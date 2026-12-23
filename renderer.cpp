#include "renderer.h"
#include <MiniFB.h>

void drawBoid( const Boid& bird , std::vector<unsigned int>& pixels , int width)
{
      //二维转换坐标给数组
      int x = static_cast<int>(bird.x);
      int y = static_cast<int>(bird.y);

      //画点
      pixels[y*width + x] = MFB_RGB(255,255,255);


}
