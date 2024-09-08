#include "common.h"

void ping(char* command) {
    char *args[3];
    char *token = strtok(command, " ");
    int i = 0;

    while (token != NULL && i < 3) {
        args[i] = token;
        i++;
        token = strtok(NULL, " ");
    }

    if (i != 3) {
        printf("Format for ping not correct\nUse: ping <pid> <signal_number>\n");
        return;
    }

    pid_t pid = atoi(args[1]);
    int signal_number = atoi(args[2]) % 32;

    if (kill(pid, 0) == -1) {
        perror("No such process found");
        return;
    }

    if (kill(pid, signal_number) == 0) {
        printf("Sent signal %d to process with pid %d\n", signal_number, pid);
    } else {
        perror("Failed to send signal");
    }
}

void handle_sigint(int sig) {
    if (foreground_pid != -1) {
        kill(foreground_pid, SIGINT);
    } else{
        printf("\n");
    }
    return;
}

void handle_sigtstp(int sig) {
    if (foreground_pid != -1) {
        // Push the process to background
        for (int i = 0; i < process_count; i++) {
            if (processes[i].pid == foreground_pid) {
                strcpy(processes[i].state, "stopped");
                if(bg_process_count < MAX_PROCESSES){
                    bg_processes[bg_process_count].pid = foreground_pid;
                    bg_processes[bg_process_count].command = malloc(strlen(processes[i].command) + 1);
                    strcpy(bg_processes[bg_process_count].command, processes[i].command);
                    bg_process_count++;
                } else {
                    printf("Cannot push process to background. Maximum limit reached\n");
                }
                break;
            }
        }
    } else{
        printf("\n");
    }
    return;
}

void handle_background_processes() {
    int status;
    pid_t pid;
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        char *curr_proc = NULL;
        for (int i = 0; i < bg_process_count; i++) {
            if (bg_processes[i].pid == pid) {
                curr_proc = bg_processes[i].command;
                for (int j = i; j < bg_process_count - 1; j++) {
                    bg_processes[j] = bg_processes[j + 1];
                }
                bg_process_count--;
                break;
            }
        }
        if (WIFEXITED(status)) {
            if(WEXITSTATUS(status) == 0){
                printf("\nBackground process %s with pid: %d exited normally\n", curr_proc, pid);
            } else {
                printf("\nBackground process %s with pid: %d exited with status %d\n", curr_proc, pid, WEXITSTATUS(status));
            }
        } else if (WIFSIGNALED(status)) {
            printf("\nBackground process %s with pid: %d was terminated by signal %d\n", curr_proc, pid, WTERMSIG(status));
        }
        update_process_state(pid, "Stopped");
        free(curr_proc);
    }
    return;
}

void handle_sigchld(int sig) {
    handle_background_processes();
}