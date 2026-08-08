/*
 * Semáforo com Botão de Pedestre
 * Pinos: LED_R=2, LED_Y=3, LED_G=4, BTN=7, PED_G=8, PED_R=9
 */
const int PIN_RED=2, PIN_YELLOW=3, PIN_GREEN=4;
const int PIN_BUTTON=7, PIN_PED_GREEN=8, PIN_PED_RED=9;
const long T_GREEN=5000, T_YELLOW=2000, T_RED=5000, T_PED=4000;
bool pedestreEsperando = false;

void setup() {
  int outputs[] = {PIN_RED,PIN_YELLOW,PIN_GREEN,PIN_PED_GREEN,PIN_PED_RED};
  for (int p : outputs) pinMode(p, OUTPUT);
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  Serial.begin(9600);
  estadoVerde();
}

void loop() {
  if (digitalRead(PIN_BUTTON) == LOW) { pedestreEsperando = true; delay(50); }
  estadoVerde();
  if (pedestreEsperando) atenderPedestre();
  estadoAmarelo();
  estadoVermelho();
}

void estadoVerde() {
  digitalWrite(PIN_GREEN, HIGH); digitalWrite(PIN_YELLOW, LOW); digitalWrite(PIN_RED, LOW);
  digitalWrite(PIN_PED_RED, HIGH); digitalWrite(PIN_PED_GREEN, LOW);
  Serial.println("Verde - Carros passam");
  aguardarComBotao(T_GREEN);
}
void estadoAmarelo() {
  digitalWrite(PIN_GREEN, LOW); digitalWrite(PIN_YELLOW, HIGH); digitalWrite(PIN_RED, LOW);
  Serial.println("Amarelo - Atenção!"); delay(T_YELLOW);
}
void estadoVermelho() {
  digitalWrite(PIN_GREEN, LOW); digitalWrite(PIN_YELLOW, LOW); digitalWrite(PIN_RED, HIGH);
  Serial.println("Vermelho - Carros param"); delay(T_RED);
}
void atenderPedestre() {
  Serial.println("==> Travessia de pedestres!");
  digitalWrite(PIN_PED_RED, LOW); digitalWrite(PIN_PED_GREEN, HIGH);
  delay(T_PED - 2000);
  for (int i=0; i<6; i++) { digitalWrite(PIN_PED_GREEN, !digitalRead(PIN_PED_GREEN)); delay(333); }
  digitalWrite(PIN_PED_GREEN, LOW); digitalWrite(PIN_PED_RED, HIGH);
  pedestreEsperando = false;
}
void aguardarComBotao(long tempo) {
  long inicio = millis();
  while (millis() - inicio < tempo) {
    if (digitalRead(PIN_BUTTON) == LOW) { pedestreEsperando = true; delay(50); break; }
    delay(10);
  }
}