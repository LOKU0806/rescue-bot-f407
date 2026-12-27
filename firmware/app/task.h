#ifndef APP_TASK_H
#define APP_TASK_H

void task_init(void);
void task_poll(void);
void task_request_start(void);
void task_request_stop(void);
const char *task_state_name(void);
int task_running(void);
void task_set_zone(int zone);
int task_zone(void);

#endif
