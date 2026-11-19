/**
 Robô NAV (desvia obstáculos)
 @author Tainara, Clayton e João 
 @version 1.0
 @link https://github.com/TainaraDomingues09/robo-nav 
*/

//Sensor ultrassonico
#define echo 11  // recebe o pulso
#define trig 12  // envia pulso
// Led indicador
#define led 13  // led indicador
// Motores
#define M1A 5   // MOTOR DA ESQUERDA
#define M1B 6   // MOTOR ESQUERDA
#define M2A 9   // MOTOR DIREITA
#define M2B 10  // MOTOR DIREITA

//Variáveis para ajuste de velocidade
int velM1 = 255;  // velocidade do motor M1 (0 a 255)
int velM2 = 255;  // velocidade do motor M2 (0 a 255)

void setup() {
  pinMode(led, OUTPUT);   // led indicador
  pinMode(trig, OUTPUT);  // sensor
  pinMode(echo, INPUT);   // sensor
  pinMode(M1A, OUTPUT);   // MOTOR ESQUERDA
  pinMode(M1B, OUTPUT);   // MOTOR ESQUERDA
  pinMode(M1A, OUTPUT);   // MOTOR DIREITA
  pinMode(M1B, OUTPUT);   // MOTOR DIREITA
  Serial.begin(9600);     //teste do sonar (provisório)
}

void loop() {
  // executa a função ping (dispara o pulso) e guarda na variável distancia
  int distancia = ping();
  Serial.print(distancia);
  Serial.println(" cm");

  //lógica principal
  if (distancia < 30) {
    digitalWrite(led, HIGH);
    parar();
    delay(1000); //ficar para por 1 segundo
    direita();//girar sentiod horário
    delay(300);////por 300ms

  } else {
    digitalWrite(led, LOW);
    frente();
  }

  delay(60);  //60ms entre leituras para evitar eco residual
}

// função para ler o sensor e retornar o valor em cm.
int ping() {
  // iniciar o trig desligado
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  // enviar pulso de 10 microsegundos
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  // ler o tempo de duração(retorno) no echo
  long duracao = pulseIn(echo, HIGH);
  // converter para centímetros
  int distancia = duracao / 58.0;
  //retorna o valor da distância em cm
  return distancia;
}

// função para mover o robô a frente
void frente() {
  analogWrite(M1A, velM1);
  analogWrite(M1B, 0);
  analogWrite(M2A, velM2);
  analogWrite(M2B, 0);
}

// FUNÇÃO PARA MOVER O ROBÔ DE RÉ
void re() {
  analogWrite(M1B, velM1);
  analogWrite(M1A, 0);
  analogWrite(M2B, velM2);
  analogWrite(M2A, 0);
}

// função para girar o robô no sentido horário(direita)
void direita() {
  analogWrite(M1B, velM1);
  analogWrite(M1A, 0);
  analogWrite(M2A, velM2);
  analogWrite(M2B, 0);
}
// função para girar o robô no sentido antihorário(esquerda)
void esquerda() {
  analogWrite(M1A, velM1);
  analogWrite(M1B, 0);
  analogWrite(M2B, velM2);
  analogWrite(M2A, 0);
}

// função parar o robô
void parar() {
  analogWrite(M1A, 0);
  analogWrite(M1B, 0);
  analogWrite(M2A, 0);
  analogWrite(M2B, 0);
}