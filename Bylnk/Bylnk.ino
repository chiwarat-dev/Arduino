#define BLYNK_PRINT Serial

/* Fill in information from Blynk Device Info here */
//#define BLYNK_TEMPLATE_ID           "TMPxxxxxx"
//#define BLYNK_TEMPLATE_NAME         "Device"
//#define BLYNK_AUTH_TOKEN            "YourAuthToken"
#define BLYNK_TEMPLATE_ID "TMPL6h-tawAco"
#define BLYNK_TEMPLATE_NAME "LED4"
#define BLYNK_AUTH_TOKEN "eiWm6G3mUzqk_tJ6bY_lOB8gi3sF9QN4"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

// Your WiFi credentials.
// Set password to "" for open networks.
char ssid[] = "YEENLEE";
char pass[] = "0989532275";


#define LED1 D1 // กำหนดขาที่ใช้งานสำหรับ LED 1
#define LED2 D2 // กำหนดขาที่ใช้งานสำหรับ LED 2
#define LED3 D3 // กำหนดขาที่ใช้งานสำหรับ LED 3
#define LED4 D4 // กำหนดขาที่ใช้งานสำหรับ LED 4

#define BUTTON1 V0 // กำหนด Virtual Pin สำหรับปุ่มที่ใช้ควบคุม LED 1
#define BUTTON2 V1 // กำหนด Virtual Pin สำหรับปุ่มที่ใช้ควบคุม LED 2
#define BUTTON3 V2 // กำหนด Virtual Pin สำหรับปุ่มที่ใช้ควบคุม LED 3
#define BUTTON4 V3 // กำหนด Virtual Pin สำหรับปุ่มที่ใช้ควบคุม LED 4

bool ledState1 = LOW; // สถานะปัจจุบันของ LED 1
bool ledState2 = LOW; // สถานะปัจจุบันของ LED 2
bool ledState3 = LOW; // สถานะปัจจุบันของ LED 3
bool ledState4 = LOW; // สถานะปัจจุบันของ LED 4

BlynkTimer timer;

void setup()
{
  Serial.begin(9600);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);
  pinMode(LED4, OUTPUT);

  // กำหนดฟังก์ชันให้รับการเรียกใช้เมื่อมีการเปลี่ยนแปลงในปุ่มในแอพ Blynk
  Blynk.virtualWrite(BUTTON1, ledState1);
  Blynk.virtualWrite(BUTTON2, ledState2);
  Blynk.virtualWrite(BUTTON3, ledState3);
  Blynk.virtualWrite(BUTTON4, ledState4);
}

void loop()
{
  Blynk.run();
  timer.run();
}

// ฟังก์ชันสำหรับควบคุมสถานะของ LED และปรับปรุงสถานะของปุ่มในแอพ Blynk
BLYNK_WRITE(BUTTON1)
{
  ledState1 = param.asInt();
  digitalWrite(LED1, ledState1);
}

BLYNK_WRITE(BUTTON2)
{
  ledState2 = param.asInt();
  digitalWrite(LED2, ledState2);
}

BLYNK_WRITE(BUTTON3)
{
  ledState3 = param.asInt();
  digitalWrite(LED3, ledState3);
}

BLYNK_WRITE(BUTTON4)
{
  ledState4 = param.asInt();
  digitalWrite(LED4, ledState4);
}
