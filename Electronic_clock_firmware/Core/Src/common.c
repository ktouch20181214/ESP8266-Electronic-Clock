#include <string.h>
#include <stdlib.h>

#include "common.h"

static unsigned int time_count = 0; //must be 0

void jiffies_add(void)
{
	time_count++;
}

unsigned int get_jiffies(void)
{
	return time_count;
}

unsigned int get_checksum(unsigned char *data, int len)
{
	int i;
	unsigned int sum = 0;

	for(i=0;i<len;i++)
	{
		sum += data[i];
	}

	return sum;
}

unsigned char get_xor_checksum(unsigned char *data, int len)
{
	int i = 0;
	unsigned char xor_data = data[0];

	for(i=1; i<len; i++)
	{
		xor_data ^= data[i];
	}

	return xor_data;
}

int get_mask_value(unsigned int value, unsigned char index)
{
	if((value & BIT(index)) == BIT(index))
	{
		return 1;
	}

	return 0;
}

unsigned int get_max_data(unsigned int data0, unsigned int data1)
{
	return data0>data1?data0:data1;
}

unsigned int get_min_data(unsigned int data0, unsigned int data1)
{
	return data0>data1?data1:data0;
}

unsigned char bcd2hex ( unsigned char bcd )
{
	unsigned char i = 0;

	i = ( bcd / 16 ) * 10;
	i += ( bcd % 16 );
	return i;
}

unsigned char hex2bcd ( unsigned char hex )
{
	unsigned char i = 0;

	if ( hex <= 99 )
	{
		i = ( ( hex / 10 ) << 4 ) + ( hex % 10 );
	}
	else
	{
		i = 0xff;
	}
	return i;
}

unsigned char bcd2dec ( unsigned char bcd )
{
	return ( bcd >> 4 ) * 10 + ( ( bcd & 0x0f ) % 10 );
}

unsigned char dec2bcd ( unsigned char dec )
{
	return ( ( dec /10 ) << 4 ) + ( dec % 10 );
}


