void setup() {
  //CONFIGURACION DE LOS PINES DE CONTROL DE LOS MOTORES
  pinMode(2,OUTPUT);
  pinMode(3,OUTPUT);
  pinMode(4,OUTPUT);
  pinMode(5,OUTPUT);
  pinMode(6,OUTPUT);
  pinMode(7,OUTPUT);
  pinMode(8,OUTPUT);
  pinMode(9,OUTPUT);
}

void loop() {
  digitalWrite(2,HIGH);//Motor 1 avanza hacia adelante
  digitalWrite(3,LOW);
  digitalWrite(4,HIGH);//Motor 2 avanza hacia adelante
  digitalWrite(5,LOW);
  digitalWrite(6,HIGH);//Motor 3 avanza hacia adelante
  digitalWrite(7,LOW);
  digitalWrite(8,HIGH);//Motor 4 avanza hacia adelante
  digitalWrite(9,LOW);
}
