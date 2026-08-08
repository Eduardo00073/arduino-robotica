/*
  Leitura de Potenciômetro
  Lê valor analógico e controla brilho do LED (PWM)
  Potenciômetro no A0, LED no pino 9
*/
const int POT = A0;
const int LED = 9;

void setup() {
  Serial.begin(9600);
  pinMode(LED, OUTPUT);
}

void loop() {
  int leitura = analogRead(POT);          // 0 a 1023
  int brilho = map(leitura, 0, 1023, 0, 255); // Mapeia para PWM
  analogWrite(LED, brilho);
  
  Serial.print("Potenciômetro: ");
  Serial.print(leitura);
  Serial.print(" | Brilho: ");
  Serial.println(brilho);
  
  delay(100);
}