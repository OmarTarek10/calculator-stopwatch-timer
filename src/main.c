#include "lcd.h"
#include "keypad.h"
#include "gpio.h"
#include "Calculator.h"
#include "time_operations.h"
#include "gptm.h"

#define NUM_OF_MODES            3

#define CALCULATOR_MODE         0
#define STOPWATCH_MODE          1
#define TIMER_MODE              2 

char keypadBuff[16];
int8 keypadBuffCntr = 0;

uint8 curMode = 0;

volatile uint16 timerModeSeconds = 0;
volatile uint8 timerModeActive = 0;
volatile uint8 timerModeTimeChanged = 1;

volatile uint16 stopwatchModeSeconds = 0;
volatile uint16 stopwatchModeActive = 0;
volatile uint8 stopwatchModeTimeChanged = 1;

void displayCurrentStatus(void);

void timer0ISR(void)
{
  if(timerModeSeconds == 0)
  {
    GPIO_write(PORTF_ID, PIN1_ID, GPIO_LOGIC_HIGH);
  }
  else
  {
    timerModeSeconds--;
    timerModeTimeChanged = 1;
  }
}

void timer1ISR(void)
{
  stopwatchModeSeconds++;
  stopwatchModeTimeChanged = 1;
}

void portdISR(void)
{
  if(!stopwatchModeActive)
  {
    Timer_Conf timer1Conf = {TIMER_DOUBLE_MODE, TIMER_PERIODIC_UP, TIMER_A, TIMER1_ID, 1, TA_HALT};
    GPTM_Init(&timer1Conf);
    stopwatchModeActive = 1;
    stopwatchModeTimeChanged = 1;
    displayCurrentStatus();
  }
  GPIO_interruptClear(PORTD_ID, PIN7_ID);
}

void portaISR(void)
{
  if(stopwatchModeActive)
  {
    GPTM_DeInit(TIMER1_ID);
    stopwatchModeActive = 0;
    displayCurrentStatus();
  }
  GPIO_interruptClear(PORTA_ID, PIN2_ID);
}

void porteISR(void)
{
  stopwatchModeSeconds = 0;
  stopwatchModeTimeChanged = 1;
  GPIO_interruptClear(PORTE_ID, PIN4_ID);
}

void diplayCurrentMode(const char* mode)
{
  LCD_clearScreen();
  LCD_displayString(mode);
  LCD_moveCursor(1, 0); 
}

void displayCurrentStatus(void)
{
  LCD_moveCursor(0, 11);
  LCD_displayCharacter('S');
  if(stopwatchModeActive)
  {
    LCD_displayCharacter('W');
  }
  else
  {
    LCD_displayCharacter('N');
  }
  
  LCD_displayString(" T");
  if(timerModeActive)
  {
    LCD_displayCharacter('W');
  }
  else
  {
    LCD_displayCharacter('N');
  }
  
  LCD_moveCursor(1, 0);
}

void calculatorMode(void)
{
  while(1)
  {
    keypadBuffCntr = 0;
    diplayCurrentMode("CALCULATOR");
    displayCurrentStatus();
    uint8 keypadChar;
    uint8 operationChar;
    while(1)
    {
      keypadChar = KEYPAD_read();
      if(keypadChar == '#')
      {
        keypadBuffCntr = 0;
        LCD_clearScreen();
        return;
      }
      if(keypadChar == 'D')
      {
        continue;
      }
      if((operationChar = CALCULATOR_recOperation(keypadChar)))
      {
        break;
      }
      LCD_displayCharacter(keypadChar);
      keypadBuff[keypadBuffCntr++] = keypadChar;
    }
    keypadBuff[keypadBuffCntr] = '\0';
    keypadBuffCntr = 0;
    
    CALCULATOR_recFirstNum(keypadBuff);
    LCD_displayCharacter(operationChar);
    
    while(1)
    {
      keypadChar = KEYPAD_read();
      if(keypadChar == '#')
      {
        keypadBuffCntr = 0;
        LCD_clearScreen();
        return;
      }
      if('A' == keypadChar || 'B' == keypadChar || 'C' == keypadChar || '*' == keypadChar)
      {
        continue;
      }
      if('D' == keypadChar)
      {
        break;
      }
      LCD_displayCharacter(keypadChar);
      keypadBuff[keypadBuffCntr++] = keypadChar;      
    }
    keypadBuff[keypadBuffCntr] = '\0';
    keypadBuffCntr = 0;
    
    CALCULATOR_recSecondNum(keypadBuff);
    LCD_displayCharacter('=');
    
    LCD_intgerToString(CALCULATOR_getResult());

    do
    {
      keypadChar = KEYPAD_read();
    }while('#' != keypadChar && 'D' != keypadChar);
    
    if('#' == keypadChar)
    {
      keypadBuffCntr = 0;
      return;
    }
  }
}

void stopwatchMode(void)
{
  while(1)
  {
    stopwatchModeTimeChanged = 0;
    char keypadStr[16];
    LCD_clearScreen();
    fromSecToTime(stopwatchModeSeconds, keypadStr);
    LCD_displayString(keypadStr);
    displayCurrentStatus();
    
    LCD_moveCursor(1, 0);
    LCD_displayString("SW1:menu");

    while(!stopwatchModeTimeChanged)
    {
      if(!GPIO_read(PORTF_ID, PIN4_ID))
      {
        while(!GPIO_read(PORTF_ID, PIN4_ID));
        return;
      }        
    }
  }
}

void timerMode(void)
{
  uint8 keypadChar; 
  keypadBuffCntr = 0;
  diplayCurrentMode("TIMER");
  displayCurrentStatus();
  if(!timerModeActive)
  {
    LCD_displayString("--:--");

    for(uint8 input = 0; input < 4; input++)
    {
      keypadChar = KEYPAD_read();
      if(keypadChar == 'D')
      {
        for(uint8 remaining = input; remaining < 4; remaining++)
        {
          keypadBuff[keypadBuffCntr++] = '0';
        }
        break;
      }
      if(keypadChar == '#')
      {
        keypadBuffCntr = 0;
        LCD_clearScreen();
        return;
      }
  
      keypadBuff[keypadBuffCntr++] = keypadChar;
      if(input < 2)
      {
        LCD_moveCursor(1, input);
      }
      else
      {
        LCD_moveCursor(1, input + 1);
      }
      LCD_displayCharacter(keypadChar);
    }
  
    keypadBuff[keypadBuffCntr] = '\0';
    while(keypadChar != 'D')
    {
      keypadChar = KEYPAD_read();
      if(keypadChar == '#')
      {
        keypadBuffCntr = 0;
        LCD_clearScreen();
        return;
      }
    }
    timerModeSeconds = fromTimeToSec(keypadBuff);
    keypadBuffCntr = 0;
    if(timerModeSeconds == 0xFFFF)
    {
      timerModeSeconds = 0;
      return;
    }
    Timer_Conf timer0Conf = {TIMER_DOUBLE_MODE, TIMER_PERIODIC_UP, TIMER_A, TIMER0_ID, 1, TA_HALT};
    GPTM_Init(&timer0Conf);
    timerModeActive = 1;
  }
  while(1)
  {
    timerModeTimeChanged = 0;
    char keypadStr[16];
    LCD_clearScreen();
    fromSecToTime(timerModeSeconds, keypadStr);
    LCD_displayString(keypadStr);
    displayCurrentStatus();
    
    LCD_moveCursor(1, 0);
    LCD_displayString("SW1:menu SW2:rst");

    while(!timerModeTimeChanged)
    {
      if(!GPIO_read(PORTF_ID, PIN0_ID))
      {
        while(!GPIO_read(PORTF_ID, PIN0_ID));
        GPTM_DeInit(TIMER0_ID);
        LCD_clearScreen();
        timerModeSeconds = 0;
        timerModeActive = 0;
        GPIO_write(PORTF_ID, PIN1_ID, GPIO_LOGIC_LOW);
        return;
      }
      if(!GPIO_read(PORTF_ID, PIN4_ID))
      {
        while(!GPIO_read(PORTF_ID, PIN4_ID));
        return;
      }        
    }
  }
  
}

void modeChooser()
{
  uint8 modeChosen = 0;
  uint8 getNext = 1;
  do{
    if(getNext)
    {
      getNext = 0;
      if(CALCULATOR_MODE == curMode)
      {
        diplayCurrentMode("Calculator");
        displayCurrentStatus();
        LCD_displayString("SW1 ok   SW2 nxt");
      }
      else if(STOPWATCH_MODE == curMode)
      {
        diplayCurrentMode("Stopwatch");
        displayCurrentStatus();
        LCD_displayString("SW1 ok   SW2 nxt");
      }
      else
      {
        diplayCurrentMode("Timer");
        displayCurrentStatus();
        LCD_displayString("SW1 ok   SW2 nxt");      
      }
    }
    if(!GPIO_read(PORTF_ID, PIN0_ID))
    {
      while(!GPIO_read(PORTF_ID, PIN0_ID));
      curMode++;
      if(NUM_OF_MODES <= curMode)
      {
        curMode = 0;
      }
      getNext = 1;
    }
    if(!GPIO_read(PORTF_ID, PIN4_ID))
    {
      while(!GPIO_read(PORTF_ID, PIN4_ID));
      modeChosen = 1;
    }
  }while(!modeChosen);
}

void main()
{
  LCD_init();
  KEYPAD_init();
  GPIO_init(PORTF_ID, FIRST_TWO_PINS | PIN4_ID);
  GPIO_init(PORTD_ID, PIN7_ID); 
  GPIO_init(PORTA_ID, PIN2_ID); 
  GPIO_init(PORTE_ID, PIN4_ID);
  GPIO_setDirection(PORTF_ID, PIN1_ID, GPIO_OUTPUT);
  GPIO_setDirection(PORTF_ID, PIN0_ID | PIN4_ID, GPIO_INPUT_PULLUP);
  GPIO_setDirection(PORTD_ID, PIN7_ID, GPIO_INPUT_PULLUP);
  GPIO_setDirection(PORTA_ID, PIN2_ID, GPIO_INPUT_PULLUP);
  GPIO_setDirection(PORTE_ID, PIN4_ID, GPIO_INPUT_PULLUP);
  
  GPIO_interruptEnable(PORTD_ID, PIN7_ID, GPIO_FALLING_EDGE);
  GPIO_interruptEnable(PORTA_ID, PIN2_ID, GPIO_FALLING_EDGE);
  GPIO_interruptEnable(PORTE_ID, PIN4_ID, GPIO_FALLING_EDGE);
  GPIO_setCallBack(PORTD_ID, portdISR);
  GPIO_setCallBack(PORTA_ID, portaISR);
  GPIO_setCallBack(PORTE_ID, porteISR);
  
  GPTM0_setCallBackA(timer0ISR);
  GPTM1_setCallBackA(timer1ISR);
  
  displayCurrentStatus();
  
  while(1)
  {
    modeChooser();
    if(CALCULATOR_MODE == curMode)
    {
      calculatorMode();
    }
    else if(STOPWATCH_MODE == curMode)
    {
      stopwatchMode();
    }
    else if(TIMER_MODE == curMode)
    {
      timerMode();
    }
  }
}
