/*
 * Rtc_LcdMain.c
 *
 *  Created on: Jan 7, 2026
 *      Author: hussaina
 */

#include "Ds1307.h"
//#include <time.h>
#define SYSTICK_TIM_CLK   16000000UL
void init_systick_timer(uint32_t tick_hz)
{
	uint32_t *pSRVR = (uint32_t*)0xE000E014;
	uint32_t *pSCSR = (uint32_t*)0xE000E010;

    /* calculation of reload value */
    uint32_t count_value = (SYSTICK_TIM_CLK/tick_hz)-1;

    //Clear the value of SVR
    *pSRVR &= ~(0x00FFFFFFFF);

    //load the value in to SVR
    *pSRVR |= count_value;

    //do some settings
    *pSCSR |= ( 1 << 1); //Enables SysTick exception request:
    *pSCSR |= ( 1 << 2);  //Indicates the clock source, processor clock source

    //enable the systick
    *pSCSR |= ( 1 << 0); //enables the counter

}
void number_to_str(uint8_t num,char *buf)
{
	if(num<10)
	{
		buf[0]='0';
		buf[1]=num+48;
	}
	else
	{
		buf[0]=(num/10)+48;
		buf[1]=(num%10)+48;
	}
}
char* time_to_string(RTC_time_t *pTime)
{
	//hh:mm:ss
	static char Time[9];
	Time[2]=':';
	Time[5]=':';
	number_to_str(pTime->hours,&Time[0]);
	number_to_str(pTime->hours,&Time[3]);
	number_to_str(pTime->hours,&Time[6]);
	Time[8]='\0';
	return Time;
}
char* date_to_string(RTC_time_t *pTime)
{
	//dd/mm/yy
	static char Date[9];
	Date[2]='/';
	Date[5]='/';
	number_to_str(pTime->hours,&Date[0]);
	number_to_str(pTime->hours,&Date[3]);
	number_to_str(pTime->hours,&Date[6]);
	Date[8]='\0';
	return Date;
}
const char* weekDays[] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
int main()
{

	RTC_date_t Curr_date;
	RTC_time_t Curr_Time;
/*	time_t now = time(NULL);

	// Convert to local time structure
	struct tm *local = localtime(&now);

	// Extract year, month, day, hour, minute, second
	Curr_date.year = (local->tm_year + 1900)%100;        // tm_year is years since 1900,2026->26
	Curr_date.month = local->tm_mon + 1;           // tm_mon is months since January (0-11)
	Curr_date.date= local->tm_mday;
	Curr_date.day= local->tm_wday;

	Curr_Time.hours = local->tm_hour;
	Curr_Time.minutes = local->tm_min;
	Curr_Time.seconds = local->tm_sec;
	Curr_Time.time_format = TIME_FORMAT_24HRS;*/

	Curr_date.day = FRIDAY;
	Curr_date.date = 15;
	Curr_date.month = 1;
	Curr_date.year = 21;

	Curr_Time.hours = 11;
	Curr_Time.minutes = 59;
	Curr_Time.seconds = 30;
	Curr_Time.time_format = TIME_FORMAT_12HRS_PM;

	if(!ds1307_init())
	{
		printf("Ds1307 Init failed\n");
		while(1);
	}
	init_systick_timer(1);
	ds1307_set_current_date(&Curr_date);
	ds1307_set_current_time(&Curr_Time);

	ds1307_get_current_date(&Curr_date);
	ds1307_get_current_time(&Curr_Time);

	char *am_pm;
	if(Curr_Time.time_format!=TIME_FORMAT_24HRS)
	{
		am_pm=Curr_Time.time_format?"PM":"AM";
		printf("Current time = %s %s\n",time_to_string(&Curr_Time),am_pm);//04:26:42
	}
	else
		printf("Current time=%s\n",time_to_string(&Curr_Time));//04:26:42
	printf("Current data=%s %s\n",date_to_string(&Curr_Time),weekDays[Curr_date.day]);//04:26:42
	while(1);
	return 0;
}

void SysTick_Handler(void)
{
	RTC_time_t current_time;
	RTC_date_t current_date;

	ds1307_get_current_time(&current_time);

	char *am_pm;
	if(current_time.time_format != TIME_FORMAT_24HRS)
	{
		am_pm = (current_time.time_format) ? "PM" : "AM";
		printf("Current time = %s %s\n",time_to_string(&current_time),am_pm);     // 04:25:41 PM
	}
	else
			printf("Current time = %s\n",time_to_string(&current_time));             // 04:25:41

	ds1307_get_current_date(&current_date);
	printf("Current date = %s <%s>\n",date_to_string(&current_date), weekDays[current_date.day]);
}
