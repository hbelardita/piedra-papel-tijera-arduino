# Piedra, Papel o Tijera con Arduino

Proyecto interactivo para prototipado educativo en Tinkercad o físico, donde jugás contra el Arduino. El sistema detecta presencia a través de un sensor ultrasónico, elige una jugada al azar y levanta el servomotor correspondiente.

## Componentes

*   **1 x Arduino Uno R3** (o placa compatible)
*   **1 x Sensor ultrasónico HC-SR04**
*   **3 x Servomotores SG90** (microservos de 9g)
*   **1 x Protoboard** (Placa de pruebas)
*   **Cables de conexión (jumpers)**

## Conexiones Eléctricas

| Componente | Pin del Componente | Pin del Arduino / Protoboard |
| :--- | :--- | :--- |
| **Sensor HC-SR04** | VCC | Protoboard Canal Positivo (+) |
| | GND | Protoboard Canal Negativo (-) |
| | Trig (Disparador) | **Pin D9** |
| | Echo (Eco) | **Pin D10** |
| **Servo Piedra** | VCC (Rojo) | Protoboard Canal Positivo (+) |
| | GND (Marrón/Negro) | Protoboard Canal Negativo (-) |
| | Señal (Naranja) | **Pin D3** (PWM) |
| **Servo Papel** | VCC (Rojo) | Protoboard Canal Positivo (+) |
| | GND (Marrón/Negro) | Protoboard Canal Negativo (-) |
| | Señal (Naranja) | **Pin D5** (PWM) |
| **Servo Tijera** | VCC (Rojo) | Protoboard Canal Positivo (+) |
| | GND (Marrón/Negro) | Protoboard Canal Negativo (-) |
| | Señal (Naranja) | **Pin D6** (PWM) |
| **Alimentación** | 5V | Protoboard Canal Positivo (+) |
| | GND | Protoboard Canal Negativo (-) |

> [!WARNING]
> En un montaje físico real, **no alimentes los 3 servos directamente desde el pin 5V de Arduino**. Su consumo de corriente al activarse juntos o en condiciones de carga puede provocar caídas de tensión (brownouts) que resetean la placa. Usá una fuente externa de 5V y uní su masa (GND) a la del Arduino.

## Funcionamiento del Código

1.  **Lectura del Sensor**: El `loop()` consulta periódicamente la distancia usando la biblioteca `NewPing`. Si no se detecta eco, se asume una distancia por encima del límite (999 cm).
2.  **Detección y Activación**: Cuando un objeto (la mano del jugador) se sitúa a menos de **50 cm**, se activa el algoritmo de decisión.
3.  **Selección Aleatoria**: Mediante `random(0, 3)` se elige una de tres opciones: 0 (Piedra), 1 (Papel) o 2 (Tijera).
4.  **Movimiento de Servos**:
    *   El servo de la opción elegida rota a $90^\circ$ ("levantado").
    *   Los otros dos servos rotan o permanecen en $0^\circ$ ("abajo").
5.  **Filtro Antirrebote y Retorno**:
    *   Se sostiene la jugada durante **3 segundos** para que sea visible.
    *   Todos los servos retornan a $0^\circ$.
    *   Se aplica un retardo de **1 segundo** adicional antes de volver a leer el sensor para evitar activaciones consecutivas accidentales.

## Diagrama de Conexión en Tinkercad

Para armar el circuito en la interfaz de simulación de Tinkercad:

1.  **Alimentación Principal**:
    *   Conectá el pin **5V** del Arduino al riel de alimentación positivo (`+`) de la protoboard.
    *   Conectá el pin **GND** del Arduino al riel de alimentación negativo (`-`) de la protoboard.
2.  **Sensor de Distancia (HC-SR04)**:
    *   Llevá el pin **VCC** (borde izquierdo del sensor) al riel positivo `+`.
    *   Llevá el pin **GND** (borde derecho del sensor) al riel negativo `-`.
    *   Conectá el pin **TRIG** al pin digital **9** del Arduino.
    *   Conectá el pin **ECHO** al pin digital **10** del Arduino.
3.  **Servomotores**:
    *   Conectá los cables de alimentación de los tres servos (generalmente cable rojo para potencia y cable marrón/negro para tierra) en paralelo a los rieles positivo (`+`) y negativo (`-`) de la protoboard, respectivamente.
    *   Conectá el cable de señal (naranja o amarillo) del **Servo de Piedra** al pin digital **3** del Arduino.
    *   Conectá el cable de señal (naranja o amarillo) del **Servo de Papel** al pin digital **5** del Arduino.
    *   Conectá el cable de señal (naranja o amarillo) del **Servo de Tijera** al pin digital **6** del Arduino.

## Diseño del Gabinete (Caja de Cartón)

Para contener toda la electrónica de forma prolija y funcional, se recomienda diseñar la caja con las siguientes especificaciones físicas:

### Dimensiones Recomendadas
*   **Base y Tapa**: 2 piezas de **$20 \times 12\text{ cm}$**
*   **Laterales (Largo)**: 2 piezas de **$20 \times 7\text{ cm}$**
*   **Bordes (Ancho/Frente/Fondo)**: 2 piezas de **$12 \times 7\text{ cm}$**

### Justificación Técnica de las Medidas
1.  **Altura de Seguridad ($7\text{ cm}$)**:
    *   El Arduino Uno mide aproximadamente $1.3\text{ cm}$ de alto.
    *   Al conectar cables jumper comunes, la cabeza plástica rígida sobresale unos $2.5\text{ cm}$ antes de poder curvarse.
    *   Si usás una altura menor (como $4\text{ cm}$), la tapa aplastará el cableado contra la placa, doblando los pines y provocando **falsos contactos** mecánicos que harán fallar el sistema.
2.  **Distribución de Servos ($20\text{ cm}$ de largo)**:
    *   Los tres servos SG90 miden casi $2.3\text{ cm}$ de largo cada uno.
    *   Con $20\text{ cm}$ de longitud total, tenés margen de sobra para alinearlos en la tapa con un espaciado de unos $4\text{ cm}$ entre ejes. Esto evita que las figuras de cartón (Piedra, Papel o Tijera) choquen entre sí o se enreden con el cableado interno al levantarse por las ranuras de la tapa.
3.  **Comodidad del cableado ($12\text{ cm}$ de ancho)**:
    *   Permite alojar el Arduino Uno ($6.9 \times 5.3\text{ cm}$) y una protoboard pequeña lado a lado de forma holgada, dejando espacio para enrutar los cables sin tensionarlos.

## Plantilla de Manos para Recortar

Para los brazos de los servomotores, podés imprimir y recortar la siguiente plantilla diseñada para adherir sobre las tiras de cartón de $1\text{ cm} \times 11\text{ cm}$:

![Plantilla de Piedra, Papel o Tijera](./juego_manos_recortables.png)
