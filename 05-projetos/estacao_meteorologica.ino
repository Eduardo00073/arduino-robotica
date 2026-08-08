/*
 * Estação Meteorológica com DHT11
 * Pino DHT11: 4 | Exibe temperatura, umidade e índice de calor via Serial
 */
#include <DHT.h>
#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);
const int HIST=10;
float tH[10]={0}, uH[10]={0};
int idx=0, total=0;

void setup() { Serial.begin(9600); dht.begin(); delay(2000); Serial.println("=== Estacao Meteorologica ==="); }
void loop() {
  float t=dht.readTemperature(), u=dht.readHumidity();
  if (isnan(t)||isnan(u)) { Serial.println("Erro sensor!"); delay(2000); return; }
  tH[idx]=t; uH[idx]=u; idx=(idx+1)%HIST; total++;
  int q=min(total,HIST); float mT=0,mU=0;
  for (int i=0;i<q;i++) { mT+=tH[i]; mU+=uH[i]; }
  mT/=q; mU/=q;
  float hI=dht.computeHeatIndex(t,u,false);
  Serial.println("---");
  Serial.print("Temp: "); Serial.print(t,1); Serial.println("C");
  Serial.print("Umid: "); Serial.print(u,1); Serial.println("%");
  Serial.print("Sensacao: "); Serial.print(hI,1); Serial.println("C");
  Serial.print("Media("); Serial.print(q); Serial.print("): T="); Serial.print(mT,1); Serial.print("C U="); Serial.print(mU,1); Serial.println("%");
  if(t>35) Serial.println("ALERTA: Calor intenso!");
  if(u>80) Serial.println("ALERTA: Alta umidade!");
  delay(2000);
}