_Este proyecto ha sido creado como parte del currículo de 42 por aluzardo._

## Descripción

**get_next_line** es una función escrita en C que permite leer una línea completa desde un file descriptor (descriptor de archivo). El propósito principal del proyecto es aprender a manejar variables estáticas y la asignación dinámica de memoria mediante buffers de tamaño variable, garantizando que no existan fugas de memoria al leer archivos grandes o flujos de datos continuos.

## Instrucciones

### Requisitos

- Un compilador de C (como `gcc` o `clang`).
- Las librerías estándar de C.

### Compilación y Uso

Dado que la función depende de un tamaño de buffer configurable en tiempo de compilación (`BUFFER_SIZE`), debes compilar el proyecto definiendo esta macro. Por ejemplo, con un tamaño de buffer de 42:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c get_next_line.h -o programa
```

Si deseas utilizar la versión bonus, que soporta la lectura de múltiples archivos simultáneamente sin perder el hilo de ninguno:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c get_next_line_bonus.h -o programa_bonus
```

### Integración en el código

Para integrar la función en tu código principal, incluye su cabecera y llama a la función en un bucle:

```c
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int main(void)
{
	int fd = open("archivo.txt", O_RDONLY);
	char *line;

	if (fd < 0)
		return (1);
	while ((line = get_next_line(fd)) != NULL)
	{
		printf("%s", line);
		free(line); // IMPORTANTE
	}
	close(fd);
	return (0);
}
```

## Algoritmo Seleccionado y Justificación

El algoritmo implementado se apoya en un búfer de tamaño `BUFFER_SIZE` y una variable estática (`stash`) para acumular y retener el texto que se va leyendo.

### Funcionamiento detallado:

1. **Lectura**: Se leen bloques de datos del descriptor de archivo utilizando `read()`. Cada bloque se concatena a la variable estática `stash`.
2. **Búsqueda del salto de línea**: Se recorre el acumulador (`stash`) buscando un salto de línea (`\n`). Si se encuentra, o si el archivo llega a su fin (EOF), detenemos el bucle de lectura.
3. **Extracción y limpieza**:
   - Extraemos los caracteres desde el inicio de `stash` hasta el primer `\n` (incluido) y los movemos a una nueva cadena de texto que será devuelta.
   - El resto de la información sobrante en el `stash` se desplaza al inicio del puntero para que sirva de punto de partida en la siguiente llamada a la función.
4. **Control de errores**: Si la función `read()` devuelve un error (valor negativo) o el acumulador queda vacío tras alcanzar el final del archivo, liberamos toda la memoria restante para evitar leaks y devolvemos `NULL`.

### Justificación:

Este diseño de búfer estático con reubicación de memoria es ideal porque:

- Evita almacenar todo el archivo en la memoria del sistema (RAM), algo inviable para archivos pesados.
- Controla flujos dinámicos sin importar la longitud de las líneas o el tamaño del búfer.
- Utiliza funciones auxiliares muy optimizadas de bajo nivel (`ft_memmove`, `ft_strcat`, `ft_strdup`) para minimizar la sobrecarga de copia de caracteres.

En la versión **bonus**, la variable estática pasa a ser un array de punteros (`static char *stash[FD_SIZE]`). Esto permite indexar el estado de lectura de múltiples file descriptors de manera independiente, logrando que las lecturas intercaladas funcionen perfectamente sin interferir entre sí.

## Recursos

- [Manual de read(2) en Linux](https://man7.org/linux/man-pages/man2/read.2.html): Información detallada sobre el comportamiento del sistema al leer descriptors.
- [Explicación de static variables en C](https://www.geeksforgeeks.org/static-variables-in-c/): Conceptos clave sobre el ciclo de vida y alcance de estas variables en C.
- [Valgrind](https://valgrind.org/): Herramienta utilizada para depurar la memoria y verificar que no existan fugas (_leaks_).

### Uso de Inteligencia Artificial

Para este proyecto se utilizó un asistente de Inteligencia Artificial con los siguientes fines:

- Diseñar casos de prueba específicos para comprobar el comportamiento del buffer y descartar pérdidas de memoria con herramientas como Valgrind.
- Análisis de conceptos como: variables estáticas, heap y stack
