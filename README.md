# 📟 Projeto Monitor de Ambiente – M5Stack Core + ENV II

Projeto para monitoramento de temperatura e umidade usando **M5Stack Core** e **ENV II (SHT30)**, com interface gráfica fluida, menu interativo, calibração persistente e otimizações profissionais de UI.

---

## 🔧 Hardware Utilizado
- **M5Stack Core**
- **M5Stack ENV II**
  - Sensor: **SHT30** (Temperatura e Umidade)
- Conexão: **PORT A – I2C**

---

## 📚 Bibliotecas Utilizadas
- `M5Unified`
- `M5UnitENV`
- `Preferences` (ESP32 – armazenamento persistente)

---

## 🎮 Controles
- **Botão A**
  - Dashboard: abrir menu
  - Menu: navegar / diminuir valores
- **Botão B**
  - Confirmar / selecionar
- **Botão C**
  - Navegar / aumentar valores

---

## 🗂️ Histórico de Versões

---

### 🟢 v1.0 – Leitura básica
- Leitura simples do SHT30
- Exibição direta de temperatura e umidade
- Redesenho total da tela

---

### 🟡 v1.1 – Interface gráfica inicial
- Layout com cartões
- Melhor organização visual
- Título fixo

---

### 🟠 v1.2 – Menu básico
- Introdução do uso dos botões A / B / C
- Navegação entre telas

---

### 🔵 v1.3 – Sistema de calibração
- Offset de temperatura
- Offset de umidade
- Ajuste em tempo real

---

### 🟣 v1.4 – Otimização de tela
- Layout fixo
- Atualização parcial dos valores
- Eliminação do flicker

---

### 🟢 v1.5 – Correções visuais
- Remoção de faixas coloridas
- Limpeza correta das áreas de texto
- Visual mais limpo e profissional

---

### ⭐ v2.0 – Versão estável
- Interface
- Menu funcional
- Código modular
- Base pronta para expansão

### 🚀 v2.1 – Interface avançada + Configurações persistentes (ATUAL)

#### ✨ Novidades principais
- Uso de **M5Canvas (Sprite / Double Buffer)**
  - Zero flicker
  - Redesenho suave
- Máquina de estados bem definida:
  - `DASHBOARD`
  - `MENU_NAV`
  - `MENU_EDIT`

#### ⚙️ Menu de configurações completo
- Ajuste de:
  - Offset de Temperatura
  - Offset de Umidade
  - Brilho da tela
- Navegação intuitiva por botões
- Feedback visual do item selecionado

#### 💾 Persistência de dados
- Uso da biblioteca **Preferences**
- Configurações salvas na memória interna (NVS):
  - Offsets
  - Brilho
- Valores restaurados automaticamente ao ligar

#### 📊 Dashboard aprimorado
- Leitura com offset aplicado
- Indicador de bateria
- Indicador visual de calibração ativa
- Cores dinâmicas conforme temperatura
- Atualização por tempo (`refreshRate`)

#### 🧠 Experiência profissional
- Atualização controlada por `millis()`
- Leitura desacoplada da navegação
- Suporte a botão pressionado contínuo (`pressedFor`)
- Interface comparável a produto final
