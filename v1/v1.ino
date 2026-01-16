#include <M5Unified.h>
#include <M5UnitENV.h>

SHT3X sht30;

void drawCard(int x, int y, int w, int h, uint32_t colorBG) {
  M5.Display.fillRoundRect(x, y, w, h, 8, colorBG);
}

void setup() {
  auto cfg = M5.config();
  M5.begin(cfg);

  M5.Display.clear(TFT_BLACK);
  M5.Display.setTextDatum(MC_DATUM);
  M5.Display.setBrightness(200);

  // Inicializa SHT30
  if (!sht30.begin(&Wire, SHT3X_I2C_ADDR, 21, 22, 400000U)) {
    M5.Display.setTextSize(3);
    M5.Display.setTextColor(TFT_RED);
    M5.Display.drawString("ERRO: ENV nao encontrado", 160, 120);
    while (1) delay(100);
  }
}

void loop() {

  if (sht30.update()) {

    float temp = sht30.cTemp;
    float hum  = sht30.humidity;

    // Tela com fundo elegante
    M5.Display.fillScreen(TFT_DARKGREY);

    // Título
    M5.Display.setTextColor(TFT_WHITE);
    M5.Display.setTextSize(3);
    M5.Display.drawString("Monitor de Ambiente", 160, 20);

    // Cartão de Temperatura
    drawCard(20, 60, 280, 80, TFT_NAVY);
    M5.Display.setTextColor(TFT_CYAN);
    M5.Display.setTextSize(2);
    M5.Display.drawString("Temperatura", 160, 85);

    M5.Display.setTextColor(TFT_WHITE);
    M5.Display.setTextSize(4);
    M5.Display.drawString(String(temp, 1) + " C", 160, 115);

    // Cartão de Umidade
    drawCard(20, 160, 280, 80, TFT_DARKGREEN);
    M5.Display.setTextColor(TFT_GREENYELLOW);
    M5.Display.setTextSize(2);
    M5.Display.drawString("Umidade", 160, 185);

    M5.Display.setTextColor(TFT_WHITE);
    M5.Display.setTextSize(4);
    M5.Display.drawString(String(hum, 1) + " %", 160, 215);

  }

  delay(1000);
}