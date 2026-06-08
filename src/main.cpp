#include <Arduino.h>
#include <Servo.h>
#include <NewPing.h>

// Definición de pines para el sensor ultrasónico HC-SR04
const int PIN_TRIG = 9;
const int PIN_ECHO = 10;
const int MAX_DISTANCIA_SENSOR = 200; // Distancia máxima a medir en cm

// Definición de pines para los servomotores
const int PIN_SERVO_PIEDRA = 3;
const int PIN_SERVO_PAPEL = 5;
const int PIN_SERVO_TIJERA = 6;

// Umbral de distancia en centímetros para activar la jugada
const int UMBRAL_DISTANCIA = 50;

// Ángulos de los servomotores
const int ANGULO_ABAJO = 0;
const int ANGULO_ARRIBA = 90;

// Instancias de los componentes
NewPing sonar(PIN_TRIG, PIN_ECHO, MAX_DISTANCIA_SENSOR);
Servo servoPiedra;
Servo servoPapel;
Servo servoTijera;

void setup() {
  // Inicialización de la comunicación serial para depuración
  Serial.begin(9600);

  // Vinculación de los servomotores a sus respectivos pines
  servoPiedra.attach(PIN_SERVO_PIEDRA);
  servoPapel.attach(PIN_SERVO_PAPEL);
  servoTijera.attach(PIN_SERVO_TIJERA);

  // Posición inicial de reposo (todos abajo)
  servoPiedra.write(ANGULO_ABAJO);
  servoPapel.write(ANGULO_ABAJO);
  servoTijera.write(ANGULO_ABAJO);

  // Semilla para el generador de números aleatorios usando un pin analógico libre
  randomSeed(analogRead(A0));

  Serial.println("Juego inicializado con NewPing. Esperando oponente...");
}

void loop() {
  // Medición de distancia usando la librería NewPing
  int distancia = sonar.ping_cm();

  // Si da 0 significa que está fuera de rango o sin eco
  if (distancia == 0) {
    distancia = 999;
  }

  // Muestra la distancia en el monitor serial para calibración
  Serial.print("Distancia: ");
  Serial.print(distancia);
  Serial.println(" cm");

  // Si se detecta un oponente a menos de la distancia umbral
  if (distancia < UMBRAL_DISTANCIA) {
    Serial.println("¡Oponente detectado! Generando jugada...");

    // Genera una jugada aleatoria: 0 = Piedra, 1 = Papel, 2 = Tijera
    int jugada = random(0, 3);

    // Mueve los servos según la jugada seleccionada
    if (jugada == 0) {
      Serial.println("Jugada: PIEDRA");
      servoPiedra.write(ANGULO_ARRIBA);
      servoPapel.write(ANGULO_ABAJO);
      servoTijera.write(ANGULO_ABAJO);
    } else if (jugada == 1) {
      Serial.println("Jugada: PAPEL");
      servoPiedra.write(ANGULO_ABAJO);
      servoPapel.write(ANGULO_ARRIBA);
      servoTijera.write(ANGULO_ABAJO);
    } else {
      Serial.println("Jugada: TIJERA");
      servoPiedra.write(ANGULO_ABAJO);
      servoPapel.write(ANGULO_ABAJO);
      servoTijera.write(ANGULO_ARRIBA);
    }

    // Espera para mantener la jugada visible y evitar rebotes en la detección
    delay(3000);

    // Reinicia los servos a la posición de reposo
    servoPiedra.write(ANGULO_ABAJO);
    servoPapel.write(ANGULO_ABAJO);
    servoTijera.write(ANGULO_ABAJO);

    // Pequeño delay de transición antes de permitir una nueva jugada
    delay(1000);
  }

  // Retraso entre lecturas del sensor en reposo
  delay(100);
}
