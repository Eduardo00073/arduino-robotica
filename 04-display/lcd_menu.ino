/*
 * Menu Interativo no LCD 16x2 com Botões
 * LCD: modo 4 bits — RS=7, EN=6, D4=5, D5=4, D6=3, D7=2
 * BTN_UP=8, BTN_DOWN=9, BTN_OK=10
 */
#include <LiquidCrystal.h>
LiquidCrystal lcd(7,6,5,4,3,2);
const int BTN_UP=8, BTN_DOWN=9, BTN_OK=10;

const char* menuItems[] = {"1. Temperatura","2. Umidade","3. Luminosidade","4. Sobre o Sistema"};
const int MENU_SIZE=4;
int selecao=0;
int telaAtual=0; // 0=menu, 1=item

void setup() {
  lcd.begin(16,2);
  for (int p:{ BTN_UP,BTN_DOWN,BTN_OK}) pinMode(p,INPUT_PULLUP);
  Serial.begin(9600);
  mostrarMenu();
}
void loop() {
  if (telaAtual==0) {
    if (digitalRead(BTN_UP)==LOW) { selecao=(selecao-1+MENU_SIZE)%MENU_SIZE; mostrarMenu(); delay(200); }
    if (digitalRead(BTN_DOWN)==LOW) { selecao=(selecao+1)%MENU_SIZE; mostrarMenu(); delay(200); }
    if (digitalRead(BTN_OK)==LOW) { telaAtual=1; mostrarItem(); delay(200); }
  } else {
    if (digitalRead(BTN_OK)==LOW || digitalRead(BTN_UP)==LOW) { telaAtual=0; mostrarMenu(); delay(200); }
  }
}
void mostrarMenu() {
  lcd.clear();
  lcd.setCursor(0,0); lcd.print("> "); lcd.print(menuItems[selecao]);
  lcd.setCursor(0,1);
  int prox=(selecao+1)%MENU_SIZE;
  lcd.print("  "); lcd.print(menuItems[prox]);
}
void mostrarItem() {
  lcd.clear();
  lcd.setCursor(0,0);
  switch(selecao) {
    case 0: lcd.print("Temp: 24.5 C"); lcd.setCursor(0,1); lcd.print("Status: OK"); break;
    case 1: lcd.print("Umidade: 65%"); lcd.setCursor(0,1); lcd.print("Condicao: Boa"); break;
    case 2: lcd.print("Luz: 78%"); lcd.setCursor(0,1); lcd.print("Ambiente: Cla"); break;
    case 3: lcd.print("EduTech v1.0"); lcd.setCursor(0,1); lcd.print("Jales-SP 2024"); break;
  }
}