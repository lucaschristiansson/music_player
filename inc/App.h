#ifndef _APP_H
#define _APP_H

#include "TinyTimber.h"
#include "sioTinyTimber.h"
#include "sciTinyTimber.h"

#include "LED.h"
#include "Button.h"
#include "ToneGenerator.h"
#include "MusicPlayer.h"
#include "Can.h"

#include <stdbool.h>

void printFm(char *format, int arg);

typedef struct
{
  Object super;
  char buffer[128];
  int index;
} App;

#define initApp() \
  {initObject(), {}, 0}


extern Button button;
extern ToneGenerator toneGenerator;
extern Led led;
extern MusicPlayer musicPlayer;
extern App app;
extern Serial sci0;
extern SysIO sio;
extern Can can0;

void reader(App *, int);
void receiver(App *, int);
void startApp(App *, int);


#endif
