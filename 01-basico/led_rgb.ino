/*
 * Controle de LED RGB com PWM
 * Pinos PWM: R=9, G=10, B=11
 * Efeitos: paleta de cores, arco-iris suave, fade
 */
const int PIN_R=9, PIN_G=10, PIN_B=11;
struct Cor { uint8_t r,g,b; };
Cor paleta[] = {{255,0,0},{255,165,0},{255,255,0},{0,255,0},{0,0,255},{75,0,130},{148,0,211},{255,20,147},{255,255,255}};

void setup() {
  pinMode(PIN_R, OUTPUT); pinMode(PIN_G, OUTPUT); pinMode(PIN_B, OUTPUT);
  Serial.begin(9600); Serial.println("LED RGB iniciado!");
}
void loop() {
  Serial.println("=== Paleta de Cores ===");
  for (int i=0; i<9; i++) { setColor(paleta[i]); delay(800); }
  Serial.println("=== Arco-iris ===");
  for (int h=0; h<360; h++) { hsvToRgb(h,255,255); delay(10); }
  Serial.println("=== Fade ===");
  fadeEntreCores({255,0,0},{0,0,255},50);
  fadeEntreCores({0,0,255},{0,255,0},50);
  fadeEntreCores({0,255,0},{255,0,0},50);
}
void setColor(Cor c) {
  analogWrite(PIN_R,c.r); analogWrite(PIN_G,c.g); analogWrite(PIN_B,c.b);
}
void fadeEntreCores(Cor de, Cor para, int passos) {
  for (int i=0; i<=passos; i++) {
    Cor c; c.r=de.r+(para.r-de.r)*i/passos; c.g=de.g+(para.g-de.g)*i/passos; c.b=de.b+(para.b-de.b)*i/passos;
    setColor(c); delay(20);
  }
}
void hsvToRgb(int h, uint8_t s, uint8_t v) {
  float hh=h/60.0; int i=(int)hh; float f=hh-i;
  uint8_t p=v*(1-s/255.0), q=v*(1-s/255.0*f), t=v*(1-s/255.0*(1-f));
  switch(i%6){
    case 0: analogWrite(PIN_R,v); analogWrite(PIN_G,t); analogWrite(PIN_B,p); break;
    case 1: analogWrite(PIN_R,q); analogWrite(PIN_G,v); analogWrite(PIN_B,p); break;
    case 2: analogWrite(PIN_R,p); analogWrite(PIN_G,v); analogWrite(PIN_B,t); break;
    case 3: analogWrite(PIN_R,p); analogWrite(PIN_G,q); analogWrite(PIN_B,v); break;
    case 4: analogWrite(PIN_R,t); analogWrite(PIN_G,p); analogWrite(PIN_B,v); break;
    case 5: analogWrite(PIN_R,v); analogWrite(PIN_G,p); analogWrite(PIN_B,q); break;
  }
}