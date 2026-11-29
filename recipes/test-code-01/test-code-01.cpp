#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD I2C adresi genellikle 0x27 veya 0x3F'dir.
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pin Tanımlamaları
const int trigPin = D5;
const int echoPin = D6;

const int isikKirmizi = D0;
const int sensorKirmizi = D1;
const int sensorYesil = D4;
const int isikYesil = D2;

void setup() {
  Serial.begin(115200);

  // Pin Modları
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(isikKirmizi, OUTPUT);
  pinMode(sensorKirmizi, OUTPUT);
  pinMode(sensorYesil, OUTPUT);
  pinMode(isikYesil, OUTPUT);

  // LCD Başlatma
  lcd.init();                      
  lcd.backlight();

  // Rastgele sayı üreteci için
  randomSeed(analogRead(0));
}

void loop() {
  // 1. Mesafe Ölçümü (HC-SR04)
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);
  int distance = duration * 0.034 / 2; // Mesafe (cm)

  Serial.print("Mesafe: ");
  Serial.print(distance);
  Serial.println(" cm");

  // 2. 50 cm'den yakınsa LCD backlight kapat, değilse aç
  if (distance > 0 && distance < 50) {
    lcd.noBacklight();
  } else {
    lcd.backlight();
  }

  // 3. Ekranda rastgele metinler/sayılar göster
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Dist: ");
  lcd.print(distance);
  lcd.print("cm");

  lcd.setCursor(0, 1);
  // Rastgele bir karakter dizisi veya sembol yazdıralım
  long randText = random(1000, 9999);
  lcd.print("Rnd: ");
  lcd.print(randText);

  // 4. Renkli LED'leri mesafeye bağlı ve rastgele yakıp söndür
  // Mesafeye bağlı bir gecikme veya parlaklık/yanma sıklığı ayarlayabiliriz
  digitalWrite(isikKirmizi, random(0, 2));
  digitalWrite(sensorKirmizi, random(0, 2));
  digitalWrite(sensorYesil, random(0, 2));
  digitalWrite(isikYesil, random(0, 2));

  // Mesafe ne kadar yakınsa LED'ler o kadar hızlı yanıp sönsün
  int delayTime = map(constrain(distance, 5, 100), 5, 100, 50, 500);
  delay(delayTime);
}
