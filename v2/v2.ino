#include <M5Unified.h>
#include <M5UnitENV.h>

SHT3X sht30;
M5Canvas canvas(&M5.Display);

unsigned long lastUpdate = 0;
const int refreshRate = 1000;

void setup() {
  auto cfg = M5.config();
  M5.begin(cfg);

  M5.Display.setBrightness(128);
  M5.Display.fillScreen(TFT_BLACK); 

  // Configuração de memória (8-bit)
  canvas.setColorDepth(8);
  
  if (canvas.createSprite(M5.Display.width(), M5.Display.height()) == NULL) {
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(TFT_RED);
    M5.Display.drawString("ERRO: Falta RAM", 10, 100);
    while(1);
  }
  
  canvas.setTextDatum(MC_DATUM);

  if (!sht30.begin(&Wire, SHT3X_I2C_ADDR, 21, 22, 400000U)) {
    M5.Display.setTextColor(TFT_RED);
    M5.Display.setTextSize(2);
    M5.Display.setTextDatum(MC_DATUM);
    M5.Display.drawString("Erro: ENV nao achado!", M5.Display.width()/2, M5.Display.height()/2);
    while (1) delay(100);
  }
}

void loop() {
  M5.update();

  if (millis() - lastUpdate > refreshRate) {
    lastUpdate = millis();

    if (sht30.update()) {
      float temp = sht30.cTemp;
      float hum  = sht30.humidity;
      int batLevel = M5.Power.getBatteryLevel();

      canvas.fillSprite(TFT_BLACK);

      // Bateria
      canvas.setTextColor(TFT_LIGHTGREY);
      canvas.setTextSize(1);
      canvas.setTextDatum(TR_DATUM); 
      canvas.drawString("Bat: " + String(batLevel) + "%", M5.Display.width() - 5, 5);
      canvas.setTextDatum(MC_DATUM);

      // Cor da Temperatura
      if(temp > 28) canvas.setTextColor(TFT_ORANGE);
      else if(temp < 18) canvas.setTextColor(TFT_CYAN);
      else canvas.setTextColor(TFT_WHITE);

      int centerX = M5.Display.width() / 2;
      int centerY = M5.Display.height() / 2;
      int offsetVisual = 20; // Empurra o conjunto para a esquerda

      // 1. Desenha o NÚMERO (Tamanho 6)
      canvas.setTextSize(6); 
      canvas.drawString(String(temp, 1), centerX - offsetVisual, centerY - 20);
      
      // --- NOVA LÓGICA PARA °C ---
      
      // Define onde começa a área das unidades (à direita do número)
      // Ajuste fino: se for >= 10 graus (ex: 25.5) precisa de mais espaço que < 10 (ex: 9.5)
      int startX_units = centerX + (temp >= 10 ? 95 : 70) - offsetVisual;
      
      // 2. Desenha o 'C' (Celsius) na linha normal (Tamanho 4)
      canvas.setTextSize(4); 
      // 'centerY - 20' é o mesmo alinhamento vertical do centro do número grande
      // '+ 15' no X é para dar um espacinho entre a bolinha do grau e a letra C
      canvas.drawString("C", startX_units + 15, centerY - 20);

      // 3. Desenha o 'o' (Grau) menor e lá em cima (Tamanho 2)
      canvas.setTextSize(2); 
      // 'centerY - 50'. Quanto menor esse número Y, mais alto o texto fica.
      canvas.drawString("o", startX_units, centerY - 50);


      // Umidade
      canvas.setTextColor(TFT_SKYBLUE);
      canvas.setTextSize(2);
      canvas.drawString("Umidade: " + String(hum, 0) + "%", centerX, centerY + 60);

      canvas.pushSprite(0, 0);
    }
  }
}