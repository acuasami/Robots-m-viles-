// Pines para el sensor ultrasónico
#define PIN_TRIG 12
#define PIN_ECHO 13

// Pines para el Motor Izquierdo
int motorIzqDir = 2;   // Pin de dirección
int motorIzqVel = 5;   // Pin de velocidad (PWM)

// Pines para el Motor Derecho 
int motorDerDir = 4;   // Pin de dirección
int motorDerVel = 6;   // Pin de velocidad (PWM)

// Variables de distancia y velocidad
const int distanciaFreno = 60;  // Distancia para comenzar a frenar (cm)
const int velocidadMaxima = 255; // Velocidad máxima del motor
const int velocidadMinima = 10;  // Velocidad mínima
const int distanciaMinima = 8;  // Distancia para detenerse (cm)

void setup() {
  // Configurar pines de motor como salida
  pinMode(motorIzqDir, OUTPUT);
  pinMode(motorIzqVel, OUTPUT);
  pinMode(motorDerDir, OUTPUT);
  pinMode(motorDerVel, OUTPUT);

  // Configuración del sensor ultrasónico
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
}

// Función para medir distancia con el sensor ultrasónico
long medirDistancia() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  long duracion = pulseIn(PIN_ECHO, HIGH);
  long distancia = duracion * 0.034 / 2; // Convertir a cm
  return distancia;
}

// Función para calcular el promedio de 3 mediciones
long promedioDistancia() {
  long distancia1 = medirDistancia();
  delay(50); // Pausa entre mediciones
  long distancia2 = medirDistancia();
  delay(50);
  long distancia3 = medirDistancia();

  long promedio = (distancia1 + distancia2 + distancia3) / 3;
  return promedio;
}

// Función para avanzar
void avanzar(int vel) {
  digitalWrite(motorIzqDir, HIGH); // Avanzar hacia adelante
  digitalWrite(motorDerDir, LOW);
  analogWrite(motorIzqVel, vel);
  analogWrite(motorDerVel, vel);
}

// Función para detener
void parar() {
  analogWrite(motorIzqVel, 0);
  analogWrite(motorDerVel, 0);
}

void loop() {
  // Calcular el promedio de distancia
  long distancia = promedioDistancia();
  
  // Si la distancia es mayor a 30 cm, mantener velocidad máxima
  if (distancia > distanciaFreno) {
    avanzar(velocidadMaxima);
  } 
  // Si la distancia está entre 25 y 10 cm, reducir la velocidad gradualmente
  else if (distancia > 10) {
    int velocidad = map(distancia, 25, 10, velocidadMaxima, velocidadMinima);
    avanzar(velocidad);
  } 
  // Si la distancia está entre 5 y 10 cm, continuar reduciendo la velocidad
  else if (distancia <= 10 && distancia > distanciaMinima) {
    int velocidad = map(distancia, 10, 5, velocidadMinima, 0);
    avanzar(velocidad);
  } 
  // Si la distancia es menor o igual a 5 cm, detenerse
  else {
    parar();
  }

  delay(100); // Pausa para evitar lecturas demasiado frecuentes
}