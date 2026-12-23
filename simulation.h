#pragma once

#include "boid.h"
#include <vector>

struct SimulationParams
{
  float separationRadius = 60.0f;
  float alignmentRadius = 100.0f;
  float cohesionRadius = 100.0f;
  float separationWeight = 0.001f;
  float alignmentWeight = 0.05f;
  float cohesionWeight = 0.0005f;
  float maxSpeed = 2.0f;

};

void wrapBoid(Boid& bird, int width, int height);

float distanceSquared(const Boid& a, const Boid& b);

Vec2 separation(const Boid& bird, const std::vector<Boid>& birds, float radius);

int countNeighbors(const Boid& bird, const std::vector<Boid>& birds, float radius);

void limitSpeed( Boid& bird , float maxSpeed);

Vec2 alignment ( const Boid& bird , const std::vector<Boid>& birds , float radius);

Vec2 cohesion ( const Boid& bird , const std::vector<Boid>& birds , float radius);