/*
 * Sensor de Presença PIR — Alarme com contador
 * PIR: pino 2, LED: 13, Buzzer: 8
 */
const int PIN_PIR=2, PIN_LED=13, PIN_BUZZER=8;
int contador=0;

void setup() {
  pinMode(PIN_PIR, INPUT); pinMode(PIN_LED, OUTPUT); pinMode(PIN_BUZZER, OUTPUT);
  Serial.begin(9600);
  Serial.println("Calibrando PIR... 5s"); delay(5000);
  Serial.println("Monitorando...");
}
void loop() {
  if (digitalRead(PIN_PIR)==HIGH) {
    contador++;
    Serial.print("MOVIMENTO #"); Serial.println(contador);
    for (int i=0; i<3; i++) {
      digitalWrite(PIN_LED, HIGH); tone(PIN_BUZZER, 1000, 200);
      delay(250); digitalWrite(PIN_LED, LOW); delay(150);
    }
  } else {
    static unsigned long ultimo=0;
    if (millis()-ultimo > 2000) {
      digitalWrite(PIN_LED, HIGH); delay(50); digitalWrite(PIN_LED, LOW);
      ultimo=millis();
    }
  }
  delay(100);
}