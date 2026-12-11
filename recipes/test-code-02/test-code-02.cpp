/*
const int sagLedKirmizi = D0;
const int sagLedYesil = D14;
const int solLedKirmizi = D12;
const int solLedYesil = D13;
const int ultrasonikTrig = D9;
const int ultrasonikEcho = D8;

// Mesafe eşikleri (cm cinsinden)
const int MESAFE_GUVENLI = 40;
const int MESAFE_YAKIN   = 20;
const int MESAFE_TEHLIKE = 10;

// Sensör fiziksel sınırları (cm)
const int MIN_GECERLI_CM = 2;
const int MAX_GECERLI_CM = 400;

enum DurumKodu {
    OK_00_NORMAL,
    ERR_01_ECHO_TIMEOUT,
    ERR_02_OUT_OF_RANGE_MAX,
    ERR_03_OUT_OF_RANGE_MIN,
    WARN_04_CRITICAL_PROXIMITY
};

const char* durumEtiketi(DurumKodu kod) {
    switch (kod) {
        case OK_00_NORMAL:             return "OK_00_NORMAL";
        case ERR_01_ECHO_TIMEOUT:      return "ERR_01_ECHO_TIMEOUT";
        case ERR_02_OUT_OF_RANGE_MAX:  return "ERR_02_OUT_OF_RANGE_MAX";
        case ERR_03_OUT_OF_RANGE_MIN:  return "ERR_03_OUT_OF_RANGE_MIN";
        case WARN_04_CRITICAL_PROXIMITY: return "WARN_04_CRITICAL_PROXIMITY";
        default:                       return "ERR_99_UNKNOWN";
    }
}

long mesafeOlcCm(DurumKodu &durumOut) {
    digitalWrite(ultrasonikTrig, LOW);
    delayMicroseconds(2);
    digitalWrite(ultrasonikTrig, HIGH);
    delayMicroseconds(10);
    digitalWrite(ultrasonikTrig, LOW);

    long sure = pulseIn(ultrasonikEcho, HIGH, 30000);
    if (sure == 0) {
        durumOut = ERR_01_ECHO_TIMEOUT;
        return -1;
    }

    long cm = (sure * 0.0343) / 2;

    if (cm > MAX_GECERLI_CM) {
        durumOut = ERR_02_OUT_OF_RANGE_MAX;
        return cm;
    }
    if (cm < MIN_GECERLI_CM) {
        durumOut = ERR_03_OUT_OF_RANGE_MIN;
        return cm;
    }

    durumOut = OK_00_NORMAL;
    return cm;
}

void ledleriAyarla(bool solY, bool solK, bool sagY, bool sagK) {
    digitalWrite(solLedYesil, solY ? HIGH : LOW);
    digitalWrite(solLedKirmizi, solK ? HIGH : LOW);
    digitalWrite(sagLedYesil, sagY ? HIGH : LOW);
    digitalWrite(sagLedKirmizi, sagK ? HIGH : LOW);
}

void seriRaporYaz(DurumKodu kod, long mesafe, const char* bolge) {
    Serial.print("[KOD: ");
    Serial.print(durumEtiketi(kod));
    Serial.print("] | Mesafe: ");
    if (mesafe < 0) {
        Serial.print("N/A");
    } else {
        Serial.print(mesafe);
        Serial.print(" cm");
    }
    Serial.print(" | Bolge: ");
    Serial.println(bolge);
}

void setup() {
    Serial.begin(115200);
    pinMode(ultrasonikEcho, INPUT);
    pinMode(ultrasonikTrig, OUTPUT);
    pinMode(sagLedKirmizi, OUTPUT);
    pinMode(sagLedYesil, OUTPUT);
    pinMode(solLedKirmizi, OUTPUT);
    pinMode(solLedYesil, OUTPUT);

    ledleriAyarla(false, false, false, false);
    Serial.println("Sistem baslatildi.");
}

void loop() {
    DurumKodu durum = OK_00_NORMAL;
    long mesafe = mesafeOlcCm(durum);

    if (durum != OK_00_NORMAL) {
        ledleriAyarla(false, false, false, false);
        seriRaporYaz(durum, mesafe, "HATA");
        delay(150);
        return;
    }

    if (mesafe > MESAFE_GUVENLI) {
        ledleriAyarla(true, false, true, false);
        seriRaporYaz(OK_00_NORMAL, mesafe, "GUVENLI");
    } else if (mesafe > MESAFE_YAKIN) {
        ledleriAyarla(false, true, true, false);
        seriRaporYaz(OK_00_NORMAL, mesafe, "ORTA");
    } else if (mesafe > MESAFE_TEHLIKE) {
        ledleriAyarla(false, true, false, true);
        seriRaporYaz(OK_00_NORMAL, mesafe, "YAKIN");
    } else {
        ledleriAyarla(true, true, true, true);
        seriRaporYaz(WARN_04_CRITICAL_PROXIMITY, mesafe, "TEHLIKE");
    }

    delay(100);
}
*/
const int sagLedKirmizi = D0;
const int lambaPin = D1;
const int ultrasonikEcho = D8;
const int ultrasonikTrig = D9;
const int solLedKirmizi = D12;
const int solLedYesil = D13;
const int sagLedYesil = D14;
const int pirSensor = D15;

const unsigned long DEGISTI_SURESI_MS = 20000UL;
const unsigned long LAMBA_YANIK_KALMA_MS = 30000UL;
const float KAPAK_ACIK_MESAFE_CM = 40.0f;
const float GUVENLI_MESAFE_ESIGI_CM = 80.0f;
const float MESAFE_DEGISIM_ESIGI_CM = 5.0f;

long sureMikrosaniye = 0;
float mesafeCm = -1.0f;
float oncekiGecerliMesafeCm = -1.0f;
int pirDurumu = LOW;
int oncekiPirDurumu = LOW;

bool geceModu = false;
unsigned long sonHareketMs = 0;
bool lambaYanik = false;

unsigned long sonDegisimZamaniMs = 0;
bool ilkDegisimKaydedildi = false;

unsigned long sagLedAcikKalmaSuresiMs = 0;
unsigned long sagLedBaslangicMs = 0;
bool sagLedAktif = false;
int aktifSagLedPin = -1;

float mesafeOlcCm() {
  digitalWrite(ultrasonikTrig, LOW);
  delayMicroseconds(2);
  digitalWrite(ultrasonikTrig, HIGH);
  delayMicroseconds(10);
  digitalWrite(ultrasonikTrig, LOW);

  sureMikrosaniye = pulseIn(ultrasonikEcho, HIGH, 30000);
  if (sureMikrosaniye == 0) {
    return -1.0f;
  }
  return (sureMikrosaniye * 0.0343f) / 2.0f;
}

unsigned long mesafeyeGoreSureHesaplaMs(float mesafe) {
  float oran = (mesafe - KAPAK_ACIK_MESAFE_CM) / (200.0f - KAPAK_ACIK_MESAFE_CM);
  if (oran < 0.0f) oran = 0.0f;
  if (oran > 1.0f) oran = 1.0f;
  return (unsigned long)(1000.0f + oran * 4000.0f);
}

void tumLedleriKapat() {
  digitalWrite(sagLedKirmizi, LOW);
  digitalWrite(sagLedYesil, LOW);
  digitalWrite(solLedKirmizi, LOW);
  digitalWrite(solLedYesil, LOW);
  sagLedAktif = false;
  aktifSagLedPin = -1;
}

void lambayiKapat() {
  lambaYanik = false;
  digitalWrite(lambaPin, LOW);
}

void seriKomutOku() {
  if (!Serial.available()) return;

  String komut = Serial.readStringUntil('\n');
  komut.trim();
  komut.toLowerCase();

  if (komut == "aksam") {
    geceModu = true;
    oncekiPirDurumu = digitalRead(pirSensor);
    sonHareketMs = 0;
    Serial.println("Mod: AKSAM (PIR aktif, lamba hareketle yanar)");
  } else if (komut == "sabah") {
    geceModu = false;
    pirDurumu = LOW;
    oncekiPirDurumu = LOW;
    sonHareketMs = 0;
    lambayiKapat();
    Serial.println("Mod: SABAH (PIR kapali, lamba kapali, sadece mesafe sensoru)");
  } else if (komut.length() > 0) {
    Serial.println("Bilinmeyen komut. 'aksam' veya 'sabah' yaz.");
  }
}

void lambaGuncelle(unsigned long simdiMs, bool kapakAktif) {
  if (!geceModu) {
    if (lambaYanik) lambayiKapat();
    return;
  }

  if (pirDurumu == HIGH) sonHareketMs = simdiMs;

  bool yanmali = kapakAktif && sonHareketMs != 0 &&
                 ((simdiMs - sonHareketMs) <= LAMBA_YANIK_KALMA_MS);

  if (yanmali != lambaYanik) {
    lambaYanik = yanmali;
    digitalWrite(lambaPin, yanmali ? HIGH : LOW);
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(sagLedKirmizi, OUTPUT);
  pinMode(lambaPin, OUTPUT);
  pinMode(ultrasonikTrig, OUTPUT);
  pinMode(solLedKirmizi, OUTPUT);
  pinMode(solLedYesil, OUTPUT);
  pinMode(sagLedYesil, OUTPUT);

  pinMode(ultrasonikEcho, INPUT);
  pinMode(pirSensor, INPUT);

  tumLedleriKapat();
  lambayiKapat();
  Serial.println("Lamba sistemi baslatildi. Mod: SABAH");
}

void loop() {
  unsigned long simdiMs = millis();

  seriKomutOku();

  mesafeCm = mesafeOlcCm();

  bool degisimOldu = false;

  if (geceModu) {
    pirDurumu = digitalRead(pirSensor);
    if (pirDurumu != oncekiPirDurumu) {
      degisimOldu = true;
      oncekiPirDurumu = pirDurumu;
    }
  } else {
    pirDurumu = LOW;
  }

  if (mesafeCm >= 0.0f) {
    if (oncekiGecerliMesafeCm < 0.0f ||
        fabs(mesafeCm - oncekiGecerliMesafeCm) >= MESAFE_DEGISIM_ESIGI_CM) {
      degisimOldu = true;
      oncekiGecerliMesafeCm = mesafeCm;
    }
  }

  if (degisimOldu) {
    sonDegisimZamaniMs = simdiMs;
    ilkDegisimKaydedildi = true;
  }

  bool kapakAcikVeMesafeUygun = (mesafeCm >= 0.0f) && (mesafeCm >= KAPAK_ACIK_MESAFE_CM);

  if (!kapakAcikVeMesafeUygun) {
    tumLedleriKapat();
  } else {
    bool son20SnIcindeDegisti = ilkDegisimKaydedildi &&
                                ((simdiMs - sonDegisimZamaniMs) <= DEGISTI_SURESI_MS);

    if (son20SnIcindeDegisti) {
      digitalWrite(solLedYesil, HIGH);
      digitalWrite(solLedKirmizi, LOW);
    } else {
      digitalWrite(solLedKirmizi, HIGH);
      digitalWrite(solLedYesil, LOW);
    }

    int hedefSagLed = (mesafeCm >= GUVENLI_MESAFE_ESIGI_CM) ? sagLedYesil : sagLedKirmizi;

    if (!sagLedAktif || (simdiMs - sagLedBaslangicMs >= sagLedAcikKalmaSuresiMs)) {
      digitalWrite(sagLedKirmizi, LOW);
      digitalWrite(sagLedYesil, LOW);

      aktifSagLedPin = hedefSagLed;
      sagLedAcikKalmaSuresiMs = mesafeyeGoreSureHesaplaMs(mesafeCm);
      sagLedBaslangicMs = simdiMs;
      sagLedAktif = true;

      digitalWrite(aktifSagLedPin, HIGH);
    } else if (aktifSagLedPin != hedefSagLed) {
      digitalWrite(sagLedKirmizi, LOW);
      digitalWrite(sagLedYesil, LOW);
      aktifSagLedPin = hedefSagLed;
      digitalWrite(aktifSagLedPin, HIGH);
    }
  }

  lambaGuncelle(simdiMs, kapakAcikVeMesafeUygun);

  Serial.print("Mod: ");
  Serial.print(geceModu ? "AKSAM" : "SABAH");
  Serial.print(" | PIR: ");
  if (geceModu) {
    Serial.print(pirDurumu == HIGH ? "1 (Hareket)" : "0 (Hareket Yok)");
  } else {
    Serial.print("kapali");
  }
  Serial.print(" | Mesafe: ");
  if (mesafeCm < 0.0f) {
    Serial.print("Olcum yok");
  } else {
    Serial.print(mesafeCm, 1);
    Serial.print(" cm");
  }
  Serial.print(" | Kapak: ");
  Serial.print(kapakAcikVeMesafeUygun ? "AKTIF" : "KAPALI");
  Serial.print(" | Lamba: ");
  Serial.println(lambaYanik ? "YANIK" : "SONUK");

  delay(100);
}
