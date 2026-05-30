
/* Sweep
  by BARRAGAN <http://barraganstudio.com>
  This example code is in the public domain.

  modified 8 Nov 2013
  by Scott Fitzgerald
  https://www.arduino.cc/en/Tutorial/LibraryExamples/Sweep
*/

// Importa a biblioteca que permite controlar o motor da tampa
#include <Servo.h>

// Cria o "controle" do motor (como se fosse um controle remoto da tampa)
Servo meumotor;

// Guarda a posição atual da tampa (começa fechada)
int pos = 0;

void setup() {
  // Liga a conversa entre Arduino e computador
  // (essa velocidade é um padrão de comunicação)
  Serial.begin(9600);

  // Diz ao Arduino em qual pino o motor está conectado (pino 9)
  // O fio de sinal do servo deve estar nesse pino
  meumotor.attach(9);

  // Coloca a tampa na posição inicial (0 graus = fechada)
  meumotor.write(0);
}

void loop() {
  // Fica verificando, o tempo todo, se chegou algum comando do computador
  if (Serial.available()) {
    // Lê 1 caractere enviado pelo computador (por exemplo: '1', '2' ou '3')
    char comando = Serial.read();

    // Se receber '1', move a tampa para 0 graus (fechada)
    if (comando == '1') {
      meumotor.write(0);
    }

    // Se receber '2', move a tampa para 90 graus (meio aberta)
    if (comando == '2') {
      meumotor.write(90);
    }

    // Se receber '3', move a tampa para 180 graus (totalmente aberta)
    if (comando == '3') {
      meumotor.write(180);
    }
  }
}
