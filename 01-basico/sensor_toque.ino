/*
 * Sensor Capacitivo de Toque — CapSense
 * Pino de envio: 4, Pino de recebimento: 2
 * LED: 13. Toque: acende e mantém; 2x toque rápido: pisca
 */
#include <CapacitiveSensor.h>
CapacitiveSensor cs = CapacitiveSensor(4, 2);
const int PIN_LED = 13;
bool ledLigado = false;
long ultimoToque = 0;
int contagemToques = 0;

void setup() {
  cs.set_CS_AutocaL_Millis(0xFFFFFFFF); // desabilita autocalibracao
  pinMode(PIN_LED, OUTPUT);
  Serial.begin(9600);
  Serial.println("Sensor de Toque Capacitivo pronto!");
}
void loop() {
  long leitura = cs.capacitiveSensor(30);
  Serial.println(leitura);

  if (leitura > 200) { // threshold de toque
    long agora = millis();
    if (agora - ultimoToque < 400) { // duplo toque
      contagemToques++;
      if (contagemToques >= 2) { piscaRapido(); contagemToques=0; }
    } else { contagemToques=1; }
    ultimoToque = agora;
    ledLigado = !ledLigado;
    digitalWrite(PIN_LED, ledLigado ? HIGH : LOW);
    delay(200); // debounce
  }
  delay(10);
}
void piscaRapido() {
  for (int i=0; i<5; i++) { digitalWrite(PIN_LED,HIGH); delay(80); digitalWrite(PIN_LED,LOW); delay(80); }
}