#ifndef __COMMON__
#define __COMMON__

#define HZ_1MS                          1   //50/1
#define HZ_10MS                          10   //50/1
#define HZ_12MS                          12   //50/1
#define HZ_50MS                          50   //50/1
#define HZ_100MS                         100   //100/1
#define HZ_200MS                         200  //200/1
#define HZ_300MS                         300  //300/1
#define HZ_500MS                         500  //300/1
#define HZ		                         1000  //1000/1
#define HZ_1S  		                     1000  //1000/1
#define HZ_2S  		                     2000 
#define HZ_3S  		                     3000 
#define HZ_5S  		                     5000  //5000/1
#define HZ_10S  		                 10000  //5000/1
#define HZ_20S  		                 20000  //20000/1
#define HZ_40S                           40000  //40000/1
#define HZ_60S  		                 60000  //60000/1

#define time_after(a,b)            ((int)(b) - (int)(a) < 0)
#define time_before(a,b)           time_after(b,a)  
#define time_after_eq(a,b)         ((int)(a) - (int)(b) >= 0)  
#define time_before_eq(a,b)        time_after_eq(b,a)  
#define jiffies_diff(jiffies_begin, jiffies_end) ((int)jiffies_end - (int)jiffies_begin)

#define BIT(n) ((unsigned int)1 << (n))

void jiffies_add(void);
unsigned int get_jiffies(void);

unsigned int get_checksum(unsigned char *data, int len);
unsigned char get_xor_checksum(unsigned char *data, int len);
unsigned int get_max_data(unsigned int data0, unsigned int data1);
unsigned int get_min_data(unsigned int data0, unsigned int data1);
int get_mask_value(unsigned int value, unsigned char index);

unsigned char bcd2hex(unsigned char bcd);
unsigned char hex2bcd(unsigned char hex);
unsigned char bcd2dec(unsigned char bcd);
unsigned char dec2bcd(unsigned char dec);

#endif

