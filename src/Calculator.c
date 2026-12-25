#include "Calculator.h"
#include <stdlib.h>

static uint16 firstNum = 0;
static char symbol = 0;
static uint16 secondNum = 0;

void CALCULATOR_recFirstNum(char* str)
{
  firstNum = atoi(str);
}

uint8 CALCULATOR_recOperation(const char keypadSymbol)
{
  if('A' == keypadSymbol)
  {
    symbol = '+';
  }
  else if('B' == keypadSymbol)
  {
    symbol = '-';
  }
  else if('C' == keypadSymbol)
  {
    symbol = '/';
  }
  else if('*' == keypadSymbol)
  {
    symbol = '*';
  }
  else 
  {
    return 0;
  }
  return symbol;
}

void CALCULATOR_recSecondNum(char* str)
{
  secondNum = atoi(str);
}

int CALCULATOR_getResult(void)
{
  if('+' == symbol)
  {
    return firstNum + secondNum;
  }
  else if('-' == symbol)
  {
    return firstNum - secondNum;
  }
  else if('*' == symbol)
  {
    return firstNum * secondNum;
  }
  else
  {
    return firstNum / secondNum;
  }
}