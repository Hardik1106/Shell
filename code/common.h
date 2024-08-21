#ifndef _COMMON_H
#define _COMMON_H


#include <unistd.h>
#include <string.h>
#include <sys/utsname.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>
#include <dirent.h>
#include <pwd.h>
#include <grp.h>
#include <time.h>

#include "displayprompt.h"
#include "trimextra.h"
#include "execomand.h"
#include "processinput.h"
#include "hop.h"
#include "reveal.h"
#include "log.h"

#define PATH_MAX 4096
#define INPUT_MAX_SIZE 1024
extern char* home_dir;
extern char* prev_dir;
// extern int filedeslog;


#endif