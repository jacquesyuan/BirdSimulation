#include "simulation.h"
#include <cmath>

void wrapBoid ( Boid& bird , int width , int height)
{
   //边界处理
   if( bird.x >= width) bird.x = 0.0f;
   if( bird.x < 0.0f )  bird.x = width - 1.0f;
   if( bird.y >= height) bird.y = 0.0f;
   if(bird.y < 0.0f )    bird.y = height - 1.0f;
}

float distanceSquared( const Boid& a , const Boid& b)
{
   
   float dx = a.x - b.x;
   float dy = a.y - b.y;
   return dx*dx + dy*dy;

}

Vec2 separation(const Boid& bird , const std::vector<Boid>& birds , float radius)
{
   Vec2 result;
   result.x = 0;
   result.y = 0;

   for( const Boid& other : birds)
   {

      if( &other == &bird) continue;

      if( distanceSquared( other , bird) < radius*radius) 
      {
        result.x += bird.x - other.x;
         result.y += bird.y - other.y;
      }
   }
   return result;




}

int countNeighbors( const Boid& bird , const std::vector<Boid>& birds , float radius)
{
   int count = 0;
   for(const Boid& other : birds)
   {
      if( &other == &bird) continue;
      if( distanceSquared(bird, other) < radius*radius ) count++;
      
   }
   return count;

}


//限制速度，如果超速，用（限制速度/当前速度）得到的值去把速度分量削减一些
void limitSpeed( Boid& bird , float maxSpeed)
{

   float speedSquared = (bird.vx*bird.vx + bird.vy*bird.vy);

   if( speedSquared > maxSpeed*maxSpeed)
   {
      float speed = std::sqrt(speedSquared);
      float scale = maxSpeed/speed;

      bird.vx *= scale;
      bird.vy *= scale;

   }

}


//让自己的速度接近同伴的速度
Vec2 alignment(const Boid& bird, const std::vector<Boid>& birds, float radius)
{

   Vec2 result{}; // 邻居速度的总合
   int count = 0; // 符合体条件的数量


   //按次访问鸟群数组里面的鸟，用other保存引用，遇到自己则跳过
   for( const Boid& other : birds)
   {
      if( &other == &bird) continue;

      if( distanceSquared( bird , other) < radius*radius){

            result.x += other.vx;
            result.y += other.vy;
            count++;
      }
      
   }

   if ( count > 0 )
   { 
      //同伴速度的总和除以符合条件的同伴得到同伴平均速度 ， 我们去给自己加速度
      result.x = result.x / count - bird.vx;
      result.y = result.y / count - bird.vy;
   }
   
   return result;


}


Vec2 cohesion( const Boid& bird ,  const std::vector<Boid>& birds , float radius )
{  
   Vec2 result{};

   int count = 0;

   for ( const Boid& other : birds) 
   {
      if ( &other == &bird) continue;

      if ( distanceSquared( bird , other) < radius*radius)
      {
         result.x += other.x;
         result.y += other.y;
         count++;

      }

   }
    if( count > 0)
      {
         result.x = result.x / count - bird.x;
         result.y = result.y / count - bird.y;

      }

      return result;


}