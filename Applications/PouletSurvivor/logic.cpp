#include "Applications/PouletSurvivor/spawner.h"
#include "sextant/Synchronisation/Semaphore/Semaphore.h"
#include "util.h"
#include "logic.h"

#define RATE TICK_RATE

State snapshot;



Logic::Logic(Clock* clock, Keyboard* kb, Mutex* mut, Queue* q) {
  this->sem = new Semaphore();
  this->kb = kb;
  this->mut = mut;
  this->q = q;
  
  clock->subscribe(this->sem, RATE);
}

void Logic::run() {
  int tick = 0;
  while (!quit) {
    sem->P();

    if (!s.paused)
      update(tick++);

    mut->lock();
    snapshot = s;
    mut->unlock();
  }
}

void Logic::update(int tick) {
  int x = 0, y = 0;
  if (kb->is_pressed(AZERTY::K_D))
    x += 1;
  if (kb->is_pressed(AZERTY::K_Q))
    x -= 1;
  if (kb->is_pressed(AZERTY::K_S))
    y += 1;
  if (kb->is_pressed(AZERTY::K_Z))
    y -= 1;
  s.player.dir = Point(x, y);

  // update positions
  s.player.update_pos(RATE);
  if (s.player.dir.x() + s.player.dir.y() != 0)
    s.player.looking = s.player.dir;

  for (int i = 0; i < s.enemy_count; i++)
    s.enemies[i].update_pos(RATE);

  // damage enemies
  for (int i = 0; i < s.enemy_count; i++) {
    Point p = s.player.pos + s.player.looking.normalized() * s.player.range;
    if (p.dist2(s.enemies[i].pos) < 15*15)
      s.enemies[i].damage(5, TICK_RATE/4);
  }

  // spawn enemies
  {
    // copy queue
    q->mut->lock();
    int count = q->count;
    int hps[QUEUE_SIZE];
    for (int i = 0; i < count; i++)
      hps[i] = q->items[i];
    q->count = 0;
    q->mut->unlock();

    while (count > 0 && s.enemy_count < MAX_ENEMIES) {
      Point dir = rand.dir();
      s.enemies[s.enemy_count] = Enemy{s.player.pos + dir * SPAWN_RADIUS, hps[count-1]};
      count--;
      s.enemy_count++;
    }
  }
  
  // enemies look at player
  for (int i = 0; i < s.enemy_count; i++)
    s.enemies[i].dir = s.player.pos - s.enemies[i].pos;

  // fade immune
  if (s.player.immune)
    s.player.immune--;
  for (int i = 0; i < s.enemy_count; i++)
    if (s.enemies[i].immune)
        s.enemies[i].immune--;

  update_hp(tick);
}

void Logic::update_hp(int tick) {
  if (s.player.immune > 0)
    return;
  
  for (int i = 0; i < s.enemy_count; i++) {
    if (!s.enemies[i].dead() && s.player.pos.dist2(s.enemies[i].pos) < 12*12) {
      s.player.damage(5);
      break;
    }
  }

  if (s.player.hp < 0)
    s.paused = true;
}
