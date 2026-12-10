#ifndef INTERNET_PROTOCOL_H
#define INTERNET_PROTOCOL_H

#include "constants.h"

struct time_hms
{
    int hour;
    int minute;
    int second;
};

struct internet_protocol
{
    time_hms start;
    time_hms finish;
    long long received;
    long long sent;
    char program[MAX_STRING_SIZE];
};

#endif