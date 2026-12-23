#include "simulation.h"
#include "renderer.h"

#include <MiniFB.h>
#include <vector>
#include <algorithm>
#include <iostream>

#include <cstddef>

int main()
{  

   //创建一群鸟
   std::vector<Boid> birds;

   for (int i = 0 ; i < 30 ;i++)
   {  Boid bird{};
      bird.x = 100.0f + (i % 10) * 50.0f;
      bird.y = 100.0f + (i / 10) * 80.0f;
      bird.vx = 0.5f;
      bird.vy = 0.25f;

      birds.push_back(bird);
  
   };

   int firstCount = countNeighbors(birds[0] , birds , 60.0f);
   int secondCount = countNeighbors(birds[1] , birds , 60.0f);
   std::cout<<"firstCount = "<<firstCount<<'\n';
   std::cout<<"secondCount ="<<secondCount<<'\n';

   Vec2 force = separation(birds[0] , birds , 60.0f);
   std::cout<<"force.x ="<<force.x<<'\n';
   std::cout<<"force.y ="<<force.y<<'\n';

   //窗口的数值

   int width = 800;
   int height = 600;

   //创建一个mfb_window指针来保存窗口地址，而mfb_open则是打开函数
   mfb_window* window = mfb_open("Bird Simulation" , width , height);

   //检查空指针
   if ( window == nullptr) return 1;

   //有了窗口还得有像素，创建一个像素数组，一共W*H个像素点，初始化均为0
   std::vector<unsigned int> pixels( width*height , 0);

   //创建成功进入循环，其中mfb_update_ex()为显示且处理，pixels.data()为获取地址
   //pixels是对象,pixels[0]是颜色值
   //pixels.data() 返回指向第一个像素元素的指针
   mfb_set_target_fps(60);

     const SimulationParams params{};
   
   while( mfb_update_ex(window , pixels.data() , width , height) == MFB_STATE_OK)
   {  

      //清空画面，用 std::fill 把所有像素设为 0，即黑色
      std::fill(pixels.begin(), pixels.end(),0);

      const std::vector<Boid> previousBirds = birds;


    


      for( std::size_t i = 0 ; i < birds.size() ; ++i)
      {
         Boid& bird = birds[i];
         const Boid& previous = previousBirds[i];

         Vec2 avoidance = separation(previous , previousBirds ,params.separationRadius);

         Vec2 matching = alignment( previous , previousBirds , params.alignmentRadius);

         Vec2 centering = cohesion(previous , previousBirds , params.cohesionRadius);
         
         bird.vx += matching.x * params.alignmentWeight;
         bird.vy += matching.y * params.alignmentWeight;

         bird.vx += centering.x * params.cohesionWeight;
         bird.vy += centering.y * params.cohesionWeight;



         bird.vx += avoidance.x*params.separationWeight;
         bird.vy += avoidance.y*params.separationWeight;

          limitSpeed(bird , params.maxSpeed);

      }
      
      for( Boid& bird: birds)
      {

         //更新位置
         bird.x += bird.vx;
         bird.y += bird.vy;

        

         wrapBoid (bird , width , height);

         drawBoid ( bird , pixels , width);

      }
      
       if(!mfb_wait_sync(window)) break;

   }

   return 0;
}