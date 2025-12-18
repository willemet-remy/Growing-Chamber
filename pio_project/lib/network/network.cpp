#include <WiFi.h>
#include "mcp_controller.h"

//   Network configuration
const char* ssid     = "ESP32-Growing-Chamber";
const char* password = "[REDACTED_PASSWORD]";

WiFiServer server(80);

static const int MCP_PINS = 16;
bool mcpState[MCP_PINS];   // false = OFF, true = ON

const unsigned long timeoutTime = 2000;

//   Network init
void network_init() {

  // MCP assumed initialized in main
  for (int i = 0; i < MCP_PINS; i++) {
    mcpState[i] = false;
    mcpWritePin(i, false);   // ensure OFF at startup
  }

  WiFi.softAP(ssid, password);
  server.begin();

  Serial.print("AP started. IP: ");
  Serial.println(WiFi.softAPIP());
}

// Network loop
void network_loop() {

  WiFiClient client = server.available();
  if (!client) return;

  Serial.println("New client connected");

  unsigned long startTime = millis();
  String request;

  while (client.connected() && millis() - startTime < timeoutTime) {
    if (!client.available()) continue;

    char c = client.read();
    if (c == '\n') break;   // read request line only
    request += c;
  }

  // Handle MCP commands
  for (int i = 0; i < MCP_PINS; i++) {
    int n = i + 1;

    if (request.indexOf("/p" + String(n) + "/on") >= 0) {
      mcpState[i] = true;
      mcpWritePin(i, true);
      Serial.printf("Pin %d -> ON\n", n);
    }
    else if (request.indexOf("/p" + String(n) + "/off") >= 0) {
      mcpState[i] = false;
      mcpWritePin(i, false);
      Serial.printf("Pin %d -> OFF\n", n);
    }
  }

  //HTTP response
  client.println("HTTP/1.1 200 OK");
  client.println("Content-Type: text/html");
  client.println("Connection: close");
  client.println();

  client.println("<!DOCTYPE html><html>");
  client.println("<head>");
  client.println("<meta name='viewport' content='width=device-width, initial-scale=1'>");
  client.println("<style>");
  client.println("body{font-family:monospace;text-align:center}");
  client.println(".pin{display:inline-block;margin:6px}");
  client.println(".on{background:#7fbf7f;padding:10px 20px;border:none}");
  client.println(".off{background:#ccc;padding:10px 20px;border:none}");
  client.println("</style></head>");

  client.println("<body>");
  client.println("<h2>MCP Control</h2>");

  for (int i = 0; i < MCP_PINS; i++) {
    int n = i + 1;
    client.print("<div class='pin'>Pin ");
    client.print(n);
    client.print("<br>");

    if (mcpState[i]) {
      client.print("<a href='/p");
      client.print(n);
      client.println("/off'><button class='on'>ON</button></a>");
    } else {
      client.print("<a href='/p");
      client.print(n);
      client.println("/on'><button class='off'>OFF</button></a>");
    }
    client.println("</div>");
  }

  client.println("</body></html>");
  client.stop();
}
