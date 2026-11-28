# Sistema-Riego-IA-Simbolica
Prototipo de riego inteligente mediante IA simbólica, basado en reglas y estados utilizando Arduino Uno.

# Sistema de Riego con Inteligencia Artificial Simbólica

Proyecto final de la asignatura de Inteligencia Artificial del Instituto Tecnológico de Ensenada, grupo 8SS.

## Descripción

Prototipo de riego inteligente desarrollado con Arduino Uno, utilizando un modelo de inteligencia artificial simbólica basado en reglas SI–ENTONCES y una máquina de estados finitos.

El sistema evalúa las condiciones de humedad del suelo y la disponibilidad de agua para autorizar o detener un ciclo de riego solicitado manualmente.

## Características

- Inicio manual mediante pulsador.
- Lectura del sensor de humedad.
- Detección de disponibilidad de agua.
- Detención automática por cambio de humedad.
- Protección por falta de agua.
- Límite máximo de riego de 10 segundos.
- Indicadores visuales y sonoros.
- Visualización de estados mediante el monitor serie.

## Componentes utilizados

- Arduino Uno.
- Sensor de humedad FC-28.
- Sensor de nivel flotador.
- Módulo relevador de 5 V.
- Bomba de agua de 3–6 V.
- Pulsador.
- Zumbador KY-012.
- LED rojo y verde.
- Resistencias de 330 Ω.
- Protoboard y cables de conexión.

## Conexiones

| Componente | Pin |
|---|---|
| Sensor de humedad | A0 |
| Flotador | D2 |
| Pulsador | D3 |
| Relevador | D7 |
| Zumbador | D8 |
| LED rojo | D9 |
| LED verde | D10 |

## Modelo de inteligencia artificial

El sistema utiliza reglas explícitas para transformar los hechos obtenidos mediante los sensores en decisiones.

No requiere entrenamiento estadístico ni un dataset de aprendizaje automático, debido a que las reglas y los parámetros se establecen manualmente.

## Instrucciones de ejecución

1. Descargar o clonar el repositorio.
2. Abrir `regadora/regadora.ino` en Arduino IDE.
3. Seleccionar la placa Arduino Uno.
4. Seleccionar el puerto correspondiente.
5. Compilar y cargar el programa.
6. Colocar el sensor en tierra seca antes de la calibración.
7. Abrir el monitor serie a 9600 baudios.
8. Presionar el pulsador para solicitar un ciclo de riego.

Realizar las primeras pruebas sin conectar la bomba, hasta verificar el funcionamiento del relevador y del flotador.

## Limitaciones

La humedad se interpreta mediante una referencia relativa y no representa un porcentaje real. Los umbrales fueron establecidos manualmente y requieren validación experimental adicional.

## Integrantes

- Alejandro León Lomelí.
- Silvia León Lomelí.
- Christofer Mijares Gómez.
