/*
  Botão controlando LED
  Quando o botão é pressionado, o LED acende
  Botão no pino 2, LED no pino 13
*/
const int BOTAO = 2;
const int LED = 13;

void setup() {
  pinMode(LED, OUTPUT);
  pinMode(BOTAO, INPUT_PULLUP); // Resistor pull-up interno
}

void loop() {
  if (digitalRead(BOTAO) == LOW) {  // Botão pressionado
    digitalWrite(LED, HIGH);
  } else {
    digitalWrite(LED, LOW);
  }
}