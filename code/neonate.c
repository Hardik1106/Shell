#include "common.h"

void enable_raw_mode(struct termios *orig_termios) {
    struct termios raw = *orig_termios;
    raw.c_lflag &= ~(ICANON | ECHO); // Disable canonical mode and echo
    raw.c_cc[VMIN] = 0;              // Min number of characters for non-canonical read
    raw.c_cc[VTIME] = 1;             // Timeout in deciseconds for non-canonical read

    tcsetattr(STDIN_FILENO, TCSANOW, &raw); // Apply the settings immediately
}

void disable_raw_mode(struct termios *orig_termios) {
    tcsetattr(STDIN_FILENO, TCSANOW, orig_termios); // Restore original terminal settings
}

pid_t get_most_recent_pid() {
    DIR *proc_dir;
    struct dirent *entry;
    pid_t most_recent_pid = -1;
    time_t most_recent_time = 0;

    if ((proc_dir = opendir("/proc")) == NULL) {
        perror("opendir");
        return -1;
    }

    while ((entry = readdir(proc_dir)) != NULL) {
        if (entry->d_type == DT_DIR) {
            pid_t pid = atoi(entry->d_name);
            if (pid > 0) {
                char path[256];
                snprintf(path, sizeof(path), "/proc/%d", pid);
                struct stat statbuf;
                if (stat(path, &statbuf) == 0) {
                    if (statbuf.st_ctime > most_recent_time) {
                        most_recent_time = statbuf.st_ctime;
                        most_recent_pid = pid;
                    }
                }
            }
        }
    }

    closedir(proc_dir);
    return most_recent_pid;
}

int kbhit(void) {
    struct termios oldt, newt;
    int ch;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if (ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

void neonate(int time_arg) {
    struct termios orig_termios;
    tcgetattr(STDIN_FILENO, &orig_termios); // Get current terminal settings
    enable_raw_mode(&orig_termios);

    time_t last_check = time_arg;
    if(time_arg == 0){
        printf("Most recent PID: ");
        printf("%d\n", get_most_recent_pid());
        return;
    }
    while (1) {
        // Check the most recent PID every 'time_arg' seconds
        if (difftime(time(NULL), last_check) >= time_arg) {
            pid_t pid = get_most_recent_pid();
            if (pid != -1) {
                printf("%d\n", pid);
            }
            last_check = time(NULL);
        }
        if (kbhit() && getchar() == 'x') {
            break;
        }
    }

    disable_raw_mode(&orig_termios);
}

void handle_neonate(char *command) {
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
}