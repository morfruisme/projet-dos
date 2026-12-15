#include <assets/generated/colors.h>
#include <assets/generated/pigeon.h>
#include <assets/generated/mouse.h>
#include <assets/generated/wolf.h>
#include <assets/generated/bear.h>

#include "render.h"
#include "entity.h"

void Entity::update_pos(int rate) {
  pos = pos + (dir.normalized() * speed) / rate;
}

void Player::draw(int frame) const {
  int x = SCREEN_WIDTH/2;
  int y = SCREEN_HEIGHT/2;
  draw::frame(pigeon_data, PIGEON_WIDTH, 16, 16, PIGEON_FRAMES, x - 8, y - 8, frame, dir.x() < 0);
}

void Player::draw_effect(int tick) const {
  int x = SCREEN_WIDTH/2;
  int y = SCREEN_HEIGHT/2;
  int len = 10;
  Point d = looking.normalized() * len;
  draw::slash(x, y, x + d.x(), y + d.y(), range, 10, len, tick, 20, 10);
}

ui8_t* get_sheet(int kind) {
  switch (kind) {
    case 0:  return mouse_data;
    case 1:  return wolf_data;
    default: return bear_data;
  }
}

void Enemy::draw(const Point& offset, int frame) const {
  if (dead()) return;
  
  int x = pos.x() - offset.x();
  int y = pos.y() - offset.y();
   
  const ui8_t* sheet = get_sheet(kind());
  draw::frame(sheet, 64, 16, 16, 4, x - 8, y - 8, frame, dir.x() < 0);

  if (hp < max_hp) {
    draw::rectangle(x - 6, y - 11, 12, 2, 5);
    draw::rectangle(x - 6, y - 11, 12 * hp / max_hp, 2, COL_RED);
  }
}
