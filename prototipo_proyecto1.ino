// =========================================================
// PROYECTO ECOSENS: Detección de Fugas de Gas Remota 
// Buzzer configurado para sonido intermitente.
// =========================================================

// --- LIBRERÍAS ---
#include <Wire.h> 
#include <LiquidCrystal_I2C.h> 

// --- Inicialización de la LCD ---
// USAMOS 0x27 (Dirección I2C) - 16 columnas, 2 filas
LiquidCrystal_I2C lcd(0x27, 16, 2); 

// --- Definición de Pines ---
const int PIN_SENSOR_GAS = A0;  // Sensor de gas (AO) conectado a A0
const int PIN_ALARMA = 13;      // Buzzer (alarma local) conectado a D13

// --- Parámetros de Alerta ---
const int UMBRAL_ALARMA = 400;  // Umbral crítico para activar la alerta.
int valorGasActual = 0;         
bool alertaActiva = false;      

// **********************************
// FUNCIÓN SETUP
// **********************************
void setup() {
  // Inicialización del Serial (Simula la comunicación Bluetooth remota)
  Serial.begin(9600); 
  Serial.println("--- Ecosens: Sistema ON ---");
  
  // Inicialización de la LCD
  lcd.init();
  lcd.begin(16, 2); // Línea crucial para inicializar en Tinkercad
  lcd.backlight(); 
  
  // Mensaje de Inicio
  lcd.print("Ecosens ON");
  lcd.setCursor(0, 1);
  lcd.print("Monitoreo OK");
  delay(1500);
  lcd.clear();

  // Configuración del pin de la alarma (Buzzer)
  pinMode(PIN_ALARMA, OUTPUT);
  digitalWrite(PIN_ALARMA, LOW); 
}

// **********************************
// FUNCIÓN LOOP (Bucle Principal)
// **********************************
void loop() {
  
  valorGasActual = analogRead(PIN_SENSOR_GAS); // 1. Leer el sensor
  
  // 2. Mostrar Lectura en LCD y Serial
  lcd.setCursor(0, 0); // Fila 1
  lcd.print("Gas: ");
  lcd.print(valorGasActual);
  lcd.print("       "); 
  
  // 3. Evaluación de la Fuga
  if (valorGasActual > UMBRAL_ALARMA) {
    
    // ===============================================
    // CAMBIO CLAVE: ALARMA INTERMITENTE
    // Creamos un ciclo de sonido corto
    // ===============================================
    digitalWrite(PIN_ALARMA, HIGH); // Buzzer: ON
    delay(200);                     // Suena por 200 ms
    digitalWrite(PIN_ALARMA, LOW);  // Buzzer: OFF (Se apagará en 200ms)
    delay(200);                     // Silencio por 200 ms
    // El 'loop' se repite y crea el patrón 'beep-pausa-beep-pausa'
    
    // Alerta Local en LCD
    lcd.setCursor(0, 1); 
    lcd.print("!!! FUGA GAS !!!");

    // Alerta Remota (Simulación Bluetooth)
    if (!alertaActiva) {
      String mensaje = "CRITICO! Fuga detectada. Lectura: " + String(valorGasActual);
      Serial.println(mensaje); 
      alertaActiva = true;     
    }
    
  } else {
    
    // -- Nivel Seguro --
    digitalWrite(PIN_ALARMA, LOW); // Asegura que el Buzzer esté apagado
    alertaActiva = false;
    
    // Estado Seguro en LCD
    lcd.setCursor(0, 1); 
    lcd.print("ESTADO: Seguro  "); 
    
    // Si está seguro, el delay debe ser más largo para no revisar tan rápido
    delay(500); 
  }
  
  // 4. Procesar Comandos Remotos ('S' para Solicitud de Estado)
  if (Serial.available()) {
    char comando = Serial.read(); 
    
    if (comando == 'S' || comando == 's') { 
      String estado = "ESTADO: Gas = " + String(valorGasActual);
      Serial.println(estado);
    }
  }
}