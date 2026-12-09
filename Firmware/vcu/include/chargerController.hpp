#pragma once

#include <elapsedMillis.h>

class ChargerController {
  private:
    static inline elapsedMillis timeout;
    static inline bool enabled{true};

  public:
    static void poll();
};