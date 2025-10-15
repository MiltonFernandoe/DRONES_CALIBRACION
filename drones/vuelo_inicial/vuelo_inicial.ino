

#include <Servo.h>

// Límites PWM
#define SENAL_MAX 2000
#define SENAL_MIN 1000

// Pines de los ESC
#define M1 3
#define M2 5
#define M3 6
#define M4 9

// Objetos Servo (uno por motor)
Servo motor1, motor2, motor3, motor4;

// -------------------------- SETUP --------------------------
void setup() {
  Serial.begin(9600);
  Serial.println("Iniciando ciclo de motores...");

  // Conectar ESCs
  motor1.attach(M1);
  motor2.attach(M2);
  motor3.attach(M3);
  motor4.attach(M4);

  // Arrancar todos en señal mínima
  motor1.writeMicroseconds(SENAL_MIN);
  motor2.writeMicroseconds(SENAL_MIN);
  motor3.writeMicroseconds(SENAL_MIN);
  motor4.writeMicroseconds(SENAL_MIN);

  Serial.println("Motores conectados. Esperando 3 segundos...");
  delay(3000);
  Serial.println("Comenzando secuencia cíclica...");
}

// -------------------------- LOOP --------------------------
void loop() {
  // Subida progresiva
  for (int pulso = SENAL_MIN; pulso <= SENAL_MAX; pulso += 5) {
    motor1.writeMicroseconds(pulso);
    motor2.writeMicroseconds(pulso);
    motor3.writeMicroseconds(pulso);
    motor4.writeMicroseconds(pulso);

    float velocidad = (pulso - 1000) / 10.0;
    Serial.print("Velocidad ↑ ");
    Serial.print(velocidad);
    Serial.println("%");
    delay(10);  // Ajusta la velocidad de aceleración
  }

  // Mantener máxima velocidad 5 segundos
  Serial.println("Manteniendo máxima potencia 5 segundos...");
  delay(5000);

  // Bajada progresiva
  for (int pulso = SENAL_MAX; pulso >= SENAL_MIN; pulso -= 5) {
    motor1.writeMicroseconds(pulso);
    motor2.writeMicroseconds(pulso);
    motor3.writeMicroseconds(pulso);
    motor4.writeMicroseconds(pulso);

    float velocidad = (pulso - 1000) / 10.0;
    Serial.print("Velocidad ↓ ");
    Serial.print(velocidad);
    Serial.println("%");
    delay(10);  // Ajusta la velocidad de descenso
  }

  // Pausa antes de repetir
  Serial.println("Ciclo completo. Reiniciando en 3 segundos...");
  delay(3000);
}
