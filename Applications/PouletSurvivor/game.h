#include <drivers/timer.h>

#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 200

// timer freq in Sextant_main
#define TIMER_RATE 1000
#define TICK_RATE 240
#define FRAME_RATE 60
#define SPAWN_RATE 10

#define MAX_ENEMIES 256

// 10e-4 precision
#define FIXED_POINT_PRECISION 1000

void game(Timer* timer);
