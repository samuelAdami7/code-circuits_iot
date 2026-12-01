/**
 *
 * @file monitoramento_ambiental.ino
 * @brief Programa que monitora a temperatura, a umidade e a luminosidade
 * do ambiente utilizando os sensores DHT22 e LDR, acionando LEDs conforme
 * as condições identificadas.
 * @author Samuel da Cruz Adami
 * @date 01/12/2026
 * @version 1.0.0
 *==============================================================================
 * @section DESCRIPTION
 * 1 - Inicializa o sensor DHT22 e configura os pinos dos componentes.
 * 2 - Realiza a leitura da luminosidade através do sensor LDR.
 * 3 - Realiza a leitura da temperatura e da umidade através do sensor DHT22.
 * 4 - Exibe os valores dos sensores no monitor serial.
 * 5 - Verifica se ocorreu algum erro na leitura do sensor DHT22.
 * 6 - Acende o LED verde quando as condições ambientais estão adequadas.
 * 7 - Acende o LED amarelo quando os valores indicam situação de atenção.
 * 8 - Acende o LED vermelho quando são identificadas condições críticas.
 *
 * @section HARDWARE
 * O sistema utiliza um Arduino, um sensor DHT22, um sensor LDR, três LEDs
 * (verde, amarelo e vermelho) e um buzzer.
 *
 */

#include <DHT.h> // Inclui a biblioteca responsável pelo funcionamento do sensor DHT

// Define os pinos utilizados pelos componentes
#define DHTPIN A1
#define DHTTYPE DHT22
#define LEDVERMELHO 3
#define LEDVERDE 2
#define LEDAMARELO 1
#define BUZZER 4
#define LDR A0

// Cria o objeto do sensor DHT
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600); // Inicializa a comunicação serial
  dht.begin(); // Inicializa o sensor DHT

  // Configura os LEDs e o buzzer como saídas
  pinMode(LEDAMARELO, OUTPUT);
  pinMode(LEDVERMELHO, OUTPUT);
  pinMode(LEDVERDE, OUTPUT);
  pinMode(BUZZER, OUTPUT);
}

void loop() {

  // Realiza a leitura do sensor de luminosidade (LDR)
  int valorLDR = analogRead(LDR);

  delay(2000); // Aguarda 2 segundos entre as leituras
  digitalWrite(LEDVERMELHO, LOW); // Desliga o LED vermelho
  digitalWrite(LEDAMARELO, LOW);

  // Realiza a leitura da umidade e da temperatura pelo sensor DHT22
  float umidade = dht.readHumidity();
  float temperatura = dht.readTemperature();

  // Realiza a leitura da luminosidade pelo sensor LDR
  float luminosidade = analogRead(LDR);

  // Verifica se ocorreu algum erro na leitura do sensor DHT
  if(isnan(umidade) || isnan(temperatura)) {
    Serial.println("Falha ao ler o sensor DHT!");
    return; // Interrompe a execução desta repetição do loop
  }

  // Exibe os valores de umidade e temperatura no monitor serial
  Serial.print("Umidade: ");
  Serial.print(umidade);
  Serial.print("% | Temperatura: ");
  Serial.print(temperatura);
  Serial.println("°C");

  // Exibe a informação de luminosidade no monitor serial
  Serial.print("Luminosidade:");
  Serial.print("% | luminosidade");

  // Verifica se a temperatura, umidade e luminosidade estão nas condições definidas
  if(temperatura <= 26 && umidade == 40 && luminosidade > 500){
    digitalWrite(LEDVERDE, HIGH); // Acende o LED verde
  }

  // Verifica se algum dos valores está dentro das condições de alerta
  else if((temperatura >= 26  && temperatura <= 30)|| (luminosidade <= 300 && luminosidade >= 500) || (umidade >= 60 && umidade <= 80)){
    digitalWrite(LEDVERDE, LOW); // Apaga o LED verde
    digitalWrite(LEDAMARELO, HIGH); // Acende o LED amarelo
  }

  // Verifica se a temperatura ou umidade estão em condições críticas
  else if((temperatura > 30) || (temperatura > 27 && luminosidade < 300) || (umidade >80)){
    digitalWrite(LEDAMARELO, LOW); // Apaga o LED amarelo
    digitalWrite(LEDVERMELHO, HIGH); // Acende o LED vermelho
  }
}