/* Calibración de ESC (Controlador Electrónico de Velocidad)
   Autor original: Milton CB
*/

#include <Servo.h>  

#define SENAL_MAX 2000     // Señal máxima en microsegundos (máxima potencia)
#define SENAL_MIN 1000     // Señal mínima en microsegundos (motor apagado)
#define PIN_MOTOR 9        // Pin donde está conectado el ESC
int RETARDO = 1000;        // Variable auxiliar

Servo motor;

void setup() {
  Serial.begin(9600);
  Serial.println("¡Bienvenido al programa de calibración de ESC!");
  Serial.println(" ");
  delay(1500);
  Serial.println("Iniciando el programa...");
  delay(1000);
  Serial.println("Este programa calibrará tu ESC.");

  motor.attach(PIN_MOTOR);

  Serial.print("Enviando señal máxima: (");
  Serial.print(SENAL_MAX);
  Serial.print(" microsegundos)");
  Serial.println("\nEnciende la fuente de alimentación del ESC, espera 2 segundos y luego presiona cualquier tecla.");
  motor.writeMicroseconds(SENAL_MAX);

  while (!Serial.available());
  Serial.read();

  Serial.println("\n\n");
  Serial.print("Enviando señal mínima: (");
  Serial.print(SENAL_MIN);
  Serial.print(" microsegundos)\n");
  motor.writeMicroseconds(SENAL_MIN);
  Serial.println("¡ESC calibrado correctamente!");
  Serial.println("----------------------------");
  Serial.println("Ahora escribe un valor entre 1000 y 2000 y presiona ENTER.");
  Serial.println("→ 1000 = motor apagado");
  Serial.println("→ 2000 = máxima velocidad");
}

void loop() {
  if (Serial.available() > 0)
  {
    int valor = Serial.parseInt();
    if (valor > 999)
    {
      motor.writeMicroseconds(valor);
      float velocidad = (valor - 1000) / 10.0;
      Serial.print("\nVelocidad del motor: ");
      Serial.print(velocidad);
      Serial.println("%");
    }     
  }
}
