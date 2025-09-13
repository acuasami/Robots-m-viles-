// Definición de pines para cada sensor
int trigFront = 12, echoFront = 13;
int trigRight = ??, echoRight = ??;
int trigLeft = ??, echoLeft = ??;

float distanciaFront = 0, distanciaRight = 0, distanciaLeft = 0;
int tiempoEco = 0;

void setup() {
  Serial.begin(9600);

  // Configurar pines de cada sensor
  pinMode(trigFront, OUTPUT);
  pinMode(echoFront, INPUT);
  
  pinMode(trigRight, OUTPUT);
  pinMode(echoRight, INPUT);
  
  pinMode(trigLeft, OUTPUT);
  pinMode(echoLeft, INPUT);
}

float medirDistancia(int trig, int echo) {
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  
  tiempoEco = pulseIn(echo, HIGH);
  return 0.0343 * (tiempoEco / 2.0);
}

void loop() {
  // Medir distancias de cada sensor
  distanciaFront = medirDistancia(trigFront, echoFront);
  distanciaRight = medirDistancia(trigRight, echoRight);
  distanciaLeft = medirDistancia(trigLeft, echoLeft);

  // Imprimir en consola
  Serial.print("Frente: ");
  Serial.print(distanciaFront);
  Serial.print(" cm | Derecha: ");
  Serial.print(distanciaRight);
  Serial.print(" cm | Izquierda: ");
  Serial.println(distanciaLeft);

  delay(250);
}

