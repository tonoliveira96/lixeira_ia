import cv2
import numpy as np
import serial
import time
# tf_keras mantém compatibilidade com modelos Keras 2 (ex.: Teachable Machine)
import tf_keras as keras

# ------------------------------
# 1) Conexão com o Arduino
# ------------------------------
# Porta onde o Arduino está conectado no computador
port = 'COM9'  # Substitua pelo número da porta correta
# Velocidade da comunicação serial
baud_rate = 9600 
# Abre a conexão com o Arduino
arduino = serial.Serial(port, baud_rate, timeout=2)
time.sleep(2)  # aguarda Arduino reiniciar após conexão
print(f"[DEBUG] Arduino conectado: {arduino.is_open}, porta: {arduino.name}")

# ------------------------------
# 2) Nomes das classes esperadas
# ------------------------------
# Esses nomes devem bater com as classes do arquivo labels.txt
classe1 = "0 direita"
classe2 = "1 acima"
classe3 = "2 esquerda"

# Mostra confirmação no terminal
print("Connected to Arduino")

# ------------------------------
# 3) Carregamento do modelo de IA
# ------------------------------
# Carrega o modelo treinado (arquivo .h5)
# Carrega o modelo treinado (arquivo .h5)
model = keras.models.load_model('converted_keras/keras_model.h5', compile=False)

# Carrega os nomes das classes (um nome por linha)
with open('converted_keras/labels.txt', 'r') as f:
    labels = [line.strip() for line in f.readlines()]

# Abre a câmera padrão do computador (geralmente webcam 0)
camera = cv2.VideoCapture(0)

# Guarda a última classe enviada para não repetir comando sem necessidade
ultima_classe = ""

# ------------------------------
# 4) Laço principal: captura imagem, prevê classe e envia comando
# ------------------------------
while True:
    # Lê um frame (imagem atual) da câmera
    ret, frame = camera.read()
    # Se não conseguir ler imagem, encerra o laço
    if not ret:
        break

    # Redimensionar a imagem para o tamanho esperado pelo modelo
    img = cv2.resize(frame, (224, 224))

    # Normalizar a imagem
    # Converte para formato numérico e ajusta para faixa esperada pelo modelo
    img = np.asarray(img)
    img = img.astype('float32') / 127.5 - 1
    # Adiciona dimensão de lote: (1, 224, 224, 3)
    img = np.expand_dims(img, axis=0)

    # Faz previsão
    predictions = model.predict(img, verbose=0)

    # Pega o índice da classe com maior probabilidade
    index = np.argmax(predictions)

    # Recupera o nome da classe e a confiança da previsão
    classe = labels[index]
    confianca = predictions[0][index] * 100

    # Mostra no terminal o que foi detectado e com qual confiança
    print(classe, confianca)

    # Só dispara acima de 90
    if confianca > 75:
        # Evita enviar o mesmo comando várias vezes seguidas
        if classe != ultima_classe:
            print(f"Detectado: {classe}")

            # Tradução da classe detectada para comando enviado ao Arduino
            if classe == classe1:
                cmd = b'1'
            elif classe == classe2:
                cmd = b'2'
            elif classe == classe3:
                cmd = b'3'
            else:
                cmd = None

            if cmd:
                enviado = arduino.write(cmd)
                arduino.flush()  # garante envio imediato do byte
                print(f"[DEBUG] Enviado: {cmd} ({enviado} byte) -> classe '{classe}'")

            # Atualiza a última classe enviada
            ultima_classe = classe

    # Mostra imagem da câmera em tempo real
    cv2.imshow('Dector de lixo', frame)

    # Tecla ESC (código 27) encerra o programa
    if cv2.waitKey(1) == 27:
        break

# ------------------------------
# 5) Encerramento seguro
# ------------------------------
# Libera câmera, fecha conexão com Arduino e fecha janelas
camera.release()
arduino.close()
cv2.destroyAllWindows()
