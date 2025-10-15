/* ==============================================================
   Control de 4 Motores Brushless con 4 ESCs
   Autor: MiltonCB
   ==============================================================
*/

#include <Servo.h>

// Límites de señal PWM
#define SENAL_MAX 2000
#define SENAL_MIN 1000

// Pines donde van los ESCs
#define MOTOR1_PIN 3
#define MOTOR2_PIN 5
#define MOTOR3_PIN 6
#define MOTOR4_PIN 9

// Objetos Servo (uno por motor)
Servo motor1;
Servo motor2;
Servo motor3;
Servo motor4;

// ------------------------- SETUP --------------------------
void setup() {
  Serial.begin(9600);
  Serial.println("===== Calibración de los 4 ESCs =====");
  delay(1500);
  Serial.println("Conecta la alimentación de los ESCs ahora...");
  delay(2000);

  // Conectar motores a sus pines
  motor1.attach(MOTOR1_PIN);
  motor2.attach(MOTOR2_PIN);
  motor3.attach(MOTOR3_PIN);
  motor4.attach(MOTOR4_PIN);

  // Enviar señal máxima para iniciar calibración
  Serial.println("Enviando señal máxima (2000 µs)...");
  motor1.writeMicroseconds(SENAL_MAX);
  motor2.writeMicroseconds(SENAL_MAX);
  motor3.writeMicroseconds(SENAL_MAX);
  motor4.writeMicroseconds(SENAL_MAX);

  Serial.println("Espera 2 segundos y presiona cualquier tecla...");
  while (!Serial.available());
  Serial.read();

  // Enviar señal mínima para finalizar calibración
  Serial.println("Enviando señal mínima (1000 µs)...");
  motor1.writeMicroseconds(SENAL_MIN);
  motor2.writeMicroseconds(SENAL_MIN);
  motor3.writeMicroseconds(SENAL_MIN);
  motor4.writeMicroseconds(SENAL_MIN);
  delay(2000);
  Serial.println("¡Calibración completada con éxito!");
  Serial.println("-------------------------------------");
  Serial.println("Ahora escribe un valor entre 1000 y 2000 y presiona ENTER.");
  Serial.println("→ 1000 = motores apagados");
  Serial.println("→ 2000 = máxima velocidad");
  Serial.println("También puedes escribir:");
  Serial.println("'m1 1500' para controlar un solo motor");
  Serial.println("'all 1800' para controlar los 4 motores a la vez");
  Serial.println("-------------------------------------");
}

// -------------------------- LOOP --------------------------
void loop() {
  // Si hay datos disponibles en el monitor serial
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim();

    // Comando para todos los motores
    if (input.startsWith("all")) {
      int valor = input.substring(3).toInt();
      if (valor >= SENAL_MIN && valor <= SENAL_MAX) {
        motor1.writeMicroseconds(valor);
        motor2.writeMicroseconds(valor);
        motor3.writeMicroseconds(valor);
        motor4.writeMicroseconds(valor);
        float velocidad = (valor - 1000) / 10.0;
        Serial.print("Velocidad global: ");
        Serial.print(velocidad);
        Serial.println("%");
      }
    }

    // Control individual
    else if (input.startsWith("m1") || input.startsWith("m2") || input.startsWith("m3") || input.startsWith("m4")) {
      int valor = input.substring(2).toInt();
      if (valor >= SENAL_MIN && valor <= SENAL_MAX) {
        if (input.startsWith("m1")) motor1.writeMicroseconds(valor);
        if (input.startsWith("m2")) motor2.writeMicroseconds(valor);
        if (input.startsWith("m3")) motor3.writeMicroseconds(valor);
        if (input.startsWith("m4")) motor4.writeMicroseconds(valor);

        float velocidad = (valor - 1000) / 10.0;
        Serial.print("Motor ");
        Serial.print(input.substring(1,2));
        Serial.print(" → ");
        Serial.print(velocidad);
        Serial.println("%");
      }
    }

    else {
      int valor = input.toInt();
      if (valor >= SENAL_MIN && valor <= SENAL_MAX) {
        motor1.writeMicroseconds(valor);
        motor2.writeMicroseconds(valor);
        motor3.writeMicroseconds(valor);
        motor4.writeMicroseconds(valor);
        float velocidad = (valor - 1000) / 10.0;
        Serial.print("Velocidad (todos): ");
        Serial.print(velocidad);
        Serial.println("%");
      }
    }
  }
}
