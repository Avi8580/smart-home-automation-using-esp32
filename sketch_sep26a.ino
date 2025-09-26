#include <WiFi.h>
#include <WebServer.h>

int gpio[8] = {13, 12, 14, 27, 26, 25, 33, 32}; // GPIO pins for lamps
int led_green = 2;  // Green LED for connection status
int led_yellow = 4; // Yellow LED for connection status

IPAddress local_IP(172, 14, 2, 143); // Adjusted static IP address
IPAddress gateway(172, 14, 0, 1);   // Corrected gateway address
IPAddress subnet(255, 255, 240, 0); // Correct subnet mask

const char* ssid = "ISBM_Wifi";
const char* password = "isbmnande";

WebServer server(80);
bool switchStates[8] = {false, false, false, false, false, false, false, false}; // States of switches

// Generate HTML dynamically for the web interface
String generateHTML() {
  String html = "<html><head><style>";
  html += "/* From Uiverse.io by Shoh2008 */ "
          ".checkbox-wrapper-8 .tgl { display: none; }"
          ".checkbox-wrapper-8 .tgl, .checkbox-wrapper-8 .tgl:after, .checkbox-wrapper-8 .tgl:before, "
          ".checkbox-wrapper-8 .tgl *, .checkbox-wrapper-8 .tgl *:after, .checkbox-wrapper-8 .tgl *:before, "
          ".checkbox-wrapper-8 .tgl + .tgl-btn { box-sizing: border-box; }"
          ".checkbox-wrapper-8 .tgl + .tgl-btn { outline: 0; display: block; width: 4em; height: 2em; position: relative; "
          "cursor: pointer; user-select: none; }"
          ".checkbox-wrapper-8 .tgl + .tgl-btn:after, .checkbox-wrapper-8 .tgl + .tgl-btn:before { position: relative; "
          "display: block; content: ''; width: 50%; height: 100%; }"
          ".checkbox-wrapper-8 .tgl + .tgl-btn:after { left: 0; }"
          ".checkbox-wrapper-8 .tgl:checked + .tgl-btn:after { left: 50%; }"
          ".checkbox-wrapper-8 .tgl-skewed + .tgl-btn { overflow: hidden; transform: skew(-10deg); "
          "transition: all 0.2s ease; font-family: sans-serif; background: #888; }"
          ".checkbox-wrapper-8 .tgl-skewed + .tgl-btn:after, .checkbox-wrapper-8 .tgl-skewed + .tgl-btn:before { "
          "transform: skew(10deg); display: inline-block; transition: all 0.2s ease; width: 100%; text-align: center; "
          "position: absolute; line-height: 2em; font-weight: bold; color: #fff; text-shadow: 0 1px 0 rgba(0, 0, 0, 0.4); }"
          ".checkbox-wrapper-8 .tgl-skewed + .tgl-btn:after { left: 100%; content: attr(data-tg-on); }"
          ".checkbox-wrapper-8 .tgl-skewed + .tgl-btn:before { left: 0; content: attr(data-tg-off); }"
          ".checkbox-wrapper-8 .tgl-skewed:checked + .tgl-btn { background: #86d993; }"
          ".checkbox-wrapper-8 .tgl-skewed:checked + .tgl-btn:before { left: -100%; }"
          ".checkbox-wrapper-8 .tgl-skewed:checked + .tgl-btn:after { left: 0; }";
  html += "</style></head><body>";
  html += "<h1>ESP32 Lamp Control</h1>";

  for (int i = 0; i < 8; i++) {
    html += "<div style='display: flex; align-items: center; margin-bottom: 10px;'>";
    html += "<span style='margin-right: 10px;'>Lamp " + String(i + 1) + ":</span>";
    html += "<div class='checkbox-wrapper-8'>";
    html += "<input type='checkbox' id='cb3-" + String(i) + "' class='tgl tgl-skewed' onchange=\"window.location.href='/toggle?id=" + String(i) + "&state=' + (this.checked ? '1' : '0');\"";
    if (switchStates[i]) {
      html += " checked";
    }
    html += ">";
    html += "<label for='cb3-" + String(i) + "' data-tg-on='ON' data-tg-off='OFF' class='tgl-btn'></label>";
    html += "</div>";
    html += "</div>";
  }

  html += "</body></html>";
  return html;
}

void handleRoot() {
  server.send(200, "text/html", generateHTML());
}

void handleToggle() {
  if (server.hasArg("id") && server.hasArg("state")) {
    int id = server.arg("id").toInt();
    if (id >= 0 && id < 8) {
      switchStates[id] = server.arg("state").toInt();
      Serial.printf("Switch %d toggled to %s\n", id + 1, switchStates[id] ? "ON" : "OFF");
      binary(switchStates);
    }
  }
  server.sendHeader("Location", "/");
  server.send(303);
}

void binary(bool switchStates[8]) {
  for (int i = 0; i < 8; i++) {
    digitalWrite(gpio[i], switchStates[i] ? HIGH : LOW);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(led_green, OUTPUT);
  pinMode(led_yellow, OUTPUT);

  // Configure Static IP
  if (!WiFi.config(local_IP, gateway, subnet)) {
    Serial.println("Failed to configure static IP");
    while (true); // Halt if static IP configuration fails
  }

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
    digitalWrite(led_green, LOW);
    digitalWrite(led_yellow, HIGH);
  }

  Serial.println("Connected to WiFi!");
  digitalWrite(led_green, HIGH);
  digitalWrite(led_yellow, LOW);
  Serial.printf("ESP32 IP Address: %s\n", WiFi.localIP().toString().c_str());

  for (int i = 0; i < 8; i++) {
    pinMode(gpio[i], OUTPUT);
    digitalWrite(gpio[i], LOW);
  }

  server.on("/", handleRoot);
  server.on("/toggle", handleToggle);
  server.begin();

  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();
}void setup() {
  // put your setup code here, to run once:

}

void loop() {
  // put your main code here, to run repeatedly:

}
