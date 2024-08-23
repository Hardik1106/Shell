#include "common.h"

void handle_background_processes() {
    int status;
    pid_t pid;
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        if (WIFEXITED(status)) {
            printf("\nBackground process %d exited with status %d\n", pid, WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("\nBackground process %d was terminated by signal %d\n", pid, WTERMSIG(status));
        }
    }
}

void execute_command(char *command, bool is_background) {
    // custom commands
    strcpy(command, trim_whitespace(command));

    if (strncmp(command, "hop", 3) == 0 || strncmp(command, "cd", 2) == 0) {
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
    if(strncmp(command, "proclore", 8) == 0){
        handle_proclore(command);
        return;
    }
    if(strncmp(command, "seek", 4) == 0){
        seek_init(command);
        return;
    }

    // system commands
    // printf("%d\n", is_background);
    char *args[100];
    char *rest = command;
    char *token;
    int i = 0;
    while ((token = strtok_r(rest, " ", &rest))) {
        args[i] = token;
        i++;
    }
    args[i] = NULL;
    pid_t pid = fork();
    if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("execvp() error");
        }
        exit(1);
    } else if (pid < 0) {
        // Fork failed
        perror("fork() error");
    } else {
        // Parent process
        if (!is_background) {
            int status;
            waitpid(pid, &status, 0);
        } else{
            printf("Background process started with pid: %d\n", pid);
        }
    }
    return;
}