#include "common.h"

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
    while (1) {
        pid_t pid = get_most_recent_pid();
        if (pid != -1) {
            printf("%d\n", pid);
        }
        sleep(time_arg);
        if (kbhit() && getchar() == 'x') {
            break;
        }
    }
}