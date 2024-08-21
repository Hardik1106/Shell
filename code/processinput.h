#ifndef _PROCESSINPUT_H
#define _PROCESSINPUT_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/utsname.h>
#include <sys/wait.h>
#include <limits.h>
#include <ctype.h>

void process_input(char *input);
void execute_command(char *command);

#endif