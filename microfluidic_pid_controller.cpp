#include <Arduino.h>

const int PIN_SENSOR_ADC = 34;
const int PIN_VALVE_PWM = 25;
const int PIN_PUMP_CTRL = 26;

const double PWM_FREQ = 1000.0;
const int PWM_CHANNEL = 0;
const int PWM_RES = 10;

const float R1 = 9100.0;
const float R2 = 6800.0;
const float RINT = 1000.0;
const float DIVIDER_RATIO = ((R1 + RINT) + R2) / R2;

const int FILTER_SIZE = 10;
float readings[FILTER_SIZE];
int readIndex = 0;
float total = 0.0;

float Kp = 2.5;
float Ki = 0.8;
float Kd = 0.1;

float setpoint = 150.0;
float integralSum = 0.0;
float lastError = 0.0;

unsigned long lastTime = 0;
const unsigned long SAMPLE_TIME_MS = 10;

float readFilteredADC() {
  total = total - readings[readIndex];
  readings[readIndex] = analogRead(PIN_SENSOR_ADC);
  total = total + readings[readIndex];
  readIndex = (readIndex + 1) % FILTER_SIZE;
  return total / FILTER_SIZE;
}

void setup() {
  Serial.begin(115200);

  pinMode(PIN_PUMP_CTRL, OUTPUT);
  digitalWrite(PIN_PUMP_CTRL, HIGH);

  if (!ledcAttach(PIN_VALVE_PWM, PWM_FREQ, PWM_RES)) {
    Serial.println("Error initializing PWM!");
  }

  ledcWrite(PIN_VALVE_PWM, 0);

  for (int i = 0; i < FILTER_SIZE; i++) {
    readings[i] = 0;
  }

  lastTime = millis();
}

void loop() {
  unsigned long now = millis();
  if (now - lastTime >= SAMPLE_TIME_MS) {
    float dt = (now - lastTime) / 1000.0;
    lastTime = now;

    float rawADC = readFilteredADC();
    float vADC = (rawADC / 4095.0) * 3.3;

    float vSensor = vADC * DIVIDER_RATIO;
    float currentFlow = 125.0 * (vSensor - 1.0);
    if (currentFlow < 0.0) currentFlow = 0.0;

    float error = setpoint - currentFlow;

    float pTerm = Kp * error;
    float dTerm = Kd * ((error - lastError) / dt);

    integralSum += error * dt;
    float iTerm = Ki * integralSum;
    if (iTerm > 500.0) { iTerm = 500.0; integralSum = 500.0 / Ki; }
    if (iTerm < 0.0) { iTerm = 0.0; integralSum = 0.0; }

    float outputPWM = pTerm + iTerm + dTerm;

    if (outputPWM > 1023.0) outputPWM = 1023.0;
    if (outputPWM < 0.0) outputPWM = 0.0;

    ledcWrite(PIN_VALVE_PWM, (int)outputPWM);

    lastError = error;

    Serial.print(now);
    Serial.print(",");
    Serial.print(iTerm);
    Serial.print(",");
    Serial.print(setpoint);
    Serial.print(",");
    Serial.print(rawADC);
    Serial.print(",");
    Serial.print(currentFlow);
    Serial.print(",");
    Serial.println(outputPWM);
  }
}
