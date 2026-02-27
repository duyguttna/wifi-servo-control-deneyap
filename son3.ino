#include <WiFi.h>
#include <ESP32Servo.h>

Servo myservo;
static const int servoPin = D9;

const char* ssid = "YOUR_SSID";
const char* password = "YOUR_PASSWORD";

WiFiServer server(80);
String header;
String valueString = String(5);

int pos1 = 0;
int pos2 = 0;

void setup() {
  Serial.begin(115200);
  myservo.attach(servoPin);

  Serial.print("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected.");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
  while (WiFi.status() != WL_CONNECTED) {
  delay(500);
  Serial.print(".");
}
Serial.println("");
Serial.println("WiFi connected.");
Serial.println("IP address: ");
Serial.println(WiFi.localIP());
  server.begin();
}

void loop() {
  WiFiClient client = server.available();

  if (client) {
    Serial.println("New Client.");
    String currentLine = "";

    while (client.connected()) {
      if (client.available()) {
        char c = client.read();
        Serial.write(c);
        header += c;

        if (c == '\n') {
          if (currentLine.length() == 0) {

            
             if (header.indexOf("GET /?value=") >= 0) {
            pos1 = header.indexOf('=');
             pos2 = header.indexOf('&');
              valueString = header.substring(pos1 + 1, pos2);
              int servoPos = valueString.toInt();
              if (servoPos >= 0 && servoPos <= 180) {
              myservo.write(servoPos);
              delay(15);
              Serial.println(valueString);
             }
}

            client.println("HTTP/1.1 200 OK");
            client.println("Content-type:text/html");
            client.println("Connection: close");
            client.println();

            client.println("<!DOCTYPE html><html>");
            client.println("<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">");
            client.println("<link rel=\"icon\" href=\"data:,\">");
            client.println("<style>body { text-align: center; font-family: 'Trebuchet MS', Arial; margin: auto; }");
            client.println(".slider { width: 300px; }</style>");
            client.println("<script src=\"https://ajax.googleapis.com/ajax/libs/jquery/3.3.1/jquery.min.js\"></script>");

            client.println("</head><body><h1>Deneyap Mini v2 with Servo</h1>");
            client.println("<p>Position: <span id=\"servoPos\"></span></p>");
            client.println("<input type=\"range\" min=\"0\" max=\"180\" class=\"slider\" id=\"servoSlider\" onchange=\"servo(this.value)\">");

            client.println("<script>");
            client.println("var slider = document.getElementById(\"servoSlider\");");
            client.println("var servoP = document.getElementById(\"servoPos\");");
            client.println("slider.oninput = function() { servoP.innerHTML = this.value; }");
            client.println("$.ajaxSetup({timeout:1000});");
            client.println("function servo(pos) { $.get(\"/?value=\" + pos + \"&\"); }</script>");
            
            client.println("<br>");
            client.println("<br>");



            client.println("<button style='background-color:red;color:white;width:20%;'> ILERI </button>"
            "<button style='background-color:red;color:white;width:20%;'> GERI </button>"
            "<button style='background-color:red;color:white;width:20%;'> SAG </button>"
            "<button style='background-color:red;color:white;width:20%;'> SOL </button>");
        
               
             client.println("</body></html>");




           
            client.println();
            break;
          } else {
            currentLine = "";
          }
        } else if (c != '\r') {
          currentLine += c;
        }
      }
    }
    delay(1);
    client.stop();
    Serial.println("Client disconnected.");
    header = "";
  }
}
