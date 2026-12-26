#include <stdio.h>
#include <stdbool.h>
#include <ctype.h>
#include <stdlib.h>
#include <windows.h>
#include <string.h>

// CreateProcessA()	Crear un proceso hijo.
// WaitForSingleObject()	Esperar a que termine un proceso.
// Sleep()	Suspender temporalmente el hilo actual.
// CloseHandle()	Liberar los handles abiertos.
// GetExitCodeProcess()	Obtener el código de salida de un proceso.
// SetConsoleCursorPosition()	Cambiar la posición del cursor.
// SetConsoleMode()	Configurar el comportamiento de la consola.
// CreatePipe()	Crear un canal de comunicación entre procesos.
// SetConsoleCtrlHandler()	Gestionar eventos como Ctrl+C.

typedef struct {
    bool interval;
    int intervalTime;
} Options;

#define SECONDARY_COMMAND_INITIAL_SIZE 10

int parseArguments(int argc, char* argv[], Options* options, char** command);

int main(int argc, char* argv[]) {
    Options options = {0};
    int resultStatus = 0;
    char* command = malloc(SECONDARY_COMMAND_INITIAL_SIZE * sizeof(char));
    command[0] = '\0';

    if(parseArguments(argc, argv, &options, &command) != 0) {
        resultStatus = 1;
    }

    printf("Command %s", command);

    free(command);

    return resultStatus;
}

int parseArguments(int argc, char* argv[], Options* options, char** command) {
    for(int i = 1; i < argc; i++) {
        switch (*argv[i]) {
            case '-':
                if(argv[i][1] == 'n') {
                    if(i + 1 < argc && isdigit(*argv[i + 1])) {
                        options -> interval = true;
                        options -> intervalTime = atoi(argv[i + 1]);

                        i++;
                        break;
                    } else {
                        fprintf(stderr, "usage: wwatch [options] command\n");
                        return 1;
                    }
                } else {
                    fprintf(stderr, "[ERROR] %s argument not valid.\n", argv[i]);
                    return 1;
                }
            
            default:
                int capacity = SECONDARY_COMMAND_INITIAL_SIZE;

                // Begins command part. Example: wwatch -n 2 free -m (Command part: free -m)
                for(int n = i; n < argc; n++) {

                    // If new word doesn't fit (+2 for \0 and " ")
                    if((strlen(argv[n]) + strlen(*command) + 2) > capacity) {
                        capacity += strlen(argv[n]) + 2;
                        *command = realloc(*command, (capacity) * sizeof(char));
                    }

                    // Concat              
                    strcat(*command, argv[n]);

                    // If is not the last word, add whitespace
                    if(n != argc - 1) {
                        strcat(*command, " ");
                    }
                }

                return 0;
        }
    }

    return 0;
}