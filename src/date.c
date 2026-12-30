#include <stdlib.h>
#include "date.h"

struct date {
    int year;
    int month;
    int day;
    int hour;
    int minutes;
};

static int daysInMonth(int year, int month) {
    static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month < 1 || month > 12) return 0;
    if (month == 2 && year % 4 == 0 && (year % 100 != 0 || year % 400 == 0)) return 29;
    return days[month - 1];
}

int isValidDate(int year, int month, int day, int hour, int minutes) {
    return year >= 1 && year <= 9999 && day >= 1 && day <= daysInMonth(year, month)
        && hour >= 0 && hour < 24 && minutes >= 0 && minutes < 60;
}

Date createDate(int year, int month, int day, int hour, int minutes) {
    Date date = malloc(sizeof(struct date));
    if (date == NULL) return NULL;
    date->year = year;
    date->month = month;
    date->day = day;
    date->hour = hour;
    date->minutes = minutes;
    return date;
}

void deleteDate(Date date) { free(date); }
int getDay(Date date) { return date->day; }
int getMonth(Date date) { return date->month; }
int getYear(Date date) { return date->year; }
int getHour(Date date) { return date->hour; }
int getMinutes(Date date) { return date->minutes; }

int compareEqualDates(Date a, Date b) {
    return a->year == b->year && a->month == b->month && a->day == b->day
        && a->hour == b->hour && a->minutes == b->minutes;
}

int sameDay(Date a, Date b) {
    return a->year == b->year && a->month == b->month && a->day == b->day;
}

int earliestDate(Date a, Date b) {
    if (a->year != b->year) return a->year < b->year;
    if (a->month != b->month) return a->month < b->month;
    if (a->day != b->day) return a->day < b->day;
    if (a->hour != b->hour) return a->hour < b->hour;
    return a->minutes < b->minutes;
}

int oldestDay(Date a, Date b) {
    if (a->year != b->year) return a->year < b->year;
    if (a->month != b->month) return a->month < b->month;
    return a->day < b->day;
}

/* The duration is non-negative. Carry minutes across calendar boundaries. */
Date sumMinutes(Date date, int duration) {
    if (date == NULL || duration < 0) return NULL;
    long long total = (long long)date->hour * 60 + date->minutes + duration;
    int year = date->year, month = date->month, day = date->day;
    long long extraDays = total / 1440;
    while (extraDays > 0) {
        int remaining = daysInMonth(year, month) - day;
        if (extraDays <= remaining) {
            day += (int)extraDays;
            break;
        }
        extraDays -= remaining + 1;
        day = 1;
        if (++month == 13) { month = 1; year++; }
    }
    return createDate(year, month, day, (int)((total % 1440) / 60), (int)(total % 60));
}
