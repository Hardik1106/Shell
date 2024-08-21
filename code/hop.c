#include "common.h"

char* makenice(char *command) {
    int i=0;
    while(command[i] != ' '){
        i++;
    }
    i++;
    if(strncmp(command+i, "..", 2) == 0 && strlen(command+i) > 2){
        command[i+2] = ' ';
    } else if(strncmp(command+i, ".", 1) == 0 && strlen(command+i) > 1){
        command[i+1] = ' ';
    } else if(strncmp(command+i, "~", 1) == 0 && strlen(command+i) > 1){
        command[i+1] = ' ';
    } else if(strncmp(command+i, "-", 1) == 0 && strlen(command+i) > 1){
        command[i+1] = ' ';
    }   
    return command;
}

void hop(char* command) {
    strcpy(command,makenice(command));

    char *args[100];
    int i = 0;
    args[i] = strtok(command, " ");
    while (args[i] != NULL) {
        args[++i] = strtok(NULL, " ");
    }
    if(i == 1){
        strcpy(args[1], "~");
        i++;
    }
    for (int j = 1; j < i; j++) {
        char *path = args[j];
        char temp[PATH_MAX];
        if (strcmp(path, "~") == 0) {
            strcpy(temp, home_dir);
        } else if (strcmp(path, "..") == 0) {
            strcpy(temp, "..");
        } else if (strcmp(path, ".") == 0) {
            strcpy(temp, ".");
        } else if (strcmp(path, "-") == 0) {
            strcpy(temp, prev_dir);
        } else {
            strcpy(temp, path);
        }

        // Save current directory as previous directory
        char cwd[PATH_MAX];
        getcwd(cwd, sizeof(cwd));
        strcpy(prev_dir, cwd);

        if (chdir(temp) != 0) {
            perror("chdir() error");
            return;
        }

        // Print the full path of the current working directory
        if (getcwd(temp, sizeof(temp)) != NULL) {
            printf("%s\n", temp);
        } else {
            perror("getcwd() error");
        }
    }
    return;
}