#pragma once

#include "sextant/types.h"



float fsqrt(float x);
int pos_mod(int a, int b);

// fixed point
class Point {
  static const int scale = 1000;
  int _x = 0;
  int _y = 0;

  static Point raw(int x, int y) {
    Point p;
    p._x = x;
    p._y = y;
    return p;
  }

public:
  Point() = default;
  Point(int x, int y) : _x(x * scale), _y(y * scale) {}

  int x() const { return _x / scale; }
  int y() const { return _y / scale; }

  Point operator+(const Point& d) const { return raw(_x + d._x, _y + d._y); }
  Point operator-(const Point& d) const { return raw(_x - d._x, _y - d._y); }
  Point operator*(const int s) const { return raw(_x * s, _y * s); }
  Point operator/(const int s) const { return raw(_x / s, _y / s); }

  int dist2(const Point& p) const {
    int dx = (_x - p._x) / scale;
    int dy = (_y - p._y) / scale;
    return dx*dx + dy*dy;
  }

  Point normalized() const;
};



class Random {
  ui32_t state;

public:
  Random(ui32_t seed) : state(seed) {}
  
  ui32_t next() {
    state = rand(state);
    return state;
  }

  // evenly distributed
  Point dir() {
    const int max = 10000;
    int x;
    int y;
    
    do {
      x = next() % (2*max) - max;
      y = next() % (2*max) - max;
    } while ((x == 0 && y == 0) || x*x + y*y > max*max);

    return Point(x, y).normalized();
  }

  static ui32_t rand(ui32_t x) { // lowbias32
    x ^= x >> 16;
    x *= 0x7feb352dU;
    x ^= x >> 15;
    x *= 0x846ca68bU;
    x ^= x >> 16;
    return x;
  }

  static ui32_t rand3d(ui32_t x, ui32_t y, ui32_t z) {
    return rand(x ^ rand(y ^ rand(z)));
  }
};
