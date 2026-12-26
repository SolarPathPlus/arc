#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const int sagLedKirmizi  = D12;
const int lambaPin       = D1;
const int butonPin       = D0;
const int ultrasonikEcho = D8;
const int ultrasonikTrig = D9;
const int solLedKirmizi  = D14;
const int solLedYesil    = D13;
const int pirSensor      = D6;

LiquidCrystal_I2C lcd(0x27, 16, 2);

bool hataAyiklamaModu = false;
bool kapakKapali = false;
bool sonButonDurumu = HIGH;

unsigned long sonButonZamani = 0;
unsigned long sonEkranGuncelleme = 0;

float sonGecerliMesafe = 50.0;
int kapakKapanmaSayaci = 0;
int kapakAcilmaSayaci = 0;
int menzilDisiSayaci = 0;

int testAsamasi = 0;
unsigned long asamaBaslangic = 0;
unsigned long sonSensorZamani = 0;
unsigned long sonLedZamani = 0;
unsigned long sonKelimeZamani = 0;

bool hata02_HCSR04 = false;
int toplamOlcum = 0;
int gecerliOlcum = 0;
int echoTimeoutSayisi = 0;
int absurdOlcumSayisi = 0;
float minMesafe = 9999.0;
float maxMesafe = 0.0;

const char* lcdTestKelimeleri[] = {
  "DENEYAP KART V2 ",
  "HATA_03 EKRAN   ",
  "0123456789 TEST ",
  "BAGLANTI KONTROL",
  "SARI KABLOLAR OK"
};
int kelimeIndex = 0;
bool ledTestDurumu = false;

void setup() {
  pinMode(sagLedKirmizi, OUTPUT);
  pinMode(lambaPin, OUTPUT);
  pinMode(solLedKirmizi, OUTPUT);
  pinMode(solLedYesil, OUTPUT);

  pinMode(ultrasonikTrig, OUTPUT);
  pinMode(ultrasonikEcho, INPUT);
  pinMode(pirSensor, INPUT);
  pinMode(butonPin, INPUT_PULLUP);

  Wire.begin();
  lcd.init();
  lcd.backlight();
  lcd.clear();

  delay(250);
  sonButonDurumu = digitalRead(butonPin);
}

float hamMesafeOlc() {
  digitalWrite(ultrasonikTrig, LOW);
  delayMicroseconds(2);
  digitalWrite(ultrasonikTrig, HIGH);
  delayMicroseconds(10);
  digitalWrite(ultrasonikTrig, LOW);

  long sure = pulseIn(ultrasonikEcho, HIGH, 25000);
  if (sure == 0) return -1.0;
  return (sure * 0.0343) / 2.0;
}

float mesafeOlc() {
  float olcum = hamMesafeOlc();

  if (olcum < 0) {
    menzilDisiSayaci++;
    if (menzilDisiSayaci >= 5) return 999.0;
    return sonGecerliMesafe;
  }

  menzilDisiSayaci = 0;
  if (olcum < 2.0) return sonGecerliMesafe;

  sonGecerliMesafe = (sonGecerliMesafe * 0.5) + (olcum * 0.5);
  return sonGecerliMesafe;
}

void tumLedleriAyarla(bool durum) {
  digitalWrite(solLedYesil, durum ? HIGH : LOW);
  digitalWrite(solLedKirmizi, durum ? HIGH : LOW);
  digitalWrite(sagLedKirmizi, durum ? HIGH : LOW);
  digitalWrite(lambaPin, durum ? HIGH : LOW);
}

void icLedleriKapat() {
  digitalWrite(solLedYesil, LOW);
  digitalWrite(solLedKirmizi, LOW);
  digitalWrite(sagLedKirmizi, LOW);
}

void hataAyiklamaBaslat() {
  if (kapakKapali) {
    kapakKapali = false;
    lcd.display();
    lcd.backlight();
  }
  lcd.clear();
  tumLedleriAyarla(false);

  testAsamasi = 1;
  asamaBaslangic = millis();
  sonSensorZamani = 0;
  sonLedZamani = 0;
  sonKelimeZamani = 0;

  hata02_HCSR04 = false;
  toplamOlcum = 0;
  gecerliOlcum = 0;
  echoTimeoutSayisi = 0;
  absurdOlcumSayisi = 0;
  minMesafe = 9999.0;
  maxMesafe = 0.0;

  kelimeIndex = 0;
  ledTestDurumu = false;
}

void hataAyiklamaCalistir() {
  unsigned long simdi = millis();
  unsigned long gecenSure = simdi - asamaBaslangic;

  if (testAsamasi == 1) {
    int kalanSn = 20 - (gecenSure / 1000);
    if (kalanSn < 0) kalanSn = 0;

    if (simdi - sonSensorZamani >= 200) {
      sonSensorZamani = simdi;

      float olcum = hamMesafeOlc();
      toplamOlcum++;

      if (olcum < 0) {
        echoTimeoutSayisi++;
      } else if (olcum > 400.0 || olcum < 2.0) {
        absurdOlcumSayisi++;
      } else {
        gecerliOlcum++;
        if (olcum < minMesafe) minMesafe = olcum;
        if (olcum > maxMesafe) maxMesafe = olcum;
      }

      lcd.setCursor(0, 0);
      lcd.print("TEST SURUYOR:");
      if (kalanSn < 10) lcd.print("0");
      lcd.print(kalanSn);
      lcd.print("s");
    }

    if (simdi - sonLedZamani >= 500) {
      sonLedZamani = simdi;
      ledTestDurumu = !ledTestDurumu;
      tumLedleriAyarla(ledTestDurumu);
    }

    if (simdi - sonKelimeZamani >= 2000) {
      sonKelimeZamani = simdi;
      lcd.setCursor(0, 1);
      lcd.print(lcdTestKelimeleri[kelimeIndex]);
      kelimeIndex = (kelimeIndex + 1) % 5;
    }

    if (gecenSure >= 20000) {
      tumLedleriAyarla(false);

      bool cokTimeout = (echoTimeoutSayisi > (toplamOlcum * 0.40));
      bool cokAbsurd  = (absurdOlcumSayisi > (toplamOlcum * 0.10));
      bool yetersiz   = (gecerliOlcum < 5);
      bool veriDonmus = (gecerliOlcum >= 5 && (maxMesafe - minMesafe) < 0.5);

      if (cokTimeout || cokAbsurd || yetersiz || veriDonmus) {
        hata02_HCSR04 = true;
      }

      testAsamasi = 2;
      lcd.clear();
    }
  } else if (testAsamasi == 2) {
    lcd.setCursor(0, 0);
    if (!hata02_HCSR04) {
      lcd.print("TEST TAMAMLANDI ");
      lcd.setCursor(0, 1);
      lcd.print("SENSOR SORUN YOK");
    } else {
      lcd.print("TESPIT EDILEN:  ");
      lcd.setCursor(0, 1);
      lcd.print("HATA_02 HC-SR04 ");
    }
  }
}

void loop() {
  bool butonDurumu = digitalRead(butonPin);
  if (butonDurumu == LOW && sonButonDurumu == HIGH && (millis() - sonButonZamani > 300)) {
    hataAyiklamaModu = !hataAyiklamaModu;
    sonButonZamani = millis();

    if (hataAyiklamaModu) {
      hataAyiklamaBaslat();
    } else {
      tumLedleriAyarla(false);
      lcd.clear();
      sonEkranGuncelleme = 0;
    }
  }
  sonButonDurumu = butonDurumu;

  if (hataAyiklamaModu) {
    hataAyiklamaCalistir();
    delay(40);
    return;
  }

  float mesafe = mesafeOlc();
  bool hareket = digitalRead(pirSensor);

  digitalWrite(lambaPin, hareket ? HIGH : LOW);

  if (!kapakKapali) {
    if (mesafe <= 18.5) {
      kapakKapanmaSayaci++;
      if (kapakKapanmaSayaci >= 3) {
        kapakKapali = true;
        kapakKapanmaSayaci = 0;
        kapakAcilmaSayaci = 0;
        icLedleriKapat();
        lcd.noBacklight();
        lcd.noDisplay();
      }
    } else {
      kapakKapanmaSayaci = 0;
    }
  } else {
    if (mesafe >= 20.5) {
      kapakAcilmaSayaci++;
      if (kapakAcilmaSayaci >= 5) {
        kapakKapali = false;
        kapakAcilmaSayaci = 0;
        kapakKapanmaSayaci = 0;
        lcd.display();
        lcd.backlight();
        lcd.clear();
        sonEkranGuncelleme = 0;
      }
    } else {
      kapakAcilmaSayaci = 0;
    }
  }

  if (kapakKapali) {
    delay(60);
    return;
  }

  if (hareket) {
    digitalWrite(solLedYesil, HIGH);
    digitalWrite(solLedKirmizi, LOW);
  } else {
    digitalWrite(solLedYesil, LOW);
    digitalWrite(solLedKirmizi, HIGH);
  }

  if (mesafe < 40.0 || mesafe >= 999.0) {
    digitalWrite(sagLedKirmizi, HIGH);
  } else {
    digitalWrite(sagLedKirmizi, LOW);
  }

  if (millis() - sonEkranGuncelleme >= 400) {
    sonEkranGuncelleme = millis();
    lcd.setCursor(0, 0);
    if (hareket) {
      lcd.print("HAREKET VAR     ");
    } else {
      lcd.print("BEKLEMEDE       ");
    }
    lcd.setCursor(0, 1);
    if (mesafe >= 999.0) {
      lcd.print("Menzil Disi     ");
    } else {
      lcd.print("Mesafe: ");
      lcd.print(mesafe, 1);
      lcd.print(" cm   ");
    }
  }

  delay(60);
}
