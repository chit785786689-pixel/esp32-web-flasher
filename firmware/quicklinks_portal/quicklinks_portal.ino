#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <Preferences.h>
#include "portal_html.h"

const char* AP_SSID = "MYM-QuickLinks";
const char* AP_PASS = "12345678";

const IPAddress AP_IP(192, 168, 4, 1);
const IPAddress AP_MASK(255, 255, 255, 0);
const IPAddress AP_LEASE_START(192, 168, 4, 2);
const IPAddress AP_DNS_PUBLIC(8, 8, 8, 8);

const byte DNS_PORT = 53;
DNSServer dnsServer;
WebServer server(80);
Preferences prefs;

String savedStaSsid = "";
String savedStaPass = "";
bool hasSavedSta = false;
bool captiveDnsActive = false;
volatile bool staConnected = false;
volatile bool naptEnabled = false;
unsigned long pendingRestartAt = 0;

String escapeJson(const String& in) {
  String out;
  out.reserve(in.length() + 8);
  for (size_t i = 0; i < in.length(); i++) {
    char c = in[i];
    switch (c) {
      case '\"': out += "\\\""; break;
      case '\\': out += "\\\\"; break;
      case '\b': out += "\\b"; break;
      case '\f': out += "\\f"; break;
      case '\n': out += "\\n"; break;
      case '\r': out += "\\r"; break;
      case '\t': out += "\\t"; break;
      default:
        if (static_cast<uint8_t>(c) < 0x20) {
          out += ' ';
        } else {
          out += c;
        }
        break;
    }
  }
  return out;
}

void onNetworkEvent(arduino_event_id_t event, arduino_event_info_t info) {
  (void)info;
  switch (event) {
    case ARDUINO_EVENT_WIFI_STA_GOT_IP:
      staConnected = true;
      naptEnabled = WiFi.AP.enableNAPT(true);
      Serial.print("STA Got IP: ");
      Serial.println(WiFi.localIP());
      Serial.print("NAPT Enabled: ");
      Serial.println(naptEnabled ? "YES" : "NO");
      break;
    case ARDUINO_EVENT_WIFI_STA_LOST_IP:
    case ARDUINO_EVENT_WIFI_STA_DISCONNECTED:
      WiFi.AP.enableNAPT(false);
      staConnected = false;
      naptEnabled = false;
      break;
    default:
      break;
  }
}

void sendNoCacheHeaders() {
  server.sendHeader("Cache-Control", "no-cache, no-store, must-revalidate");
  server.sendHeader("Pragma", "no-cache");
  server.sendHeader("Expires", "0");
}

void handleRoot() {
  sendNoCacheHeaders();
  server.send_P(200, "text/html; charset=utf-8", PORTAL_HTML, sizeof(PORTAL_HTML) - 1);
}

void handleChrome() {
  server.sendHeader("Location", "intent://com.android.settings/#Intent;scheme=android-app;end", true);
  server.send(302, "text/plain", "");
}

void handleWifiStatus() {
  sendNoCacheHeaders();
  bool connected = (WiFi.status() == WL_CONNECTED) && staConnected;
  String json = "{";
  json += "\"connected\":";
  json += connected ? "true" : "false";
  json += ",\"napt\":";
  json += (connected && naptEnabled) ? "true" : "false";
  json += ",\"configured\":";
  json += hasSavedSta ? "true" : "false";
  json += ",\"ssid\":\"";
  json += escapeJson(connected ? WiFi.SSID() : savedStaSsid);
  json += "\",\"staIp\":\"";
  json += connected ? WiFi.localIP().toString() : "";
  json += "\",\"rssi\":";
  json += connected ? String(WiFi.RSSI()) : String(0);
  json += ",\"apSsid\":\"";
  json += escapeJson(AP_SSID);
  json += "\",\"apIp\":\"";
  json += AP_IP.toString();
  json += "\"}";
  server.send(200, "application/json; charset=utf-8", json);
}

void handleWifiScan() {
  sendNoCacheHeaders();
  int count = WiFi.scanNetworks(false, false);
  String json = "{\"networks\":[";
  if (count > 0) {
    // Collect unique SSIDs keeping strongest RSSI
    const int MAX_OUT = 15;
    String seenSsid[MAX_OUT];
    int seenRssi[MAX_OUT];
    bool seenEnc[MAX_OUT];
    int outCount = 0;

    for (int i = 0; i < count; i++) {
      String ssid = WiFi.SSID(i);
      if (ssid.length() == 0 || ssid == AP_SSID) continue;
      int rssi = WiFi.RSSI(i);
      bool enc = (WiFi.encryptionType(i) != WIFI_AUTH_OPEN);

      int existing = -1;
      for (int j = 0; j < outCount; j++) {
        if (seenSsid[j] == ssid) {
          existing = j;
          break;
        }
      }
      if (existing >= 0) {
        if (rssi > seenRssi[existing]) {
          seenRssi[existing] = rssi;
          seenEnc[existing] = enc;
        }
      } else if (outCount < MAX_OUT) {
        seenSsid[outCount] = ssid;
        seenRssi[outCount] = rssi;
        seenEnc[outCount] = enc;
        outCount++;
      }
    }

    // Sort strongest signal first
    for (int i = 0; i < outCount - 1; i++) {
      for (int j = i + 1; j < outCount; j++) {
        if (seenRssi[j] > seenRssi[i]) {
          String ts = seenSsid[i]; seenSsid[i] = seenSsid[j]; seenSsid[j] = ts;
          int tr = seenRssi[i]; seenRssi[i] = seenRssi[j]; seenRssi[j] = tr;
          bool te = seenEnc[i]; seenEnc[i] = seenEnc[j]; seenEnc[j] = te;
        }
      }
    }

    for (int i = 0; i < outCount; i++) {
      if (i > 0) json += ",";
      json += "{\"ssid\":\"";
      json += escapeJson(seenSsid[i]);
      json += "\",\"rssi\":";
      json += String(seenRssi[i]);
      json += ",\"secured\":";
      json += seenEnc[i] ? "true" : "false";
      json += "}";
    }
  }
  WiFi.scanDelete();
  json += "]}";
  server.send(200, "application/json; charset=utf-8", json);
}

void handleWifiConnect() {
  sendNoCacheHeaders();
  String ssid = server.hasArg("ssid") ? server.arg("ssid") : "";
  String pass = server.hasArg("pass") ? server.arg("pass") : "";
  ssid.trim();

  if (ssid.length() == 0 || ssid.length() > 32) {
    server.send(400, "application/json; charset=utf-8", "{\"ok\":false,\"error\":\"Invalid SSID\"}");
    return;
  }

  prefs.begin("wifi_cfg", false);
  prefs.putString("ssid", ssid);
  prefs.putString("pass", pass);
  prefs.end();

  savedStaSsid = ssid;
  savedStaPass = pass;
  hasSavedSta = true;

  server.send(200, "application/json; charset=utf-8",
              "{\"ok\":true,\"restarting\":true,\"ssid\":\"" + escapeJson(ssid) + "\"}");
  pendingRestartAt = millis() + 900;
}

void handleWifiDisconnect() {
  sendNoCacheHeaders();
  prefs.begin("wifi_cfg", false);
  prefs.remove("ssid");
  prefs.remove("pass");
  prefs.end();

  savedStaSsid = "";
  savedStaPass = "";
  hasSavedSta = false;

  server.send(200, "application/json; charset=utf-8", "{\"ok\":true,\"restarting\":true}");
  pendingRestartAt = millis() + 900;
}

void handleNotFound() {
  if (captiveDnsActive) {
    String apIpStr = AP_IP.toString();
    if (server.hostHeader() != apIpStr) {
      server.sendHeader("Location", String("http://") + apIpStr + "/", true);
      server.send(302, "text/plain", "");
      return;
    }
  }
  handleRoot();
}

void setup() {
  Serial.begin(115200);
  delay(200);

  prefs.begin("wifi_cfg", true);
  savedStaSsid = prefs.getString("ssid", "");
  savedStaPass = prefs.getString("pass", "");
  prefs.end();
  hasSavedSta = savedStaSsid.length() > 0;

  Network.onEvent(onNetworkEvent);

  WiFi.STA.begin();
  WiFi.setAutoReconnect(true);

  WiFi.AP.begin();
  // Advertise public DNS (8.8.8.8) when upstream router is configured so NAPT internet works,
  // or local AP IP (192.168.4.1) when offline so Captive Portal popup triggers automatically.
  WiFi.AP.config(AP_IP, AP_IP, AP_MASK, AP_LEASE_START, hasSavedSta ? AP_DNS_PUBLIC : AP_IP);
  WiFi.AP.create(AP_SSID, AP_PASS);
  WiFi.AP.waitStatusBits(ESP_NETIF_STARTED_BIT, 1000);

  if (hasSavedSta) {
    Serial.print("Connecting to saved Wi-Fi: ");
    Serial.println(savedStaSsid);
    if (savedStaPass.length() > 0) {
      WiFi.begin(savedStaSsid.c_str(), savedStaPass.c_str());
    } else {
      WiFi.begin(savedStaSsid.c_str());
    }
    captiveDnsActive = false;
  } else {
    dnsServer.start(DNS_PORT, "*", AP_IP);
    captiveDnsActive = true;
  }

  server.on("/", HTTP_GET, handleRoot);
  server.on("/chrome", HTTP_GET, handleChrome);
  server.on("/api/wifi/status", HTTP_GET, handleWifiStatus);
  server.on("/api/wifi/scan", HTTP_GET, handleWifiScan);
  server.on("/api/wifi/connect", HTTP_POST, handleWifiConnect);
  server.on("/api/wifi/disconnect", HTTP_POST, handleWifiDisconnect);
  server.onNotFound(handleNotFound);
  server.begin();

  Serial.print("AP SSID: ");
  Serial.println(AP_SSID);
  Serial.print("AP IP: ");
  Serial.println(AP_IP);
}

void loop() {
  if (captiveDnsActive) {
    dnsServer.processNextRequest();
  }
  server.handleClient();

  if (pendingRestartAt > 0 && millis() >= pendingRestartAt) {
    pendingRestartAt = 0;
    ESP.restart();
  }
}
