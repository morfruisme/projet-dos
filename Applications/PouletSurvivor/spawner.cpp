#include "spawner.h"

#define RATE SPAWN_RATE



Spawner::Spawner(Clock* clock, Queue* q) {
  this->sem = new Semaphore();
  this->q = q;
  
  clock->subscribe(this->sem, SPAWN_RATE);
}

void Spawner::run() {
  int tick = 0;

  while (!quit) {
    sem->P();

    q->mut->lock();
    if (q->count < QUEUE_SIZE) {
      q->items[q->count] = 8 + tick / (RATE * HP_EVERY);
      q->count++;
    }
    q->mut->unlock();

    tick++;
  }
}
