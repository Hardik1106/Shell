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

void handle_sigint() {
    if (foreground_pid == -1){
        printf("\n");
        return;
    } else {
        if(kill(foreground_pid, SIGINT) == -1){
            perror("Failed to send signal");
        }
    }
    return;
}

void handle_sigstop() {
    if (foreground_pid != -1){
        // setpgid(foreground_pid, 0); // Move to background process group
        // Push the process to background
        (kill(foreground_pid, SIGTSTP) == -1);
        // add the process to the background process list
        add_process(foreground_pid, fg_proc_name);
        foreground_pid = -1;
    } else{
        printf("\n");
    }
}

void handle_sigchld() { 
    int status;
    pid_t pid;
    while ((pid = waitpid(-1, &status, WNOHANG|WUNTRACED)) > 0) {
        char *curr_proc = NULL;
        bool flag = false;
        for (int i = 0; i < process_count; i++) {
            if (processes[i].pid == pid) {
                curr_proc = malloc(strlen(processes[i].command) + 1);
                strcpy(curr_proc, processes[i].command);
                flag = true;
                break;
            }
        }
        if(!flag){
            continue;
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
        free(curr_proc);
    }
    return;
}