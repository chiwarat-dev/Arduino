#define BLYNK_PRINT Serial

#define BLYNK_TEMPLATE_ID "TMPL6h-tawAco"
#define BLYNK_TEMPLATE_NAME "LED4"
#define BLYNK_AUTH_TOKEN "eiWm6G3mUzqk_tJ6bY_lOB8gi3sF9QN4"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>


char ssid[] = "YEENLEE";
char pass[] = "0989532275";

int ledPins[] = {0,1,2,3}; // ตั้งค่าพอร์ตของ LED

BlynkTimer timer;

void setup()
{
  Serial.begin(9600);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  for (int i = 0; i < 4; i++)
  {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
  }
}

void loop()
{
  Blynk.run();
  timer.run();
}

BLYNK_WRITE(V0) // ปุ่มสำหรับ LED ที่ 1
{
  int pinValue = param.asInt();
  digitalWrite(ledPins[0], pinValue);
  Serial.println(pinValue); // แสดงค่า pinValue ใน Serial Monitor
  if (pinValue >= 1) {
    
    digitalWrite(ledPins[1], HIGH); // เปิด LED ที่ 1 หากมีการกดปุ่ม
  } else {
    digitalWrite(ledPins[0], LOW); // ปิด LED ที่ 1 หากไม่มีการกดปุ่ม
  }
}

 /* digitalWrite(ledPins[0], pinValue);
}
*/
BLYNK_WRITE(V1) // ปุ่มสำหรับ LED ที่ 1
{
  int pinValue = param.asInt();
  digitalWrite(ledPins[1], pinValue);
  Serial.println(pinValue); // แสดงค่า pinValue ใน Serial Monitor
  if (pinValue >= 1) {
    digitalWrite(ledPins[1], HIGH); // เปิด LED ที่ 1 หากมีการกดปุ่ม
  } else {
    digitalWrite(ledPins[0], LOW); // ปิด LED ที่ 1 หากไม่มีการกดปุ่ม
  }
}

BLYNK_WRITE(V2) // ปุ่มสำหรับ LED ที่ 1
{
  int pinValue = param.asInt();
  digitalWrite(ledPins[2], pinValue);
  Serial.println(pinValue); // แสดงค่า pinValue ใน Serial Monitor
  if (pinValue >= 1) {
    digitalWrite(ledPins[1], HIGH); // เปิด LED ที่ 1 หากมีการกดปุ่ม
  } else {
    digitalWrite(ledPins[0], LOW); // ปิด LED ที่ 1 หากไม่มีการกดปุ่ม
  }
}

BLYNK_WRITE(V3) // ปุ่มสำหรับ LED ที่ 1
{
  int pinValue = param.asInt();
  digitalWrite(ledPins[3], pinValue);
  Serial.println(pinValue); // แสดงค่า pinValue ใน Serial Monitor
  if (pinValue >= 1) {
    digitalWrite(ledPins[1], HIGH); // เปิด LED ที่ 1 หากมีการกดปุ่ม
  } else {
    digitalWrite(ledPins[0], LOW); // ปิด LED ที่ 1 หากไม่มีการกดปุ่ม
  }
}