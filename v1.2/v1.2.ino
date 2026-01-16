#include <M5Unified.h>
#include <M5UnitENV.h>

SHT3X sht30;

// ===== OFFSETS =====
float tempOffset = 0.0;
float humOffset  = 0.0;

// ===== MENU =====
enum ScreenMode {
  MODE_VIEW,
  MODE_CAL_TEMP,
  MODE_CAL_HUM
};

ScreenMode currentMode = MODE_VIEW;

// ===== CONTROLE DE UI =====
bool layoutDrawn = false;
float lastTemp = -1000;
float lastHum  = -1000;

// ===== UI =====
void drawCard(int x, int y, int w, int h, uint32_t colorBG) {
  M5.Display.fillRoundRect(x, y, w, h, 8, colorBG);
}

// ===== LAYOUT FIXO =====
void drawStaticLayout() {
  M5.Display.fillScreen(TFT_DARKGREY);

  M5.Display.setTextDatum(MC_DATUM);
  M5.Display.setTextColor(TFT_WHITE);
  M5.Display.setTextSize(3);
  M5.Display.drawString("Monitor Ambiente", 160, 20);

  drawCard(20, 60, 280, 80, TFT_NAVY);
  drawCard(20, 160, 280, 80, TFT_DARKGREEN);

  M5.Display.setTextSize(2);
  M5.Display.setTextColor(TFT_CYAN);
  M5.Display.drawString("Temperatura", 160, 85);

  M5.Display.setTextColor(TFT_GREENYELLOW);
  M5.Display.drawString("Umidade", 160, 185);

  layoutDrawn = true;
}

// ===== ATUALIZA VALORES =====
void updateTemperature(float temp) {
  if (abs(temp - lastTemp) < 0.1) return;

  M5.Display.fillRect(60, 100, 200, 40, TFT_NAVY);
  M5.Display.setTextSize(4);
  M5.Display.setTextColor(TFT_WHITE);
  M5.Display.drawString(String(temp, 1) + " C", 160, 115);

  lastTemp = temp;
}

void updateHumidity(float hum) {
  if (abs(hum - lastHum) < 0.5) return;

  M5.Display.fillRect(60, 200, 200, 40, TFT_DARKGREEN);
  M5.Display.setTextSize(4);
  M5.Display.setTextColor(TFT_WHITE);
  M5.Display.drawString(String(hum, 1) + " %", 160, 215);

  lastHum = hum;
}

// ===== TELA DE CALIBRACAO =====
void drawCalibrationScreen(const char* title, float value, const char* unit) {
  M5.Display.fillScreen(TFT_BLACK);

  M5.Display.setTextColor(TFT_WHITE);
  M5.Display.setTextSize(3);
  M5.Display.drawString(title, 160, 40);

  M5.Display.setTextSize(4);
  M5.Display.drawString(String(value, 2) + " " + unit, 160, 120);

  M5.Display.setTextSize(2);
  M5.Display.drawString("A -   B Menu   C +", 160, 200);
}

// ===== BOTÕES =====
void handleButtons() {
  M5.update();

  if (M5.BtnB.wasPressed()) {
    if (currentMode == MODE_VIEW) currentMode = MODE_CAL_TEMP;
    else if (currentMode == MODE_CAL_TEMP) currentMode = MODE_CAL_HUM;
    else currentMode = MODE_VIEW;

    layoutDrawn = false;
  }

  if (currentMode == MODE_CAL_TEMP) {
    if (M5.BtnA.wasPressed()) tempOffset -= 0.1;
    if (M5.BtnC.wasPressed()) tempOffset += 0.1;
  }

  if (currentMode == MODE_CAL_HUM) {
    if (M5.BtnA.wasPressed()) humOffset -= 0.5;
    if (M5.BtnC.wasPressed()) humOffset += 0.5;
  }
}

// ===== SETUP =====
void setup() {
  auto cfg = M5.config();
  M5.begin(cfg);

  M5.Display.setBrightness(200);
  M5.Display.setTextDatum(MC_DATUM);

  if (!sht30.begin(&Wire, SHT3X_I2C_ADDR, 21, 22, 400000U)) {
    M5.Display.setTextSize(3);
    M5.Display.setTextColor(TFT_RED);
    M5.Display.drawString("ERRO: ENV nao encontrado", 160, 120);
    while (1) delay(100);
  }
}

// ===== LOOP =====
void loop() {
  handleButtons();

  if (sht30.update()) {
    float temp = sht30.cTemp + tempOffset;
    float hum  = sht30.humidity + humOffset;

    if (currentMode == MODE_VIEW) {
      if (!layoutDrawn) drawStaticLayout();
      updateTemperature(temp);
      updateHumidity(hum);
    } 
    else {
      drawCalibrationScreen(
        currentMode == MODE_CAL_TEMP ? "Offset Temperatura" : "Offset Umidade",
        currentMode == MODE_CAL_TEMP ? tempOffset : humOffset,
        currentMode == MODE_CAL_TEMP ? "C" : "%"
      );
    }
  }

  delay(100);
}
