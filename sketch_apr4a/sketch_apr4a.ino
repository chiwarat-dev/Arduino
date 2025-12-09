#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

#define DHTPIN 4 // กำหนดขาที่ต่อ DHT Sensor
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

LiquidCrystal_I2C lcd(0x27, 16, 2); // 0x27 คือที่อยู่ I2C ของจอ LCD 16x2

int mq2_pin = A1;
int mq9_pin = A2;
int mq135_pin = A3;

void setup() {
  Serial.begin(9600);
  lcd.init(); // สั่งเริ่มต้นการใช้งาน LCD
  lcd.backlight(); // เปิดใช้งาน Backlight ของ LCD
  dht.begin();
}

void loop() {
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  float smoke = analogRead(mq2_pin);
  float co = analogRead(mq9_pin);
  float airQuality = analogRead(mq135_pin);

  lcd.clear(); // ล้างหน้าจอ LCD

  // แสดงผลข้อมูลอุณหภูมิ (temperature) และความชื้น (humidity) โดยไม่มีทศนิยม
  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(int(temperature));
  //lcd.print(" C");
  Serial.print("T:");
  Serial.print(temperature);



  lcd.setCursor(5, 0);
  lcd.print("H:");
  lcd.print(int(humidity));
  //lcd.print("");
  Serial.print("H:");
  Serial.print(humidity);



  // แสดงผลข้อมูลควัน (smoke) และคาร์บอนมอนอกไซด์ (CO) โดยไม่มีทศนิยม
  lcd.setCursor(10, 0);
  lcd.print("S:");
  lcd.print(int(smoke));

  Serial.print("CIG:");
  Serial.print(smoke);




  lcd.setCursor(0, 1);
  lcd.print("CO:");
  lcd.print(int(co));
Serial.print("CO:");
Serial.print(co);

  // แสดงผลคุณภาพของอากาศ (air quality) โดยไม่มีทศนิยม
  lcd.setCursor(8, 1);
  lcd.print("AQI:");
  if (airQuality >= 250 && airQuality <= 1000) {
    lcd.print("Good");
  } else if (airQuality > 1000) {
    lcd.print("Bad");
  }
Serial.print("AQI:");
Serial.print(airQuality);


  // delay(5000);
}
