#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "main.h"

#include "common.h"
#include "input.h"

#define MAX_FILTER_COUNT    20  //20ms

static const unsigned int input_ports[] = {MCU_CHECK0_Pin, MCU_CHECK1_Pin, MCU_CHECK2_Pin, MCU_CHECK3_Pin};

static unsigned char current_input_value[MAX_INPUT_PORT] = {1};

//有按键读出1，读后删除，抬起后赋值
static unsigned char current_key_value[MAX_INPUT_PORT] = {0};

//有按键读出1，读后删除，抬起后赋值
static unsigned char current_key_press_value[MAX_INPUT_PORT] = {0};

//每个主循环先清零，然后读取一次all_input_values状态
unsigned int current_key_value_keep_one_loop = 0;
unsigned int current_key_press_value_keep_one_loop = 0;

unsigned int all_input_values = 0;

static unsigned char input_status_change_flag = 0;

int get_input_filter_run_1ms ( void )
{
	int i = 0;
	unsigned char read_status = 0;

	static unsigned int input_value_count[MAX_INPUT_PORT] = {0};
	static unsigned char last_input_status[MAX_INPUT_PORT] = {1,1,1,1};

	for ( i = 0 ; i < MAX_INPUT_PORT; i++ )
	{
		if ( i<3 )
		{
			read_status = HAL_GPIO_ReadPin ( GPIOB, input_ports[i] );
		}
		else
		{
			read_status = HAL_GPIO_ReadPin ( GPIOA, input_ports[i] );
		}

		if ( read_status != last_input_status[i] )
		{
			if ( input_value_count[i] < MAX_FILTER_COUNT )
			{
				input_value_count[i]++;
			}
			else
			{
				current_input_value[i] = read_status;
				last_input_status[i] = read_status;

				if ( read_status == 1 ) //key up
				{
					current_key_value[i] = 1;
					all_input_values &= ~BIT ( i );

				}
				else
				{
					current_key_press_value[i] = 1;
					all_input_values |= BIT ( i );
				}

				input_status_change_flag = 1;
			}
		}
		else
		{
			input_value_count[i] = 0;
		}
	}

	return -1;
}

int get_input_value ( unsigned char index )
{
	if ( index < MAX_INPUT_PORT )
	{
		return current_input_value[index];
	}

	return -1;
}

static int get_key_value ( unsigned char index,int clear )
{
	if ( index < MAX_INPUT_PORT )
	{
		if ( current_key_value[index] == 1 )
		{
			if ( clear > 0 )
			{
				current_key_value[index] = 0;
			}
			return 1;
		}
	}

	return 0;
}

static int get_key_press_value ( unsigned char index,int clear )
{
	if ( index < MAX_INPUT_PORT )
	{
		if ( current_key_press_value[index] == 1 )
		{
			if ( clear > 0 )
			{
				current_key_press_value[index] = 0;
			}
			return 1;
		}
	}

	return 0;
}

int set_current_key_value_keep_one_loop ( void )
{
	int i = 0;

	current_key_value_keep_one_loop = 0;

	for ( i=0; i<MAX_INPUT_PORT; i++ )
	{
		if ( get_key_value ( i, 1 ) == 1 )
		{
			current_key_value_keep_one_loop |= BIT ( i );
		}
	}

	return 0;
}

int set_current_key_press_value_keep_one_loop ( void )
{
	int i = 0;

	current_key_press_value_keep_one_loop = 0;

	for ( i=0; i<MAX_INPUT_PORT; i++ )
	{
		if ( get_key_press_value ( i, 1 ) == 1 )
		{
			current_key_press_value_keep_one_loop |= BIT ( i );
		}
	}

	return 0;
}


int get_key_value_keep_one_loop ( unsigned char index )
{
	if ( ( current_key_value_keep_one_loop & BIT ( index ) ) == BIT ( index ) )
	{
		return 1;
	}

	return 0;
}

int get_key_press_value_keep_one_loop ( unsigned char index )
{
	if ( ( current_key_press_value_keep_one_loop & BIT ( index ) ) == BIT ( index ) )
	{
		return 1;
	}

	return 0;
}

unsigned int get_all_input_values ( void )
{
	return all_input_values;
}

unsigned char get_input_status_change_flag ( void )
{
	if ( input_status_change_flag == 1 )
	{
		input_status_change_flag = 0;
		return 1;
	}

	return 0;
}

int input_key_init ( void )
{
	memset ( current_key_value, 0, sizeof ( current_key_value ) );
	memset ( current_key_press_value, 0, sizeof ( current_key_press_value ) );

	return 0;
}

