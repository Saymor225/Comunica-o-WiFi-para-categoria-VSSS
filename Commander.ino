#include <WiFi.h>
#include <WiFiUdp.h>
WiFiUDP udp;
unsigned char packetBuffer[255];
unsigned int localPort = 8089;
const char* ssid = "TP-Link_8D26";
const char* pass = "58426470";
int id = 2;
int pinMotorEsqA = 16;
int pinMotorEsqB = 12;
int pinMotorDirA = 14;
int pinMotorDirB = 16;
//int led1 = 33;
//int led2 = 32;
void motorValue(){
  unsigned int motorEsq =packetBuffer[id*2];
  unsigned int motorDir =packetBuffer[id*2+1];
 
  if(motorEsq <= 16 && motorEsq != 0){
    //digitalWrite(led2, HIGH);
     //delay(100);
     //digitalWrite(led2, LOW);
     //delay(100);    
    analogWrite(pinMotorEsqA, 180);
    analogWrite(pinMotorEsqB, 0);
  }else{
     //digitalWrite(led2, HIGH);
     //delay(100);
     //digitalWrite(led2, LOW);
     //delay(100);    
    analogWrite(pinMotorEsqA, 0);
    analogWrite(pinMotorEsqB, motorEsq);
  }
  
  if(motorDir <= 16 && motorDir != 0){
     //digitalWrite(led1, HIGH);
     //delay(100);
     //digitalWrite(led1, LOW);
     //delay(100);   
    analogWrite(pinMotorDirA, 180);
    analogWrite(pinMotorDirB, 0);
  }else{
     //digitalWrite(led1, HIGH);
     //delay(100);
     //digitalWrite(led1, LOW);
     //delay(100);   
    analogWrite(pinMotorDirA, 0);
    analogWrite(pinMotorDirB, motorDir);  
  }
  
}

void setup() {
   //pinMode(led1, OUTPUT);
   //pinMode(led2, OUTPUT);
  Serial.begin(115200);
  // Connect to Wifi network.
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED){
    delay(500); Serial.print(F("."));
  }
  udp.begin(localPort);
  Serial.printf("UDP server : %s:%i \n", WiFi.localIP().toString(), localPort);
}


void loop() {
  int packetSize = udp.parsePacket();
  
  Serial.print(" Received packet from : "); Serial.println(udp.remoteIP());
  Serial.print(" Size : "); Serial.println(packetSize);
  if (packetSize) {
    int len = udp.read(packetBuffer, 255);
    if (len > 0) packetBuffer[len - 1] = 0;
    //Serial.printf("Data : %x\n", packetBuffer);
    for(int i = 0; i < 9; i++)
      Serial.printf("%02X ", packetBuffer[i]);
      //digitalWrite(led1, HIGH);
      //digitalWrite(led2, HIGH);
      //delay(1000);
      //digitalWrite(led1, LOW);
      //digitalWrite(led2, LOW);
      //delay(1000);    
      Serial.println();
    //udp.beginPacket(udp.remoteIP(), udp.remotePort());
    //udp.printf("UDP packet was received OK\r\n");
    //udp.endPacket();
  }
  Serial.println("\n");
  //delay(100);
  Serial.print("[Server Connected] ");
  Serial.println (WiFi.localIP());
  
  motorValue();
}
