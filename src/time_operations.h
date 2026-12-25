#ifndef TIME_OPERATIONS_H
#define TIME_OPERATIONS_H

#include "std_types.h"

uint16 fromTimeToSec(char* str);
void fromSecToTime(uint16 seconds, char str[]);

#endif