/*
 * Robô Seguidor de Linha
 * Sensores IR: ESQ=2, DIR=3 (LOW=linha detectada)
 * Motor E: IN1=4 IN2=5 PWM=6  |  Motor D: IN1=7 IN2=8 PWM=9
 */
const int IR_ESQ=2, IR_DIR=3;
const int ME_IN1=4, ME_IN2=5, ME_PWM=6;
const int MD_IN1=7, MD_IN2=8, MD_PWM=9;
const int V_NORM=160, V_CURVA=200;

void setup() {
  pinMode(IR_ESQ,INPUT); pinMode(IR_DIR,INPUT);
  int out[]={ME_IN1,ME_IN2,ME_PWM,MD_IN1,MD_IN2,MD_PWM};
  for (int p:out) pinMode(p,OUTPUT);
  Serial.begin(9600); Serial.println("Robo seguidor pronto!");
}
void loop() {
  bool sE=digitalRead(IR_ESQ)==LOW;
  bool sD=digitalRead(IR_DIR)==LOW;
  if(sE&&sD) { frente(V_NORM,V_NORM); Serial.println("FRENTE"); }
  else if(!sE&&sD) { frente(V_CURVA,0); Serial.println("CURVA DIR"); }
  else if(sE&&!sD) { frente(0,V_CURVA); Serial.println("CURVA ESQ"); }
  else { parar(); Serial.println("PERDEU LINHA"); }
  delay(10);
}
void frente(int vE, int vD) {
  digitalWrite(ME_IN1,HIGH); digitalWrite(ME_IN2,LOW); analogWrite(ME_PWM,vE);
  digitalWrite(MD_IN1,HIGH); digitalWrite(MD_IN2,LOW); analogWrite(MD_PWM,vD);
}
void parar() {
  analogWrite(ME_PWM,0); analogWrite(MD_PWM,0);
  digitalWrite(ME_IN1,LOW); digitalWrite(ME_IN2,LOW);
  digitalWrite(MD_IN1,LOW); digitalWrite(MD_IN2,LOW);
}