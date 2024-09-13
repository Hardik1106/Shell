#include "common.h"

void execute_command(char *command, bool is_background) {
    strcpy(command, trim_whitespace(command));

    bool input = false;
    bool output = false;
    bool append = false;
    char input_file[INPUT_MAX_SIZE];
    char output_file[INPUT_MAX_SIZE];
    int Inputfd, Outputfd;
    int InFileIndex = -1, OutFileIndex = -1;
    int Stdin, Stdout;

    // saving the stdin and stdout
    Stdin = dup(STDIN_FILENO);
    Stdout = dup(STDOUT_FILENO);
    // checking for input and output redirection, if more than one then error and return
    for (int i = 0; i < strlen(command); i++) {
        if (command[i] == '<') {
            if (input) {
                printf("Error: Multiple input redirections\n");
                return;
            }
            input = true;
            InFileIndex = i+1;
        } else if (command[i] == '>') {
            if (output || append) {
                printf("Error: Multiple output redirections\n");
                return;
            }
            if (i + 1 < strlen(command) && command[i + 1] == '>') {
                append = true;
                i++;
            } else {
                output = true;
            }
            OutFileIndex = i+1;
        }
    }

    if (input) {
        if(command[InFileIndex] == ' '){
            InFileIndex++;
        }
        strcpy(input_file, command + InFileIndex);
        for(int i = InFileIndex; i < strlen(command); i++){
            if(command[i] == ' ' || command[i] == '>'){
                input_file[i-InFileIndex] = '\0';
                break;
            }
        }
    }
    if(output || append){
        if(command[OutFileIndex] == ' '){
            OutFileIndex++;
        }
        strcpy(output_file, command + OutFileIndex);
        for(int i = OutFileIndex; i < strlen(command); i++){
            if(command[i] == ' ' || command[i] == '<'){
                output_file[i-OutFileIndex] = '\0';
                break;
            }
        }
    }

    // printf("Command: %s\n", command);
    // printf("Input: %d\n", InFileIndex);
    // printf("Output: %d\n", OutFileIndex);
    // printf("Input file: %s\n", input_file);
    // printf("Output file: %s\n", output_file);

    // making command correct
    for(int i=0;i<strlen(command);i++){
        if(command[i] == '<' || command[i] == '>'){
            command[i] = '\0';
        }
    }
    strcpy(command,trim_whitespace(command));

    if(input){
        trim_whitespace(input_file);
        Inputfd = open(input_file, O_RDONLY);
        if(Inputfd < 0){
            printf("Failed to open input file\n");
            close(Inputfd);
            return;
        }
        char buffer[INPUT_MAX_SIZE];
        int n = read(Inputfd, buffer, INPUT_MAX_SIZE);
        if(n < 0){
            printf("Error reading from input file\n");
            close(Inputfd);
            return;
        }
        buffer[n] = '\0';
        strcat(command, " ");
        strcat(command, buffer);
        close(Inputfd);
    }
    if(output){
        trim_whitespace(output_file);
        Outputfd = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if(Outputfd < 0){
            printf("Failed to open input file\n");
            close(Outputfd);
            return;
        }
        if(dup2(Outputfd, STDOUT_FILENO) == -1){
            printf("Error in dup2\n");
            close(Outputfd);
            return;
        }
        close(Outputfd);
    } else if(append){
        Outputfd = open(output_file, O_WRONLY | O_CREAT | O_APPEND, 0644);
        if(Outputfd < 0){
            printf("Error opening output file");
            close(Outputfd);
            return;
        }
        if(dup2(Outputfd, STDOUT_FILENO) == -1){
            printf("Error in dup2");
            close(Outputfd);
            return;
        }
        close(Outputfd);
    }

    // custom commands
        if(strncmp(command, "hop", 3) == 0 && (strncmp(command+3,"\0",1) == 0 || strncmp(command+3," ",1) == 0)){
            hop(command,(output|append),Stdout);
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
            handle_fg(command);
            return;
        }
        if(strncmp(command, "bg",2) == 0 && (strncmp(command+2,"\0",1) == 0 || strncmp(command+2," ",1) == 0)){
            handle_bg(command);
            return;
        }
        if(strncmp(command, "neonate", 7) == 0 && strncmp(command+7," ",1) == 0){
            handle_neonate(command);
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
    char *token = strtok(command, " ");
    int i = 0;
    while (token != NULL) {
        args[i] = token;
        token = strtok(NULL, " ");
        i++;
    }
    args[i] = NULL;
    if (args[0] == NULL) {
        return;
    }
    if(strcmp(args[0],"echo") == 0 && input){
        printf("Error: Input redirection not allowed with echo\n");
        return;
    }
    pid_t pid = fork();
    if (pid == 0) {
        // Child process
        // printf("Command: %s\n", args[0]);
        // printf("Args: ");
        for(int j=0;j<i;j++){
            printf("%s ", args[j]);
        }
        if (execvp(args[0], args) == -1) {
            fg_proc_time = 0;
            printf("Error: %s: command not found\n", args[0]);
        }
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        // Fork failed
        perror("fork() error");
    } else {
        // Parent process
        if (!is_background) {
            foreground_pid = pid;
            strcpy(fg_proc_name, args[0]);
            int status;
            time_t start_time, end_time;
            time(&start_time); // Record start time
            waitpid(pid, &status, WUNTRACED);
            foreground_pid = -1;
            strcpy(fg_proc_name, "");
            fg_proc_time = 0;
            time(&end_time); // Record end time
            double elapsed_time = difftime(end_time, start_time);
            if (elapsed_time > 2) {
                strcpy(fg_proc_name, args[0]);
                fg_proc_time = (int)elapsed_time;
            }
        } else{
            // Set a different group ID for the background process
            if (setpgid(pid, 0) == -1) {
                perror("Failed to set process group ID");
            } else {
                add_process(pid, args[0]);
                printf("Background process %s started with pid: %d\n", args[0], pid);
            }
        }
    }

    // restoring the stdin and stdout
    if(output || append){
        dup2(Stdout, STDOUT_FILENO);
    }
    input_file[0] = '\0';
    output_file[0] = '\0';
    return;
}