#include "common.h"

void process_input(char *input) {
    char *command;
    char *rest = input;

    trim_whitespace(input);

    while ((command = strtok_r(rest, ";", &rest))) {
        char *sub_command;
        char *sub_rest = command;
        while ((sub_command = strtok_r(sub_rest, "&", &sub_rest))) {
            trim_whitespace(sub_command);

            pid_t pid = fork();
            if (pid == 0) {
                execute_command(sub_command);
            } else if (pid > 0) {
                if (*sub_rest == '\0') {
                    waitpid(pid, NULL, 0);
                } else {
                    printf("Created Child: %d\n", pid);
                }
            } else {
                perror("fork() error");
            }
        }
    }
    return;
}