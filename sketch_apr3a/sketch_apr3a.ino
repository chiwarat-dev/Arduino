#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

#define DHTPIN 2 // กำหนดขาที่ต่อ DHT Sensor
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

LiquidCrystal_I2C lcd(0x27, 16, 2); // 0x27 คือที่อยู่ I2C ของจอ LCD 16x2

// สร้าง Custom Characters
byte smokeChar[8] = {
  B00000,
  B01110,
  B01110,
  B01110,
  B01110,
  B01110,
  B01110,
  B00000
};

byte humidityChar[8] = {
  B00000,
  B00010,
  B00101,
  B01001,
  B10000,
  B10000,
  B10001,
  B01110
};

byte temperatureChar[8] = {
  B00100,
  B01010,
  B01010,
  B00100,
  B00100,
  B00100,
  B00100,
  B00100
};

byte airQualityChar[8] = {
  B00000,
  B01010,
  B10101,
  B01010,
  B00100,
  B01010,
  B10001,
  B00000
};

void setup() {
  Serial.begin(9600);
  lcd.init(); // สั่งเริ่มต้นการใช้งาน LCD
  lcd.backlight(); // เปิดใช้งาน Backlight ของ LCD
  dht.begin();

  // Load Custom Characters
  lcd.createChar(0, smokeChar);
  lcd.createChar(1, humidityChar);
  lcd.createChar(2, temperatureChar);
  lcd.createChar(3, airQualityChar);
}

void loop() {
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  float smoke = analogRead(A1);
  float co = analogRead(A2);
  float airQuality = analogRead(A3);

  lcd.clear(); // ล้างหน้าจอ LCD

  // แสดงผลข้อมูลอุณหภูมิและความชื้น
  lcd.setCursor(0, 0);
  lcd.write((byte)2); // แสดงตัวอักษรอุณหภูมิ
  lcd.print(": ");
  lcd.print(int(temperature));
  //lcd.print("C");

  lcd.setCursor(0, 1);
  lcd.write((byte)1); // แสดงตัวอักษรความชื้น
  lcd.print(": ");
  lcd.print(int(humidity));
  //lcd.print("%");

  // แสดงผลข้อมูลควันและค่า CO
  lcd.setCursor(6, 0);
  lcd.write((byte)0); // แสดงตัวอักษรควัน
  lcd.print(":");
  lcd.print(int(smoke));

  lcd.setCursor(6, 1);
  lcd.print("CO");

  // แสดงค่า CO
  lcd.setCursor(9, 1);
  lcd.print(int(co));

  // แสดงผลคุณภาพของอากาศ
  lcd.setCursor(12, 1);
  lcd.write((byte)3); // แสดงตัวอักษรคุณภาพอากาศ
  lcd.print(": ");
  lcd.print(airQuality);
  if (airQuality >= 250 && airQuality <= 1000) {
    lcd.print("Normal");
  } else if (airQuality > 1000) {
    lcd.print("Bad");
  }
}
