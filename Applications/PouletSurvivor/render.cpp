#include <sextant/types.h>
#include <assets/generated/colors.h>
#include <assets/generated/grass.h>
#include <assets/generated/pigeon.h>
#include <assets/generated/mouse.h>
#include <assets/generated/wolf.h>
#include <assets/generated/bear.h>

#include "hal/multiboot.h"
#include "util.h"
#include "logic.h"
#include "render.h"

#define WIDTH  SCREEN_WIDTH
#define HEIGHT SCREEN_HEIGHT

#define SEED 6767

// row first !!!
volatile ui8_t frame_buf[WIDTH * HEIGHT];
extern volatile ui8_t* video;

extern State snapshot;



namespace draw {
  void rectangle(int x, int y, int w, int h, ui8_t color) {

    int x0 = x,     y0 = y    ;
    int x1 = x + w, y1 = y + h;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > WIDTH) x1 = WIDTH;
    if (y1 > HEIGHT) y1 = HEIGHT;
    
    for (int j = y0; j < y1; j++)
      for (int i = x0; i < x1; i++)
        frame_buf[i + j * WIDTH] = color;
  }

  void sprite(const ui8_t* sheet, int sheet_w, int clip_x, int clip_y, int clip_w, int clip_h, \
    int x, int y, bool flip) {
    
    int x0 = x, y0 = y;
    int x1 = x + clip_w, y1 = y + clip_h;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > WIDTH) x1 = WIDTH;
    if (y1 > HEIGHT) y1 = HEIGHT;
  
    for (int j = y0; j < y1; j++) {
      for (int i = x0; i < x1; i++) {
        int u = clip_x + (flip ? clip_w-1 - (i - x) : (i - x));
        int v = clip_y + (j - y);
        ui8_t color = sheet[u + v * sheet_w];

        if (color != 0) // discard 0
          frame_buf[i + j * WIDTH] = color;
      }
    }
  }

  void sprite(const ui8_t* sprite, int sprite_w, int sprite_h, int x, int y, bool flip) {
    draw::sprite(sprite, sprite_w, 0, 0, sprite_w, sprite_h, x, y, flip);
  }

  // assuming row only
  void frame(const ui8_t* sheet, int sheet_w, int sprite_w, int sprite_h, \
    int frame_count, int x, int y, int frame, bool flip) {

    draw::sprite(sheet, sheet_w, sprite_w * (frame % frame_count), 0, \
      sprite_w, sprite_h, x, y, flip);
  }



  void ground(const Point& p) {
    const ui8_t* sprite = grass_data;
    int w = GRASS_WIDTH;
    int h = GRASS_HEIGHT;

    int i0 = -pos_mod(p.x(), w);
    int j0 = -pos_mod(p.y(), h);

    for (int j = j0; j < HEIGHT; j += h)
      for (int i = i0; i < WIDTH; i += w)
        draw::sprite(sprite, w, h, i, j, false);
  }

  void slash(int x0, int y0, int x1, int y1, int r0, int r1, int len, int frame, int max_frame, int fade) {
    int dx = (x1 - x0)*(len + r1) / len;
    int dy = (y1 - y0)*(len + r1) / len;
    frame = frame % max_frame;
    
    for (int i1 = -r1; i1 < r1; i1++) {
      for (int j1 = -r1; j1 < r1; j1++) {
        int i0 = i1 - (x0 - x1), j0 = j1 - (y0 - y1);
        
        if (i1*i1 + j1*j1 < r1*r1 && i0*i0 + j0*j0 >= r0*r0) { // in slash area
          int d = dx*i0 + dy*j0;  // dot
          int dn = dy*i0 - dx*j0; // dot normal
          int max = dx*dx + dy*dy;
          int p = (dn > 0 ? 1 : -1) * (max - d) + max; // min p = 0, max p = +2max

          int a = (frame - fade) * 2*max;
          int b = (frame + 1) * 2*max;
          
          if (a < p * max_frame && p * max_frame < b) // sweep
            frame_buf[x0 + i0 + (y0 + j0) * WIDTH] = COL_BLUE;
        }
      }
    }
  }
}


void Render::hud(int tick) {
  if (!s.player.dead())
    draw::rectangle(5, 5, s.player.hp * 105 / (s.player.max_hp + 1), 10, COL_DARK_RED);
  else {
    if (end_tick == 0)
      end_tick = tick;
    
    int w = (tick - end_tick) * 10;
    draw::rectangle(0, 0, w, HEIGHT, COL_DARK_RED);

    // quit after animation
    if (w > 3 * SCREEN_WIDTH / 2)
      quit = true;
  }
}

void Render::render(int tick) {
  // no clear, draw over last frame

  int frame = 4 * tick / FRAME_RATE; // 4 images/s animations

  // offset, player in center thus : player.pos / SCALE - off = (WIDTH/2, HEIGHT/2)
  Point offset(s.player.pos.x() - WIDTH/2 , s.player.pos.y() - HEIGHT/2);

  draw::ground(s.player.pos);
  s.player.draw(frame);
  for (int i = 0; i < s.enemy_count; i++)
    s.enemies[i].draw(offset, frame);

  s.player.draw_effect(tick);
  hud(tick);

  // asm copy frame_buf to video
  const void* src = (void*)frame_buf;
  void* dst = (void*)video;
  ui32_t c = WIDTH * HEIGHT / 4;
  asm volatile("cld; rep movsl" : "+S"(src), "+D"(dst), "+c"(c) :: "memory");
}

void Render::run() {
  set_vga_mode13();
  set_palette_vga(palette_vga);
  clear_vga_screen(0);

  int tick = 0;
  while(!quit) {
    sem->P();

    mut->lock();
    s = snapshot;
    mut->unlock();
    
    render(tick++);
  }
}
