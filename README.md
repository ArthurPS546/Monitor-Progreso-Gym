# Monitor de Progreso en el Gimnasio (PGym)

Aplicación de consola desarrollada en C/C++ para registrar entrenamientos de fuerza, calcular métricas de rendimiento y proyectar futuros récords personales (PR) a partir del historial guardado.

## Características principales

* **Registro de sesiones:** Captura ejercicios (predefinidos o personalizados), series, repeticiones y peso levantado en kilogramos, con validación de entradas y opción de cancelar en cualquier paso.
* **Cálculo automático de métricas:**
  * **Volumen total:** Tonelaje acumulado por ejercicio (Peso × Repeticiones).
  * **1RM Estimado:** Cálculo de repetición máxima teórica mediante la fórmula de Epley.
* **Persistencia de datos en archivo:** Almacena, consulta y reinicia el historial de entrenamientos de forma automática en el archivo local `historial_gym.txt`.
* **Predicción de PR:** Analiza el historial de un ejercicio específico y aplica regresión lineal simple (mínimos cuadrados) para proyectar el peso máximo estimado a futuro.

## Conceptos técnicos implementados

* **Modularización:** División de la lógica en funciones independientes para captura de datos, validación de buffers, cálculos matemáticos y manejo de archivos.
* **Apuntadores y memoria dinámica:** Asignación y liberación dinámica de memoria (`malloc` y `free`) para estructuras anidadas (`Ejercicio` y `Serie`) y arreglos de análisis histórico, además de paso de estructuras por referencia (`Ejercicio*`).
* **Manejo de archivos (`FILE*`):** Lectura y escritura secuencial en disco mediante `fopen`, `fprintf`, `fscanf` y `fclose`.

## Compilación y ejecución

1. Clona este repositorio o descarga el archivo `PGym.cpp`.
2. Compila el código desde la terminal:
   ```bash
   g++ PGym.cpp -o PGym
