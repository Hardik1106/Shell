#ifndef _COMMON_H
#define _COMMON_H

#include <unistd.h>
#include <string.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <fcntl.h>
#include <ftw.h>
#include <errno.h>
#include <signal.h>
#include <dirent.h>
#include <pwd.h>
#include <grp.h>
#include <time.h>
#include <sys/utsname.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/time.h>
#include <sys/stat.h>
#include <sys/resource.h>
#include <sys/select.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <arpa/inet.h>
#include <netdb.h>

#include "displayprompt.h"
#include "trimextra.h"
#include "execomand.h"
#include "processinput.h"
#include "hop.h"
#include "reveal.h"
#include "log.h"
#include "proclore.h"
#include "seek.h"
#include "myshrc.h"
#include "activities.h"
#include "signals.h"
#include "fgbg.h"
#include "neonate.h"
#include "iman.h"

#define PATH_MAX 4096
#define INPUT_MAX_SIZE 1024
#define MAX_CMD_LEN 1024
#define MAX_ARGS 100
#define MAX_PROCESSES 100

extern char* home_dir;
extern char* prev_dir;
extern search_context_t context;

typedef struct bg_process {
    pid_t pid;
    char *command;
} bg_process;

typedef struct {
    pid_t pid;
    char command[INPUT_MAX_SIZE];
    char state[10]; // can only be running stopped
} ProcessInfo;

extern bg_process bg_processes[MAX_PROCESSES];
extern int bg_process_count;

extern ProcessInfo processes[MAX_PROCESSES];
extern int process_count;

extern int fg_proc_time;
extern char* fg_proc_name;
extern pid_t foreground_pid;

#endif