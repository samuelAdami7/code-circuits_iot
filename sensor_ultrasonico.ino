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