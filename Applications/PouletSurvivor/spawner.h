#pragma once

#include "Applications/PouletSurvivor/clock.h"
#include "sextant/Activity/Threads.h"
#include "sextant/Synchronisation/Mutex/Mutex.h"
#include "sextant/Synchronisation/Semaphore/Semaphore.h"

#include "game.h"

#define QUEUE_SIZE 10
#define HP_EVERY 1



struct Queue {
  Mutex* mut = new Mutex();
  int count = 0;
  int items[10];
};



class Spawner : public Threads {
  Semaphore* sem;
  Queue* q;

public:
  Spawner(Clock* clock, Queue* q);

private:
  void run();
};
