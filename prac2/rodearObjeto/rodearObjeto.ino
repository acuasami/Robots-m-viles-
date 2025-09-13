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
int velocidad = 200;   // Velocidad de 0 a 255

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

// Función para calcular el promedio de tres mediciones de distancia
long calcularPromedioDistancia() {
  long distancia1 = medirDistancia();
  delay(50); // Pequeña pausa entre mediciones
  long distancia2 = medirDistancia();
  delay(50);
  long distancia3 = medirDistancia();

  long promedio = (distancia1 + distancia2 + distancia3) / 3;
  Serial.print("Promedio de distancia: ");
  Serial.println(promedio);
  return promedio;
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
  // Calcular el promedio de tres mediciones de distancia
  long promedioDistancia = calcularPromedioDistancia();

  if (promedioDistancia > 10 && promedioDistancia <= 25) {
    // Obstáculo detectado dentro del rango, realizar maniobra para rodearlo
    parar();
    delay(500);

    // Primera maniobra para rodear el obstáculo
    girarDerecha();
    delay(255);
    parar();
    delay(500);

    avanzar();
    delay(400);
    parar();
    delay(500);

    // Segunda maniobra para completar el rodeo
    girarIzquierda();
    delay(255);
    parar();
    delay(500);

    avanzar();
    delay(600);
    parar();
    delay(500);

    // Tercer maniobra para completar el rodeo
    girarIzquierda();
    delay(300);
    parar();
    delay(500);

    avanzar();
    delay(500);
    parar();
    delay(500);

    // Cuarta maniobra para completar el rodeo 
    girarDerecha();
    delay(300);
    parar();
    delay(500);

    avanzar();
    delay(600);
    parar();
    delay(500);

    // maniobra para completar el rodeo en 180
    girarIzquierda();
    delay(525);
    parar();
    delay(500);
  } else {
    // Sin obstáculos, continuar avanzando
    avanzar();
  }

  delay(100); // Pausa para evitar lecturas demasiado frecuentes
}

