#include <LiquidCrystal.h>
LiquidCrystal lcd(19, 23, 18, 27, 26, 15);
#include <SoftwareSerial.h>
#define MYPORT_TX 4
#define MYPORT_RX 2
EspSoftwareSerial::UART mySerial;
#include <TinyGPS++.h>
#define GPS_BAUDRATE 9600 
TinyGPSPlus gps;
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_ADXL345_U.h> 
Adafruit_ADXL345_Unified accel = Adafruit_ADXL345_Unified();
const int KEY=32;
const int BUZZ=13;
int   k=0;
float x;
float y;
int   flag=0;
int   flag1=0;
int   flag2=0;
int   flag3=0;
int   flag4=0;
int   flag5=0;
int   count=0;
int   q=0;
void setup() {
  lcd.begin(16, 2);
  lcd.setCursor(0,0);
  lcd.print("   WELCOME      ");
  lcd.setCursor(0,1);
  lcd.print(" SYSTEM NORMAL  ");  
  pinMode(KEY,INPUT);
  pinMode(BUZZ,OUTPUT);      
  digitalWrite(KEY,HIGH);  
  digitalWrite(BUZZ,LOW);        
  Serial.begin(9600);
  Serial.println("WELCOME");
  mySerial.begin(9600, SWSERIAL_8N1, MYPORT_RX, MYPORT_TX, false);
  Serial2.begin(GPS_BAUDRATE);  
  Serial.println("Checking I2C device...");
   if(!accel.begin())
   {
   Serial.println("No valid sensor found");
   while(1);
   }
}
 
void loop() {
    if(digitalRead(KEY)==LOW)
    {
    digitalWrite(BUZZ,HIGH);  
    lcd.setCursor(0,0);
    lcd.print("   EMERGENCY    ");
    lcd.setCursor(0,1);
    lcd.print("    REQUIRED    ");    
    Serial2.begin(GPS_BAUDRATE);
    gpss();
    lcd.clear();  
    lcd.setCursor(0,0);
    lcd.print(gps.location.lat(), 6);
    lcd.setCursor(0,1);
    lcd.print(gps.location.lng(), 6);      
    delay(1000);  
    mySerial.begin(9600);  
    mySerial.println("AT"); 
    delay(1000);
    mySerial.println("AT+CMGF=1"); 
    delay(1000);
    mySerial.println("AT+CMGS=\"+91XXXXXXXXXX\"");
    delay(1000);
    mySerial.print("ALERT,EMERGENCY REQUIRED AT LOCATION: https://www.google.co.in/maps/place/");    
    mySerial.print(gps.location.lat(), 6);
    mySerial.print(",");
    mySerial.print(gps.location.lng(), 6);
    delay(1000);
    mySerial.write(26);
    lcd.setCursor(0,0);
    lcd.print("   WELCOME      ");
    lcd.setCursor(0,1);
    lcd.print(" SYSTEM NORMAL  ");  
    }        
   sensors_event_t event;
   accel.getEvent(&event);
   Serial.print("X: ");
   Serial.println(event.acceleration.x);
   x=event.acceleration.x;
 
   Serial.print("Y: ");
   Serial.println(event.acceleration.y);
   y=event.acceleration.y;
   delay(500);
   if((y<-9)||(y>9)||(x<-9)||(x>9))
   {
    digitalWrite(BUZZ,HIGH);  
    lcd.setCursor(0,0);
    lcd.print("    ACCIDENT    ");
    lcd.setCursor(0,1);
    lcd.print("    DETECTED    ");    
    Serial2.begin(GPS_BAUDRATE);
    gpss();
    lcd.clear();  
    lcd.setCursor(0,0);
    lcd.print(gps.location.lat(), 6);
    lcd.setCursor(0,1);
    lcd.print(gps.location.lng(), 6);      
    delay(1000);  
    mySerial.begin(9600);  
    mySerial.println("AT");
    delay(1000);
    mySerial.println("AT+CMGF=1");
    delay(1000);
    mySerial.println("AT+CMGS=\"+91XXXXXXXXXX\"");
    delay(1000);
    mySerial.print("ALERT,ACCIDENT DETECTED FOR VEH.NO.TS1234 AT LOCATION: https://www.google.co.in/maps/place/");    
    mySerial.print(gps.location.lat(), 6);
    mySerial.print(",");
    mySerial.print(gps.location.lng(), 6);
    delay(1000);
    mySerial.write(26);
    lcd.setCursor(0,0);
    lcd.print("   WELCOME      ");
    lcd.setCursor(0,1);
    lcd.print(" SYSTEM NORMAL  ");  
   }
}
  void gpss()
 {
    for(k=0;k<=20;k++)
    {
    while (Serial2.available() > 0)
    {
    gps.encode(Serial2.read());
    if (gps.location.isUpdated())
    {
      Serial.print("Latitude= ");
      Serial.print(gps.location.lat(), 6);
      Serial.print(" Longitude= ");
      Serial.println(gps.location.lng(), 6);
    delay(1000);
    }
    }
    delay(500);
    }  
 
 }
