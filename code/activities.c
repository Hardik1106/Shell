#include "common.h"

void add_process(pid_t pid, const char *command) {
    if (process_count < MAX_PROCESSES) {
        processes[process_count].pid = pid;
        strncpy(processes[process_count].command, command, sizeof(processes[process_count].command) - 1);
        strcpy(processes[process_count].state, "Running");
        process_count++;
    } else{
        for (int i = 0; i < MAX_PROCESSES - 1; i++) {
            processes[i] = processes[i + 1];
        }
        processes[MAX_PROCESSES - 1].pid = pid;
        strncpy(processes[MAX_PROCESSES - 1].command, command, sizeof(processes[MAX_PROCESSES - 1].command) - 1);
        strcpy(processes[MAX_PROCESSES - 1].state, "Running");
    }
    return;
}

void update_process_state(pid_t pid, const char *state) {
    for (int i = 0; i < process_count; i++) {
        if (processes[i].pid == pid) {
            strncpy(processes[i].state, state, sizeof(processes[i].state) - 1);
            break;
        }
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
    for (int i = 0; i < process_count; i++) {
        printf("%d : %s - %s\n", processes[i].pid, processes[i].command, processes[i].state);
    }
    return;
}