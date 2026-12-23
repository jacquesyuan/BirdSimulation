#pragma once

#include "boid.h"
#include <vector>

// 调用前，鸟的位置应已由 wrapBoid 调整到窗口范围内。
void drawBoid(const Boid& bird, std::vector<unsigned int>& pixels, int width);
