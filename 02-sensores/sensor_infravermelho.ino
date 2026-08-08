/*
 * Sensor IR de Obstáculos — Detecção e Parada
 * IR_L: pino 2, IR_R: pino 3 (LOW = obstáculo detectado)
 * LED verde: 4 (livre), LED vermelho: 5 (bloqueado), Buzzer: 8
 */
const int IR_L=2, IR_R=3, LED_G=4, LED_R=5, BUZZER=8;

void setup() {
  pinMode(IR_L, INPUT); pinMode(IR_R, INPUT);
  int out[]={LED_G,LED_R,BUZZER};
  for (int p:out) pinMode(p, OUTPUT);
  Serial.begin(9600); Serial.println("Sensor IR de Obstáculos");
}
void loop() {
  bool obsL = digitalRead(IR_L)==LOW;
  bool obsR = digitalRead(IR_R)==LOW;
  if (obsL || obsR) {
    digitalWrite(LED_R, HIGH); digitalWrite(LED_G, LOW);
    tone(BUZZER, 800, 100);
    Serial.print("OBSTÁCULO: ");
    if (obsL && obsR) Serial.println("AMBOS os lados!");
    else if (obsL) Serial.println("Esquerda");
    else Serial.println("Direita");
  } else {
    digitalWrite(LED_R, LOW); digitalWrite(LED_G, HIGH);
    noTone(BUZZER);
    Serial.println("Caminho livre.");
  }
  delay(200);
}