#include <WiFi.h>

const char* ssid = "TENDA FACULTY";
const char* password = "msme@chn85";

const int ledPin = 22;
WiFiServer server(80);

// --- HTML Page Stored as a Raw String ---
const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
  <head>
    <title>LED Control Interface</title>
    <style>
      /* --- Global Styles --- */
      body {
        font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif; /* Modern font */
        background-color: #f4f7f9; /* Light, subtle background */
        color: #333; /* Dark text for contrast */
        text-align: center;
        margin: 0;
        padding: 50px 20px;
        display: flex; /* For centering content */
        flex-direction: column;
        align-items: center;
        min-height: 100vh;
        box-sizing: border-box;
      }

      /* --- Header Style --- */
      h2 {
        color: #2c3e50; /* A strong, dark blue for the title */
        font-size: 2.2em;
        margin-bottom: 40px;
        border-bottom: 3px solid #3498db; /* A blue underline for emphasis */
        padding-bottom: 10px;
        display: inline-block; /* Makes the border only as wide as the text */
      }

      /* --- Button Container --- */
      .control-panel {
        display: flex;
        gap: 30px; /* Space between the buttons */
        padding: 30px;
        background-color: #ffffff; /* White card background */
        border-radius: 15px; /* Rounded corners for the panel */
        box-shadow: 0 4px 15px rgba(0, 0, 0, 0.1); /* Subtle shadow for depth */
      }

      /* --- Link (Anchor) Styling --- */
      a {
        text-decoration: none; /* Removes the default link underline */
        transition: transform 0.2s; /* Smooth hover effect */
      }

      a:hover {
        transform: translateY(-3px); /* Lifts the button slightly on hover */
      }

      /* --- Button Base Styling --- */
      button {
        font-size: 1.5em; /* Large, easy-to-read text */
        padding: 15px 35px;
        border: none;
        border-radius: 10px;
        cursor: pointer;
        font-weight: bold;
        transition: background-color 0.3s, box-shadow 0.3s;
        width: 180px; /* Fixed width for uniform size */
        height: 80px;
      }

      /* --- ON Button Specific Style --- */
      .on-button {
        background-color: #2ecc71; /* Green for 'ON' */
        color: white;
      }

      .on-button:hover {
        background-color: #27ae60; /* Darker green on hover */
        box-shadow: 0 5px 10px rgba(46, 204, 113, 0.4); /* Green shadow */
      }

      /* --- OFF Button Specific Style --- */
      .off-button {
        background-color: #e74c3c; /* Red for 'OFF' */
        color: white;
      }

      .off-button:hover {
        background-color: #c0392b; /* Darker red on hover */
        box-shadow: 0 5px 10px rgba(231, 76, 60, 0.4); /* Red shadow */
      }
    </style>
  </head>
  <body>
    <h2>ESP32 External LED Control</h2>
    <div class="control-panel">
      <a href="/LED=ON">
        <button class="on-button">Turn ON</button>
      </a>
      
      <a href="/LED=OFF">
        <button class="off-button">Turn OFF</button>
      </a>
    </div>
  </body>
</html>
)rawliteral";

void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  Serial.print("Connecting to WiFi");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }

  Serial.println("\nConnected to WiFi!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  server.begin();
}

void loop() {
  WiFiClient client = server.available();
  if (client) {
    Serial.println("Client connected");
    String request = client.readStringUntil('\r');
    Serial.println(request);
    client.flush();

    if (request.indexOf("/LED=ON") != -1) {
      digitalWrite(ledPin, HIGH);
    } else if (request.indexOf("/LED=OFF") != -1) {
      digitalWrite(ledPin, LOW);
    }

    client.println("HTTP/1.1 200 OK");
    client.println("Content-type:text/html");
    client.println();
    client.print(webpage);  // serve the page
    client.println();

    client.stop();
    delay(100);
    Serial.println("Client disconnected");
  }
}
