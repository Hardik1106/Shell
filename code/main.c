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

    while (1){
        // Display the prompt
        display_prompt();

        // Read the command
        char command[INPUT_MAX_SIZE];
        if (fgets(command, sizeof(command), stdin) == NULL) {
            perror("fgets() error , exiting...");
            continue;
        }
        command[strcspn(command, "\n")] = 0; // Remove newline character
        strcpy(command,trim_whitespace(command));

        // Process the command accordingly 
        if(strcmp(command,"exit")==0 || strcmp(command,"quit")==0 || strcmp(command,"q")==0){
            break;
        } else {
            if(strncmp(command, "log", 3)){
                log_message(command);
            }
            process_input(command);
        }
    }

    free(home_dir);
    free(prev_dir);
    return 0;
}