#include "common.h"

void cleanup_background_processes() {
    for (int i = 0; i < process_count; i++) {
        if (strcmp(processes[i].state, "Running") == 0) {
            kill(processes[i].pid, SIGKILL);
        }
    }
}

int main() {
    // Get the home directory
    char temp[PATH_MAX];
    if (getcwd(temp, sizeof(temp)) == NULL) {
        perror("getcwd() error");
        return 1;
    }
    home_dir = malloc(strlen(temp) + 1);
    strcpy(home_dir, temp);
    prev_dir = malloc(PATH_MAX);

    fg_proc_name = malloc(INPUT_MAX_SIZE);

    Shell = getpid();
    struct sigaction act;
    act.sa_handler = handle_sigstop;
    sigemptyset(&act.sa_mask);
    act.sa_flags = 0;
    sigaction(SIGTSTP, &act, NULL);  

    struct sigaction act2;
    act2.sa_handler = handle_sigchld;
    sigemptyset(&act2.sa_mask);
    act2.sa_flags = 0;
    sigaction(SIGCHLD, &act2, NULL);
    
    struct sigaction act3;
    act3.sa_handler = handle_sigint;
    sigemptyset(&act3.sa_mask);
    act3.sa_flags = 0;
    sigaction(SIGINT, &act3, NULL);

    // Clear the screen
    // fputs("\033c", stdout);

    while (1){
        // Display the prompt
        display_prompt();

        // Read the command
        char command[INPUT_MAX_SIZE];
        fgets(command, INPUT_MAX_SIZE, stdin);
        // printf("%s\n", command);
        command[strlen(command) - 1] = '\0';
        // handle ctrl+d
        if(feof(stdin)){
            printf("Loging Out...\n");
            // clear all the processes
            cleanup_background_processes();
            exit(0);
        }
        strcpy(command, trim_whitespace(command));
        if (strlen(command) == 0) {
            continue;
        }
        // Process the command accordingly 
        if(strcmp(command,"exit")==0 || strcmp(command,"quit")==0 || strcmp(command,"q")==0){
            cleanup_background_processes();
            break;
        } else {
            bool flag = 0;
            if(strlen(command)>=3){
                for(int i=0;i<strlen(command)-2;i++){
                    if(strncmp(command+i,"log",3)==0){
                        flag = 1;
                        break;
                    }
                }
            }
            if(!flag){
                log_message(command);
            }

            process_input(command);
            command[0] = '\0';
        }
    }

    free(fg_proc_name);
    free(home_dir);
    free(prev_dir);
    return 0;
}