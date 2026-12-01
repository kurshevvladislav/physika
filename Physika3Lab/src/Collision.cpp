#include "Collision.h"

#include <limits>

namespace {

	constexpr float kPenetrationSlop = 0.01f;
	constexpr float kCorrectionPercent = 0.8f;
	constexpr float kAxisEpsilon = 1e-6f;

}  // namespace

bool overlaps(const Body& a, const Body& b) {
	const bool overlapX =
		a.position.x - a.halfSize.x < b.position.x + b.halfSize.x &&
		a.position.x + a.halfSize.x > b.position.x - b.halfSize.x;

	const bool overlapY =
		a.position.y - a.halfSize.y < b.position.y + b.halfSize.y &&
		a.position.y + a.halfSize.y > b.position.y - b.halfSize.y;

	return overlapX && overlapY;
}

bool resolveCollision(Body& a, Body& b, float restitution) {
	const float deltaX = b.position.x - a.position.x;
	const float deltaY = b.position.y - a.position.y;

	const float overlapX = (a.halfSize.x + b.halfSize.x) - std::fabs(deltaX);
	const float overlapY = (a.halfSize.y + b.halfSize.y) - std::fabs(deltaY);

	if (overlapX <= 0.0f || overlapY <= 0.0f) {
		return false;
	}

	sf::Vector2f normal;
	float penetration = 0.0f;

	if (overlapX < overlapY) {
		normal = sf::Vector2f{ deltaX < 0.0f ? -1.0f : 1.0f, 0.0f };
		penetration = overlapX;
	}
	else {
		normal = sf::Vector2f{ 0.0f, deltaY < 0.0f ? -1.0f : 1.0f };
		penetration = overlapY;
	}

	const float invMassA = a.getInvMass();
	const float invMassB = b.getInvMass();
	const float invMassSum = invMassA + invMassB;

	if (invMassSum <= 0.0f) {
		return false;
	}

	const float correctionMagnitude =
		std::max(penetration - kPenetrationSlop, 0.0f) / invMassSum *
		kCorrectionPercent;
	const sf::Vector2f correction = normal * correctionMagnitude;

	a.position -= correction * invMassA;
	b.position += correction * invMassB;

	const sf::Vector2f relativeVelocity = b.velocity - a.velocity;
	const float velocityAlongNormal =
		relativeVelocity.x * normal.x + relativeVelocity.y * normal.y;

	if (velocityAlongNormal < 0.0f) {
		const float impulseMagnitude =
			-(1.0f + restitution) * velocityAlongNormal / invMassSum;
		const sf::Vector2f impulse = normal * impulseMagnitude;

		a.velocity -= impulse * invMassA;
		b.velocity += impulse * invMassB;
	}

	return true;
}

SweepHit sweepAABB(const Body& moving, const Body& obstacle, float maxTime) {
	SweepHit result;

	if (!obstacle.isStatic()) {
		return result;
	}

	const float minX =
		obstacle.position.x - obstacle.halfSize.x - moving.halfSize.x;
	const float maxX =
		obstacle.position.x + obstacle.halfSize.x + moving.halfSize.x;

	const float minY =
		obstacle.position.y - obstacle.halfSize.y - moving.halfSize.y;
	const float maxY =
		obstacle.position.y + obstacle.halfSize.y + moving.halfSize.y;

	float entryX = -std::numeric_limits<float>::infinity();
	float exitX = std::numeric_limits<float>::infinity();

	if (std::fabs(moving.velocity.x) > kAxisEpsilon) {
		entryX = (minX - moving.position.x) / moving.velocity.x;
		exitX = (maxX - moving.position.x) / moving.velocity.x;

		if (entryX > exitX) {
			std::swap(entryX, exitX);
		}
	}
	else if (moving.position.x < minX || moving.position.x > maxX) {
		return result;
	}

	float entryY = -std::numeric_limits<float>::infinity();
	float exitY = std::numeric_limits<float>::infinity();

	if (std::fabs(moving.velocity.y) > kAxisEpsilon) {
		entryY = (minY - moving.position.y) / moving.velocity.y;
		exitY = (maxY - moving.position.y) / moving.velocity.y;

		if (entryY > exitY) {
			std::swap(entryY, exitY);
		}
	}
	else if (moving.position.y < minY || moving.position.y > maxY) {
		return result;
	}

	const float entry = std::max(entryX, entryY);
	const float exit = std::min(exitX, exitY);

	if (entry > exit || exit < 0.0f || entry < 0.0f || entry > maxTime) {
		return result;
	}

	result.found = true;
	result.time = entry;

	if (entryX > entryY) {
		result.normal = sf::Vector2f{ moving.velocity.x > 0.0f ? -1.0f : 1.0f, 0.0f };
	}
	else {
		result.normal = sf::Vector2f{ 0.0f, moving.velocity.y > 0.0f ? -1.0f : 1.0f };
	}

	return result;
}

void reflectVelocity(Body& body, sf::Vector2f normal, float restitution) {
	const float velocityAlongNormal =
		body.velocity.x * normal.x + body.velocity.y * normal.y;

	if (velocityAlongNormal < 0.0f) {
		body.velocity -= normal * ((1.0f + restitution) * velocityAlongNormal);
	}
}