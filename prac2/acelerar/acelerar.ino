// Pines para el Motor Izquierdo
int motorIzqDir = 2;   // Pin de dirección
int motorIzqVel = 5;   // Pin de velocidad (PWM)

// Pines para el Motor Derecho 
int motorDerDir = 4;   // Pin de dirección
int motorDerVel = 6;   // Pin de velocidad (PWM)

void setup() {
  // Configurar los pines de motor como salida
  pinMode(motorIzqDir, OUTPUT);
  pinMode(motorIzqVel, OUTPUT);
  pinMode(motorDerDir, OUTPUT);
  pinMode(motorDerVel, OUTPUT);

  Serial.begin(9600);
}

// Función para acelerar ambos motores
void acelerar() {
  // Configurar ambos motores para avanzar
  digitalWrite(motorIzqDir, HIGH); // Motor izquierdo hacia adelante
  digitalWrite(motorDerDir, LOW);  // Motor derecho hacia adelante

  // Incrementar la velocidad gradualmente
  for (int i = 0; i <= 255; i++) {
    analogWrite(motorIzqVel, i); // Aumentar velocidad del motor izquierdo
    analogWrite(motorDerVel, i); // Aumentar velocidad del motor derecho
    delay(20);                   // Pequeña pausa para una aceleración progresiva
  }
}

void loop() {
  acelerar();   // Llamar a la función para acelerar
  delay(3000);  // Mantener la velocidad máxima durante 3 segundos
  parar();      // Detener los motores
  delay(2000);  // Pausa antes de reiniciar el ciclo
}

// Función para detener ambos motores
void parar() {
  analogWrite(motorIzqVel, 0);
  analogWrite(motorDerVel, 0);
}
