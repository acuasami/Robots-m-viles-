int echo =13;
int trig =12;
float distancia= 0;
int techo =0;

void setup() {
  // protocolo de información
  Serial.begin(9600);
  pinMode(echo, INPUT);
  pinMode(trig, OUTPUT);
}

void loop() {
  // Trig dispara al emisor del sensor ultrasónico
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig,LOW);
  //Medir el tiempo en microsegundos que el pin echo esta en HIGH
  techo = pulseIn(echo, HIGH);
  //Calcular distancia
  distancia= 0.0343*(techo/2);
  //Imprime en CONSOLA
  Serial.println(distancia);
  delay(250);
}
//Acelerar en los dos lados, derecha y izquierda incrementar con in for (0, 255, i++)
