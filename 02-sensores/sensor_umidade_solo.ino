/*
 * Irrigação Automática por Umidade do Solo
 * Sensor: A0, Bomba/Relé: 7, LED verde: 4, LED vermelho: 5
 */
const int PIN_SENSOR=A0, PIN_BOMBA=7, PIN_OK=4, PIN_AV=5;
const int SOLO_SECO=850, SOLO_UMIDO=400;
const int LIGAR=30, DESLIGAR=70;
bool bombaOn=false;
unsigned long ultimaReg=0;

void setup() {
  int pins[]={PIN_BOMBA,PIN_OK,PIN_AV};
  for (int p:pins) pinMode(p,OUTPUT);
  digitalWrite(PIN_BOMBA, LOW);
  Serial.begin(9600); Serial.println("=== Irrigação Inteligente ===");
}
void loop() {
  int raw=analogRead(PIN_SENSOR);
  int umid=constrain(map(raw, SOLO_SECO, SOLO_UMIDO, 0, 100), 0, 100);
  bool podeRegar=(millis()-ultimaReg > 30000UL);
  if (umid < LIGAR && !bombaOn && podeRegar) {
    digitalWrite(PIN_BOMBA, HIGH); bombaOn=true; ultimaReg=millis();
    Serial.println("IRRIGANDO!");
  } else if (umid >= DESLIGAR && bombaOn) {
    digitalWrite(PIN_BOMBA, LOW); bombaOn=false;
    Serial.println("Irrigação concluída.");
  }
  digitalWrite(PIN_OK, umid>=50 ? HIGH : LOW);
  digitalWrite(PIN_AV, umid<30 ? HIGH : LOW);
  Serial.print("Umidade: "); Serial.print(umid); Serial.print("% Bomba:");
  Serial.println(bombaOn ? "ON" : "OFF");
  delay(1000);
}