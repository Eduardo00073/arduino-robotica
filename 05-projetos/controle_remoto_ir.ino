/*
 * Controlar LEDs e Servo via Controle Remoto IR
 * IR Receptor: pino 11 | LEDs: 3,4,5 | Servo: 6
 * Teclas: 1=LED1 2=LED2 3=LED3 + -=servo < >=servo
 */
#include <IRremote.h>
#include <Servo.h>
const int IR_PIN=11, LED1=3, LED2=4, LED3=5, SERVO_PIN=6;
IRrecv ir(IR_PIN);
decode_results res;
Servo servo;
int angulo=90;
bool leds[]={false,false,false};

void setup() {
  Serial.begin(9600); ir.enableIRIn();
  int l[]={LED1,LED2,LED3}; for(int p:l) pinMode(p,OUTPUT);
  servo.attach(SERVO_PIN); servo.write(angulo);
  Serial.println("Controle IR pronto! Use os botoes 1-3 e setas.");
}
void loop() {
  if (ir.decode(&res)) {
    Serial.print("Codigo: 0x"); Serial.println(res.value, HEX);
    switch(res.value) {
      case 0xFF30CF: toggleLed(0, LED1); break; // botao 1
      case 0xFF18E7: toggleLed(1, LED2); break; // botao 2
      case 0xFF7A85: toggleLed(2, LED3); break; // botao 3
      case 0xFF629D: moverServo(10);  break;     // +
      case 0xFFA857: moverServo(-10); break;     // -
    }
    ir.resume();
  }
}
void toggleLed(int i, int pin) {
  leds[i]=!leds[i]; digitalWrite(pin,leds[i]?HIGH:LOW);
  Serial.print("LED "); Serial.print(i+1); Serial.println(leds[i]?" ON":" OFF");
}
void moverServo(int delta) {
  angulo=constrain(angulo+delta,0,180);
  servo.write(angulo);
  Serial.print("Servo: "); Serial.println(angulo);
}