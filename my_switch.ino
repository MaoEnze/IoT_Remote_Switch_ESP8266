#include <ESP8266WiFi.h>
#include <ESP8266WiFiMulti.h>
#include <ESP8266WebServer.h>
#include <Servo.h>        // 引入Servo库，用于控制舵机

ESP8266WiFiMulti wifiMulti;           // 建立ESP8266WiFiMulti对象,对象名称是 'wifiMulti'
ESP8266WebServer esp8266_server(80);   // 建立网络服务器对象，该对象用于响应HTTP请求。监听端口（80）

Servo myServo;                        // 创建一个舵机对象
const int openAngle = 33;
const int closeAngle = 153;
const int initialAngle = 93;

void setup() {
  Serial.begin(9600);                 // 初始化串口通信，波特率为9600bps
  myServo.attach(0);                  // 将舵机信号引脚连接到数字引脚0

  //连接wifi
  wifiMulti.addAP("maoling", "123123456456"); // 将需要连接的一系列WiFi ID和密码输入这里
  int i = 0;
  while (wifiMulti.run() != WL_CONNECTED){
    delay(1000);
    Serial.println(i++);Serial.print(' ');
  }

  //成功连接wifi，输出信息
  Serial.println('\n');
  Serial.print("Connected to ");
  Serial.println(WiFi.SSID());
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  //建立网站
  esp8266_server.begin();
  esp8266_server.on("/", HTTP_GET, handleRoot);
  esp8266_server.on("/open", HTTP_POST, handleOpen);
  esp8266_server.on("/close", HTTP_POST, handleClose);
  esp8266_server.onNotFound(handleNotFound);

  myServo.write(initialAngle);

  Serial.println("HTTP esp8266_server started");
}

void loop() {
  esp8266_server.handleClient();
}

void handleRoot() {
  String html = "<html><body>";
  html += "<h1>Light Control</h1>";
  html += "<form action=\"/open\" method=\"POST\">";
  html += "<input type=\"submit\" value=\"OPEN\" style=\"padding:10px 20px; background-color:#4CAF50; color:white; border:none;\">";
  html += "</form><br>";
  html += "<form action=\"/close\" method=\"POST\">";
  html += "<input type=\"submit\" value=\"CLOSE\" style=\"padding:10px 20px; background-color:#f44336; color:white; border:none;\">";
  html += "</form>";
  html += "</body></html>";

  esp8266_server.send(200, "text/html", html);
}

void handleOpen() {
  Serial.println("Open");
  myServo.write(openAngle);
  delay(1000);
  myServo.write(initialAngle);
  esp8266_server.sendHeader("Location", "/");  // 重定向回主页
  esp8266_server.send(303);
}

void handleClose() {
  Serial.println("Close");
  myServo.write(closeAngle);
  delay(1000);
  myServo.write(initialAngle);
  esp8266_server.sendHeader("Location", "/");  // 重定向回主页
  esp8266_server.send(303);
}

void handleNotFound() {
  esp8266_server.send(404, "text/plain", "404: Not found");
}
