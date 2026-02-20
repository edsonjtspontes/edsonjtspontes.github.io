# Matriz LED WS2812B - Controle Web 🎨

Sistema completo de controle de matriz LED WS2812B 8x8 via interface web, com WiFi Access Point e configuração dinâmica.

## 🌟 Recursos

- ✅ **WiFi Access Point** automático na primeira inicialização
- ✅ **Interface Web** moderna e responsiva
- ✅ **9 Efeitos visuais** pré-programados
- ✅ **Controle de brilho** em tempo real
- ✅ **Ajuste de velocidade** das animações
- ✅ **Seletor de cores** personalizado
- ✅ **Modo automático** liga/desliga
- ✅ **Reconfiguração WiFi** via navegador
- ✅ **API REST** para integração

## 📋 Hardware Necessário

- ESP8266 D1 Mini (ou clone)
- Matriz LED WS2812B-64 (8x8)
- Fonte 5V 2A (recomendado)
- Cabos jumper

## 🔌 Conexões

| Matriz WS2812B | ESP8266 D1 Mini |
|----------------|-----------------|
| VCC (5V)       | 5V              |
| GND            | GND             |
| DIN            | D3 (GPIO0)      |

## 📚 Bibliotecas Necessárias

Instale via Arduino IDE Library Manager:

1. **Adafruit NeoPixel** (by Adafruit)
2. **ESPAsyncWebServer** (by me-no-dev)
3. **ESPAsyncTCP** (by me-no-dev)
4. **WiFiManager** (by tzapu)
5. **ArduinoJson** (by Benoit Blanchon)

### Instalação Manual das Bibliotecas Async

As bibliotecas ESPAsyncWebServer e ESPAsyncTCP não estão no Library Manager. Instale manualmente:

```bash
# Clone os repositórios
cd ~/Documents/Arduino/libraries/

git clone https://github.com/me-no-dev/ESPAsyncWebServer.git
git clone https://github.com/me-no-dev/ESPAsyncTCP.git
```

Ou baixe os ZIPs:
- [ESPAsyncWebServer](https://github.com/me-no-dev/ESPAsyncWebServer/archive/master.zip)
- [ESPAsyncTCP](https://github.com/me-no-dev/ESPAsyncTCP/archive/master.zip)

E instale via **Sketch → Include Library → Add .ZIP Library**

## 🚀 Como Usar

### 1. Upload do Código

1. Abra `MatrixLED_ESP8266.ino` no Arduino IDE
2. Configure a placa: **LOLIN(WEMOS) D1 R2 & mini**
3. Selecione a porta COM correta
4. Clique em **Upload** (→)

### 2. Upload dos Arquivos Web (LittleFS)

Os arquivos HTML, CSS e JS precisam ser enviados para o sistema de arquivos do ESP8266:

#### Opção A: Plugin LittleFS (Recomendado)

1. Baixe o plugin: [ESP8266LittleFS](https://github.com/earlephilhower/arduino-esp8266littlefs-plugin/releases)
2. Extraia para `~/Documents/Arduino/tools/`
3. Reinicie o Arduino IDE
4. Vá em **Tools → ESP8266 LittleFS Data Upload**
5. Aguarde o upload dos arquivos da pasta `data/`

#### Opção B: Via PlatformIO

Se preferir usar PlatformIO:

```bash
cd "/Users/edsontavarespontes/Documents/Matix Arduino"
pio run --target uploadfs
```

### 3. Primeira Configuração

1. Após o upload, o ESP8266 criará uma rede WiFi chamada **"MatrixLED-Setup"**
2. Conecte-se a essa rede com seu celular/computador
3. O portal captivo abrirá automaticamente (ou acesse `192.168.4.1`)
4. Selecione sua rede WiFi e insira a senha
5. O ESP8266 conectará e reiniciará

### 4. Acessar a Interface

1. Abra o Serial Monitor (115200 baud) para ver o IP
2. Acesse `http://[IP-DO-ESP]/` no navegador
3. Controle a matriz pela interface web! 🎉

## 🎨 Efeitos Disponíveis

| Efeito | Descrição |
|--------|-----------|
| 🌈 Rainbow | Onda de arco-íris animada |
| 🔴 Red Wipe | Preenchimento vermelho |
| 🟢 Green Wipe | Preenchimento verde |
| 🔵 Blue Wipe | Preenchimento azul |
| 🎭 Theater | Efeito teatro chase |
| 💓 Pulse | Pulsação de cor |
| ✨ Sparkle | Faíscas aleatórias |
| ❤️ Coração | Desenho de coração |
| 😊 Smile | Desenho de smile |

## 🔧 API REST

### Endpoints Disponíveis

```http
GET  /                    # Interface web
GET  /api/status          # Status atual
POST /api/effect          # Mudar efeito
POST /api/brightness      # Ajustar brilho
POST /api/color           # Cor personalizada
POST /api/speed           # Ajustar velocidade
POST /api/auto            # Modo automático
POST /api/reset-wifi      # Resetar WiFi
```

### Exemplos de Uso

```bash
# Mudar para efeito Rainbow
curl -X POST http://192.168.1.100/api/effect \
  -H "Content-Type: application/json" \
  -d '{"effect":0}'

# Ajustar brilho para 100
curl -X POST http://192.168.1.100/api/brightness \
  -H "Content-Type: application/json" \
  -d '{"brightness":100}'

# Definir cor roxa (RGB: 255, 0, 255)
curl -X POST http://192.168.1.100/api/color \
  -H "Content-Type: application/json" \
  -d '{"r":255,"g":0,"b":255}'
```

## ⚙️ Configurações

Ajuste no código conforme necessário:

```cpp
#define LED_PIN     D3        // Pino de dados
#define LED_COUNT   64        // Total de LEDs
#define BRIGHTNESS  50        // Brilho inicial (0-255)
```

## 🔄 Reconfigurar WiFi

Duas opções:

1. **Via Interface Web**: Clique em "Reconfigurar WiFi"
2. **Via Hardware**: Mantenha o botão RESET pressionado por 3 segundos (se implementado)

## 📱 Interface Responsiva

A interface funciona perfeitamente em:
- 📱 Smartphones
- 💻 Tablets
- 🖥️ Desktops

## 🐛 Solução de Problemas

### Interface não carrega
- Verifique se os arquivos foram enviados via LittleFS
- Confirme que está acessando o IP correto
- Tente limpar o cache do navegador

### WiFi não conecta
- Verifique se a senha está correta
- Tente resetar as configurações WiFi
- Verifique se o roteador está no alcance

### LEDs não respondem
- Confirme as conexões de hardware
- Verifique se a fonte de alimentação é adequada
- Teste com brilho reduzido primeiro

### Efeitos travando
- Reduza a velocidade das animações
- Verifique se há interferência WiFi
- Reinicie o ESP8266

## 📂 Estrutura do Projeto

```
Matix Arduino/
├── MatrixLED_ESP8266.ino    # Código principal
├── README.md                 # Este arquivo
└── data/                     # Arquivos web (LittleFS)
    ├── index.html           # Interface HTML
    ├── style.css            # Estilos CSS
    └── script.js            # Lógica JavaScript
```

## 🎯 Próximos Passos

Ideias para expandir o projeto:

- [ ] Adicionar mais efeitos visuais
- [ ] Criar editor de desenhos pixel-a-pixel
- [ ] Salvar playlists de efeitos
- [ ] Integração com MQTT/Home Assistant
- [ ] Controle por voz (Alexa/Google)
- [ ] Modo relógio/temperatura
- [ ] Animações baseadas em música

## 📝 Licença

Projeto open-source. Use e modifique livremente!

## 🤝 Contribuições

Sugestões e melhorias são bem-vindas! 🚀
