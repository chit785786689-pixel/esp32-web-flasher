#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>

const char* AP_SSID = "MYM-QuickLinks";
const char* AP_PASS = "12345678";

const byte DNS_PORT = 53;
DNSServer dnsServer;
WebServer server(80);

const char PORTAL_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="my">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>MYM Quick-Links Portal</title>
  <style>
    body {
      background: #0b0e1c;
      color: #eef0ff;
      font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", sans-serif;
      margin: 0;
      padding: 24px;
      display: flex;
      justify-content: center;
    }
    .box {
      width: 100%;
      max-width: 480px;
      background: #151a2e;
      border: 1px solid #232a4a;
      border-radius: 18px;
      padding: 24px;
    }
    h1 { font-size: 1.3rem; margin: 0 0 8px; color: #3fb6ff; }
    p { color: #9aa3c7; font-size: 0.9rem; margin: 0 0 18px; }
    a.btn {
      display: block;
      text-decoration: none;
      background: #6a5bff;
      color: #fff;
      padding: 12px 16px;
      border-radius: 10px;
      margin-bottom: 10px;
      font-weight: 600;
      text-align: center;
    }
    a.btn.alt { background: #1e2642; border: 1px solid #2f3a63; }
  </style>
</head>
<body>
  <div class="box">
    <h1>⚡ MYM Quick-Links</h1>
    <p>Offline ESP32 Portal — 192.168.4.1</p>
    <a class="btn" href="intent://com.android.settings/#Intent;scheme=android-app;end">Open Settings (Intent)</a>
    <a class="btn alt" href="/chrome">Chrome Helper Redirect</a>
  </div>
</body>
</html>
)rawliteral";

void handleRoot() {
  server.send_P(200, "text/html", PORTAL_HTML);
}

void handleChrome() {
  server.sendHeader("Location", "intent://com.android.settings/#Intent;scheme=android-app;end", true);
  server.send(302, "text/plain", "");
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);

  dnsServer.start(DNS_PORT, "*", WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/chrome", handleChrome);
  server.onNotFound(handleRoot);
  server.begin();

  Serial.print("AP IP: ");
  Serial.println(WiFi.softAPIP());
}

void loop() {
  dnsServer.processNextRequest();
  server.handleClient();
}
