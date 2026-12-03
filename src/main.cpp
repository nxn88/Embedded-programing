#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#define I2C_ADDR    0x27
#define LCD_COLUMNS 16
#define LCD_LINES   2
#define R1 12
#define R2 11
#define R3 10
#define R4 9
#define C1 8
#define C2 7
#define C3 6
#define Led 4

unsigned long Ttime;
int keyindex=0;
int in1=0,in2=0,set=20;
const float BETA = 3950;
LiquidCrystal_I2C lcd(I2C_ADDR, LCD_COLUMNS, LCD_LINES);
//pototype of function
int scankey();
//[prototype of function
void checkT();


void setup() 
{
  pinMode(Led,OUTPUT);
  pinMode(R1,OUTPUT);
  pinMode(R2,OUTPUT);
  pinMode(R3,OUTPUT);
  pinMode(R4,OUTPUT);
  pinMode(C1,INPUT_PULLUP);
  pinMode(C2,INPUT_PULLUP);
  pinMode(C3,INPUT_PULLUP);
  digitalWrite(R1,HIGH);
  digitalWrite(R2,HIGH);
  digitalWrite(R3,HIGH);
  digitalWrite(R4,HIGH); 
  Serial.begin(115200);
  lcd.init();
  lcd.backlight();
  // Print something
  lcd.setCursor(0, 0);
  lcd.print(F("Hello, world!"));
  lcd.setCursor(0, 1);
  lcd.print(F("enter set temp"));
  delay(2000);
}

void loop() 
{
 int key=scankey();
 if(key!=200)
 {
     Serial.println(key);
   
     lcd.setCursor(0, 1);
     lcd.print(F("Set T:            "));
     lcd.setCursor(6, 1);
     lcd.print(key);
     set=key;
    delay(100);
 }
 checkT();
}

void checkT()
{
   if ((millis() - Ttime) > 1000)
  {
  Ttime=millis();
  int analogValue = analogRead(A0);
  float celsius = 1 / (log(1 / (1023. / analogValue - 1)) / BETA + 1.0 / 298.15) - 273.15;
  Serial.print("Temperature: ");
  Serial.print(celsius);
  Serial.println(" ℃");

   lcd.setCursor(0, 0);
   lcd.print(F("Temperature:"));
   lcd.print(celsius,1);
   lcd.print((char)223);
   lcd.print(F("C  "));

   //////////////////////////////////////////////////////////////
  // Write your code here //
    digitalWrite(4,1);
   if(celsius>set)
    {
      digitalWrite(4,0);

    }
    
  


    
   /////////////////////////////////////////////////////////////
  }
}

int scankey()
{
  int tempKey=200;
  digitalWrite(R1,LOW);
  if(digitalRead(C1)==0){ tempKey=0;}
  else if(digitalRead(C2)==0){ tempKey=10;}
  else if(digitalRead(C3)==0){ tempKey=20;}
  digitalWrite(R1,HIGH);
  
  digitalWrite(R2,LOW);
  if(digitalRead(C1)==0){ tempKey=30;}
  else if(digitalRead(C2)==0){ tempKey=40;}
  else if(digitalRead(C3)==0){ tempKey=50;}
  digitalWrite(R2,HIGH);

  digitalWrite(R3,LOW);
  if(digitalRead(C1)==0){ tempKey=60;}
  else if(digitalRead(C2)==0){ tempKey=70;}
  else if(digitalRead(C3)==0){ tempKey=80;}
  digitalWrite(R3,HIGH);
  
  digitalWrite(R4,LOW);
  if(digitalRead(C1)==0){ tempKey=90;}
  else if(digitalRead(C2)==0){ tempKey=100;}
  else if(digitalRead(C3)==0){ tempKey=110;}
  digitalWrite(R4,HIGH);
  delay(40);
  return tempKey;
}


