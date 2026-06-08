# 🤖 Universal Sumobot Firmware

¡Bienvenido al repositorio oficial de firmware para el **Universal Sumobot Controller**! 📱🏁

Este repositorio contiene las plantillas de código para Arduino diseñadas específicamente para funcionar en perfecta sincronía con nuestra aplicación móvil de control Bluetooth. Ya sea que estés construyendo tu primer chasis o compitiendo en ligas mayores de robótica con manipulación a nivel de silicio, aquí encontrarás la plantilla ideal.

---

## 📂 Versiones del Código

Hemos dividido el código en tres niveles de ingeniería para adaptarse a las necesidades de tu robot:

### 1. RC Básico (`RC_Basico.ino`)
Ideal para principiantes y robots de combate estándar.
* **Características:** Uso de funciones nativas de Arduino (`digitalWrite`, `analogWrite`).
* **Incluye:** Control de tracción diferencial y módulo de Arma Activa (Spinner) con control de velocidad independiente.
* **Fácil de leer:** Estructura limpia y fácil de entender.

### 2. RC Pro - Alto Rendimiento (`RC_Pro.ino`)
Para competidores que necesitan reaccionar en milisegundos.
* **Características:** Manipulación directa de puertos (`PORTD`).
* **Incluye:** Módulo de Arma Activa.
* **Ventaja:** Escribe los voltajes direccionales en 1 solo ciclo de reloj, eliminando el retraso lógico de las funciones estándar. Lectura Serial no bloqueante (`setTimeout(5)`).

### 3. RC Puro Extremo (`RC_Puro_Extremo.ino`)
El límite absoluto del hardware. Diseñado para robots **Minisumo** puros (sin arma) que solo necesitan empujar con la máxima velocidad de reacción posible.
* **Características:** *Bare-Metal puro*. Cero funciones de Arduino para movimiento.
* **Ventaja:** Enlaza directamente los **Timers de Hardware** del ATmega328P a los pines físicos. El microcontrolador inyecta el PWM automáticamente, liberando el 100% del procesador para escuchar el módulo Bluetooth.

---

## 🔌 Diagrama de Conexiones (Pinout Estándar)

Todas las plantillas utilizan el siguiente mapeo optimizado (compatible con Drivers L298N, TB6612FNG, MX1508, etc.):

| Componente | Función | Pin Arduino | Registro |
| :--- | :--- | :--- | :--- |
| **Motor A (Izq)** | Dirección 1 (AIN1) | `D4` | PORTD |
| **Motor A (Izq)** | Dirección 2 (AIN2) | `D2` | PORTD |
| **Motor A (Izq)** | Velocidad (PWMA) | `D3` | Timer 2 (OCR2B) |
| **Motor B (Der)** | Dirección 1 (BIN1) | `D7` | PORTD |
| **Motor B (Der)** | Dirección 2 (BIN2) | `D6` | PORTD |
| **Motor B (Der)** | Velocidad (PWMB) | `D5` | Timer 0 (OCR0B) |
| **Arma (Opcional)**| Velocidad / Trigger | `D9` | Timer 1 (OCR1A) |
| **Bluetooth** | RXD (Al TX del HC-05) | `D0` o SoftSerial | USART |
| **Bluetooth** | TXD (Al RX del HC-05) | `D1` o SoftSerial | USART |

> ⚠️ **Nota Importante:** Recuerda desconectar los pines RX y TX del módulo Bluetooth al momento de cargar el código a tu placa Arduino para evitar errores de compilación.

---

## 🚀 ¿Cómo usar este código con la App?

1. Descarga el archivo `.ino` que mejor se adapte a tu robot.
2. Ábrelo en el IDE de Arduino y verifica que los baudios del `Serial.begin(9600);` coincidan con la configuración de tu módulo HC-05/BLE.
3. Carga el código a tu microcontrolador.
4. Abre la aplicación **Universal Sumobot Controller**, vincúlate a tu módulo y disfruta de un protocolo de comunicación sin colisiones (usando prefijos `V` para velocidad, `S` y `W` para el arma).

---
*Desarrollado con pasión por la Mecatrónica.* ⚙️
