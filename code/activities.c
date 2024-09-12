#include "common.h"

void add_process(pid_t pid, const char *command) {
    if (process_count < MAX_PROCESSES) {
        processes[process_count].pid = pid;
        strncpy(processes[process_count].command, command, sizeof(processes[process_count].command) - 1);
        // strcpy(processes[process_count].state, "Running");
        process_count++;
    } else{
        for (int i = 0; i < MAX_PROCESSES - 1; i++) {
            processes[i] = processes[i + 1];
        }
        processes[MAX_PROCESSES - 1].pid = pid;
        strncpy(processes[MAX_PROCESSES - 1].command, command, sizeof(processes[MAX_PROCESSES - 1].command) - 1);
        // strcpy(processes[MAX_PROCESSES - 1].state, "Running");
    }
    return;
}

void remove_process(pid_t pid) {
    for (int i = 0; i < process_count; i++) {
        if (processes[i].pid == pid) {
            for (int j = i; j < process_count - 1; j++) {
                processes[j] = processes[j + 1];
            }
            process_count--;
            break;
        }
    }
}

void update_process_status(pid_t pid,int i) {
    char path[PATH_MAX];
    char buffer[INPUT_MAX_SIZE];
    int fd;
    ssize_t len;
    snprintf(path, sizeof(path), "/proc/%d/stat", pid);
    fd = open(path, O_RDONLY);
    if (fd == -1) {
        strcpy(processes[i].state, "Completed");
        return;
    }
    len = read(fd, buffer, sizeof(buffer) - 1);
    if (len == -1) {
        perror("read");
        close(fd);
        return;
    }
    buffer[len] = '\0';
    close(fd);

    // Parse the status and process group from the stat file
    char *token = strtok(buffer, " ");
    for (int i = 0; i < 2; i++) token = strtok(NULL, " "); // Skip pid and comm
    char process_status = token[0];
    if (process_status == 'T') {
        strcpy(processes[i].state, "Stopped");
    } else if (process_status == 'R') {
        strcpy(processes[i].state, "Running");
    } else if (process_status == 'S') {
        strcpy(processes[i].state, "Sleeping");
    } else if (process_status == 'Z') {
        strcpy(processes[i].state, "Zombie");
    } else if (process_status == 'D') {
        strcpy(processes[i].state, "Waiting");
    } else if (process_status == 'I') {
        strcpy(processes[i].state, "Idle");
    } else {
        strcpy(processes[i].state, "Unknown");
    }
}

void activities() {
    for (int i = 0; i < process_count - 1; i++) {
        for (int j = i + 1; j < process_count; j++) {
            if (strcmp(processes[i].command, processes[j].command) > 0) {
                ProcessInfo temp = processes[i];
                processes[i] = processes[j];
                processes[j] = temp;
            }
        }
    }
    // get the live status of all the processes
    for(int i=0;i<process_count;i++){
        update_process_status(processes[i].pid,i);
    }
    for (int i = 0; i < process_count; i++) {
        printf("%d : %s - %s\n", processes[i].pid, processes[i].command, processes[i].state);
    }
    return;
}