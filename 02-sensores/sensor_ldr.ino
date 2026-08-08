/*
 * Sensor de Luminosidade LDR — Auto-iluminação
 * LDR: A0 (com resistor 10kOhm)
 * LED PWM: pino 9 — brilho inversamente proporcional à luz ambiente
 */
const int PIN_LDR=A0, PIN_LED=9, PIN_STATUS=13;
int luzMin=0, luzMax=1023;

void setup() {
  pinMode(PIN_LED, OUTPUT); pinMode(PIN_STATUS, OUTPUT);
  Serial.begin(9600);
  Serial.println("=== Monitor de Luminosidade ===");
  calibrar();
}
void loop() {
  int raw = analogRead(PIN_LDR);
  int lum = constrain(map(raw, luzMin, luzMax, 0, 100), 0, 100);
  int brilho = map(lum, 0, 100, 255, 0);
  analogWrite(PIN_LED, brilho);
  digitalWrite(PIN_STATUS, lum < 30 ? HIGH : LOW);
  Serial.print("Luz: "); Serial.print(lum); Serial.print("% LED: ");
  Serial.print(brilho); Serial.print("/255 Raw: "); Serial.println(raw);
  delay(500);
}
void calibrar() {
  for (int i=0; i<100; i++) {
    int v=analogRead(PIN_LDR);
    luzMin=min(luzMin,v); luzMax=max(luzMax,v); delay(10);
  }
  Serial.print("Calibrado Min:"); Serial.print(luzMin);
  Serial.print(" Max:"); Serial.println(luzMax);
}