#pragma once

#include "Body.h"

bool overlaps(const Body& a, const Body& b);

bool resolveCollision(Body& a, Body& b, float restitution);

struct SweepHit {
	bool found = false;
	float time = 0.0f;
	sf::Vector2f normal{};
};

SweepHit sweepAABB(const Body& moving, const Body& obstacle, float maxTime);

void reflectVelocity(Body& body, sf::Vector2f normal, float restitution);