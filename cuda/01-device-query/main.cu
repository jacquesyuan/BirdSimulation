#include <iostream>
#include <cuda_runtime.h>
#include <cstdio>

// __global__ 是 CUDA 扩展，表示这是 GPU 核函数
// 重点！！！这个核函数由 CPU 发起（提交），在 GPU 上执行。
__global__ void helloGPU( unsigned int count)
{ 

  

  unsigned int id = blockIdx.x * blockDim.x + threadIdx.x;

  if (id >= count) return;

  printf("block=%u thread=%u id=%u\n", blockIdx.x, threadIdx.x, id);
}




int main()
{


  int deviceCount = 0;
  
  //cudaError_t是接受cuda定义的错误状态类型
  // &deviceCount取变量地址
  // cudaGetDeviceCount是在cpu上执行的一个host端调用，查询可调用的cuda显卡 
  // cudaGetDeviceCount会把查询到的数量直接写入括号里面的引用 ，这样我们一开始的deviceCount有具体数量了，同时这个函数会返回一个成功或者失败
  cudaError_t status = cudaGetDeviceCount( &deviceCount);

  //先检查状态是否成功
  if( status != cudaSuccess) 
    {
      std::cout<< cudaGetErrorString(status)<<'\n';
      return 1;
    }


  //成功再输出（cpu端口的输出）
  std::cout<<"deviceCount ="<<deviceCount<<'\n';
  

    const unsigned int elementCount = 10;
    const unsigned int threadsPerBlock = 4;

    int blockCount = (elementCount + threadsPerBlock - 1) / threadsPerBlock



  //核函数名<<<线程块block数量, 每个线程块thread里的线程数量>>>(核函数参数);
  //每个thread都会执行函数，若是<<<2,3>>>则会打印六次
  helloGPU<<<blockCount,threadsPerBlock>>>(elementCount);


  //上面helloGPU的执行是GPU在干，他和cpu是异步启动的，在这里cpu需要等gpu执行完才往下走，不写下面的，cpu就不会等gpu，因为他们是异步的
  status = cudaDeviceSynchronize();
  
  //每一次status有新值，都需要检查
  if ( status != cudaSuccess) 
  {
    std::cout<<"Kernel launch failed : "<<cudaGetLastError(status)<<'\n';
    return 1;

  }
  if ( status != cudaSuccess) 
  {
    std::cout<<"GPU execution failed : "< cudaDeviceSynchronize(status)<<'\n';
    return 1;

  }

  



  return 0;
}


//host : cpu端，负责控制程序，查询设备，启动GPU任务，main运行于此
//device： gpu端，负责计算执行
//cuda其实是c++ with GPU拓展，,cu结尾，用nvcc编译