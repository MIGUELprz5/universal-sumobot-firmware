// ==========================================================
// 🚀 PLANTILLA: RC EXTREMO (BARE-METAL PWM + PORTD)
// 📱 APP: Universal Sumobot Controller
// ==========================================================
// Descripción: Control a nivel de silicio puro. Cero funciones
// de Arduino para movimiento. Uso de Registros de Timers.
// ==========================================================

// ----------------------------------------------------------
// ⚙️ 1. MAPEO BARE-METAL (ATmega328P)
// ----------------------------------------------------------
// DIR_MASK: Pines 7, 6, 4 y 2 (0b11010100) del PORTD
#define DIR_MASK 0b11010100 

// Los pines PWM ya no necesitan declararse como variables 
// enteras porque los atacaremos directo en su memoria:
// Pin 3 (PWMA) -> Controlado por OCR2B (Timer 2)
// Pin 5 (PWMB) -> Controlado por OCR0B (Timer 0)
// Pin 9 (Arma) -> Controlado por OCR1A (Timer 1)


// ----------------------------------------------------------
// 🧠 2. VARIABLES DEL SISTEMA 
// ----------------------------------------------------------
int pwmCarro = 150;     
int pwmArma = 0;        
char ultimoMov = 'F';   


// ----------------------------------------------------------
// ⚡ 3. INICIALIZACIÓN BARE-METAL
// ----------------------------------------------------------
void setup() {
  // 1. Configurar pines como salidas físicas (DDRD y DDRB)
  DDRD |= 0b11111100; // Pines 2 a 7 como salidas
  DDRB |= 0b00000010; // Pin 9 como salida

  // 2. CONECTAR LOS TIMERS AL HARDWARE FÍSICO (Bypass de analogWrite)
  // Al encender estos bits, el microcontrolador inyecta el PWM directo al pin.
  TCCR2A |= (1 << COM2B1); // Enlaza Timer 2 al Pin 3
  TCCR0A |= (1 << COM0B1); // Enlaza Timer 0 al Pin 5
  TCCR1A |= (1 << COM1A1); // Enlaza Timer 1 al Pin 9

  Serial.begin(9600); 
  Serial.setTimeout(5); // Lectura serial no bloqueante

  frenar();
  apagarArma();
}


// ----------------------------------------------------------
// 📡 4. CEREBRO PRINCIPAL (Lectura Rápida)
// ----------------------------------------------------------
void loop() {
  if (Serial.available() > 0) {
    char comando = Serial.read();

    switch (comando) {
      case 'A': ultimoMov = 'A'; avanzar();       break;
      case 'B': ultimoMov = 'B'; retroceder();    break;
      case 'I': ultimoMov = 'I'; giroIzquierda(); break;
      case 'D': ultimoMov = 'D'; giroDerecha();   break;
      case 'F': ultimoMov = 'F'; frenar();        break;

      case 'V': 
        pwmCarro = constrain(map(Serial.parseInt(), 0, 100, 0, 255), 0, 255);
        refrescarMovimiento();
        break;

      case 'S':
        pwmArma = constrain(map(Serial.parseInt(), 0, 100, 0, 255), 0, 255);
        break;

      case 'W':
        if (Serial.parseInt() == 1) activarArma();
        else apagarArma();
        break;
    }
  }
}


// ----------------------------------------------------------
// 🏎 5. MOTOR FÍSICO (1 Ciclo de Reloj por instrucción)
// ----------------------------------------------------------

void avanzar() {
  PORTD &= ~DIR_MASK;       
  PORTD |= 0b10010000;      // HIGH en AIN1(D4) y BIN1(D7)
  OCR2B = pwmCarro;         // Inyecta velocidad al Pin 3 al instante
  OCR0B = pwmCarro;         // Inyecta velocidad al Pin 5 al instante
}

void retroceder() {
  PORTD &= ~DIR_MASK;       
  PORTD |= 0b01000100;      // HIGH en AIN2(D2) y BIN2(D6)
  OCR2B = pwmCarro;
  OCR0B = pwmCarro;
}

void giroIzquierda() {
  PORTD &= ~DIR_MASK;       
  PORTD |= 0b10000100;      // HIGH en AIN2(D2) y BIN1(D7)
  OCR2B = pwmCarro;
  OCR0B = pwmCarro;
}

void giroDerecha() {
  PORTD &= ~DIR_MASK;       
  PORTD |= 0b01010000;      // HIGH en AIN1(D4) y BIN2(D6)
  OCR2B = pwmCarro;
  OCR0B = pwmCarro;
}

void frenar() {
  PORTD &= ~DIR_MASK;       
  OCR2B = 0;                // Corta la energía al Timer 2
  OCR0B = 0;                // Corta la energía al Timer 0
}

void refrescarMovimiento() {
  if (ultimoMov == 'A') avanzar();
  else if (ultimoMov == 'B') retroceder();
  else if (ultimoMov == 'I') giroIzquierda();
  else if (ultimoMov == 'D') giroDerecha();
}

void activarArma() {
  OCR1A = pwmArma;          // Inyecta velocidad al Pin 9 al instante
}

void apagarArma() {
  OCR1A = 0;                // Corta la energía al Timer 1
}
