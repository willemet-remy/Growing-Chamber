// Load Wi-Fi library
#include <WiFi.h>
#include "mcp_controller.h"

// Network credentials Here
const char* ssid     = "ESP32-Growing-Chamber";
const char* password = "[REDACTED_PASSWORD]";

// Set web server port number to 80
WiFiServer server(80);

// Variable to store the HTTP request
String header;

// MCP interface: 16 outputs (MCP pins 0..15). We track their states for the web UI.
const int MCP_PINS = 16;
String mcpState[MCP_PINS];

// Current time
unsigned long currentTime = millis();
// Previous time
unsigned long previousTime = 0;
// Define timeout time in milliseconds
const long timeoutTime = 2000;

void network_init() {
  Serial.begin(115200);

  // Do NOT call mcpInit() here - let main initialize MCP once during startup.
  // Initialize state strings (assume MCP pins are OFF after main initialization)
  for (int i = 0; i < MCP_PINS; ++i) mcpState[i] = "off";

  // Start soft AP and server
  WiFi.softAP(ssid,password);

  // Print IP address and start web server
  Serial.println("");
  Serial.println("IP address: ");
  Serial.println(WiFi.softAPIP());
  server.begin();
  Serial.println("MCP web UI available: use /pN/on or /pN/off (N=1..16) or open web page");
}

void network_loop() {
  WiFiClient client = server.available();   // Listen for incoming clients

  if (client) {                             // If a new client connects,
    currentTime = millis();
    previousTime = currentTime;
    Serial.println("New Client.");          // print a message out in the serial port
    String currentLine = "";                // make a String to hold incoming data from the client

    while (client.connected() && currentTime - previousTime <= timeoutTime) {
      // loop while the client's connected
      currentTime = millis();
      if (client.available()) {             // if there's bytes to read from the client,
        char c = client.read();             // read a byte, then
        Serial.write(c);                    // print it out the serial monitor
        header += c;
        if (c == '\n') {                    // if the byte is a newline character
          // if the current line is blank, you got two newline characters in a row.
          // that's the end of the client HTTP request, so send a response:
          if (currentLine.length() == 0) {
            // HTTP headers always start with a response code (e.g. HTTP/1.1 200 OK)
            // and a content-type so the client knows what's coming, then a blank line:
            client.println("HTTP/1.1 200 OK");
            client.println("Content-type:text/html");
            client.println("Connection: close");
            client.println();

            // handle MCP pin control requests (routes: /pN/on and /pN/off where N=1..16)
            for (int i = 0; i < MCP_PINS; ++i) {
              int n = i + 1; // displayed pin number
              String onPath = String("/p") + n + "/on";
              String offPath = String("/p") + n + "/off";
              if (header.indexOf(onPath) >= 0) {
                mcpState[i] = "on";
                mcpWritePin(i, true);
              } else if (header.indexOf(offPath) >= 0) {
                mcpState[i] = "off";
                mcpWritePin(i, false);
              }
            }

            // Display the HTML web page
            client.println("<!DOCTYPE html><html>");
            client.println("<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">");
            client.println("<link rel=\"icon\" href=\"data:,\">");
            // CSS to style the buttons
            client.println("<style>html { font-family: monospace; display: inline-block; margin: 0px auto; text-align: center;}");
            client.println(".button { background-color: yellowgreen; border: none; color: white; padding: 12px 24px;");
            client.println("text-decoration: none; font-size: 20px; margin: 4px; cursor: pointer;}");
            client.println(".button2 {background-color: gray;}");
            client.println(".pin { display:inline-block; margin:6px; text-align:center; width:120px; }");
            client.println("</style></head>");

            client.println("<body><h1>ESP32 MCP Web Server</h1>");
            client.println("<p>Control MCP pins 0..15 (shown as 1..16) — click to turn ON/OFF</p>");

            client.println("<div style=\"display:flex;flex-wrap:wrap;justify-content:center;\">");
            for (int i = 0; i < MCP_PINS; ++i) {
              int n = i + 1;
              client.println("<div class=\"pin\">\n<p>Pin " + String(n) + "</p>");
              if (mcpState[i] == "off") {
                client.println("<a href=\"/p" + String(n) + "/on\"><button class=\"button\">ON</button></a>");
              } else {
                client.println("<a href=\"/p" + String(n) + "/off\"><button class=\"button button2\">OFF</button></a>");
              }
              client.println("</div>");
            }
            client.println("</div>");
            client.println("</body></html>");

            // The HTTP response ends with another blank line
            client.println();
            // Break out of the while loop
            break;
          } else { // if you got a newline, then clear currentLine
            currentLine = "";
          }
        } else if (c != '\r') {  // if you got anything else but a carriage return character,
          currentLine += c;      // add it to the end of the currentLine
        }
      }
    }
    // Clear the header variable
    header = "";
    // Close the connection
    client.stop();
    Serial.println("Client disconnected.");
    Serial.println("");
  }
}