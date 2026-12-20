#include <MiniFB.h>
#include <vector>

struct Boid
{
   float x ;
   float y ;
   float vx;
   float vy;

};

int main()
{  

   //创建一只鸟
   Boid bird
   {
      400.0f,300.0f,-0.5f,-0.5f
   };


   int width = 800;
   int height = 600;

   //创建一个mfb_window指针来保存窗口地址，而mfb_open则是打开函数
   mfb_window* window = mfb_open("Bird Simulation" , width , height);

   //检查空指针
   if ( window == nullptr) return 1;
   

   //创建一个像素数组，一共W*H个像素点，初始化均为0
   std::vector<unsigned int> pixels( width*height , 0);




   int x = static_cast<int>(bird.x);
   int y = static_cast<int>(bird.y);

   pixels[y*width + x] = MFB_RGB(255,255,255);




   //创建成功进入循环，其中mfb_update_ex()为显示且处理，pixels.data()为获取地址
   //pixels是对象,pixels[0]是颜色值
   //pixels.data()是起始地址，这和c语言中的int array[] , array是数组首地址是一样的，在C++STL中，我们用创建vector的名称.data去描述首地址
   mfb_set_target_fps(60);
   while( mfb_update_ex(window , pixels.data() , width , height) == MFB_STATE_OK)
   {
      pixels[y*width + x] = 0;
      
      bird.x += bird.vx;
      bird.y += bird.vy;


      if( bird.x >= width) bird.x = 0.0f;
      if( bird.x < 0.0f )  bird.x = width - 1.0f;
      if( bird.y >= height) bird.y = 0.0f;
      if(bird.y < 0.0f )    bird.y = height - 1.0f;




      x = static_cast<int>(bird.x);
      y = static_cast<int>(bird.y);

      pixels[y*width + x] = MFB_RGB(255,255,255);
      if(!mfb_wait_sync(window)) break;
      

   }


   return 0;
}