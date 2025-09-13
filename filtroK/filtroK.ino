#include <math.h>

// Pines para control de motores
const int DirA = 2;  // Dirección motor A
const int PWMA = 5;  // PWM motor A
const int DirB = 4;  // Dirección motor B
const int PWMB = 6;  // PWM motor B

// Pines para el sensor ultrasónico izquierdo
const int trigPinIzq = 8;
const int echoPinIzq = 7;

// Pines para el sensor ultrasónico derecho
const int trigPinDer = 11;
const int echoPinDer = 10; 

// Pines para el sensor ultrasónico frontal
const int trigPinFront = 12;
const int echoPinFront = 13;

// Distancia frontal para giro
const int distanciaFrontalGiro = 25;   

// Variables de estado
bool siguiendoPared = false;

// Parámetros del controlador proporcional para el seguimiento lateral
const float kP = 3;  // Ganancia proporcional reducida

// Velocidad base reducida
const int baseSpeed = 30; // Velocidad base más lenta

// Definición de la estructura del Filtro de Kalman
struct KalmanFilter {
  float Q; // Ruido de proceso
  float R; // Ruido de medición
  float x; // Estimación actual
  float P; // Error de estimación
  float K; // Ganancia de Kalman
};

// Inicialización de filtros de Kalman para izquierda y derecha
KalmanFilter kalmanIzq = { 1, 4, 0, 0, 0 };
KalmanFilter kalmanDer = { 1, 4, 0, 0, 0 };

// Función de inicialización del filtro de Kalman
void kalmanInit(KalmanFilter &kf, float initialValue) {
  kf.x = initialValue;
  kf.P = 1;
}

// Función de actualización del filtro de Kalman
float kalmanUpdate(KalmanFilter &kf, float measurement) {
  // Predicción
  
  // Actualización
  kf.K = kf.P / (kf.P + kf.R);
  kf.x = kf.x + kf.K * (measurement - kf.x);
  kf.P = (1 - kf.K) * kf.P + kf.Q;
  
  // Limitar la estimación a un máximo de 100
  if (kf.x > 100.0) {
    kf.x = 100.0;
  }
  
  return kf.x;
}

void setup() {
  pinMode(DirA, OUTPUT);
  pinMode(PWMA, OUTPUT);
  pinMode(DirB, OUTPUT);
  pinMode(PWMB, OUTPUT);

  pinMode(trigPinIzq, OUTPUT);
  pinMode(echoPinIzq, INPUT);

  pinMode(trigPinDer, OUTPUT);
  pinMode(echoPinDer, INPUT); 

  pinMode(trigPinFront, OUTPUT);
  pinMode(echoPinFront, INPUT);

  Serial.begin(9600); // Comunicación serial

  // Inicializar los filtros de Kalman con la primera lectura
  int initialIzq = medirDistanciaPromedio(trigPinIzq, echoPinIzq, 3);
  int initialDer = medirDistanciaPromedio(trigPinDer, echoPinDer, 3);
  kalmanInit(kalmanIzq, (float)initialIzq);
  kalmanInit(kalmanDer, (float)initialDer);
}

void loop() {
  // Medir distancias
  int distIzqRaw = medirDistanciaPromedio(trigPinIzq, echoPinIzq, 3);
  int distDerRaw = medirDistanciaPromedio(trigPinDer, echoPinDer, 3);
  int distFront = medirDistanciaPromedio(trigPinFront, echoPinFront, 3);

  // Aplicar Filtro de Kalman
  float distIzqFilt = (distIzqRaw < 100) ? kalmanUpdate(kalmanIzq, (float)distIzqRaw) : kalmanIzq.x;
  float distDerFilt = (distDerRaw < 100) ? kalmanUpdate(kalmanDer, (float)distDerRaw) : kalmanDer.x;

  // Asegurar que las distancias filtradas no excedan 100
  distIzqFilt = min(distIzqFilt, 100.0);
  distDerFilt = min(distDerFilt, 100.0);

  // Asegurar que las distancias crudas no excedan 100
  distIzqRaw = min(distIzqRaw, 100);
  distDerRaw = min(distDerRaw, 100);
  distFront = min(distFront, 100);

  // Enviar datos para plotear: distIzqRaw, distIzqFilt, distDerRaw, distDerFilt
  Serial.print(distIzqRaw);
  Serial.print(",");
  Serial.print(distIzqFilt);
  Serial.print(",");
  Serial.print(distDerRaw);
  Serial.print(",");
  Serial.println(distDerFilt);

  // Verificar si detecta paredes en ambos lados (sin distancia objetivo)
  bool hayParedIzq = distIzqFilt < 100; // Modificado de <999 a <100
  bool hayParedDer = distDerFilt < 100; // Modificado de <999 a <100

  if(!siguiendoPared) {
    if (hayParedIzq && hayParedDer) {
      siguiendoPared = true;
    } else {
      // No hay dos paredes detectadas, se detiene
      detener();
      return;
    }
  }

  if(siguiendoPared) {
    // Verificamos si aún detecta ambas paredes
    if (!(hayParedIzq && hayParedDer)) {
      siguiendoPared = false;
      detener();
      delay(200);
      return;
    }

    // Si hay un obstáculo al frente
    if (distFront < distanciaFrontalGiro) {
      // Detenerse o realizar una maniobra específica
      detener();
      // Opcional: Implementar una lógica de evasión si se desea
      return;
    }

    // Cálculo del error como la diferencia entre las distancias izquierda y derecha
    float error = distIzqFilt - distDerFilt;

    // Aplicamos el controlador proporcional
    float correction = kP * error;

    // Ajuste de velocidades base con corrección
    int speedLeft = baseSpeed - (int)correction; 
    int speedRight = baseSpeed + (int)correction; 

    // Limitar las velocidades al rango [20,50]
    speedLeft = constrain(speedLeft, 20, 40); // Rango ajustado para velocidades bajas
    speedRight = constrain(speedRight, 20, 50);

    moverAdelanteConVelocidades(speedLeft, speedRight);
  }

  delay(1);
}

// Función para medir distancia (lectura individual)
int medirDistancia(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duracion = pulseIn(echoPin, HIGH, 20000UL);
  if (duracion == 0) {
    return 100; // Modificado de 999 a 100 si no recibe eco
  }
  int distancia = duracion * 0.034 / 2;
  return (distancia > 100) ? 100 : distancia; // Limitar a 100 cm
}

// Función para medir distancia promedio
int medirDistanciaPromedio(int trigPin, int echoPin, int repeticiones) {
  int suma = 0;
  int validos = 0;
  for (int i = 0; i < repeticiones; i++) {
    int dist = medirDistancia(trigPin, echoPin);
    // MedirDistancia ya limita a 100, no es necesario ajustar manualmente
    if (dist <= 100) { // Considerar solo lecturas válidas
      suma += dist;
      validos++;
    }
    delay(15);
  }
  if (validos == 0) return 100; // Modificado de 100 en lugar de 999
  return suma / validos;
}

// Función para detener
void detener() {
  digitalWrite(DirA, LOW);
  digitalWrite(DirB, LOW);
  analogWrite(PWMA, 0);
  analogWrite(PWMB, 0);
}

// Función para mover con velocidades independientes
void moverAdelanteConVelocidades(int velocidadIzq, int velocidadDer) {
  // Asume que A controla rueda izquierda y B la derecha
  // Para avanzar hacia adelante:
  digitalWrite(DirA, HIGH);
  digitalWrite(DirB, LOW);

  analogWrite(PWMA, velocidadIzq);
  analogWrite(PWMB, velocidadDer);
}

// Función para avanzar recto por tiempo
void avanzar(int tiempo) {
  digitalWrite(DirA, HIGH);
  digitalWrite(DirB, HIGH);
  analogWrite(PWMA, 80); // Velocidad reducida
  analogWrite(PWMB, 80);
  delay(tiempo);
  detener();
}

// Función para girar a la derecha
void giroDerecha(int tiempo) {
  digitalWrite(DirA, HIGH);
  digitalWrite(DirB, LOW); // Gira correctamente
  analogWrite(PWMA, 80); // Velocidad reducida
  analogWrite(PWMB, 80);
  delay(tiempo);
  detener();
}

// Función para girar a la izquierda
void giroIzquierda(int tiempo) {
  digitalWrite(DirA, LOW); // Gira correctamente
  digitalWrite(DirB, HIGH);
  analogWrite(PWMA, 80); // Velocidad reducida
  analogWrite(PWMB, 80);
  delay(tiempo);
  detener();
}