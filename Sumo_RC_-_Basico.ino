// ==========================================
//   CONTROL UNIVERSAL SUMOBOT RC (BASICO)
// ==========================================

// --- PINES MOTOR A (Izquierdo) ---
const int AIN1 = 4;
const int AIN2 = 2;
const int PWMA = 3;

// --- PINES MOTOR B (Derecho) ---
const int BIN1 = 7;
const int BIN2 = 6;
const int PWMB = 5;

// --- VARIABLES DE CONTROL ---
int velocidadActual = 150; // Velocidad inicial por defecto (Rango PWM: 0 a 255)
char estadoActual = 'F';    // Guarda el último comando de movimiento recibido

void setup() {
  // Configurar pines de motores como salidas
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(PWMA, OUTPUT);
  
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);
  pinMode(PWMB, OUTPUT);

  // Iniciar puerto serie para el módulo Bluetooth (HC-05 a 9600 baudios)
  Serial.begin(9600);

  // Inicializar el robot completamente detenido por seguridad
  frenar();
}

void loop() {
  // Verificar si han llegado datos desde la aplicación móvil
  if (Serial.available() > 0) {
    char comando = Serial.read();

    switch (comando) {
      // --- COMANDOS DE DIRECCIÓN ---
      case 'A': // Arriba / Adelante
        estadoActual = 'A';
        avanzar();
        break;
        
      case 'B': // Abajo / Atrás
        estadoActual = 'B';
        retroceder();
        break;
        
      case 'I': // Izquierda 
        estadoActual = 'I';
        giroIzquierda();
        break;
        
      case 'D': // Derecha 
        estadoActual = 'D';
        giroDerecha();
        break;
        
      case 'F': // Frenar / Detener (Al soltar el joystick)
        estadoActual = 'F';
        frenar();
        break;

      // --- COMANDO DEL SLIDER DE VELOCIDAD CORREGIDO ---
      case 'V': {
        // Absorbe el porcentaje enviado por la app (0 a 100)
        int porcentaje = Serial.parseInt(); 
        
        // CORRECCIÓN: Reescalamos el porcentaje (0-100%) al rango real de Arduino (0-255 PWM)
        velocidadActual = map(porcentaje, 0, 100, 0, 255);
        
        // Filtro de seguridad para mantener el PWM dentro del límite de hardware
        velocidadActual = constrain(velocidadActual, 0, 255);
        
        // Aplicar el cambio de velocidad inmediatamente en pleno movimiento
        refrescarVelocidad();
        break;
      }
    }
  }
}

// ==========================================
//        FUNCIONES DE MOVIMIENTO NATIVAS
// ==========================================

void avanzar() {
  digitalWrite(AIN1, HIGH);
  digitalWrite(AIN2, LOW);
  analogWrite(PWMA, velocidadActual);

  digitalWrite(BIN1, HIGH);
  digitalWrite(BIN2, LOW);
  analogWrite(PWMB, velocidadActual);
}

void retroceder() {
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, HIGH);
  analogWrite(PWMA, velocidadActual);

  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, HIGH);
  analogWrite(PWMB, velocidadActual);
}

void giroIzquierda() {
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, HIGH);
  analogWrite(PWMA, velocidadActual);

  digitalWrite(BIN1, HIGH);
  digitalWrite(BIN2, LOW);
  analogWrite(PWMB, velocidadActual);
}

void giroDerecha() {
  digitalWrite(AIN1, HIGH);
  digitalWrite(AIN2, LOW);
  analogWrite(PWMA, velocidadActual);

  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, HIGH);
  analogWrite(PWMB, velocidadActual);
}

void frenar() {
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, LOW);
  analogWrite(PWMA, 0);

  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, LOW);
  analogWrite(PWMB, 0);
}

// Actualiza los motores en tiempo real si el Slider se mueve durante una maniobra
void refrescarVelocidad() {
  if (estadoActual == 'A') avanzar();
  else if (estadoActual == 'B') retroceder();
  else if (estadoActual == 'I') giroIzquierda();
  else if (estadoActual == 'D') giroDerecha();
}
