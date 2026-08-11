#include <WiFi.h>
#include <WebServer.h>
#include <ESP32Servo.h>


const char* ssid = "ESP32-Control";
const char* password = "12345678";


WebServer server(80);
Servo myServo;


const int servoPin = 18;
const int greenLED = 26;
const int redLED = 27;


String webpage(String status) {

  String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1">

  <title>ESP32 Servo Control</title>

  <style>
    body {
      font-family: Arial;
      text-align: center;
      background-color: #f2f2f2;
      margin-top: 50px;
    }

    h1 {
      color: #333;
    }

    h2 {
      margin: 30px;
    }

    button {
      width: 180px;
      padding: 18px;
      margin: 10px;
      font-size: 22px;
      border: none;
      border-radius: 10px;
      color: white;
      cursor: pointer;
    }

    .open {
      background-color: green;
    }

    .close {
      background-color: red;
    }
  </style>

</head>

<body>

  <h1>ESP32 Servo Control</h1>

  <h2>Status: )rawliteral";

  html += status;

  html += R"rawliteral(</h2>

  <a href="/open">
    <button class="open">Open</button>
  </a>

  <a href="/close">
    <button class="close">Close</button>
  </a>

</body>
</html>
)rawliteral";

  return html;
}


void openDoor() {

  
  myServo.write(90);

  
  digitalWrite(greenLED, HIGH);

 
  digitalWrite(redLED, LOW);

  server.send(200, "text/html", webpage("OPEN"));
}


void closeDoor() {

  
  myServo.write(0);

  digitalWrite(greenLED, LOW);

  
  digitalWrite(redLED, HIGH);

  server.send(200, "text/html", webpage("CLOSED"));
}


void setup() {

  Serial.begin(115200);

  
  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);

 
  myServo.attach(servoPin);

  
  myServo.write(0);

  digitalWrite(greenLED, LOW);
  digitalWrite(redLED, HIGH);


  WiFi.softAP(ssid, password);

  Serial.println();
  Serial.println("WiFi Access Point started");

  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP());

 

  server.on("/", []() {

    server.send(
      200,
      "text/html",
      webpage("CLOSED")
    );

  });

  server.on("/open", openDoor);

  server.on("/close", closeDoor);

  server.begin();

  Serial.println("Web server started");
}


void loop() {

  server.handleClient();
}