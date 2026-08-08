/*
  Projeto: Semáforo de Trânsito
  Simula um semáforo com 3 LEDs (verde, amarelo, vermelho)
  Verde=10, Amarelo=11, Vermelho=12
*/
const int VERDE = 10;
const int AMARELO = 11;
const int VERMELHO = 12;

void setup() {
  pinMode(VERDE, OUTPUT);
  pinMode(AMARELO, OUTPUT);
  pinMode(VERMELHO, OUTPUT);
}

void loop() {
  // Verde - 5 segundos
  digitalWrite(VERDE, HIGH);
  digitalWrite(AMARELO, LOW);
  digitalWrite(VERMELHO, LOW);
  delay(5000);

  // Amarelo - 2 segundos
  digitalWrite(VERDE, LOW);
  digitalWrite(AMARELO, HIGH);
  delay(2000);

  // Vermelho - 5 segundos
  digitalWrite(AMARELO, LOW);
  digitalWrite(VERMELHO, HIGH);
  delay(5000);
}