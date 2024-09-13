#include "common.h"

void tokenizewithSC(char* command,char** tokens){
    char *token = strtok(command, ";");
    while(token != NULL){
        tokens[0] = token;
        tokens++;
        token = strtok(NULL, ";");
    }
    return;
}

int tokenizewithA(char *command, char **tokens) {
    // if more than 2 tokens then not possible
    int count = 0;
    char *token = strtok(command, "&");
    while(token != NULL){
        tokens[0] = token;
        tokens++;
        count++;
        if(count > 2){
            return -1;
        }
        token = strtok(NULL, "&");
    }
    return 1;
}

int tokenizewithpipes(char *command, char **tokens) {
    int count = 0;
    char *token = strtok(command, "|");
    while (token != NULL) {
        // Trim leading and trailing whitespace
        while (*token == ' ') token++;
        char *end = token + strlen(token) - 1;
        while (end > token && *end == ' ') end--;
        *(end + 1) = '\0';

        if (strlen(token) == 0) {
            fprintf(stderr, "Invalid use of pipe\n");
            return -1;
        }

        tokens[count++] = token;
        token = strtok(NULL, "|");
    }
    tokens[count] = NULL;
    return count;
}

void execute_pipe(char *command) {
    int status;
    char *tokens[MAX_TOKENS];
    int count = tokenizewithpipes(command, tokens);
    if (count == -1) {
        return;
    }
    int prev_pipefd = STDIN_FILENO;

    for (int i = 0; i < count; i++) {
        int pipefds[2];
        if (pipe(pipefds) == -1) {
            printf("Error - Unable to pipe the commands\n");
            return;
        }

        pid_t pid = fork();
        if (pid == -1) {
            perror("Error - Piping: Fork error");
            return;
        } else if (pid == 0) {
            dup2(prev_pipefd, STDIN_FILENO);

            if(i!=count-1){
                dup2(pipefds[1], STDOUT_FILENO);
            }

            close(pipefds[0]);

            if(strchr(tokens[i], '&') != NULL){
                char *tokenA[2];
                tokenizewithA(tokens[i], tokenA);
                execute_command(tokenA[0], true);
                execute_command(tokenA[1], false);
                tokenA[0] = NULL;
                tokenA[1] = NULL;
            } else {
                execute_command(tokens[i], false);
            }
            exit(0);
        } else {
            waitpid(pid, &status, WUNTRACED);
            close(pipefds[1]);
            prev_pipefd = pipefds[0];
        }
    }
}

void process_input(char *input) {
    char original_input[INPUT_MAX_SIZE];

    strcpy(original_input, input);
    strcpy(input, "");
    // replacing the aliases
    // printf("Input: %s\n", input);
    myshrc(original_input, input);

    strcpy(input, trim_whitespace(input));

    char *tokensc[MAX_TOKENS];

    tokenizewithSC(input,tokensc);

    for(int i=0;tokensc[i] != NULL;i++){
        char* commandwosc = tokensc[i];
        tokensc[i] = NULL;
        if(strchr(commandwosc, '|') != NULL){
            execute_pipe(commandwosc);
        } else {
            char *tokenA[2]; // as only 2 commands can be there
            bool presentA = false;
            for(int j=0;j<strlen(commandwosc);j++){
                if(commandwosc[j] == '&'){
                    presentA = true;
                    break;
                }
            }
            if(tokenizewithA(commandwosc, tokenA) == -1){
                printf("Error: More than 2 & not allowed\n");
                return;
            }
            if(tokenA[1] != NULL){
                execute_command(tokenA[0], true);
                execute_command(tokenA[1], false);
            } else if(tokenA[1] == NULL && presentA){
                execute_command(tokenA[0], true);
            }else {
                execute_command(tokenA[0], false);
            }
            tokenA[0] = NULL;
            tokenA[1] = NULL;
        }
    }
    return;
}   