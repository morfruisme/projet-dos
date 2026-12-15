#include <sextant/types.h>
#include <drivers/vga.h>

#include "game.h"
#include "clock.h"



bool quit = false;

void Clock::subscribe(Semaphore* sem, int rate) {
  sems[sub_count] = sem;
  rates[sub_count] = rate;
  sub_count++;
}

void Clock::run() {
  int step = TIMER_RATE / TICK_RATE;
  int next = timer->get_ticks();
  ui32_t tick = 0;

  while (!quit) {
    next += step;
    while (timer->get_ticks() < next)
      Yield();

    for (int i = 0; i < sub_count; i++) {
      if (tick % (TICK_RATE / rates[i]) == 0)
        sems[i]->V();
    }
    tick++;
  }
}

