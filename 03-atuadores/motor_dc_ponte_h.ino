/*
 * Motor DC com Ponte H L298N
 * IN1=2, IN2=3, ENA=9(PWM)
 * Comandos via Serial: F=frente R=re S=stop +=acelera -=desacelera
 */
const int IN1=2, IN2=3, ENA=9;
int vel=150;

void setup() {
  pinMode(IN1,OUTPUT); pinMode(IN2,OUTPUT); pinMode(ENA,OUTPUT);
  Serial.begin(9600);
  Serial.println("Motor DC L298N | F R S + -");
}
void loop() {
  if (Serial.available()) {
    char c=Serial.read();
    if(c=='F'||c=='f') { digitalWrite(IN1,HIGH); digitalWrite(IN2,LOW); analogWrite(ENA,vel); Serial.println("Frente"); }
    else if(c=='R'||c=='r') { digitalWrite(IN1,LOW); digitalWrite(IN2,HIGH); analogWrite(ENA,vel); Serial.println("Re"); }
    else if(c=='S'||c=='s') { digitalWrite(IN1,LOW); digitalWrite(IN2,LOW); analogWrite(ENA,0); Serial.println("Stop"); }
    else if(c=='+') { vel=min(255,vel+25); analogWrite(ENA,vel); Serial.println(vel); }
    else if(c=='-') { vel=max(0,vel-25); analogWrite(ENA,vel); Serial.println(vel); }
  }
}