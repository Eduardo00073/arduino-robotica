/*
 * Display OLED 128x64 — SSD1306 via I2C
 * Conexões: SDA=A4, SCL=A5 (Arduino Uno)
 * Exibe: texto, barras, ícones e dados de sensor
 */
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_W 128
#define SCREEN_H  64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_W, SCREEN_H, &Wire, OLED_RESET);

int valor=0;

void setup() {
  Serial.begin(9600);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED não encontrado!"); for(;;);
  }
  display.clearDisplay();
  telaInicial();
  delay(2000);
}

void loop() {
  // Simula leitura de sensor
  valor = (valor + 5) % 101;
  
  display.clearDisplay();
  
  // Cabeçalho
  display.setTextSize(1); display.setTextColor(WHITE);
  display.setCursor(0,0); display.println("Arduino Monitor v1.0");
  display.drawLine(0,10,127,10,WHITE);
  
  // Valor principal
  display.setTextSize(3);
  display.setCursor(20,18);
  display.print(valor); display.print("%");
  
  // Barra de progresso
  display.setTextSize(1);
  display.setCursor(0,52); display.print("Nivel:");
  display.drawRect(40,50,80,10,WHITE);
  display.fillRect(40,50,(80*valor)/100,10,WHITE);
  
  display.display();
  delay(300);
}

void telaInicial() {
  display.setTextSize(2); display.setTextColor(WHITE);
  display.setCursor(10,15); display.println("EduTech");
  display.setTextSize(1);
  display.setCursor(25,40); display.println("Iniciando...");
  display.display();
}