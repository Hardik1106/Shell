#include "common.h"

void bring_to_foreground(pid_t pid) {
    // Check if the process exists
    if (kill(pid, 0) == -1) {
        if (errno == ESRCH) {
            printf("No such process found\n");
            return;
        } else {
            perror("kill");
            return;
        }
    }

    // Send SIGCONT to the process to continue it if it is stopped
    if (kill(pid, SIGCONT) == -1) {
        perror("kill");
        return;
    }

    // Bring the process to the foreground
    foreground_pid = pid;
    int status;
    waitpid(pid, &status, WUNTRACED);
    if (WIFSTOPPED(status)) {
        printf("Process %d stopped\n", pid);
        foreground_pid = -1;
    } else {
        foreground_pid = -1;
    }
}

void continue_in_background(pid_t pid) {
    // Check if the process exists
    if (kill(pid, 0) == -1) {
        if (errno == ESRCH) {
            printf("No such process found\n");
            return;
        } else {
            perror("kill");
            return;
        }
    }

    // Send SIGCONT to the process to continue it if it is stopped
    if (kill(pid, SIGCONT) == -1) {
        perror("kill");
        return;
    }

    printf("Process %d continued in background\n", pid);
}

void handle_fg(char *command) {
    char *token = strtok(command, " ");
    token = strtok(NULL, " ");
    if (token == NULL) {
        printf("Usage: fg <pid>\n");
        return;
    }
    pid_t pid = atoi(token);
    bring_to_foreground(pid);
}

void handle_bg(char *command) {
    char *token = strtok(command, " ");
    token = strtok(NULL, " ");
    if (token == NULL) {
        printf("Usage: bg <pid>\n");
        return;
    }
    pid_t pid = atoi(token);
    continue_in_background(pid);
}