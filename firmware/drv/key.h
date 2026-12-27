#ifndef DRV_KEY_H
#define DRV_KEY_H

void key_init(void);
void key_poll(void);
int key_pressed_edge(void); /* 按下沿，取一次清一次 */
int key_down(void);

#endif
