# Lixeira Inteligente com IA

Projeto de uma lixeira automatica que usa a camera do celular para reconhecer gestos e abrir a tampa do lixo na posicao correta, sem precisar tocar nela.

O sistema funciona totalmente sem computador: o ESP32 cria sua propria rede Wi-Fi e serve o app web para o celular.

---

## Como funciona

1. O celular conecta na rede Wi-Fi criada pelo ESP32
2. O browser abre o app em `http://192.168.4.1`
3. O usuario seleciona os arquivos do modelo de IA no celular
4. A camera do celular captura imagens em tempo real
5. O modelo de IA (TensorFlow.js) identifica o gesto diretamente no celular
6. O app envia um comando HTTP para o ESP32
7. O ESP32 move o servo motor que abre ou fecha a tampa

```
Camera (celular) → TF.js (browser) → Wi-Fi → ESP32 → Servo Motor → Tampa
```

---

## Gestos reconhecidos

| Gesto | Posicao da tampa |
|-------|-----------------|
| **direita** | Fechada (0 graus) |
| **acima** | Meio aberta (90 graus) |
| **esquerda** | Totalmente aberta (180 graus) |

> A deteccao so e ativada quando a IA tem mais de **75% de certeza**.

---

## Estrutura do projeto

```
lixeira_ia/
├── esp32/
│   └── lixeira_esp32/
│       ├── lixeira_esp32.ino    # Firmware do ESP32 (Wi-Fi AP + servo + servidor HTTP)
│       └── data/                # Arquivos enviados para o SPIFFS do ESP32
│           ├── index.html       # App web (TF.js + camera + envio de comandos)
│           └── libs/
│               └── tf.min.js    # TensorFlow.js (servido pelo ESP32)
└── web_app/                     # Copia local do app (para desenvolvimento/teste no PC)
    ├── index.html
    ├── libs/
    │   └── teachablemachine-image.min.js
    └── modelo/                  # Modelo TF.js exportado do Teachable Machine
        ├── model.json
        ├── weights.bin
        └── metadata.json
```

---

## Requisitos

### Hardware
- ESP32 DOIT DevKit V1
- Servo motor
- Cabo USB (para programar o ESP32)
- Celular Android com Chrome

### Conexao do servo no ESP32
- Fio de sinal (laranja/amarelo) -> **GPIO 13**
- Fio de alimentacao (vermelho) -> **VIN (5V)**
- Fio terra (marrom/preto) -> **GND**

### Software (para programar o ESP32)
- Arduino IDE 1.8+
- Pacote de placas: **esp32 by Espressif Systems**
  - URL: `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json`
- Biblioteca: **ESP32Servo by Kevin Harrington**
- Plugin: **ESP32 Sketch Data Upload** (para enviar a pasta `data/` via SPIFFS)

---

## Como gravar o ESP32

### Configuracoes do Arduino IDE
| Parametro | Valor |
|-----------|-------|
| Placa | DOIT ESP32 DEVKIT V1 |
| Partition Scheme | Default 4MB with spiffs |
| Upload Speed | 921600 |

### 1. Gravar o firmware
- Abra `esp32/lixeira_esp32/lixeira_esp32.ino` no Arduino IDE
- Selecione a porta COM correta
- Clique em **Carregar**

### 2. Gravar os arquivos SPIFFS
- Ferramentas -> **ESP32 Sketch Data Upload**
- Isso envia `data/index.html` e `data/libs/tf.min.js` para a flash do ESP32

---

## Como usar

### Configuracao unica no celular (1x por celular)
Ativar camera em HTTP no Chrome:
1. Abra `chrome://flags`
2. Busque `insecure origin`
3. Ative **"Insecure origins treated as secure"**
4. Adicione `http://192.168.4.1` e clique em **Relaunch**

Copiar o modelo para o celular via USB:
```
web_app/modelo/ -> /Download/modelo_lixeira/
```

### Uso diario
1. Ligue o ESP32
2. Conecte o celular na rede Wi-Fi **Lixeira_IA** (senha: `lixeira123`)
3. Abra o Chrome e acesse `http://192.168.4.1`
4. Clique em **Selecionar arquivos do modelo** e selecione os 3 arquivos da pasta do modelo
5. Clique em **Iniciar camera**

---

## Trocar o modelo de IA

1. Treine um novo modelo no [Teachable Machine](https://teachablemachine.withgoogle.com/) (Image Project)
2. Exporte como **TensorFlow.js**
3. Substitua os arquivos em `web_app/modelo/`
4. Atualize o mapeamento `LABEL_CMD` no `esp32/lixeira_esp32/data/index.html`:
   ```js
   const LABEL_CMD = {
     "novo_label_1": 1,  // servo 0 graus
     "novo_label_2": 2,  // servo 90 graus
     "novo_label_3": 3,  // servo 180 graus
   };
   ```
5. Re-execute o **ESP32 Sketch Data Upload**
6. Copie os novos arquivos do modelo para o celular
```
Para descobrir a porta: no Windows, abra o **Gerenciador de Dispositivos** e procure por "Portas (COM e LPT)".

### 3. Rodar o detector
```bash
python detector.py
```

A janela da câmera será aberta. Mostre os gestos para a câmera e a tampa se moverá automaticamente. Pressione **ESC** para encerrar.

---

## Modelo de IA

O modelo foi treinado com o [Teachable Machine](https://teachablemachine.withgoogle.com/) do Google e exportado no formato Keras (`.h5`). As três classes reconhecidas são:

- `0 direita`
- `1 acima`
- `2 esquerda`

Para treinar um novo modelo com gestos diferentes, acesse o Teachable Machine, treine com as categorias desejadas, exporte como **Keras** e substitua os arquivos na pasta `converted_keras/`.

---

## Solução de problemas

| Problema | Possível causa | Solução |
|----------|---------------|---------|
| Erro de porta serial | Porta errada no `detector.py` | Verificar porta no Gerenciador de Dispositivos |
| Motor não se move | Arduino não carregado | Carregar `lixeira.ino` novamente |
| Erro ao carregar modelo | Versão incompatível do Keras | Certificar que `tf-keras` está instalado |
| Câmera não abre | Câmera em uso por outro programa | Fechar outros programas que usam a câmera |
