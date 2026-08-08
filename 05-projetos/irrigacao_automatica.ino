/*
 * Sistema de Irrigacao Automatica Avancada
 * Sensor solo: A0 | Bomba: 7 | Nivel d'agua: A1 | LED: 4,5,6
 */
const int S_SOLO=A0, S_NIVEL=A1, BOMBA=7, LED_OK=4, LED_AV=5, LED_ERR=6;
const int SOLO_SECO=800, SOLO_UMIDO=400;
bool bomba=false;
unsigned long tReg=0;
int ciclos=0;

void setup() {
  pinMode(BOMBA,OUTPUT); int l[]={LED_OK,LED_AV,LED_ERR}; for(int p:l) pinMode(p,OUTPUT);
  digitalWrite(BOMBA,LOW); Serial.begin(9600);
  Serial.println("=== Irrigacao Inteligente v2 ===");
}
void loop() {
  int solo=analogRead(S_SOLO), nivel=analogRead(S_NIVEL);
  int u=constrain(map(solo,SOLO_SECO,SOLO_UMIDO,0,100),0,100);
  int n=constrain(map(nivel,0,1023,0,100),0,100);
  bool reservaOk=(n>20);

  if(u<30&&!bomba&&reservaOk&&millis()-tReg>30000) {
    digitalWrite(BOMBA,HIGH); bomba=true; tReg=millis(); ciclos++;
    Serial.print("IRRIGANDO! Ciclo #"); Serial.println(ciclos);
  } else if((u>=65||!reservaOk)&&bomba) {
    digitalWrite(BOMBA,LOW); bomba=false;
    Serial.println(reservaOk ? "Solo hidratado." : "RESERVA BAIXA!");
  }

  digitalWrite(LED_OK, u>=50?HIGH:LOW);
  digitalWrite(LED_AV, (u<30&&reservaOk)?HIGH:LOW);
  digitalWrite(LED_ERR, !reservaOk?HIGH:LOW);

  Serial.print("Solo:"); Serial.print(u); Serial.print("% Reserva:");
  Serial.print(n); Serial.print("% Bomba:"); Serial.println(bomba?"ON":"OFF");
  delay(1000);
}