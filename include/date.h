
#ifndef DATE_H
#define DATE_H



typedef struct date* Date;

int isValidDate(int year, int month, int day, int hour, int minutes);
Date createDate(int year, int month, int day, int hour, int minutes);
void deleteDate(Date date);

int getDay(Date date);
int getMonth(Date date);
int getYear(Date date);
int getHour(Date date);
int getMinutes(Date date);


int compareEqualDates(Date date1, Date date2);
int sameDay(Date date1, Date date2);
int earliestDate(Date date1, Date date2);
int oldestDay(Date date1, Date date2);
Date sumMinutes(Date date, int duration);



#endif