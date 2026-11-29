#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD I2C Adresi (0x27 veya 0x3F)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// HC-SR04 Pin Tanımlamaları
const int trigPin = 5;  // D5
const int echoPin = 6;  // D6

void setup() {
  Serial.begin(9600);

  // Pin Modları
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // LCD Başlatma
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Mesafe Testi");
  delay(1000);
  lcd.clear();
}

void loop() {
  long distance = measureDistance();

  // LCD'ye mesafeyi yazdır
  lcd.setCursor(0, 0);
  lcd.print("Mesafe:         "); // Eski karakter kalıntılarını temizlemek için
  lcd.setCursor(8, 0);
  lcd.print(distance);
  lcd.print(" cm   ");

  // Seri monitöre de yazdıralım
  Serial.print("Mesafe: ");
  Serial.print(distance);
  Serial.println(" cm");

  delay(500); // Ekranın titrememesi ve okunabilir olması için
}

// HC-SR04 Mesafe Ölçüm Fonksiyonu
long measureDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000); // 30ms zaman aşımı
  if (duration == 0) return 999; // Ölçülemezse 999 döndür
  long cm = duration * 0.034 / 2;
  return cm;
}

