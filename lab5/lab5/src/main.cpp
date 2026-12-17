#include <Arduino.h>
const int LdrPin = 39;  
int sensorValue = 0;  
#define relay1 4
bool light=0;
float avg1=analogRead(LdrPin);
unsigned long delayTime1=30;

void setup() 
{
  Serial.begin(115200);
  pinMode(relay1,OUTPUT);
}

void loop() 
{
  
 if ((millis() - delayTime1) > 100)
 {
  sensorValue = analogRead(LdrPin);
  avg1=(((avg1*29)+sensorValue)/30); //moving avg 30

  //motion detect
  if(sensorValue>avg1+400) light=1; else light=0;
  
  Serial.print(avg1);
  Serial.print(" ");
  Serial.print(sensorValue);
  Serial.println(light?"\tLight on":"\tLight off");
  digitalWrite(relay1,light);
  delayTime1=millis();
 }
}
