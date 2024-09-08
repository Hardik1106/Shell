#include "common.h"

void execute_command(char *command, bool is_background) {
    // custom commands
    strcpy(command, trim_whitespace(command));

    if (strncmp(command, "hop", 3) == 0 || strncmp(command, "cd", 2) == 0) {
        hop(command);
        return;
    }
    if(strncmp(command, "reveal", 6) == 0 && (strncmp(command+6,"\0",1) == 0 || strncmp(command+6," ",1) == 0)){
        reveal(command);
        return;
    }
    if(strncmp(command, "log", 3) == 0 && (strncmp(command+3,"\0",1) == 0 || strncmp(command+3," ",1) == 0)){
        handle_log(command);
        return;
    }
    if(strncmp(command, "proclore", 8) == 0 && (strncmp(command+8,"\0",1) == 0 || strncmp(command+8," ",1) == 0)){
        handle_proclore(command);
        return;
    }
    if(strncmp(command, "seek", 4) == 0 && (strncmp(command+4,"\0",1) == 0 || strncmp(command+4," ",1) == 0)){
        seek_init(command);
        return;
    }
    if(strncmp(command, "activities" , 10) == 0 && (strncmp(command+10,"\0",1) == 0 || strncmp(command+10," ",1) == 0)){
        activities();
        return;
    }
    if(strncmp(command, "ping", 4) == 0 && (strncmp(command+4,"\0",1) == 0 || strncmp(command+4," ",1) == 0)){
        ping(command);
        return;
    }
    if(strncmp(command, "fg",2) == 0 && (strncmp(command+2,"\0",1) == 0 || strncmp(command+2," ",1) == 0)){
        char *token = strtok(command, " ");
        token = strtok(NULL, " ");
        if(token == NULL){
            printf("Usage: fg <pid>\n");
            return;
        }
        pid_t pid = atoi(token);
        bring_to_foreground(pid);
        return;
    }
    if(strncmp(command, "bg",2) == 0 && (strncmp(command+2,"\0",1) == 0 || strncmp(command+2," ",1) == 0)){
        char *token = strtok(command, " ");
        token = strtok(NULL, " ");
        if(token == NULL){
            printf("Usage: bg <pid>\n");
            return;
        }
        pid_t pid = atoi(token);
        continue_in_background(pid);
        return;
    }
    if(strncmp(command, "neonate", 7) == 0 && strncmp(command+7," ",1) == 0){
        char *token = strtok(command, " ");
        token = strtok(NULL, " ");
        if(token == NULL){
            printf("Usage: neonate -n <time>\n");
            return;
        }
        token = strtok(NULL, " ");
        if(token == NULL){
            printf("Usage: neonate -n <time>\n");
            return;
        }
        int time_arg = atoi(token);
        // printf("Starting neonate with time: %d\n", time_arg);
        neonate(time_arg);
        return;
    }
    if(strncmp(command, "iMan", 4) == 0 && strncmp(command+4," ",1) == 0){
        char *token = strtok(command, " ");
        token = strtok(NULL, " ");
        if(token == NULL){
            printf("Usage: iman <command>\n");
            return;
        }
        fetch_man_page(token);
        return;
    }
    // system commands
    // printf("%d\n", is_background);
    // printf("Command: %s\n", command);

    char *args[MAX_ARGS];
    char *input_file = NULL;
    char *output_file = NULL;
    int append = 0;

    char *rest = command;
    char *token;
    int i = 0;
    while ((token = strtok_r(rest, " ", &rest))) {
        if (strcmp(token, "<") == 0) {
            token = strtok_r(rest, " ", &rest);
            if (token == NULL) {
                fprintf(stderr, "Syntax error: expected input file after '<'\n");
                return;
            }
            input_file = token;
        } else if (strcmp(token, ">") == 0) {
            token = strtok_r(rest, " ", &rest);
            if (token == NULL) {
                fprintf(stderr, "Syntax error: expected output file after '>'\n");
                return;
            }
            output_file = token;
            append = 0;
        } else if (strcmp(token, ">>") == 0) {
            token = strtok_r(rest, " ", &rest);
            if (token == NULL) {
                fprintf(stderr, "Syntax error: expected output file after '>>'\n");
                return;
            }
            output_file = token;
            append = 1;
        } else {
            args[i] = token;
            i++;
        }    
    }
    args[i] = NULL;

    pid_t pid = fork();
    if (pid == 0) {
        // Child process

        // Handle input redirection
        if (input_file != NULL) {
            int fd = open(input_file, O_RDONLY);
            if (fd < 0) {
                perror("No such input file found!");
                exit(EXIT_FAILURE);
            }
            dup2(fd, STDIN_FILENO);
            close(fd);
        }

        // Handle output redirection
        if (output_file != NULL) {
            int fd;
            if (append) {
                fd = open(output_file, O_WRONLY | O_CREAT | O_APPEND, 0644);
            } else {
                fd = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
            }
            if (fd < 0) {
                perror("Failed to open output file");
                exit(EXIT_FAILURE);
            }
            dup2(fd, STDOUT_FILENO);
            close(fd);
        }  

        // Execute the command
        if (execvp(args[0], args) == -1) {
            printf("Error in executing command\n");
        }
        return;        

    } else if (pid < 0) {
        // Fork failed
        perror("fork() error");
    } else {
        // Parent process
        add_process(pid, args[0]);
        if (!is_background) {
            foreground_pid = pid;
            int status;
            time_t start_time, end_time;
            time(&start_time); // Record start time
            waitpid(pid, &status, WUNTRACED);
            if (WIFSTOPPED(status)) {
                update_process_state(pid, "Stopped");
            } else {
                foreground_pid = -1;
                update_process_state(pid, "Stopped");
            }
            time(&end_time); // Record end time
            double elapsed_time = difftime(end_time, start_time);
            if (elapsed_time > 2) {
                strcpy(fg_proc_name, args[0]);
                fg_proc_time = (int)elapsed_time;
            }
        } else{
            if(bg_process_count < MAX_PROCESSES){
                bg_processes[bg_process_count].pid = pid;
                bg_processes[bg_process_count].command = malloc(strlen(args[0]) + 1);
                strcpy(bg_processes[bg_process_count].command, args[0]);
                printf("Background process %s started with pid: %d\n", bg_processes[bg_process_count].command, pid);
                bg_process_count++;
            } else{
                printf("Cannot run more than %d background processes\n", MAX_PROCESSES);
            }
        }
    }
    return;
}