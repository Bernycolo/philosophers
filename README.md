# Philosophers

> 🇪🇸 [Versión en castellano](#-castellano) | 🇬🇧 [English version](#-english)

---

## 🇪🇸 Castellano

_Este proyecto ha sido creado como parte del currículo de 42 por **bconejo-**_

**Índice**
1. [Descripción](#descripción)
2. [Objetivos](#objetivos)
3. [Cómo funciona](#cómo-funciona)
4. [Instrucciones](#instrucciones)
5. [Recursos](#recursos)

Proyecto en C que implementa el clásico Problema de la Cena de los Filósofos utilizando multihilo (*multithreading*) y *mutexes* para sincronizar a los filósofos y evitar interbloqueos (*deadlocks*).

### Descripción
[⬆️ Volver al índice](#-castellano)

El Problema de la Cena de los Filósofos es un problema clásico de sincronización propuesto por Edsger Dijkstra en 1965. Simula un escenario donde los filósofos se sientan alrededor de una mesa, alternando entre pensar y comer. Cada filósofo necesita dos tenedores para comer, pero solo hay un tenedor disponible entre cada par de filósofos adyacentes. El reto consiste en diseñar un protocolo que evite el interbloqueo (*deadlock*) y la inanición (*starvation*), permitiendo a los filósofos comer y pensar.

Este proyecto implementa una solución mediante hilos POSIX (*pthreads*) y *mutexes* para garantizar una sincronización adecuada y simular escenarios con tiempos realistas.

### Objetivos
[⬆️ Volver al índice](#-castellano)

- Crear y gestionar múltiples hilos de filósofos.
- Implementar la sincronización de los tenedores mediante *mutexes* para evitar condiciones de carrera (*race conditions*).
- Detectar y prevenir situaciones de interbloqueo (*deadlock*).
- Monitorizar los estados de los filósofos (pensando, comiendo, durmiendo).
- Detectar condiciones de muerte y detener la ejecución cuando un filósofo muere de inanición.
- Llevar el conteo de comidas cuando se especifica un límite.
- Gestionar tiempos precisos para lograr una simulación realista.
- Liberar correctamente todos los recursos asignados.
- Evitar fugas de memoria (*memory leaks*) tanto en la ejecución normal como en casos de error.

#### Estructura del Proyecto

```text
/
└── free_mem.c                # Limpieza de memoria y liberación de recursos
├── init.c                    # Inicialización de la configuración y de los hilos de filósofos
├── Makefile                  # Compila el ejecutable philosophers
├── parse_in.c                # Parseo y validación de argumentos
├── philo_master.c            # Hilo monitor para detección de muertes y comprobación de estados
├── philo.c                   # Punto de entrada del programa
├── philo.h                   # Cabecera principal, estructuras, mutexes y prototipos de funciones
├── routine.c                 # Rutina del filósofo (ciclo de comer, pensar y dormir)
├── utils.c                   # Funciones de utilidad para gestión de tiempo y mensajes
```

### Cómo Funciona
[⬆️ Volver al índice](#-castellano)

El programa lanza `n` hilos de filósofos y crea `n` *mutexes* que representan los tenedores.

Cada filósofo realiza repetidamente las siguientes acciones:

- Intenta coger los tenedores izquierdo y derecho (*mutexes*).
- Come durante `time_to_eat` milisegundos.
- Suelta los tenedores.
- Duerme durante `time_to_sleep` milisegundos.
- Piensa.

Un hilo maestro independiente (`philo_master`) comprueba continuamente:

- Si algún filósofo no ha comido dentro del límite de `time_to_die` milisegundos y lo marca como muerto.
- Si todos los filósofos han alcanzado el número opcional de comidas (`must_eat`).
- Toda la impresión por salida estándar se serializa con un `mutex_print` para evitar que los mensajes se mezclen.
- El acceso al estado compartido (como `dead_flag` y `last_meal`) está protegido por los *mutexes* correspondientes.

**Parámetros de Entrada**

El programa acepta argumentos por línea de comandos en el siguiente orden:

- `number_of_philosophers` (int) - número de filósofos (y de tenedores).
- `time_to_die` (ms) - tiempo en milisegundos que un filósofo puede pasar sin comer antes de morir.
- `time_to_eat` (ms) - tiempo en milisegundos que tarda un filósofo en comer.
- `time_to_sleep` (ms) - tiempo en milisegundos que pasa un filósofo durmiendo.
- `number_of_times_each_philosopher_must_eat` (int, opcional) - si se especifica, la simulación termina cuando cada filósofo ha comido esta cantidad de veces.

**Ejemplos de ejecuciones válidas:**

```bash
./philo 5 800 200 200
./philo 4 410 200 200 7
```

**Estrategia de Sincronización**

Cada tenedor es un `pthread_mutex_t` dentro de un array de tenedores.

Los *mutexes* `mutex_dead`, `mutex_last_meal` y `mutex_print` protegen las banderas compartidas y la impresión en pantalla.

Los filósofos adquieren los tenedores en un orden consistente y los sueltan tras comer para reducir el riesgo de interbloqueo (*deadlock*).

El hilo maestro comprueba de forma atómica las marcas de tiempo y actualiza `dead_flag` para detener la simulación en cuanto se detecta una muerte.

Se implementa una espera precisa (*precise sleeping*) para permitir comprobaciones oportunas de muerte durante los ciclos de sueño.

**Gestión de Memoria y Limpieza**

- Toda la memoria asignada dinámicamente (array de filósofos, array de tenedores) se libera al finalizar.
- Todos los *mutexes* se destruyen antes de salir del programa.
- Se hace `join` de los hilos cuando corresponde para asegurar un cierre ordenado.
- Las rutas de error realizan la limpieza de recursos antes de retornar para evitar fugas de memoria.
- Las funciones auxiliares de limpieza están implementadas en `free_mem.c`.

### Instrucciones
[⬆️ Volver al índice](#-castellano)

#### Compilación

**Requisitos:**

- Compilador de C
- `make`
- Entorno POSIX con soporte para `pthread` (Linux, macOS, BSD)

Para compilar el proyecto, ejecuta:

```bash
make
```

Esto genera el ejecutable `philo`.

**Reglas disponibles en el Makefile:**

- `make` o `make all` - compila el ejecutable
- `make clean` - elimina el directorio de archivos objeto
- `make fclean` - elimina el directorio de archivos objeto y el ejecutable
- `make re` - elimina el directorio de archivos objeto y el ejecutable y vuelve a compilar

#### Uso

**Ejecutar la simulación:**

<u>Ejemplos:</u>

La salida consta de eventos con marca de tiempo (milisegundos desde el inicio) y el ID del filósofo.

<u>Los mensajes pueden incluir:</u>

```text
has taken a fork
is eating
is sleeping
is thinking
died
```

**Comportamiento Esperado**

- Acceso correctamente sincronizado a los tenedores (ningún par de filósofos come usando el mismo tenedor simultáneamente).
- El hilo maestro detecta e imprime la muerte inmediatamente cuando se cumplen las condiciones.
- Si se proporciona `must_eat`, el programa finaliza limpiamente una vez que todos los filósofos han comido el número de veces requerido.
- Sin fugas de memoria (*memory leaks*) ni *mutexes* sin destruir al finalizar el programa.

**Valgrind**

Para compilar el proyecto con símbolos de depuración para Valgrind, usa:

- `make re CFLAGS="-Wall -Werror -Wextra -g -O0"`

Para comprobar fugas de memoria:

- `valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./philo 5 800 200 20`

Para comprobar condiciones de carrera en Linux, usa Helgrind:

```bash
valgrind --tool=helgrind ./philo 4 800 200 200
```

También puedes probar DRD:

```bash
valgrind --tool=drd ./philo 4 800 200 200
```

### Recursos
[⬆️ Volver al índice](#-castellano)

- [Dining Philosophers Problem](https://en.wikipedia.org/wiki/Dining_philosophers_problem)
- [POSIX Threads Programming](https://pubs.opengroup.org/onlinepubs/9699919799/)
- [Documentación de pthread_mutex](https://man7.org/linux/man-pages/man3/pthread_mutex_lock.3.html)
- [gettimeofday y primitivas de tiempo](https://man7.org/linux/man-pages/man2/gettimeofday.2.html)
- [Procesamiento concurrente (hilos y mutex) de una mesa - UC3M](https://www.it.uc3m.es/pbasanta/asng/course_notes/c_threads_activities_multi_thread_loop_mutex_es.html)
- [Tester creado por _dantonik_](https://github.com/dantonik/42-philosophers-tester)

#### Uso de IA

Se utilizó IA como apoyo para:

- comprender mejor cómo planificar el proyecto y organizar sus componentes principales antes de la implementación.
- ayudar con la redacción y revisión de la documentación.

#### Autor

bconejo- (42 Málaga)

---

## 🇬🇧 English
[⬆️ Back to Top](#philosophers)

_This project has been created as part of the 42 curriculum by **bconejo-**_

**Table of Contents**
1. [Description](#description)
2. [Objectives](#objectives)
3. [How it works](#how-it-works)
4. [Instructions](#instructions)
5. [Resources](#resources)

C project that implements the classic Dining Philosophers Problem using multithreading and mutexes to synchronize the philosophers and prevent deadlocks.

## Description
[⬆️ Back to Top](#-english)

The Dining Philosophers Problem is a classic synchronization problem proposed by Edsger Dijkstra in 1965. It simulates a scenario where philosophers sit at a table, alternating between thinking and eating. Each philosopher needs two forks to eat, but only one fork is available between each pair of adjacent philosophers. The challenge is to design a protocol that prevents deadlock and starvation while allowing philosophers to eat and think.

This project implements a solution using POSIX threads (pthreads) and mutexes to ensure proper synchronization and simulate realistic timing scenarios.

## Objectives
[⬆️ Back to Top](#-english)

- Create and manage multiple philosopher threads.
- Implement fork synchronization using mutexes to prevent race conditions.
- Detect and prevent deadlock situations.
- Monitor philosopher states (thinking, eating, sleeping).
- Detect death conditions and stop execution when a philosopher starves.
- Track meal counts when a limit is specified.
- Manage precise timing for realistic simulation.
- Free all allocated resources correctly.
- Avoid memory leaks on both success and error paths.

### Project Structure

```text
/
└── free_mem.c                # Memory cleanup and resource deallocation
├── init.c                    # Initialization of config and philosopher threads
├── Makefile                  # Compiles the philosophers executable
├── parse_in.c                # Argument parsing and validation
├── philo_master.c            # Monitor thread for death detection and state checking
├── philo.c                   # Program entry point
├── philo.h                   # Main header, structs, mutexes, and function prototypes
├── routine.c                 # Philosopher routine (eat, think, sleep cycle)
├── utils.c                   # Utility functions for timing and messaging
```

### How It Works
[⬆️ Back to Top](#-english)

The program spawns n philosopher threads and creates n mutexes representing forks.

Each philosopher repeatedly:

- Attempts to pick up the left and right forks (mutexes).
- Eats for time_to_eat milliseconds.
- Releases the forks.
- Sleeps for time_to_sleep milliseconds.
- Thinks.

A separate master thread (philo_master) continuously checks:

- If any philosopher has not eaten within time_to_die milliseconds and marks them as dead.
- If the optional must_eat count is reached by all philosophers.
- All output printing is serialized with a mutex_print to avoid mixed messages.
- Access to shared state (like dead_flag and last_meal) is protected by appropriate mutexes.

**Input Parameters**

The program accepts command-line arguments in this order:

- number_of_philosophers (int) - number of philosophers (and forks).
- time_to_die (ms) - time in milliseconds that a philosopher may go without eating before dying.
- time_to_eat (ms) - time in milliseconds a philosopher spends eating.
- time_to_sleep (ms) - time in milliseconds a philosopher spends sleeping.
- number_of_times_each_philosopher_must_eat (int, optional) - if specified, the simulation ends when each philosopher has eaten this many times.

**Example valid invocations:**

```
./philo 5 800 200 200
./philo 4 410 200 200 7
```

**Synchronization Strategy**

Each fork is a pthread_mutex_t in an array of forks.

A mutex_dead, mutex_last_meal, and mutex_print protect shared flags and printing.

Philosophers acquire forks in a consistent order and release them after eating to reduce the risk of deadlock.

The master thread atomically checks timestamps and updates dead_flag to stop the simulation once a death is detected.

Precise sleeping is implemented to allow timely checks for death during sleep cycles.

**Memory Management and Cleanup**

- All dynamically allocated memory (philosopher array, forks array) is freed on termination.
- All mutexes are destroyed before program exit.
- Threads are joined where appropriate to ensure graceful shutdown.
- Error paths perform cleanup before returning to avoid leaks.
- Cleanup helpers are implemented in free_mem.c.

## Instructions
[⬆️ Back to Top](#-english)

### Compilation

**Requirements:**

- C compiler
- make
- POSIX environment with pthread support (Linux, macOS, BSD)

To compile the project, run:

```make```

This produces the philo executable.

**Available Makefile targets:**

- ```make or make all``` - build the executable
- ```make clean``` - remove object directory
- ```make fclean``` - remove object directory and executable
- ```make re``` - remove object directory and executable and build the executable

### Usage

**Run the simulation:**

<u>Examples:</u>

Output consists of timestamped events (milliseconds since start) and philosopher IDs.

<u>Messages may include:</u>>

```text
has taken a fork
is eating
is sleeping
is thinking
died
```

**Expected Behavior**

- Properly synchronized access to forks (no two philosophers eat using the same fork simultaneously).
- Master thread detects and prints death immediately when conditions are met.
- If must_eat is provided, the program exits cleanly once all philosophers have eaten the required number of times.
- No memory leaks or dangling mutexes at program exit.

**Valgrind**

To compile the project with debug symbols for Valgrind, use:

- ```make re CFLAGS="-Wall -Werror -Wextra -g -O0"```

To check memory leaks:

- ```valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./philo 5 800 200 20```

To check race conditions on Linux, use Helgrind:

```valgrind --tool=helgrind ./philo 4 800 200 200```

You can also try DRD:

```valgrind --tool=drd ./philo 4 800 200 200```

## Resources
[⬆️ Back to Top](#-english)

- [Dining Philosophers Problem](https://en.wikipedia.org/wiki/Dining_philosophers_problem)
- [POSIX Threads Programming](https://pubs.opengroup.org/onlinepubs/9699919799/)
- [pthread_mutex documentation](https://man7.org/linux/man-pages/man3/pthread_mutex_lock.3.html)
- [gettimeofday and timing primitives](https://man7.org/linux/man-pages/man2/gettimeofday.2.html)
- [Concurrent processing (threads and mutex) of a table - UCM3](https://www.it.uc3m.es/pbasanta/asng/course_notes/c_threads_activities_multi_thread_loop_mutex_es.html)
- [Tester created by _dantonik_ ](https://github.com/dantonik/42-philosophers-tester)

### Use of AI

AI was used as support for:

- to better understand how to plan the project and organize its main components before implementation.
- was also used to help with documentation wording and review.

### Author

bconejo- (42 Málaga)
