#ifndef _ACTIVITIES_H
#define _ACTIVITIES_H

void add_process(pid_t pid, const char *command);
void update_process_state(pid_t pid, const char *state);
void remove_process(pid_t pid);
void activities();

#endif