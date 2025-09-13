// Pines de los sensores ultrasónicos
#define PIN_TRIG_LEFT 10
#define PIN_ECHO_LEFT 11

// Pines para los motores
int motorIzqDir = 2;
int motorIzqVel = 5;
int motorDerDir = 4;
int motorDerVel = 6;

// Constantes de configuración
int velocidadNormal = 100;   // Velocidad máxima al avanzar
int velocidadLenta = 80;    // Velocidad reducida para ajustes
const int distanciaObjetivo = 5;  // Distancia deseada de la pared lateral en cm
const int margenError = 2;         // Margen de tolerancia en cm

// Parámetros del filtro de Kalman
float Q = 0.1, R = 2.0;
float P_left = 1.0;
float x_left = 0.0;
float K;

// Función del filtro de Kalman
float kalmanFilter(float measurement, float &x, float &P) {
  P += Q;
  K = P / (P + R);
  x += K * (measurement - x);
  P *= (1 - K);
  return x;
}

// Función para medir distancia
long medirDistancia(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duracion = pulseIn(echoPin, HIGH, 30000); // Timeout de 30 ms
  return duracion * 0.034 / 2; // Convertir tiempo a distancia en cm
}

// Funciones de movimiento
void avanzar(int velocidad) {
  digitalWrite(motorIzqDir, HIGH);
  digitalWrite(motorDerDir, LOW);
  analogWrite(motorIzqVel, velocidad);
  analogWrite(motorDerVel, velocidad);
}

void girarIzquierda(int velocidad) {
  digitalWrite(motorIzqDir, HIGH);
  digitalWrite(motorDerDir, HIGH);
  analogWrite(motorIzqVel, velocidad);
  analogWrite(motorDerVel, velocidad);
}

void girarDerecha(int velocidad) {
  digitalWrite(motorIzqDir, LOW);
  digitalWrite(motorDerDir, LOW);
  analogWrite(motorIzqVel, velocidad);
  analogWrite(motorDerVel, velocidad);
}

void parar() {
  analogWrite(motorIzqVel, LOW);
  analogWrite(motorDerVel, LOW);
}

void setup() {
  pinMode(motorIzqDir, OUTPUT);
  pinMode(motorIzqVel, OUTPUT);
  pinMode(motorDerDir, OUTPUT);
  pinMode(motorDerVel, OUTPUT);

  pinMode(PIN_TRIG_LEFT, OUTPUT);
  pinMode(PIN_ECHO_LEFT, INPUT);

  Serial.begin(9600);
}

void loop() {
  // Lectura de distancia con filtro de Kalman
  float distanciaIzquierda = kalmanFilter(medirDistancia(PIN_TRIG_LEFT, PIN_ECHO_LEFT), x_left, P_left);

  // Mostrar la distancia medida
  Serial.print("Distancia Izquierda: ");
  Serial.println(distanciaIzquierda);

  // Ajustar posición respecto a la pared izquierda
  if (distanciaIzquierda < distanciaObjetivo - margenError) {
    Serial.println("Muy cerca de la pared izquierda. Corrigiendo hacia la derecha con lentitud.");
    girarDerecha(velocidadLenta); // Corrección lenta
    delay(50);
    avanzar(velocidadLenta);
  } else if (distanciaIzquierda > distanciaObjetivo + margenError) {
    Serial.println("Muy lejos de la pared izquierda. Corrigiendo hacia la izquierda con lentitud.");
    girarIzquierda(velocidadLenta); // Corrección lenta
    delay(50);
    avanzar(velocidadLenta);
  } else {
    Serial.println("En posición correcta. Avanzando normalmente.");
    avanzar(velocidadNormal); // Avance normal cuando esté alineado
  }

  delay(50); // Reducir la frecuencia de actualizaciones
}
