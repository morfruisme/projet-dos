#include "util.h"



float fsqrt(float x) {
  float r;
  asm("fsqrt" : "=t"(r) : "0"(x));
  return r;
}

int pos_mod(int a, int b) {
  int r = a % b;
  return r < 0 ? r + b : r;
}

Point Point::normalized() const {
  float x = static_cast<float>(this->_x);
  float y = static_cast<float>(this->_y);

  float n = fsqrt(x*x + y*y);
  if (n < .0001f)
    return Point(0, 0);
  
  return raw(
    static_cast<int>(x * scale / n),
    static_cast<int>(y * scale / n)
  );
}



extern "C" {
  void* memcpy(void* dst, const void* src, size_t n) {
    void* ret = dst;
    asm volatile("cld; rep movsb" : "+D"(dst), "+S"(src), "+c"(n) :: "memory");
    return ret;
  }

  void* memset(void* dst, int c, size_t n) {
    void* ret = dst;
    asm volatile("cld; rep stosb" : "+D"(dst), "+c"(n) : "a"(c) : "memory");
    return ret;
  }
}
