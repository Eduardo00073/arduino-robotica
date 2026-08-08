/*
  Controle de Servo Motor
  Move o servo de 0° a 180° e volta
  Servo no pino 9
*/
#include <Servo.h>

Servo meuServo;

void setup() {
  meuServo.attach(9);
}

void loop() {
  // Varre de 0 a 180 graus
  for (int pos = 0; pos <= 180; pos++) {
    meuServo.write(pos);
    delay(15);
  }
  // Volta de 180 a 0 graus
  for (int pos = 180; pos >= 0; pos--) {
    meuServo.write(pos);
    delay(15);
  }
}