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
