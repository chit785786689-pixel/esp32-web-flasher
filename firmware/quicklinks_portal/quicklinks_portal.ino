#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include "portal_html.h"

const char* AP_SSID = "MYM-QuickLinks";
const char* AP_PASS = "12345678";

const byte DNS_PORT = 53;
DNSServer dnsServer;
WebServer server(80);

void handleRoot() {
  server.sendHeader("Cache-Control", "no-cache, no-store, must-revalidate");
  server.send_P(200, "text/html; charset=utf-8", PORTAL_HTML, sizeof(PORTAL_HTML) - 1);
}

void handleChrome() {
  server.sendHeader("Location", "intent://com.android.settings/#Intent;scheme=android-app;end", true);
  server.send(302, "text/plain", "");
}

void handleNotFound() {
  String apIp = WiFi.softAPIP().toString();
  if (server.hostHeader() != apIp) {
    server.sendHeader("Location", String("http://") + apIp + "/", true);
    server.send(302, "text/plain", "");
    return;
  }
  handleRoot();
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);

  dnsServer.start(DNS_PORT, "*", WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/chrome", handleChrome);
  server.onNotFound(handleNotFound);
  server.begin();

  Serial.print("AP IP: ");
  Serial.println(WiFi.softAPIP());
}

void loop() {
  dnsServer.processNextRequest();
  server.handleClient();
}
