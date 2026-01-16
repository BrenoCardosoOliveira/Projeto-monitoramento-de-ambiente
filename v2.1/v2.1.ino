#include <M5Unified.h>
#include <M5UnitENV.h>
#include <Preferences.h> // Biblioteca para salvar dados na memória

SHT3X sht30;
M5Canvas canvas(&M5.Display);
Preferences prefs;

// Variáveis de Controle
unsigned long lastUpdate = 0;
const int refreshRate = 1000;

// Variáveis de Calibração e Configuração
float tempOffset = 0.0;
float humOffset = 0.0;
int brightness = 128;

// Estados do Sistema
enum AppState {
  DASHBOARD,
  MENU_NAV,
  MENU_EDIT
};
AppState currentState = DASHBOARD;

// Opções do Menu
const int MENU_ITEMS = 4;
int menuIndex = 0; // Qual item está selecionado
// 0: Offset Temp, 1: Offset Hum, 2: Brilho, 3: Sair

void loadSettings() {
  prefs.begin("env_config", true); // Modo leitura
  tempOffset = prefs.getFloat("t_off", 0.0);
  humOffset = prefs.getFloat("h_off", 0.0);
  brightness = prefs.getInt("brit", 128);
  prefs.end();
  M5.Display.setBrightness(brightness);
}

void saveSettings() {
  prefs.begin("env_config", false); // Modo escrita
  prefs.putFloat("t_off", tempOffset);
  prefs.putFloat("h_off", humOffset);
  prefs.putInt("brit", brightness);
  prefs.end();
}

void setup() {
  auto cfg = M5.config();
  M5.begin(cfg);

  // Carrega configurações salvas
  loadSettings();

  M5.Display.fillScreen(TFT_BLACK); 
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

// --- FUNÇÃO DE DESENHO DO DASHBOARD (Sua lógica original com ajustes) ---
void drawDashboard() {
  // Atualiza sensor apenas se passar o tempo, mas redesenha tela se houver interação
  // Para simplificar, vamos ler sempre aqui, mas em projeto grande separaria leitura de desenho
  if (sht30.update()) {
      float temp = sht30.cTemp + tempOffset; // Aplica o OFFSET
      float hum  = sht30.humidity + humOffset; // Aplica o OFFSET
      int batLevel = M5.Power.getBatteryLevel();

      canvas.fillSprite(TFT_BLACK);

      // --- BATERIA ---
      canvas.setTextColor(TFT_LIGHTGREY);
      canvas.setTextSize(1);
      canvas.setTextDatum(TR_DATUM); 
      canvas.drawString("Bat: " + String(batLevel) + "%", M5.Display.width() - 5, 5);
      
      // --- ÍCONE DE MENU (Dica visual) ---
      canvas.setTextDatum(TL_DATUM);
      canvas.drawString("[MENU] btn A", 5, 5);
      canvas.setTextDatum(MC_DATUM);

      // --- TEMPERATURA ---
      if(temp > 28) canvas.setTextColor(TFT_RED);
      else if(temp < 18) canvas.setTextColor(TFT_CYAN);
      else canvas.setTextColor(TFT_WHITE);

      int centerX = M5.Display.width() / 2;
      int centerY = M5.Display.height() / 2;
      int offsetVisual = 20;

      canvas.setTextSize(6); 
      canvas.drawString(String(temp, 1), centerX - offsetVisual, centerY - 20);
      
      int startX_units = centerX + (temp >= 10 ? 95 : 70) - offsetVisual;
      
      canvas.setTextSize(4); 
      canvas.drawString("C", startX_units + 15, centerY - 20);

      canvas.setTextSize(2); 
      canvas.drawString("o", startX_units, centerY - 50);

      // --- UMIDADE ---
      canvas.setTextColor(TFT_SKYBLUE);
      canvas.setTextSize(2);
      canvas.drawString("Umidade: " + String(hum, 0) + "%", centerX, centerY + 60);
      
      // Indicador se houver offset aplicado
      if (tempOffset != 0 || humOffset != 0) {
        canvas.setTextSize(1);
        canvas.setTextColor(TFT_YELLOW);
        canvas.drawString("(Calibrado)", centerX, centerY + 85);
      }

      canvas.pushSprite(0, 0);
  }
}

// --- FUNÇÃO DE DESENHO DO MENU ---
void drawMenu() {
  canvas.fillSprite(TFT_DARKGREY);
  
  canvas.setTextSize(2);
  canvas.setTextColor(TFT_WHITE);
  canvas.setTextDatum(TC_DATUM);
  canvas.drawString("CONFIGURACOES", M5.Display.width()/2, 10);

  int startY = 50;
  int stepY = 35;

  String labels[MENU_ITEMS] = {
    "Offset Temp: " + String(tempOffset, 1),
    "Offset Hum: " + String(humOffset, 1),
    "Brilho: " + String(brightness),
    "Salvar e Sair"
  };

  canvas.setTextDatum(TL_DATUM);
  for (int i = 0; i < MENU_ITEMS; i++) {
    if (i == menuIndex) {
      canvas.setTextColor(TFT_YELLOW);
      canvas.drawString("> " + labels[i], 20, startY + (i * stepY));
      
      // Instruções de rodapé dependendo do modo
      canvas.setTextDatum(BC_DATUM);
      canvas.setTextSize(1);
      canvas.setTextColor(TFT_LIGHTGREY);
      if (currentState == MENU_NAV) {
        canvas.drawString("A:Desce  B:Select  C:Sobe", M5.Display.width()/2, M5.Display.height()-10);
      } else {
        canvas.drawString("A: -   B:OK   C: +", M5.Display.width()/2, M5.Display.height()-10);
      }
      canvas.setTextDatum(TL_DATUM);
      canvas.setTextSize(2); // Volta tamanho normal

    } else {
      canvas.setTextColor(TFT_WHITE);
      canvas.drawString("  " + labels[i], 20, startY + (i * stepY));
    }
  }

  canvas.pushSprite(0, 0);
}

void loop() {
  M5.update(); // Atualiza botões

  // MÁQUINA DE ESTADOS
  switch (currentState) {
    
    // --- MODO DASHBOARD (Tela Principal) ---
    case DASHBOARD:
      if (millis() - lastUpdate > refreshRate) {
        lastUpdate = millis();
        drawDashboard();
      }
      
      // Botão A entra no Menu
      if (M5.BtnA.wasPressed()) {
        currentState = MENU_NAV;
        menuIndex = 0;
        drawMenu(); // Desenha imediatamente para não esperar refreshRate
      }
      break;

    // --- MODO MENU (Navegação) ---
    case MENU_NAV:
      // Navegação Cima/Baixo
      if (M5.BtnA.wasPressed()) { // A desce (próximo item)
        menuIndex++;
        if (menuIndex >= MENU_ITEMS) menuIndex = 0;
        drawMenu();
      }
      if (M5.BtnC.wasPressed()) { // C sobe (item anterior)
        menuIndex--;
        if (menuIndex < 0) menuIndex = MENU_ITEMS - 1;
        drawMenu();
      }
      
      // Seleção
      if (M5.BtnB.wasPressed()) {
        if (menuIndex == 3) { // Opção "Salvar e Sair"
          saveSettings();
          currentState = DASHBOARD;
          // Força refresh imediato do dashboard
          lastUpdate = 0; 
        } else {
          // Entra no modo de edição do item selecionado
          currentState = MENU_EDIT;
          drawMenu();
        }
      }
      break;

    // --- MODO MENU (Edição de Valor) ---
    case MENU_EDIT:
      bool changed = false;
      
      // Botão A: Diminui valor
      if (M5.BtnA.wasPressed() || M5.BtnA.pressedFor(500)) { // pressedFor permite segurar pra ir rápido
        if (menuIndex == 0) tempOffset -= 0.1;
        if (menuIndex == 1) humOffset -= 1.0;
        if (menuIndex == 2) brightness = max(10, brightness - 10);
        changed = true;
      }

      // Botão C: Aumenta valor
      if (M5.BtnC.wasPressed() || M5.BtnC.pressedFor(500)) {
        if (menuIndex == 0) tempOffset += 0.1;
        if (menuIndex == 1) humOffset += 1.0;
        if (menuIndex == 2) brightness = min(255, brightness + 10);
        changed = true;
      }

      // Botão B: Confirma e volta para navegação
      if (M5.BtnB.wasReleased()) { // Usar released para evitar duplo clique acidental
        if (menuIndex == 2) M5.Display.setBrightness(brightness); // Aplica brilho na hora pra testar
        currentState = MENU_NAV;
        drawMenu();
      }

      if (changed) drawMenu();
      break;
  }
  
  // Pequeno delay para estabilidade dos botões se necessário, mas M5.update gerencia bem
  delay(10);
}