# Lixeira Inteligente com IA

Projeto de uma lixeira automática que usa a câmera do computador para reconhecer gestos com a mão e abrir a tampa do lixo na posição correta, sem precisar tocar nela.

---

## Como funciona

1. A câmera captura imagens em tempo real
2. Um modelo de inteligência artificial identifica o gesto mostrado
3. O computador envia um comando para o Arduino via cabo USB
4. O Arduino move o motor (servo) que abre ou fecha a tampa da lixeira

```
Câmera → Python (IA) → Arduino (USB) → Servo Motor → Tampa
```

---

## Gestos reconhecidos

| Gesto | Posição da tampa |
|-------|-----------------|
| Mão apontando para a **direita** | Fechada (0°) |
| Mão apontando para **cima** | Meio aberta (90°) |
| Mão apontando para a **esquerda** | Totalmente aberta (180°) |

> A detecção só é ativada quando a IA tem mais de **75% de certeza** sobre o gesto.

---

## Estrutura do projeto

```
lixeira_ia/
├── detector.py              # Script principal (câmera + IA + Arduino)
├── teste_camera.py          # Script de teste (só câmera + IA, sem Arduino)
├── converted_keras/
│   ├── keras_model.h5       # Modelo de IA treinado (Teachable Machine)
│   └── labels.txt           # Nomes das classes detectáveis
└── arduino/
    └── lixeira.ino          # Código do Arduino (controle do servo motor)
```

---

## Requisitos

### Hardware
- Arduino (Uno, Nano ou similar)
- Servo motor
- Webcam
- Cabo USB

### Conexão do servo no Arduino
- Fio de sinal (laranja/amarelo) → **pino digital 9**
- Fio de alimentação (vermelho) → **5V**
- Fio terra (marrom/preto) → **GND**

### Software
- Python 3.10
- Bibliotecas Python (instalar com o comando abaixo):

```bash
pip install opencv-python numpy pyserial tensorflow tf-keras
```

---

## Como executar

### 1. Carregar o código no Arduino
- Abra o arquivo `arduino/lixeira.ino` na IDE do Arduino
- Selecione a porta correta (ex.: `COM9`) e a placa utilizada
- Clique em **Carregar**

### 2. Ajustar a porta serial no Python
Abra o arquivo `detector.py` e altere a linha:
```python
port = 'COM9'  # Substitua pelo número da sua porta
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
