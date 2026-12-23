#pragma once

#include "boid.h"
#include <vector>

void wrapBoid(Boid& bird, int width, int height);
float distanceSquared(const Boid& a, const Boid& b);
Vec2 separation(const Boid& bird, const std::vector<Boid>& birds, float radius);
int countNeighbors(const Boid& bird, const std::vector<Boid>& birds, float radius);

void limitSpeed( Boid& bird , float maxSpeed);

Vec2 alignment ( const Boid& bird , const std::vector<Boid>& birds , float radius);

Vec2 cohesion ( const Boid& bird , const std::vector<Boid>& birds , float radius);