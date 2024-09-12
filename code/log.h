#ifndef _LOG_H_
#define _LOG_H_

void handle_log(char *command);
void log_message(char *message);
void log_print();
void log_delete();
void log_execute(int line_number);

#endif