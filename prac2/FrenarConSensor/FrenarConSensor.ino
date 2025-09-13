// Pines para el Motor Izquierdo
int motorIzqDir = 2;   // Pin de dirección
int motorIzqVel = 5;   // Pin de velocidad (PWM)

// Pines para el Motor Derecho
int motorDerDir = 4;   // Pin de dirección
int motorDerVel = 6;   // Pin de velocidad (PWM)

// Pines para los sensores ultrasónicos
int trigFrontal = 12, echoFrontal = 13; // Sensor frontal
int trigIzquierdo = 8, echoIzquierdo = 9; // Sensor izquierdo
int trigDerecho = 10, echoDerecho = 11; // Sensor derecho

// Variables de control
int velocidadMax = 255;        // Velocidad máxima de los motores
int velocidadMin = 100;        // Velocidad mínima de los motores
float kp = 1.0;                // Constante proporcional
int distanciaUmbral = 5;       // Distancia mínima en cm
int distanciaMaxSegura = 20;   // Distancia para moverse a velocidad máxima

void setup() {
  // Configuración de los pines de los motores
  pinMode(motorIzqDir, OUTPUT);
  pinMode(motorIzqVel, OUTPUT);
  pinMode(motorDerDir, OUTPUT);
  pinMode(motorDerVel, OUTPUT);

  // Configuración de los pines de los sensores ultrasónicos
  pinMode(trigFrontal, OUTPUT);
  pinMode(echoFrontal, INPUT);
  pinMode(trigIzquierdo, OUTPUT);
  pinMode(echoIzquierdo, INPUT);
  pinMode(trigDerecho, OUTPUT);
  pinMode(echoDerecho, INPUT);

  // Comunicación serial para depuración
  Serial.begin(9600);
}

void loop() {
  // Leer distancias
  int distanciaFrontal = medirDistancia(trigFrontal, echoFrontal);
  int distanciaIzquierda = medirDistancia(trigIzquierdo, echoIzquierdo);
  int distanciaDerecha = medirDistancia(trigDerecho, echoDerecho);

  // Mostrar distancias en el Monitor Serial
  Serial.print("Frontal: ");
  Serial.print(distanciaFrontal);
  Serial.print(" cm, Izquierda: ");
  Serial.print(distanciaIzquierda);
  Serial.print(" cm, Derecha: ");
  Serial.println(distanciaDerecha);

  // Verificar si se necesita retroceder
  if (distanciaFrontal <= distanciaUmbral) {
    retroceder();
    return; // Salir del loop para evitar avanzar
  }

  // Calcular velocidad según la distancia frontal
  int velocidad = calcularVelocidad(distanciaFrontal);

  // Calcular corrección proporcional
  int error = (distanciaIzquierda - distanciaDerecha);
  int ajuste = kp * error;

  // Ajustar velocidad de los motores
  int velocidadIzquierda = constrain(velocidad - ajuste, 0, velocidadMax);
  int velocidadDerecha = constrain(velocidad + ajuste, 0, velocidadMax);

  // Moverse hacia adelante con ajuste proporcional
  moverAdelante(velocidadIzquierda, velocidadDerecha);

  delay(100); // Pequeño retardo para evitar lecturas continuas
}

// Función para medir la distancia de un sensor ultrasónico
int medirDistancia(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duracion = pulseIn(echoPin, HIGH);
  int distancia = duracion * 0.034 / 2;

  return distancia;
}

// Función para calcular la velocidad según la distancia frontal
int calcularVelocidad(int distanciaFrontal) {
  if (distanciaFrontal > distanciaMaxSegura) {
    return velocidadMax; // Velocidad máxima si no hay obstáculos cercanos
  } else if (distanciaFrontal > distanciaUmbral) {
    // Reducir velocidad progresivamente mientras se acerca al obstáculo
    int velocidad = map(distanciaFrontal, distanciaUmbral, distanciaMaxSegura, velocidadMin, velocidadMax);
    return constrain(velocidad, velocidadMin, velocidadMax);
  } else {
    return velocidadMin; // Velocidad mínima cerca del obstáculo
  }
}

// Función para moverse hacia adelante con velocidades diferentes
void moverAdelante(int velocidadIzq, int velocidadDer) {
  digitalWrite(motorIzqDir, HIGH);
  digitalWrite(motorDerDir, HIGH);
  analogWrite(motorIzqVel, velocidadIzq);
  analogWrite(motorDerVel, velocidadDer);
}

// Función para retroceder si se detecta un obstáculo frontal
void retroceder() {
  digitalWrite(motorIzqDir, LOW);
  digitalWrite(motorDerDir, LOW);
  analogWrite(motorIzqVel, velocidadMin);
  analogWrite(motorDerVel, velocidadMin);
  delay(500); // Retrocede por medio segundo
  parar();
}

// Función para detenerse
void parar() {
  analogWrite(motorIzqVel, 0);
  analogWrite(motorDerVel, 0);
}
