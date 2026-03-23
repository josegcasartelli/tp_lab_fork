#ifndef NARGS
#define NARGS 4
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

void
ejecutar(char *comando, char *paquete[], int cantidad)
{
	char *args[NARGS + 2];
	args[0] = comando;
	for (int i = 0; i < cantidad; i++)
		args[i + 1] = paquete[i];
	args[cantidad + 1] = NULL;

	if (fork() == 0) {
		execvp(comando, args);
		fprintf(stderr, "error al ejecutar %s\n", comando);
		_exit(1);
	}
	wait(NULL);
}

int
main(int argc, char *argv[])
{
	if (argc != 2) {
		fprintf(stderr, "Uso: %s <comando>\n", argv[0]);
		return 1;
	}

	char *paquete[NARGS];
	int cantidad = 0;
	char *linea = NULL;
	size_t capacidad = 0;

	while (getline(&linea, &capacidad, stdin) != -1) {
		linea[strcspn(linea, "\n")] = '\0';
		paquete[cantidad++] = strdup(linea);

		if (cantidad == NARGS) {
			ejecutar(argv[1], paquete, cantidad);
			for (int i = 0; i < cantidad; i++)
				free(paquete[i]);
			cantidad = 0;
		}
	}

	if (cantidad > 0) {
		ejecutar(argv[1], paquete, cantidad);
		for (int i = 0; i < cantidad; i++)
			free(paquete[i]);
	}

	free(linea);
	return 0;
}