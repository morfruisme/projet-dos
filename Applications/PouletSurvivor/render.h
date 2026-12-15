#pragma once

#include <sextant/types.h>
#include <sextant/Activity/Threads.h>
#include <sextant/Synchronisation/Mutex/Mutex.h>
#include <sextant/Synchronisation/Semaphore/Semaphore.h>
#include <drivers/vga.h>

#include "game.h"
#include "logic.h"

extern volatile ui8_t frame_buf[SCREEN_WIDTH * SCREEN_HEIGHT];



namespace draw {
  void rectangle(int x, int y, int w, int h, ui8_t color);
  void slash(int x0, int y0, int x1, int y1, int r0, int r1, int len, int frame, int max_frame, int fade);

  void sprite(const ui8_t* sheet, int sheet_w, int clip_x, int clip_y, int clip_w, int clip_h, int x, int y, bool flip);
  void sprite(const ui8_t* sprite, int sprite_w, int sprite_h, int x, int y, bool flip);
  void frame(const ui8_t* sheet, int sheet_w, int sprite_w, int sprite_h, int frame_count, int x, int y, int frame, bool flip); // assuming row only

  
}



class Render : public Threads {
  Semaphore* sem;

  Mutex* mut;
  State s;

  int end_tick = 0;
  
  void run();
  void render(int frame);
  void hud(int frame);
  
public:
  Render(Clock* clock, Mutex* mut) : mut(mut) {
    this->sem = new Semaphore();
    clock->subscribe(this->sem, FRAME_RATE);
  }
};
