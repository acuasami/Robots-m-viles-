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
const float kP = 5;  // Ganancia proporcional reducida

// Velocidad base reducida
const int baseSpeed = 35; // Velocidad base más lenta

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
  // Medir distancias
  int distIzq = medirDistanciaPromedio(trigPinIzq, echoPinIzq, 3);
  int distDer = medirDistanciaPromedio(trigPinDer, echoPinDer, 3);
  int distFront = medirDistanciaPromedio(trigPinFront, echoPinFront, 3);

  // Verificar si detecta paredes en ambos lados (sin distancia objetivo)
  bool hayParedIzq = distIzq < 999;
  bool hayParedDer = distDer < 999;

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
    float error = distIzq - distDer;

    // Aplicamos el controlador proporcional
    float correction = kP * error;

    // Ajuste de velocidades base con corrección
    int speedLeft = baseSpeed - (int)correction; 
    int speedRight = baseSpeed + (int)correction; 

    // Limitar las velocidades al rango [0,255]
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
  int validos = 0;
  for (int i = 0; i < repeticiones; i++) {
    int dist = medirDistancia(trigPin, echoPin);
    if (dist < 999) { // Considerar solo lecturas válidas
      suma += dist;
      validos++;
    }
    delay(20);
  }
  if (validos == 0) return 999;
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
