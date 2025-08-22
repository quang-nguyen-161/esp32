#include <WiFi.h>
#include <WebServer.h>

const char* softAP_ssid = "ESP32_AP";
const char* softAP_password = "12345678";

String local_ssid = "";
String local_password = "";

WebServer server(80);


const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset="UTF-8">
  <title>WiFi Login</title>
  <style>
    body {
      font-family: Arial, sans-serif;
      background: #f4f6f8;
      display: flex;
      justify-content: center;
      align-items: center;
      height: 100vh;
      margin: 0;
    }
    form {
      background: #fff;
      padding: 20px 25px;
      border-radius: 10px;
      box-shadow: 0 4px 12px rgba(0,0,0,0.1);
      width: 300px;
    }
    label {
      display: block;
      margin-bottom: 6px;
      font-weight: bold;
    }
    input[type="text"], input[type="password"] {
      width: 100%;
      padding: 8px;
      margin-bottom: 15px;
      border: 1px solid #ccc;
      border-radius: 6px;
      box-sizing: border-box;
    }
    input[type="text"]:focus, input[type="password"]:focus {
      border-color: #2563eb;
      outline: none;
    }
    input[type="submit"] {
      width: 100%;
      padding: 10px;
      background: #2563eb;
      color: #fff;
      border: none;
      border-radius: 6px;
      font-weight: bold;
      cursor: pointer;
    }
    input[type="submit"]:hover {
      background: #1d4ed8;
    }
  </style>
</head>
<body>
  <form method="POST" action="/connect">
    <label for="ssid">SSID:</label>
    <input type="text" id="ssid" name="ssid" placeholder="Nhập tên Wi-Fi">
    
    <label for="password">Password:</label>
    <input type="password" id="password" name="password" placeholder="Nhập mật khẩu">
    
    <input type="submit" value="Connect">
  </form>
</body>
</html>

)rawliteral";

void setup() {
  Serial.begin(115200);

  WiFi.softAP(softAP_ssid, softAP_password);
  Serial.print("AP IP: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", HTTP_GET, []() {
    server.send(200, "text/html", index_html);
    Serial.println("Connect to main page");
  });
  server.on("/connect", HTTP_POST,[]() {
    local_ssid = server.arg("ssid");
    local_password = server.arg("password");
    Serial.println(local_ssid);
    Serial.println(local_password);
  });

  
  server.begin();
}

void loop() {
  server.handleClient();
}
