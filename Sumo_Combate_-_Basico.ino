// ==========================================================
// 🤖 PLANTILLA: RC BÁSICO (L298N / TB6612FNG)
// 📱 APP: Universal Sumobot Controller
// ==========================================================
// Descripción: Control base por Bluetooth para chasis de 2 
// motores (tracción diferencial) y un motor de arma.
// ==========================================================

// ----------------------------------------------------------
// ⚙ 1. CONFIGURACIÓN DE PINES (¡EDITAR AQUÍ!)
// ----------------------------------------------------------
// MOTOR IZQUIERDO (A)
const int AIN1 = 4;  // Pin de Dirección 1
const int AIN2 = 2;  // Pin de Dirección 2
const int PWMA = 3;  // Pin de Velocidad (Debe ser PWM: ~, 3, 5, 6, 9, 10, 11)

// MOTOR DERECHO (B)
const int BIN1 = 7;  // Pin de Dirección 1
const int BIN2 = 6;  // Pin de Dirección 2
const int PWMB = 5;  // Pin de Velocidad (Debe ser PWM)

// ARMA / SPINNER (Opcional)
const int PIN_ARMA = 9; // Pin de Velocidad del Arma (Debe ser PWM)


// ----------------------------------------------------------
// 🧠 2. VARIABLES DEL SISTEMA (No modificar)
// ----------------------------------------------------------
int pwmCarro = 150;     // Velocidad actual mapeada a PWM (0-255)
int pwmArma = 0;        // Velocidad actual del arma a PWM (0-255)
char ultimoMov = 'F';   // Memoria del último comando de dirección


// ----------------------------------------------------------
// 🚀 3. INICIALIZACIÓN
// ----------------------------------------------------------
void setup() {
  // Configurar motores de tracción como salidas
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(PWMA, OUTPUT);
  
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);
  pinMode(PWMB, OUTPUT);

  // Configurar arma como salida
  pinMode(PIN_ARMA, OUTPUT);

  // Iniciar puerto serie (Asegúrate de que los baudios coincidan con tu módulo HC-05/BLE)
  Serial.begin(9600);

  // Bloquear motores por seguridad al encender
  frenar();
  apagarArma();
}


// ----------------------------------------------------------
// 📡 4. CEREBRO PRINCIPAL (Lectura Bluetooth)
// ----------------------------------------------------------
void loop() {
  if (Serial.available() > 0) {
    char comando = Serial.read();

    switch (comando) {
      // --- DIRECCIONES PRINCIPALES ---
      case 'A': ultimoMov = 'A'; avanzar();       break; // Arriba
      case 'B': ultimoMov = 'B'; retroceder();    break; // Abajo
      case 'I': ultimoMov = 'I'; giroIzquierda(); break; // Izquierda
      case 'D': ultimoMov = 'D'; giroDerecha();   break; // Derecha
      case 'F': ultimoMov = 'F'; frenar();        break; // Detener chasis

      // --- VELOCIDAD DEL CARRO (Slider) ---
      case 'V': 
        // Lee el porcentaje de la App (0-100) y lo convierte a PWM (0-255)
        pwmCarro = map(Serial.parseInt(), 0, 100, 0, 255);
        pwmCarro = constrain(pwmCarro, 0, 255);
        refrescarMovimiento(); // Aplica el cambio sin soltar el joystick
        break;

      // --- VELOCIDAD DEL ARMA (Slider) ---
      case 'S':
        pwmArma = map(Serial.parseInt(), 0, 100, 0, 255);
        pwmArma = constrain(pwmArma, 0, 255);
        // Nota: Solo guarda la velocidad, el botón 'W1' la dispara.
        break;

      // --- CONTROL DIGITAL DEL ARMA (Botón) ---
      case 'W':
        int estadoArma = Serial.parseInt(); // Lee 1 (Encender) o 0 (Apagar)
        if (estadoArma == 1) activarArma();
        else apagarArma();
        break;
    }
  }
}


// ----------------------------------------------------------
// ⚙️ 5. FUNCIONES DE TRACCIÓN Y COMBATE
// ----------------------------------------------------------
void avanzar() {
  digitalWrite(AIN1, HIGH); digitalWrite(AIN2, LOW);  analogWrite(PWMA, pwmCarro);
  digitalWrite(BIN1, HIGH); digitalWrite(BIN2, LOW);  analogWrite(PWMB, pwmCarro);
}

void retroceder() {
  digitalWrite(AIN1, LOW);  digitalWrite(AIN2, HIGH); analogWrite(PWMA, pwmCarro);
  digitalWrite(BIN1, LOW);  digitalWrite(BIN2, HIGH); analogWrite(PWMB, pwmCarro);
}

void giroIzquierda() {
  digitalWrite(AIN1, LOW);  digitalWrite(AIN2, HIGH); analogWrite(PWMA, pwmCarro);
  digitalWrite(BIN1, HIGH); digitalWrite(BIN2, LOW);  analogWrite(PWMB, pwmCarro);
}

void giroDerecha() {
  digitalWrite(AIN1, HIGH); digitalWrite(AIN2, LOW);  analogWrite(PWMA, pwmCarro);
  digitalWrite(BIN1, LOW);  digitalWrite(BIN2, HIGH); analogWrite(PWMB, pwmCarro);
}

void frenar() {
  digitalWrite(AIN1, LOW);  digitalWrite(AIN2, LOW);  analogWrite(PWMA, 0);
  digitalWrite(BIN1, LOW);  digitalWrite(BIN2, LOW);  analogWrite(PWMB, 0);
}

void refrescarMovimiento() {
  if (ultimoMov == 'A') avanzar();
  else if (ultimoMov == 'B') retroceder();
  else if (ultimoMov == 'I') giroIzquierda();
  else if (ultimoMov == 'D') giroDerecha();
}

void activarArma() {
  // Dispara el arma usando el valor actual del slider
  analogWrite(PIN_ARMA, pwmArma); 
}

void apagarArma() {
  analogWrite(PIN_ARMA, 0);
}
