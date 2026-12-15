#include <sextant/Synchronisation/Semaphore/Semaphore.h>
#include <sextant/Synchronisation/Mutex/Mutex.h>
#include <Applications/PouletSurvivor/clock.h>
#include <Applications/PouletSurvivor/logic.h>
#include <Applications/PouletSurvivor/render.h>

#include <drivers/Keyboard.h>

#include "spawner.h"
#include "game.h"



void game(Timer* timer) {
  Keyboard* kb = new Keyboard();

  Mutex* mut_state = new Mutex();
  Queue* q = new Queue();
  
  Clock* clock = new Clock(timer);
  Logic* logic = new Logic(clock, kb, mut_state, q);
  Render* render = new Render(clock, mut_state);
  Spawner* spawner = new Spawner(clock, q);

  clock->start();
  logic->start();
  render->start();
  spawner->start();
}
