#pragma once

#include <sextant/types.h>
#include <sextant/Activity/Threads.h>
#include <sextant/Synchronisation/Mutex/Mutex.h>
#include <sextant/Synchronisation/Semaphore/Semaphore.h>
#include <drivers/Keyboard.h>

#include "entity.h"
#include "game.h"
#include "util.h"
#include "spawner.h"
#include "clock.h"

#define SPAWN_RADIUS 3 * SCREEN_WIDTH / 4



struct State {
  bool paused = false;

  Player player{50};

  int enemy_count = 0;
  Enemy enemies[MAX_ENEMIES] = {};
};



class Logic : public Threads {
  Semaphore* sem;
  Keyboard* kb;

  Mutex* mut;
  State s;
  Queue* q; // enemy queue

  Random rand{6767}; // six seven
  
public:
  Logic(Clock* clock, Keyboard* kb, Mutex* mut, Queue* q);

private:
  void run();
  void update(int tick);
  void update_hp(int tick);
};
