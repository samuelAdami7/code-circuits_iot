/**
 *
 * @file sensor_ultrassonico.ino
 * @brief Programa que utiliza um sensor ultrassônico para medir a distância
 * de objetos e apresentar o resultado em centímetros no monitor serial.
 * @author Samuel da Cruz Adami
 * @date 02/12/2026
 * @version 1.0.0
 *==============================================================================
 * @section DESCRIPTION
 * 1 - Define os pinos TRIG e ECHO do sensor ultrassônico.
 * 2 - Configura o pino TRIG como saída e o pino ECHO como entrada.
 * 3 - Inicia a comunicação serial com velocidade de 9600 bits por segundo.
 * 4 - Envia um pulso pelo pino TRIG para iniciar a medição.
 * 5 - Utiliza a função pulseIn() para medir a duração do sinal recebido pelo ECHO.
 * 6 - Chama a função calcularDistancia() para converter a duração em distância.
 * 7 - Calcula a distância em centímetros utilizando a velocidade do som.
 * 8 - Exibe o resultado da distância no monitor serial.
 *
 * @section HARDWARE
 * O sistema utiliza um Arduino e um sensor ultrassônico HC-SR04,
 * conectado aos pinos digitais 12 (TRIG) e 13 (ECHO).
 *
 */

// Define o pino TRIG como o pino digital 12
#define TRIG 12

// Define o pino ECHO como o pino digital 13
#define ECHO 13

void setup() {
  // Configura o pino TRIG como saída
  pinMode(TRIG, OUTPUT);

  // Configura o pino ECHO como entrada
  pinMode(ECHO, INPUT);

  // Inicia a comunicação serial com velocidade de 9600 bits por segundo
  Serial.begin(9600);
}

void loop() {

  // Mantém o pino TRIG desligado
  digitalWrite(TRIG, LOW);

  // Aguarda 300 milissegundos
  delay(300);

  // Envia um pulso para iniciar a medição de distância
  digitalWrite(TRIG, HIGH);

  // Mantém o pulso por 1000 milissegundos
  delay(1000);

  // Desliga o pino TRIG
  digitalWrite(TRIG, LOW);

  // Mede o tempo que o sinal permanece em nível HIGH no pino ECHO
  float duracao = pulseIn(ECHO, HIGH);

  // Chama a função calcularDistancia para converter o tempo em distância
  float distancia = calcularDistancia(duracao);

  // Exibe o texto "Distancia: " no monitor serial
  Serial.print("Distancia: ");

  // Exibe o valor da distância calculada
  Serial.print(distancia);

  // Exibe a unidade de medida em centímetros e pula para a próxima linha
  Serial.println("cm");
}

// Função responsável por calcular a distância em centímetros
float calcularDistancia(float duracao) {

  // Calcula a distância utilizando a velocidade do som
  // Divide por 2 porque o som percorre o caminho de ida e volta
  float distancia = (duracao * 0.034) / 2;

  // Retorna o valor da distância calculada
  return distancia;
}