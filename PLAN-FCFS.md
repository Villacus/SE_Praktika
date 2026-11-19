# Plan de implementación: FCFS

## Objetivo

Dar comportamiento real al Scheduler/Dispatcher implementando únicamente la política FCFS (First Come, First Served), manteniendo el modelo de hilos existente.

## Pasos

1. **Configuración**
   - Aceptar `-policy fcfs`.
   - Rechazar políticas distintas de `fcfs` con un error claro.
   - Mantener `fcfs` como valor predeterminado.

2. **Datos del proceso**
   - Añadir al PCB el tiempo de llegada para dejar explícito el orden FCFS.
   - Inicializarlo al crear cada proceso.

3. **Scheduler**
   - Seleccionar siempre el proceso READY que más tiempo lleva esperando.
   - Mantener la selección separada de la ejecución.
   - No expulsar procesos: FCFS es no expulsivo.

4. **Dispatcher**
   - Liberar los HW-threads cuyos procesos hayan terminado.
   - Mientras haya procesos READY y HW-threads libres, asignar procesos FCFS.
   - Cambiar el estado del proceso asignado a RUNNING.

5. **Clock y colas**
   - Reducir el TTL únicamente de procesos RUNNING.
   - Marcar como FINISHED y mover a `finishedQueue` cuando el TTL llegue a cero.
   - Mantener protegidos `Machine` y las colas con sus mutex.

6. **Verificación**
   - Compilar con `make` y `make full`.
   - Ejecutar una simulación corta con `-policy fcfs`.
   - Comprobar que se asignan varios procesos cuando hay varios HW-threads libres.
   - Ejecutar con AddressSanitizer y revisar `git diff --check`.

## Fuera de alcance

- SJF, Round Robin, prioridades, aging y MLFQ.
- Expulsión por quantum y cambios de contexto expulsivos.
- Contadores adicionales de hardware si no son necesarios para FCFS.
