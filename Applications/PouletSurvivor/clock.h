#pragma once

#include <sextant/types.h>
#include <sextant/Activity/Threads.h>
#include <sextant/Synchronisation/Semaphore/Semaphore.h>
#include <drivers/timer.h>

#define SUB_MAX 8

extern bool quit;

class Clock : public Threads {
  Timer* timer;
  
  int sub_count = 0;
  Semaphore* sems[SUB_MAX];
  int rates[SUB_MAX];

  void run();

public:
  Clock(Timer* timer) : timer(timer) {}
  void subscribe(Semaphore* sem, int rate);
};
