#include "common.h"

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

    // Set the signal handler for SIGCHLD
    struct sigaction sa;

    // Set up SIGINT handler
    sa.sa_handler = handle_sigint;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);

    // Set up SIGTSTP handler
    sa.sa_handler = handle_sigtstp;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGTSTP, &sa, NULL);

    // Set up SIGCHLD handler
    sa.sa_handler = handle_sigchld;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGCHLD, &sa, NULL);

    while (1){
        // Display the prompt
        display_prompt();

        // Read the command
        char command[INPUT_MAX_SIZE];
        if (fgets(command, sizeof(command), stdin) == NULL) {
            if (feof(stdin)) {
                // Handle Ctrl-D
                printf("Logging out...\n");
                for (int i = 0; i < process_count; i++) {
                    kill(processes[i].pid, SIGKILL);
                }
                break;
            }
            continue;
        }
        strcpy(command,trim_whitespace(command));
        if(strlen(command)==0 || strcmp(command,"\n")==0){
            continue;
        }
        command[strcspn(command, "\n")] = 0; // Remove newline character

        // Process the command accordingly 
        if(strcmp(command,"exit")==0 || strcmp(command,"quit")==0 || strcmp(command,"q")==0){
            break;
        } else {
            bool flag = 0;
            for(int i=0;i<strlen(command)-2;i++){
                if(strncmp(command+i,"log",3)==0){
                    flag = 1;
                    break;
                }
            }
            if(!flag){
                log_message(command);
            }
            process_input(command);
        }
    }

    free(fg_proc_name);
    free(home_dir);
    free(prev_dir);
    return 0;
}