#ifndef _APP_H
#define _APP_H

#include <stdbool.h>
#include "TinyTimber.h"

typedef struct
{
  Object super;
  char buffer[128];
  int index;
} App;

#define initApp() \
  {initObject(), {}, 0}

void reader(App *, int);
void receiver(App *, int);
void startApp(App *, int);

void print_str(char *);
void print_fm(char *format, int arg);

#endif
