#pragma once

// 一只鸟的位置与每帧位移量。
struct Boid
{
    float x;
    float y;
    float vx;
    float vy;
};

// 用于保存二维方向或累加结果。
struct Vec2
{
    float x;
    float y;
};
