#ifndef __INPUT_H
#define __INPUT_H

#define MAX_INPUT_PORT 4

int input_key_init(void);
int get_input_value(unsigned char index);
int get_input_filter_run_1ms(void);
unsigned char get_input_status_change_flag(void);
unsigned int get_all_input_values(void);
int input_key_init(void);
int set_current_key_value_keep_one_loop(void);
int set_current_key_press_value_keep_one_loop(void);
int get_key_value_keep_one_loop(unsigned char index);
int get_key_press_value_keep_one_loop(unsigned char index);

#endif

