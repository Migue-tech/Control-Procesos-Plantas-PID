# Control de Procesos: identificación y control PID de plantas de laboratorio

Laboratorios y proyecto de la asignatura Control de Procesos (Ingeniería Electrónica, Universidad del Quindío, 9.º semestre). Nota: 4,5 / 5,0. Trabajo en equipo.

## Qué se hizo

1. **Identificación** de una planta de laboratorio de flujo y temperatura con señal PRBS y la System Identification Toolbox de MATLAB. Ajustes obtenidos: 98,85 % (temperatura) y 93,26 % (flujo).
2. **Adquisición de datos** con una tarjeta de adquisición NI y calibración de cero y span.
3. **Sintonía de PID** con los métodos Ziegler-Nichols, Cohen-Coon, AMIGO, ITAE e IMC, simulados en Simulink y probados en la planta real.
4. **Planta de nivel propia de dos tanques**: bomba de 12 V, puente H, sensor ultrasónico HC-SR04 y Arduino. Se obtuvo la curva de reacción, un modelo de primer orden con retardo y un PID por Ziegler-Nichols con filtrado de la señal.

## Contenido

| Carpeta | Archivos |
| --- | --- |
| `informes/` | Informes de los laboratorios 1 a 4 y del control PID de las plantas construidas (PDF) |
| `planta-nivel/` | Procedimiento de la planta de dos tanques, prueba de retroalimentación y datos medidos (`.txt`) |
| `arduino/` | Sketches de la planta: `PIDtemp2`, `PIDtemp3`, `PIDWaterL`, `thermistor2` y `Unodistance` |

Los sketches usan las librerías PID (Brett Beauregard) y Ultrasonic, que no se incluyen: se instalan desde el Administrador de Bibliotecas del IDE de Arduino.

## Herramientas

MATLAB/Simulink, System Identification Toolbox, Arduino (C/C++), tarjeta de adquisición NI.
