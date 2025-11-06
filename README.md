# 🚨 Ecosens: Sistema de Alarma y Monitoreo Remoto de Fugas de Gas 🏡

El proyecto **Ecosens** es un prototipo de seguridad doméstica diseñado para la detección temprana de fugas de Gas LP. Utiliza un sensor MQ-x para monitorear la calidad del aire y activa una doble alarma (local y remota) cuando se detecta una concentración de gas peligrosa.

Este proyecto fue desarrollado para simulación en **Tinkercad**, utilizando el Monitor Serial como sustituto del módulo Bluetooth.


#💡 Justificación (El Problema en México)

Este proyecto aborda una necesidad crítica de seguridad en México. De acuerdo con el CENAPRED, el **79.7% de los accidentes** con Gas LP registrados entre 2003 y 2021 ocurrieron en zonas urbanas, siendo la **fuga de gas (34.3% de los eventos)** la principal causa de estos siniestros. Ecosens proporciona una alerta temprana para mitigar el riesgo de explosiones e intoxicaciones, siendo especialmente relevante en áreas de alta densidad como la Ciudad de México y el Estado de México.


# 🛠️ Componentes Utilizados

| Componente | Función | Conexión Clave |
| :--- | :--- | :--- |
| **Arduino Uno R3** | Microcontrolador. | N/A |
| **Detector de Gas (MQ-x)** | Sensor de concentración de gas. | AO $\rightarrow$ **A0** |
| **LCD 16x2 con I2C** | Muestra el estado y las lecturas locales. | SDA $\rightarrow$ **A4**, SCL $\rightarrow$ **A5** |
| **Buzzer Piezoeléctrico** | Alarma sonora local (Intermitente). | Pin Positivo $\rightarrow$ **Digital 13** |
| **Resistencia de Carga** | Necesaria para la lectura estable del sensor MQ. | Valor recomendado: **4.7 kΩ a 10 kΩ** |
| *Simulación Remota* | *Monitor Serial* | *Simula la conexión Bluetooth (HC-05/06).* |




# Conexiones Críticas:

* **Sensor de Gas (MQ-x):** VCC $\rightarrow$ **5V**, GND $\rightarrow$ **GND**, **AO** $\rightarrow$ **A0**
* **LCD I2C:** VCC/GND $\rightarrow$ **5V/GND**, **SDA** $\rightarrow$ **A4**, **SCL** $\rightarrow$ **A5**
* **Alarma (Buzzer):** Positivo $\rightarrow$ **Digital 13**, Negativo $\rightarrow$ **GND**

---

## ⚙️ Funcionamiento y Lógica del Código

El sistema utiliza un umbral de seguridad y una bandera para la comunicación remota.

# Flujo de Operación:

1.  **Lectura:** El Arduino lee el valor de gas en A0 (escala **0-1023**).
2.  **Decisión:** El código compara la lectura con el umbral crítico: **`UMBRAL_ALARMA = 400`**.

| Condición | Lógica del Sistema | Alarma y Notificación |
| :--- | :--- | :--- |
| **Seguro** | `valorGasActual <= 400` | Buzzer **APAGADO**. LCD muestra **"ESTADO: Seguro"**. |
| **Alerta** | `valorGasActual > 400` | **Buzzer INTERMITENTE** (Patrón *beep-pausa*). LCD muestra **"!!! FUGA GAS !!!"**. Envío de alerta crítica por Serial (Bluetooth). |

# Control Remoto (Comandos)

Para solicitar el estado del sistema en cualquier momento, el usuario puede enviar el comando a través del Monitor Serial:

* **Comando:** **`S`** o **`s`**
* **Respuesta del Arduino:** Envía la lectura actual del sensor y el estado de la alarma.