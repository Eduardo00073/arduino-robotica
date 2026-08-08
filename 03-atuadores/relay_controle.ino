/*
 * Controle de Relé — Liga/Desliga dispositivos
 * Relé: pino 7 (LOW = ativa; HIGH = desativa para módulo com lógica invertida)
 * Botão: pino 2 (INPUT_PULLUP), LED status: 13
 */
const int PIN_RELE=7, PIN_BTN=2, PIN_LED=13;
bool releAtivo=false;
unsigned long ultimoClique=0;

void setup() {
  pinMode(PIN_RELE, OUTPUT); pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_BTN, INPUT_PULLUP);
  digitalWrite(PIN_RELE, HIGH); // inicia desligado
  Serial.begin(9600); Serial.println("Controle de Relé pronto!");
}
void loop() {
  if (digitalRead(PIN_BTN)==LOW && millis()-ultimoClique > 300) {
    ultimoClique=millis();
    releAtivo=!releAtivo;
    digitalWrite(PIN_RELE, releAtivo ? LOW : HIGH);
    digitalWrite(PIN_LED, releAtivo ? HIGH : LOW);
    Serial.println(releAtivo ? "RELÉ LIGADO!" : "Relé desligado.");
  }
  // Também aceita comando serial: 1=liga, 0=desliga
  if (Serial.available()) {
    char c=Serial.read();
    if(c=='1') { releAtivo=true; digitalWrite(PIN_RELE,LOW); digitalWrite(PIN_LED,HIGH); Serial.println("Ligado via Serial"); }
    if(c=='0') { releAtivo=false; digitalWrite(PIN_RELE,HIGH); digitalWrite(PIN_LED,LOW); Serial.println("Desligado via Serial"); }
  }
}