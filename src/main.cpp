#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "ESP32_AP";
const char* password = "12345678";

WebServer server(80);

// HTML gói sẵn trong code (PROGMEM để lưu ở flash, không chiếm RAM)
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <title>ESP32 WebServer</title>
</head>
<body>
  <h1>Xin chào từ ESP32!</h1>
  <p>Đây là trang HTML không dùng SPIFFS.</p>
</body>
</html>
)rawliteral";

void setup() {
  Serial.begin(115200);

  WiFi.softAP(ssid, password);
  Serial.print("AP IP: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", HTTP_GET, []() {
    server.send_P(200, "text/html", index_html);
  });

  server.begin();
}

void loop() {
  server.handleClient();
}
