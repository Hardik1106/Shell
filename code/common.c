#include "common.h"

// declaring the global variables

pid_t Shell;

char *home_dir = " ";
char *prev_dir = " ";
search_context_t context;

int fg_proc_time = 0;
char *fg_proc_name = " ";
pid_t foreground_pid = -1;

ProcessInfo processes[MAX_PROCESSES];
int process_count = 0;
