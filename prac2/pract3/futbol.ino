// Pines para el sensor ultrasónico
#define PIN_TRIG 12
#define PIN_ECHO 13

// Pines para el Motor Izquierdo
int motorIzqDir = 2;   // Pin de dirección
int motorIzqVel = 5;   // Pin de velocidad (PWM)

// Pines para el Motor Derecho 
int motorDerDir = 4;   // Pin de dirección
int motorDerVel = 6;   // Pin de velocidad (PWM)

// Variable global de velocidad (ajustable)
int velocidad = 150;   // Velocidad de 0 a 255

void setup() {
  // Configurar los pines de motor como salida
  pinMode(motorIzqDir, OUTPUT);
  pinMode(motorIzqVel, OUTPUT);
  pinMode(motorDerDir, OUTPUT);
  pinMode(motorDerVel, OUTPUT);

  // Configuración de pines del sensor ultrasónico
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);

  Serial.begin(9600);
}

// Función para medir distancia
long medirDistancia() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  long duracion = pulseIn(PIN_ECHO, HIGH);
  long distancia = duracion * 0.034 / 2;
  return distancia;
}

// Funciones de movimiento

void avanzar() {
  digitalWrite(motorIzqDir, HIGH);
  digitalWrite(motorDerDir, LOW);
  analogWrite(motorIzqVel, velocidad);
  analogWrite(motorDerVel, velocidad);
}

void retroceder() {
  digitalWrite(motorIzqDir, LOW);
  digitalWrite(motorDerDir, HIGH);
  analogWrite(motorIzqVel, velocidad);
  analogWrite(motorDerVel, velocidad);
}

void girarIzquierda() {
  digitalWrite(motorIzqDir, HIGH);  // Motor izquierdo en reversa
  digitalWrite(motorDerDir, HIGH); // Motor derecho hacia adelante
  analogWrite(motorIzqVel, velocidad);
  analogWrite(motorDerVel, velocidad);
}

void girarDerecha() {
  digitalWrite(motorIzqDir, LOW); // Motor izquierdo hacia adelante
  digitalWrite(motorDerDir, LOW);  // Motor derecho en reversa
  analogWrite(motorIzqVel, velocidad);
  analogWrite(motorDerVel, velocidad);
}

void parar() {
  analogWrite(motorIzqVel, LOW);
  analogWrite(motorDerVel, LOW);
}

void loop() {
  // Medir la distancia
  long distancia = medirDistancia();

  Serial.print("Distancia medida: ");
  Serial.print(distancia);
  Serial.println(" cm");

  // Si un obstáculo está cerca, girar
  if (distancia > 5 && distancia <= 20) {
    parar();
    delay(300);  // Pausa antes de girar
    girarDerecha();
    delay(170);  // Permite que el robot gire un poco antes de volver a medir
    distancia = medirIzquierda();  // Actualizar la distancia
    // Pausa antes de avanzar de nuevo
    //parar();
    delay(100);
    avanzar();
  } else {
    // Si no hay obstáculo en el rango, avanzar
    avanzar();
  }
  delay(100);  // Pausa corta para la estabilidad
}
