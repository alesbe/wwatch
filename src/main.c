#include <stdio.h>
#include <stdbool.h>
#include <ctype.h>
#include <stdlib.h>
#include <windows.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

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
    int intervalTime;
} Options;

#define SECONDARY_COMMAND_INITIAL_SIZE 10

int parseArguments(int argc, char* argv[], Options* options, char** command);
int parseStrToInt(char* str, int* result);

int main(int argc, char* argv[]) {
    Options options = {0};
    options.intervalTime = 2;

    char* command = malloc(SECONDARY_COMMAND_INITIAL_SIZE * sizeof(char));
    if (!command) {
        return 1;
    }

    command[0] = '\0';

    if(parseArguments(argc, argv, &options, &command) != 0) {
        free(command);
        return 1;
    }

    printf("Command %s", command);

    free(command);

    return 0;
}

int parseArguments(int argc, char* argv[], Options* options, char** command) {
    if(argc <= 1) {
        printf("Usage: wwatch [...args] [command]");
        return 1;
    }

    for(int i = 1; i < argc; i++) {
        switch (*argv[i]) {
            case '-':
                if(strcmp(argv[i], "-n") == 0) {
                    if(i + 1 < argc) {
                        int timeInterval;

                        if(parseStrToInt(argv[i + 1], &timeInterval) == 1) {
                            return 1;
                        }

                        options -> intervalTime = timeInterval;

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
            
            default: {
                size_t capacity = SECONDARY_COMMAND_INITIAL_SIZE;

                // Begins command part. Example: wwatch -n 2 free -m (Command part: free -m)
                for(int n = i; n < argc; n++) {

                    // If new word doesn't fit (+2 for \0 and " ")
                    if((strlen(argv[n]) + strlen(*command) + 2) > capacity) {
                        capacity += strlen(argv[n]) + 2;
                        
                        char* tmp = realloc(*command, (capacity) * sizeof(char));
                        if(!tmp) {
                            return 1;
                        }

                        *command = tmp;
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
    }

    return 0;
}

int parseStrToInt(char* str, int* result) {
    char* end;
    errno = 0;

    long interval = strtol(str, &end, 10);

    if (end == str ||
        *end != '\0' ||
        errno == ERANGE ||
        interval <= 0 ||
        interval > INT_MAX) {

        fprintf(stderr, "[ERROR] Invalid interval.\n");
        return 1;
    }

    *result = (int)interval;
    return 0;
}