#include <Arduino.h>

// Ajustes de filtrado y deteccion de fallo
const int SAMPLE_COUNT            = 16;
const int SAMPLE_DELAY_US         = 200;
const int ADC_MARGIN              = 40;
const int MAX_SPAN_JITTER         = 70;
const int DEADBAND_DEG            = 1;
const int FAIL_THRESHOLD          = 3;

// Intervalos de envio y aviso (ms)
const unsigned long REPORT_INTERVAL_MS  = 100;  // ~10 Hz hacia la Raspberry Pi
const unsigned long WARN_INTERVAL_MS    = 3000;
const unsigned long BLINK_INTERVAL_MS   = 250;

struct JointSensor {
  const char* id;
  uint8_t analogPin;
  int adcAt0Deg;
  int adcAt180Deg;

  int lastReportedAngle;
  bool hasAngle;
  int badCycles;
  bool healthy;
  unsigned long lastWarnMs;
};

struct SampleStats {
  int avgAdc;
  int minAdc;
  int maxAdc;
};

// 5 articulaciones de cada pierna
JointSensor joints[] = {
  { "ankle_L",   A0, 110, 900, 90, false, 0, true, 0 },
  { "knee_L",  A1, 110, 900, 90, false, 0, true, 0 },
  { "hip_leg_L", A2, 110, 900, 90, false, 0, true, 0 },
  { "hip_torso_L",      A3, 110, 900, 90, false, 0, true, 0 },
  { "hip",     A4, 110, 900, 90, false, 0, true, 0 }
};

const size_t JOINT_COUNT = sizeof(joints) / sizeof(joints[0]);

unsigned long lastReportMs = 0;
unsigned long lastBlinkMs  = 0;
bool ledState              = false;

SampleStats readPinStats(uint8_t pin, int count) {
  long sum = 0;
  int minVal = 1023;
  int maxVal = 0;

  for (int i = 0; i < count; i++) {
    int v = analogRead(pin);
    sum += v;
    if (v < minVal) minVal = v;
    if (v > maxVal) maxVal = v;
    if (i < count - 1) {
      delayMicroseconds(SAMPLE_DELAY_US);
    }
  }

  SampleStats s;
  s.avgAdc = (int)(sum / count);
  s.minAdc = minVal;
  s.maxAdc = maxVal;
  return s;
}

int adcToAngle(const JointSensor& j, int adcVal) {
  long angle = map((long)adcVal, (long)j.adcAt0Deg, (long)j.adcAt180Deg, 0L, 180L);
  return (int)constrain(angle, 0L, 180L);
}

int smoothAngle(JointSensor& j, int rawAngle) {
  if (!j.hasAngle) {
    j.lastReportedAngle = rawAngle;
    j.hasAngle = true;
    return j.lastReportedAngle;
  }
  if (abs(rawAngle - j.lastReportedAngle) <= DEADBAND_DEG) {
    return j.lastReportedAngle;
  }
  j.lastReportedAngle = rawAngle;
  return j.lastReportedAngle;
}

void updateJoint(JointSensor& j, unsigned long now, bool forceBypassDeadband = false) {
  SampleStats stats = readPinStats(j.analogPin, SAMPLE_COUNT);

  int lowBound  = min(j.adcAt0Deg, j.adcAt180Deg) - ADC_MARGIN;
  int highBound = max(j.adcAt0Deg, j.adcAt180Deg) + ADC_MARGIN;
  bool inRange  = (stats.avgAdc >= lowBound && stats.avgAdc <= highBound);
  bool steady   = ((stats.maxAdc - stats.minAdc) <= MAX_SPAN_JITTER);
  bool validNow = (inRange && steady);

  if (validNow) {
    j.badCycles = 0;
    j.healthy = true;
  } else {
    if (j.badCycles < FAIL_THRESHOLD) {
      j.badCycles++;
    }
    if (j.badCycles >= FAIL_THRESHOLD) {
      j.healthy = false;
      if (j.lastWarnMs == 0 || (now - j.lastWarnMs >= WARN_INTERVAL_MS)) {
        j.lastWarnMs = now;
        Serial.print(F("WARN,"));
        Serial.print(j.id);
        Serial.print(F(",adc="));
        Serial.print(stats.avgAdc);
        Serial.print(F(",span="));
        Serial.println(stats.maxAdc - stats.minAdc);
      }
    }
  }

  int rawDeg = adcToAngle(j, stats.avgAdc);
  int deg = forceBypassDeadband ? rawDeg : smoothAngle(j, rawDeg);
  if (forceBypassDeadband) {
    j.lastReportedAngle = deg;
    j.hasAngle = true;
  }

  // Formato para la Raspberry Pi: POS,<id_articulacion>,<grados>,<adc>,<ok>
  Serial.print(F("POS,"));
  Serial.print(j.id);
  Serial.print(F(","));
  Serial.print(deg);
  Serial.print(F(","));
  Serial.print(stats.avgAdc);
  Serial.print(F(","));
  Serial.println(j.healthy ? 1 : 0);
}

void reportAllJoints(bool forceBypassDeadband = false) {
  unsigned long now = millis();
  for (size_t i = 0; i < JOINT_COUNT; i++) {
    updateJoint(joints[i], now, forceBypassDeadband);
  }
}

void updateStatusLed(unsigned long now) {
  bool allHealthy = true;
  for (size_t i = 0; i < JOINT_COUNT; i++) {
    if (!joints[i].healthy) {
      allHealthy = false;
      break;
    }
  }

  if (allHealthy) {
    if (now - lastBlinkMs >= BLINK_INTERVAL_MS) {
      lastBlinkMs = now;
      ledState = !ledState;
      digitalWrite(LED_BUILTIN, ledState ? HIGH : LOW);
    }
  } else {
    ledState = false;
    digitalWrite(LED_BUILTIN, LOW);
  }
}



void setup() {
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);

  reportAllJoints(true);
  lastReportMs = millis();
}

void loop() {
  unsigned long now = millis();

  updateStatusLed(now);

  if (now - lastReportMs >= REPORT_INTERVAL_MS) {
    lastReportMs = now;
    reportAllJoints(false);
  }
}