#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
#define DHT_PIN 2  // กำหนดขาที่ต่อ DHT Sensor
#define DHT_TYPE DHT22  // กำหนดชนิดของ DHT Sensor

#define MQ3_PIN A1  // กำหนดขาที่ต่อ MQ-3 Smoke Sensor
#define MQ9_PIN A2  // กำหนดขาที่ต่อ MQ-9 Carbon Monoxide Sensor
#define MQ135_PIN A3 // กำหนดขาที่ต่อ MQ135 Air Quality Sensor 

#define LCD_ADDRESS 0x27
#define LCD_COLUMNS 16
#define LCD_ROWS 2

DHT dht(DHT_PIN, DHT_TYPE);

void setup() {
  //*Serial.begin(9600);

  dht.begin();
  lcd.init();
  lcd.backlight();
  //* pinMode(A0, INPUT_PULLUP);

  lcd.setCursor(0, 0);
  lcd.print("T:   H:   CO:"); 
  lcd.setCursor(0, 1); 
  lcd.print("SM:   AQ:"); 
}

void loop() {
  float temperature = dht.readTemperature();  
  float humidity = dht.readHumidity();  
  int mq3Value = analogRead(MQ3_PIN);  
  int mq9Value = analogRead(MQ9_PIN);  
  int mq135Value = analogRead(MQ135_PIN);  

  lcd.setCursor(2,0);
  lcd.print(int(temperature));
  lcd.setCursor(7,0);
  lcd.print(int(humidity));
  lcd.setCursor(14,0);
  lcd.print(int((mq9Value / 1024.0) * 10.0));

  lcd.setCursor(3,1);
  lcd.print(mq3Value);
  lcd.setCursor(9,1);
  float airQualityLevel = calculateAirQualityLevel(mq135Value);
  printAirQualityStatus(airQualityLevel);
  
  delay(2000);
}

// ฟังก์ชันคำนวณค่า air quality
float calculateAirQualityLevel(int mq135Value) {
  // ดำเนินการคำนวณค่า air quality ตามสถานที่หรือการประมาณค่าสถานที่ตามความเป็นจริง
  // อาจต้องปรับแก้ค่าตามความต้องการของคุณ
  float airQualityLevel = 1000 * (pow(10, ((log10(mq135Value / 1024.0)) - 1.015) / -0.307));
  return airQualityLevel;
}

// ฟังก์ชันแสดงสถานะของคุณภาพอากาศ
void printAirQualityStatus(float airQualityLevel) {
  if (airQualityLevel <= 50) {
    lcd.print("Good");
  } else if (airQualityLevel <= 100) {
    lcd.print("Moderate");
  } else if (airQualityLevel <= 150) {
    lcd.print("Unhealthy for Sensitive Groups");
  } else if (airQualityLevel <= 200) {
    lcd.print("Unhealthy");
  } else if (airQualityLevel <= 300) {
    lcd.print("Very Unhealthy");
  } else {
    lcd.print("Bad");
  }
}