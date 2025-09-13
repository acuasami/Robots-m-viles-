// Definición de Pines y Variables
struct Motor {
  int dirPin;
  int pwmPin;
};

struct SensorUltrasonico {
  int trigPin;
  int echoPin;
};

// Motores
Motor motorIzquierdo = {2, 5};
Motor motorDerecho = {4, 6};

// Sensores Ultrasónicos
SensorUltrasonico sensorIzquierdo = {8, 7};
SensorUltrasonico sensorDerecho = {11, 10};
SensorUltrasonico sensorFrontal = {12, 13};

// Distancias para detección
const int distanciaFrontalGiro = 4.9;
const int distanciaFrontalObjetivo = 4; // Distancia de detención frente a la pared

// Variables de estado
bool siguiendoPared = false;

// Parámetros del controlador
const float kP = 5;
const int baseSpeed = 35;

// Configuración Inicial
void setup() {
  configurarMotor(motorIzquierdo);
  configurarMotor(motorDerecho);
  configurarSensor(sensorIzquierdo);
  configurarSensor(sensorDerecho);
  configurarSensor(sensorFrontal);

  Serial.begin(9600);
}

// Bucle Principal
void loop() {
  int distIzq = medirDistanciaPromedio(sensorIzquierdo, 3);
  int distDer = medirDistanciaPromedio(sensorDerecho, 3);
  int distFront = medirDistanciaPromedio(sensorFrontal, 3);

  if (distFront <= distanciaFrontalObjetivo) {
    manejarGiroSegunParedes(distIzq, distDer);
    return;
  }

  manejarSeguimientoDePared(distIzq, distDer, distFront);
  manejarSinParedes(distIzq, distDer, distFront); // Nueva función integrada
  delay(20);
}

// Nueva función: Manejo cuando no hay paredes laterales detectadas
void manejarSinParedes(int distIzq, int distDer, int distFront) {
  if (!hayPared(distIzq) && !hayPared(distDer)) {
    Serial.println("Sin paredes detectadas. Avanzando...");
    moverAdelante(baseSpeed, baseSpeed);
  } else if (!hayPared(distIzq)) {
    Serial.println("Pared izquierda no detectada. Ajustando rumbo...");
    moverAdelante(baseSpeed - 5, baseSpeed); // Ajuste menor hacia la derecha
  } else if (!hayPared(distDer)) {
    Serial.println("Pared derecha no detectada. Ajustando rumbo...");
    moverAdelante(baseSpeed, baseSpeed - 5); // Ajuste menor hacia la izquierda
  }
}

// Funciones de Configuración
void configurarMotor(Motor motor) {
  pinMode(motor.dirPin, OUTPUT);
  pinMode(motor.pwmPin, OUTPUT);
}

void configurarSensor(SensorUltrasonico sensor) {
  pinMode(sensor.trigPin, OUTPUT);
  pinMode(sensor.echoPin, INPUT);
}

// Manejar el giro según las paredes laterales
void manejarGiroSegunParedes(int distIzq, int distDer) {
  detener();
  Serial.println("Distancia crítica alcanzada. Decidiendo giro.");

  if (distIzq > distDer) {
    Serial.println("Girar a la izquierda.");
    girar90Izquierda();
  } else {
    Serial.println("Girar a la derecha.");
    girar90Derecha();
  }
}

// Manejo de Seguimiento de Pared
void manejarSeguimientoDePared(int distIzq, int distDer, int distFront) {
  if (!siguiendoPared) {
    if (hayPared(distIzq) && hayPared(distDer)) {
      siguiendoPared = true;
      Serial.println("Siguiendo paredes.");
    } else {
      Serial.println("No se detectan paredes.");
      detener();
      return;
    }
  }

  if (!(hayPared(distIzq) && hayPared(distDer))) {
    siguiendoPared = false;
    Serial.println("Paredes perdidas. Deteniendo.");
    detener();
    return;
  }

  if (distFront < distanciaFrontalGiro) {
    Serial.println("Obstáculo cerca. Deteniendo.");
    detener();
    return;
  }

  float error = distIzq - distDer;
  ajustarVelocidades(error);
}

// Ajustar Velocidades
void ajustarVelocidades(float error) {
  float correction = kP * error;
  int velocidadIzq = baseSpeed - correction;
  int velocidadDer = baseSpeed + correction;

  velocidadIzq = constrain(velocidadIzq, 20, 55);
  velocidadDer = constrain(velocidadDer, 20, 40);

  moverAdelante(velocidadIzq, velocidadDer);
}

// Funciones de Movimiento
void detener() {
  analogWrite(motorIzquierdo.pwmPin, 0);
  analogWrite(motorDerecho.pwmPin, 0);
}

void moverAdelante(int velocidadIzq, int velocidadDer) {
  digitalWrite(motorIzquierdo.dirPin, HIGH);
  digitalWrite(motorDerecho.dirPin, LOW);
  analogWrite(motorIzquierdo.pwmPin, velocidadIzq);
  analogWrite(motorDerecho.pwmPin, velocidadDer);
}

void girar90Izquierda() {
  girarIzquierda(750);
}

void girar90Derecha() {
  girarDerecha(750);
}

void girarIzquierda(int tiempo) {
  digitalWrite(motorIzquierdo.dirPin, LOW);
  digitalWrite(motorDerecho.dirPin, LOW);
  analogWrite(motorIzquierdo.pwmPin, 80);
  analogWrite(motorDerecho.pwmPin, 80);
  delay(tiempo);
  detener();
}

void girarDerecha(int tiempo) {
  digitalWrite(motorIzquierdo.dirPin, HIGH);
  digitalWrite(motorDerecho.dirPin, HIGH);
  analogWrite(motorIzquierdo.pwmPin, 80);
  analogWrite(motorDerecho.pwmPin, 80);
  delay(tiempo);
  detener();
}

// Medición de Distancias
int medirDistancia(SensorUltrasonico sensor) {
  digitalWrite(sensor.trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(sensor.trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(sensor.trigPin, LOW);

  long duracion = pulseIn(sensor.echoPin, HIGH, 20000UL);
  if (duracion == 0) return 999;

  return duracion * 0.034 / 2;
}

int medirDistanciaPromedio(SensorUltrasonico sensor, int repeticiones) {
  int suma = 0, validos = 0;
  for (int i = 0; i < repeticiones; i++) {
    int dist = medirDistancia(sensor);
    if (dist < 999) {
      suma += dist;
      validos++;
    }
    delay(20);
  }
  return validos > 0 ? suma / validos : 999;
}

// Verificar Pared
bool hayPared(int distancia) {
  return distancia < 999;
}