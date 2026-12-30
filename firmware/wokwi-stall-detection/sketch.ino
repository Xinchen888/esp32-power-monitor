// Motor stall detection - Wokwi simulation
// A potentiometer stands in for the motor current (INA219 later).
// The LED stands in for the motor: on = running, off = stalled.
// Code outline and debugging help from Claude; I filled in and tested the code.
const int POT_PIN = 34;
const int MOTOR_PIN = 13;
const int LIMIT_MA = 600;       // stall threshold
const int STARTUP_MS = 300;     // ignore inrush current
const int HOLD_MS = 200;        // must stay high this long

unsigned long startTime;
unsigned long overSince = 0;    // 0 = current is not over the limit
bool stalled = false;

void setup() {
  Serial.begin(115200);
  pinMode(MOTOR_PIN, OUTPUT);
  digitalWrite(MOTOR_PIN, HIGH);
  startTime = millis();
}

void loop() {
  int raw = analogRead(POT_PIN);
  int current = map(raw, 0, 4095, 0, 2000);
  if (millis() - startTime > STARTUP_MS && !stalled) {
    if (current > LIMIT_MA) {
      if (overSince == 0) {
        overSince = millis();
      }
      if (millis() - overSince > HOLD_MS) {
        stalled = true;
      }
    } else{
      overSince = 0;
    }
  }
  
  if (stalled) {
    digitalWrite(MOTOR_PIN, LOW);
  }
  Serial.print(current);
  Serial.print(" mA  ");
  Serial.println(stalled ? "STALLED" : "RUNNING");
  delay(10);
}
