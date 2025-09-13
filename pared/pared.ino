/// Pines para control de motores
const int DirA = 2;  // Dirección motor A
const int PWMA = 5;  // PWM motor A
const int DirB = 4;  // Dirección motor B
const int PWMB = 6;  // PWM motor B

// Pines para el sensor ultrasónico izquierdo
const int trigPinIzq = 11;
const int echoPinIzq = 10;

// Pines para el sensor ultrasónico derecho
const int trigPinDer = 7;
const int echoPinDer = 8; 

// Pines para el sensor ultrasónico frontal
const int trigPinFront = 12;
const int echoPinFront = 13;

// Distancias objetivo
// Lateral
int distanciaLateralObjetivo = 15; 
// Delantero
int distanciaFrontalGiro = 25;   

// Variables de estado
bool siguiendoPared = false;
bool paredIzquierda = false;

// Parámetros del controlador proporcional para el seguimiento lateral
float kP = 2;  // Ganancia proporcional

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
}

void loop() {
  int distIzq = medirDistanciaPromedio(trigPinIzq, echoPinIzq, 3);
  int distDer = medirDistanciaPromedio(trigPinDer, echoPinDer, 3);
  int distFront = medirDistanciaPromedio(trigPinFront, echoPinFront, 3);

  if(!siguiendoPared) {
    if (abs(distIzq - distanciaLateralObjetivo) < 10) {
      siguiendoPared = true;
      paredIzquierda = true;
    } else if (abs(distDer - distanciaLateralObjetivo) < 10) {
      siguiendoPared = true;
      paredIzquierda = false;
    } else {
      // No hay pared detectada a la distancia objetivo, se detiene
      detener();
      return;
    }
  }

  if(siguiendoPared) {
    // Verificamos la pared lateral actual
    int distLateralActual = paredIzquierda ? distIzq : distDer;

    // Si la pared se pierde
    if (distLateralActual > 80) {
      siguiendoPared = false;
      detener();
      delay(200);
      return;
    }

    // Si hay un obstáculo al frente
    if (distFront < distanciaFrontalGiro) {
      // Girar hacia el lado contrario de la pared
      if (paredIzquierda) {
        giroDerecha(550);
      } else {
        giroIzquierda(550);
      }
      return;
    }

    // Cálculo del error
    float error = (float)(distLateralActual - distanciaLateralObjetivo);

    // Aplicamos el controlador proporcional
    float correction = kP * error;

    // Ajuste de velocidades base
    int baseSpeed = 40; // Velocidad base
    if (correction > 10) correction = 10;
    if (correction < -10) correction = -10;

    int speedLeft, speedRight;

    if (paredIzquierda) {
      // Pared a la izquierda: si error > 0, pared está lejos, girar hacia la izquierda (reducir motor izq)
      speedLeft = (1.2)*baseSpeed - (int)correction; 
      speedRight = baseSpeed + (int)correction; 
    } else {
      // Pared a la derecha: si error > 0, pared está lejos, girar hacia la derecha (reducir motor der)
      speedLeft = baseSpeed + (int)correction; 
      speedRight = baseSpeed - (int)correction; 
    }

    speedLeft = constrain(speedLeft, 20, 55); // Rango ajustado para velocidades bajas
    speedRight = constrain(speedRight, 20, 40);

    moverAdelanteConVelocidades(speedLeft, speedRight);
  }

  delay(20);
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
    return 999; // Si no recibe eco
  }
  int distancia = duracion * 0.034 / 2;
  return distancia;
}

// Función para medir distancia promedio
int medirDistanciaPromedio(int trigPin, int echoPin, int repeticiones) {
  int suma = 0;
  for (int i = 0; i < repeticiones; i++) {
    suma += medirDistancia(trigPin, echoPin);
    delay(20);
  }
  return suma / repeticiones;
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
  digitalWrite(DirB, LOW);
  analogWrite(PWMA, 180);
  analogWrite(PWMB, 180);
  delay(tiempo);
  detener();
}

// Función para girar a la derecha
void giroDerecha(int tiempo) {
  digitalWrite(DirA, HIGH);
  digitalWrite(DirB, HIGH);
  analogWrite(PWMA, 180);
  analogWrite(PWMB, 180);
  delay(tiempo);
  detener();
}

// Función para girar a la izquierda
void giroIzquierda(int tiempo) {
  digitalWrite(DirA, LOW);
  digitalWrite(DirB, LOW);
  analogWrite(PWMA, 180);
  analogWrite(PWMB, 180);
  delay(tiempo);
  detener();
}
