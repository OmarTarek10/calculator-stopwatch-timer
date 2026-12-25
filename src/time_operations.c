#include "time_operations.h"
#include <stdlib.h>
#include "basic_operations.h"

uint16 fromTimeToSec(char* str)
{
  char minStr[3] = {str[0], str[1], '\0'};
  char secStr[3] = {str[2], str[3], '\0'};
  
  uint8 min = atoi(minStr);
  uint8 sec = atoi(secStr);
  
  if(min > 59)
  {
    return 0xFFFF;
  }
  
  if(sec > 59)
  {
    return 0xFFFF;
  }
    
  
  return sec + (min * 60);
}

void fromSecToTime(uint16 seconds, char str[])
{
  uint8 strCntr = 0;
  uint8 minPart = seconds / 60;
  uint8 secPart = seconds % 60;
 
  
  char minStr[3];
  char secStr[3];
  
  itoa(minPart, minStr, 10);
  itoa(secPart, secStr, 10);
  
  if(minPart < 10)
  {
    str[strCntr++] = '0';
    str[strCntr++] = minStr[0];
  }
  else
  {
    str[strCntr++] = minStr[0];
    str[strCntr++] = minStr[1];
  }
  
  str[strCntr++] = ':';
  
  if(secPart < 10)
  {
    str[strCntr++] = '0';
    str[strCntr++] = secStr[0];
  }
  else
  {
    str[strCntr++] = secStr[0];
    str[strCntr++] = secStr[1];
  }
  
  str[strCntr] = '\0';
}