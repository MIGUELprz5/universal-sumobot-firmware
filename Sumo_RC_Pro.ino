// ==========================================================
// 🚀 PLANTILLA: RC PURO EXTREMO (BARE-METAL PWM + PORTD)
// 📱 APP: Universal Sumobot Controller
// ==========================================================
// Descripción: Control puro de tracción a nivel de silicio. 
// Cero funciones de Arduino para movimiento. Uso exclusivo de
// Registros de Timers para velocidad máxima de reacción.
// ==========================================================

// ----------------------------------------------------------
// ⚙️ 1. MAPEO BARE-METAL (ATmega328P / Arduino Uno, Nano)
// ----------------------------------------------------------
// Todos los pines de movimiento están en el registro PORTD (Pines 2 al 7).
// DIR_MASK (Máscara de Dirección): Pines 7, 6, 4 y 2 (0b11010100)
#define DIR_MASK 0b11010100 

// Pines de Velocidad (PWM por Hardware):
// PWMA (Pin 3) -> Se controla inyectando directo al registro OCR2B (Timer 2)
// PWMB (Pin 5) -> Se controla inyectando directo al registro OCR0B (Timer 0)


// ----------------------------------------------------------
// 🧠 2. VARIABLES DEL SISTEMA 
// ----------------------------------------------------------
int velocidadActual = 150;     
char ultimoMov = 'F';   


// ----------------------------------------------------------
// ⚡ 3. INICIALIZACIÓN BARE-METAL
// ----------------------------------------------------------
void setup() {
  // 1. Configurar los pines 2 al 7 como salidas físicas escribiendo en DDRD.
  // Los pines 0 (RX) y 1 (TX) se dejan en 0 para no interferir con el Bluetooth.
  DDRD |= 0b11111100; 

  // 2. CONECTAR LOS TIMERS AL HARDWARE FÍSICO (Bypass de analogWrite)
  // Al encender estos bits, el microcontrolador genera el PWM de forma autónoma.
  TCCR2A |= (1 << COM2B1); // Enlaza Timer 2 al Pin 3
  TCCR0A |= (1 << COM0B1); // Enlaza Timer 0 al Pin 5

  // 3. Iniciar comunicación Serial optimizada
  Serial.begin(9600); 
  Serial.setTimeout(5); // Previene que Serial.parseInt() congele el robot

  // 4. Bloqueo inicial
  frenar();
}


// ----------------------------------------------------------
// 📡 4. CEREBRO PRINCIPAL (Lectura No Bloqueante)
// ----------------------------------------------------------
void loop() {
  if (Serial.available() > 0) {
    char comando = Serial.read();

    switch (comando) {
      // --- COMANDOS DE DIRECCIÓN ---
      case 'A': ultimoMov = 'A'; avanzar();       break;
      case 'B': ultimoMov = 'B'; retroceder();    break;
      case 'I': ultimoMov = 'I'; giroIzquierda(); break;
      case 'D': ultimoMov = 'D'; giroDerecha();   break;
      case 'F': ultimoMov = 'F'; frenar();        break;

      // --- COMANDO DE VELOCIDAD (Slider) ---
      case 'V': 
        // Reescalamos el % de la app (0-100) a hardware PWM (0-255)
        velocidadActual = constrain(map(Serial.parseInt(), 0, 100, 0, 255), 0, 255);
        refrescarMovimiento(); // Actualiza en vivo sin tener que soltar el botón
        break;
    }
  }
}


// ----------------------------------------------------------
// 🏎️ 5. MOTOR FÍSICO (Ejecución en 1 Ciclo de Reloj)
// ----------------------------------------------------------

void avanzar() {
  PORTD &= ~DIR_MASK;       // Apaga instantáneamente los 4 pines de dirección
  PORTD |= 0b10010000;      // Enciende AIN1(D4) y BIN1(D7)
  OCR2B = velocidadActual;  // Inyecta velocidad al Pin 3
  OCR0B = velocidadActual;  // Inyecta velocidad al Pin 5
}

void retroceder() {
  PORTD &= ~DIR_MASK;       
  PORTD |= 0b01000100;      // Enciende AIN2(D2) y BIN2(D6)
  OCR2B = velocidadActual;
  OCR0B = velocidadActual;
}

void giroIzquierda() {
  PORTD &= ~DIR_MASK;       
  PORTD |= 0b10000100;      // Enciende AIN2(D2) y BIN1(D7)
  OCR2B = velocidadActual;
  OCR0B = velocidadActual;
}

void giroDerecha() {
  PORTD &= ~DIR_MASK;       
  PORTD |= 0b01010000;      // Enciende AIN1(D4) y BIN2(D6)
  OCR2B = velocidadActual;
  OCR0B = velocidadActual;
}

void frenar() {
  PORTD &= ~DIR_MASK;       // Corta la energía direccional
  OCR2B = 0;                // Apaga el hardware PWM del Pin 3
  OCR0B = 0;                // Apaga el hardware PWM del Pin 5
}

void refrescarMovimiento() {
  if (ultimoMov == 'A') avanzar();
  else if (ultimoMov == 'B') retroceder();
  else if (ultimoMov == 'I') giroIzquierda();
  else if (ultimoMov == 'D') giroDerecha();
}
