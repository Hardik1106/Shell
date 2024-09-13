#include "common.h"

void handle_log(char *command) {
    char *token = strtok(command, " ");
    token = strtok(NULL, " ");
    if (token == NULL) {
        log_print();
    } else if (strcmp(token, "purge") == 0) {
        log_delete();
    } else if(strcmp(token, "execute") == 0){
        token = strtok(NULL, " ");
        if(token == NULL){
            printf("Usage: log execute <line_number>\n");
            return;
        }
        int line_number = atoi(token);
        // printf("Executing line number: %d\n", line_number);
        log_execute(line_number);
    }
    return;
}

// Function to add a log message if it's different from the last one and maintain only 15 entries
void log_message(char *message) {
    char logpath[PATH_MAX];
    snprintf(logpath, sizeof(logpath), "%s/log.txt", home_dir);

    int file = open(logpath, O_RDWR | O_CREAT, 0644);
    if (file == -1) {
        perror("Error opening file");
        return;
    }

    // Read the current content of the file
    char buffer[INPUT_MAX_SIZE * 15] = {0};
    ssize_t bytes_read = read(file, buffer, sizeof(buffer) - 1);
    if (bytes_read == -1) {
        perror("Error reading file");
        close(file);
        return;
    }
    buffer[bytes_read] = '\0';

    // Count the number of lines and find the last entry
    int line_count = 0;
    char *line_start = buffer;
    char *last_line = NULL;

    for (char *ptr = buffer; *ptr != '\0'; ptr++) {
        if (*ptr == '\n') {
            line_count++;
            last_line = line_start;
            line_start = ptr + 1;
        }
    }

    // If the last entry is the same as the new message, do nothing
    if (last_line && strncmp(last_line, message, strlen(message)) == 0) {
        close(file);
        return;
    }

    // If there are already 15 entries, remove the oldest one
    if (line_count >= 15) {
        char *new_start = strchr(buffer, '\n');
        if (new_start) {
            new_start++;
            size_t new_size = strlen(new_start);
            memmove(buffer, new_start, new_size);
            buffer[new_size] = '\0';
        }
    }

    // Append the new message
    lseek(file, 0, SEEK_SET); // Move to the start of the file for rewriting
    if (write(file, buffer, strlen(buffer)) == -1) {
        perror("Error writing to file");
    }
    if (write(file, message, strlen(message)) == -1) {
        perror("Error writing to file");
    }
    char newline = '\n';
    if (write(file, &newline, 1) == -1) {
        perror("Error writing newline to file");
    }

    close(file);
}

void log_print() {
    char logpath[PATH_MAX];
    snprintf(logpath, sizeof(logpath), "%s/log.txt", home_dir);

    int file = open(logpath, O_CREAT | O_RDWR, 0644);
    if (file == -1) {
        perror("fopen() error");
        return;
    }
    char line[INPUT_MAX_SIZE*15] = "";
    read(file, line, sizeof(line));
    if(strlen(line) == 0){
        printf("....No logs found....\n");
        return;
    }
    printf("%s", line);
    close(file);
    return;
}

void log_delete() {
    char logpath[PATH_MAX];
    snprintf(logpath, sizeof(logpath), "%s/log.txt", home_dir);

    int file = open(logpath, O_CREAT | O_RDWR | O_TRUNC, 0644);
    if (file == -1) {
        perror("fopen() error");
        return;
    }
    close(file);
}

void log_execute(int line_number) {
    char logpath[PATH_MAX];
    snprintf(logpath, sizeof(logpath), "%s/log.txt", home_dir);

    int file = open(logpath, O_CREAT | O_RDWR, 0644);
    if (file == -1) {
        perror("fopen() error");
        return;
    }
    char line[INPUT_MAX_SIZE*15];
    read(file, line, sizeof(line));

    int temp=0;
    int currsize=0;
    while(line[temp] != '\0'){
        if(line[temp] == '\n'){
            currsize++;
        }
        temp++;
    }
    if(line_number > currsize){
        printf("Invalid line number\n");
        return;
    }

    line_number = currsize-line_number+1;

    char curr[INPUT_MAX_SIZE];
    int c=0;
    int i=0;
    while(line[i] != '\0'){
        if(line[i] == '\n'){
            line_number--;
            c=0;
        } else {
            curr[c] = line[i];
            curr[++c] = '\0';
        }
        if(line_number == 0){
            break;
        }
        i++;
    }
    close(file);
    // printf("Executing: %s\n", curr);
    log_message(curr);
    process_input(curr);
    // printf("Executed\n");
    return;
}