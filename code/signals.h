#ifndef _SIGNALS_H
#define _SIGNALS_H

void ping(char* command);
void handle_sigint(int sig);
void handle_sigtstp(int sig);
void handle_sigchld(int sig);

#endif