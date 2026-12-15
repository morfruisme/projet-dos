#pragma once

#include "game.h"
#include "util.h"

struct Entity {
  Point pos{0, 0};
  Point dir{1, 0};
  int speed = 0;

  int max_hp = 0;
  int hp = 0;
  ui8_t immune = 0;

  Entity() = default;
  Entity(Point pos, int speed, int hp) : pos(pos), speed(speed), max_hp(hp), hp(hp) {}

  bool dead() const { return hp < 0; };
  void update_pos(int rate);

  void damage(int amount, int time = TICK_RATE/2) {
    if (immune) return;
    hp -= amount;
    immune = time;
  }
};

struct Player : Entity {
  Point looking{1, 0};
  int range = 16;
  
  Player(int hp) : Entity(Point(0, 0), 100, hp) {}

  void draw(int frame) const;
  void draw_effect(int tick) const;
};

struct Enemy : Entity {  
  Enemy(Point pos, int hp) : Entity(pos, 20, hp) {}
  Enemy() : Enemy(Point(0, 0), 1) {}

  int kind() const { return (max_hp >= 20) + (max_hp > 40); }
  void draw(const Point& offset, int frame) const;
};
