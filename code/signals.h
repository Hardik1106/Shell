#ifndef _SIGNALS_H
#define _SIGNALS_H

void ping(char* command);
void handle_sigint();
void handle_sigstop();
void handle_sigchld();

#endif