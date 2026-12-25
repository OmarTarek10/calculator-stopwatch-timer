#ifndef CALCULATOR_H
#define CALCULATOR_H

#include "std_types.h"

void CALCULATOR_recFirstNum(char* str);
uint8 CALCULATOR_recOperation(const char keypadSymbol);
void CALCULATOR_recSecondNum(char* str);
int CALCULATOR_getResult(void);

#endif
