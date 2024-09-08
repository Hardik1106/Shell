#include "common.h"

char* trim_whitespace(char *str) {
    if(strlen(str)==0){
        return "";
    }
    char *end;
    while (isspace((unsigned char)*str)) {
        str++;
    }
    if (*str == '\0'){
        return "";
    }
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) {
        end--;
    }
    if(end+1!=str+strlen(str)){
        *(end + 1) = '\0';
    }

    return str;
}