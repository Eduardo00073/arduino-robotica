/*
  Sensor de Temperatura (LM35)
  Lê temperatura e exibe no Serial Monitor
  LM35 no pino A0
*/
const int SENSOR = A0;

void setup() {
  Serial.begin(9600);
  Serial.println("=== Monitor de Temperatura ===");
}

void loop() {
  int leitura = analogRead(SENSOR);
  float tensao = leitura * (5.0 / 1024.0);
  float temperatura = tensao * 100.0; // LM35: 10mV por grau

  Serial.print("Temperatura: ");
  Serial.print(temperatura);
  Serial.println(" °C");

  delay(2000);
}