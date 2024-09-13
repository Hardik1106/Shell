#include "common.h"

void myshrc(char* command, char* result){
    char cpycommand[INPUT_MAX_SIZE];
    strcpy(cpycommand, command);
    char myshrcpath[PATH_MAX];
    strcpy(myshrcpath, home_dir);
    strcat(myshrcpath, "/.myshrc");
    // printf("myshrcpath: %s\n", myshrcpath);

    char* token = strtok(cpycommand, " ");
    char *args[INPUT_MAX_SIZE];
    int i = 0;
    while(token != NULL){
        args[i] = token;
        strcpy(args[i], trim_whitespace(args[i]));
        token = strtok(NULL, " ");
        i++;
    }

    int file = open(myshrcpath, O_RDONLY);
    if(file == -1){
        strcpy(result, cpycommand);
        return;
    }
    char line[INPUT_MAX_SIZE];
    // read char by char into line till /n and till EOF is encountered
    i = 0;
    bool flag = 0;
    while(read(file, &line[i], 1) > 0){
        if(line[i] == '\n' || line[i] == EOF){
            line[i] = '\0';

            // Handle comments 
            char* comment_pos = strchr(line, '#');
            if (comment_pos != NULL) {
                *comment_pos = '\0';
            }

            if (strlen(line) == 0) {
                i = 0; 
                continue;
            }

            // Process the line here
            if((strncmp(line,"}",1) == 0) && flag == 1){
                for(int i=0;i<strlen(result);i++){
                    if(strncmp(result+i, "$", 1) == 0){
                        int ori = i;
                        i++;
                        int index = 0;
                        while(result[i] >= '0' && result[i] <= '9'){
                            index = index*10 + (result[i] - '0');
                            i++;
                        }
                        // instead of $index, replace it with args[index]
                        char temp[INPUT_MAX_SIZE] = "";
                        strncpy(temp, result, ori-1);
                        strcat(temp, args[index]);
                        strcat(temp, result+i+1);
                        strcpy(result, temp);
                        i = ori + strlen(args[index]);
                        // printf("Index: %d\n", index);
                    }
                }
                // printf("Result :%s\n" , result);
                return;
            }
            if(flag){
                if(strlen(result) != 0){
                    strcat(result, " ; ");
                    strcat(result, line);
                } else {
                    strcpy(result, line);
                }
            }
            char dupline[INPUT_MAX_SIZE];
            strcpy(dupline, line);
            char* name = strtok(dupline, "()");
            if(name != NULL){
                if(strncmp(name, args[0], strlen(name)) == 0){
                    flag = 1;
                    // printf("Command found: %s\n", name);
                }
            }
            if(strncmp(line, "alias",5) == 0){
                if(strncmp(line+6, cpycommand, strlen(cpycommand)) == 0 && line[6+strlen(cpycommand)+1] == '='){
                    strcpy(result, line+7+strlen(cpycommand)+1);
                    // printf("Alias found: %s\n", result);
                    return;
                }
            }
            // printf("Line: %s\n", line);
            i = 0; // Reset the index for the next line
        } else {
            i++;
        }
    }
    close(file);

    strcpy(result, command);    // printf("myshrcpath: %s\n", myshrcpath);
    return;
}