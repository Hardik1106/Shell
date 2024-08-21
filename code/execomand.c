#include "common.h"

void execute_command(char *command) {
    if (strncmp(command, "hop ", 3) == 0 || strncmp(command, "cd ", 2) == 0) {
        hop(command);
        return;
    }
    if(strncmp(command, "reveal", 6) == 0){
        reveal(command);
        return;
    }
    if(strncmp(command, "log", 3) == 0){
        handle_log(command);
        return;
    }
    char *args[100];
    int i = 0;
    args[i] = strtok(command, " ");
    while (args[i] != NULL) {
        args[++i] = strtok(NULL, " ");
    }
    if (execvp(args[0], args) == -1) {
        perror("ERROR");
    } else{
        log_message(command);
    }
    exit(EXIT_FAILURE);
}