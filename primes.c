#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int
leer_entero(int fd, int *valor)
{
	return read(fd, valor, sizeof(*valor));
}

void
escribir_entero(int fd, int valor)
{
	if (write(fd, &valor, sizeof(valor)) < 0)
		return;
}

void
filtrar(int izq)
{
	int primo;
	if (leer_entero(izq, &primo) <= 0) {
		close(izq);
		return;
	}

	printf("primo %d\n", primo);
	fflush(stdout);

	int derecha[2];
	if (pipe(derecha) < 0) {
		close(izq);
		return;
	}

	if (fork() == 0) {
		close(derecha[1]);
		close(izq);
		filtrar(derecha[0]);
		_exit(0);
	}

	close(derecha[0]);
	int numero;
	while (leer_entero(izq, &numero) > 0)
		if (numero % primo != 0)
			escribir_entero(derecha[1], numero);

	close(izq);
	close(derecha[1]);
	wait(NULL);
}

int
main(int argc, char *argv[])
{
	if (argc != 2) {
		fprintf(stderr, "Uso: %s <n>\n", argv[0]);
		return 1;
	}

	int limite = atoi(argv[1]);
	if (limite < 2) {
		fprintf(stderr, "n debe ser >= 2\n");
		return 1;
	}

	int canal[2];
	if (pipe(canal) < 0)
		return 1;

	if (fork() == 0) {
		close(canal[1]);
		filtrar(canal[0]);
		_exit(0);
	}

	close(canal[0]);
	for (int numero = 2; numero <= limite; numero++)
		escribir_entero(canal[1], numero);

	close(canal[1]);
	wait(NULL);
	return 0;
}