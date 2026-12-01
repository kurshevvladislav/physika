#include "World.h"

#include "Collision.h"
#include "Config.h"

namespace {

	const sf::Color kStaticColor(70, 80, 104);
	const sf::Color kThinWallColor(120, 170, 230);
	const sf::Color kBulletColor(255, 96, 96);

	const sf::Color kNormalPalette[] = {
		sf::Color(64, 196, 180), sf::Color(90, 160, 240),  sf::Color(150, 200, 90),
		sf::Color(230, 180, 70), sf::Color(200, 120, 220),
	};

	const sf::Vector2f kBulletStart{ 220.0f, 200.0f };
	const sf::Vector2f kPlaygroundBulletStart{ 620.0f, 80.0f };
	const sf::Vector2f kBulletHalfSize{ 6.0f, 6.0f };

}  // namespace

World::World() { reset(); }

void World::reset() {
	staticBodies.clear();
	normalBodies.clear();
	fastBodies.clear();
	fastSpawns.clear();

	stepCount = 0;
	fastStepCount = 0;

	buildScene();
}

void World::addStatic(sf::Vector2f center, sf::Vector2f halfSize,
	sf::Color color) {
	staticBodies.push_back(
		{ center, halfSize,{ 0.0f, 0.0f }, BodyType::Static, color });
}

void World::addNormal(sf::Vector2f center, sf::Vector2f halfSize,
	sf::Vector2f velocity, sf::Color color) {
	normalBodies.push_back({ center, halfSize, velocity, BodyType::Normal, color });
}

void World::addFast(sf::Vector2f center, sf::Vector2f halfSize,
	sf::Vector2f velocity, sf::Color color) {
	fastBodies.push_back({ center, halfSize, velocity, BodyType::Fast, color });
	fastSpawns.push_back({ center, velocity });
}

void World::addRoom() {
	addStatic({ 640.0f, 712.0f }, { 640.0f, 16.0f }, kStaticColor);
	addStatic({ 640.0f, 8.0f }, { 640.0f, 16.0f }, kStaticColor);
	addStatic({ 8.0f, 360.0f }, { 16.0f, 360.0f }, kStaticColor);
	addStatic({ 1272.0f, 360.0f }, { 16.0f, 360.0f }, kStaticColor);
}

void World::buildScene() {
	switch (scene) {
	case SceneType::Bullet:
		buildBulletScene();
		break;
	case SceneType::Playground:
		buildPlaygroundScene();
		break;
	case SceneType::Stack:
		buildStackScene();
		break;
	}
}

void World::buildBulletScene() {
	const int kNormalRows = 3;
	const int kNormalPerRow = 9;
	const float kNormalRowY[kNormalRows] = { 500.0f, 580.0f, 660.0f };
	const float kNormalHalfSize[kNormalRows] = { 12.0f, 14.0f, 16.0f };
	const float kNormalSpeedBase[kNormalRows] = { 70.0f, 90.0f, 110.0f };
	const float kThinWallX = 900.0f;
	const float kThinWallY = 200.0f;

	addRoom();

	addStatic({ kThinWallX, kThinWallY },
		{ 5.f, 280.f },
		kThinWallColor);

	addStatic({ 350.0f, 500.0f }, { 24.0f, 24.0f }, kStaticColor);
	addStatic({ 1000.0f, 580.0f }, { 24.0f, 24.0f }, kStaticColor);

	for (int row = 0; row < kNormalRows; row++) {
		for (int index = 0; index < kNormalPerRow; index++) {
			const float x = 120.0f + 160.0f * static_cast<float>(index);
			const float y = kNormalRowY[row];
			const float half = kNormalHalfSize[row];
			const float direction = (index % 2 == 0) ? 1.0f : -1.0f;
			const float speed =
				kNormalSpeedBase[row] + 3.0f * static_cast<float>(index);

			addNormal({ x, y }, { half, half }, sf::Vector2f{ direction * speed, 0.0f },
				kNormalPalette[(row * kNormalPerRow + index) % 5]);
		}
	}

	addFast(kBulletStart, kBulletHalfSize, sf::Vector2f{ bulletSpeed, 0.0f },
		kBulletColor);
}

void World::buildPlaygroundScene() {
	addRoom();

	const float pairX[6] = { 160.0f, 360.0f, 560.0f, 760.0f, 960.0f, 1160.0f };
	const float lowerHalf[6] = { 12.0f, 16.0f, 20.0f, 12.0f, 16.0f, 20.0f };
	const float upperHalf[6] = { 20.0f, 16.0f, 12.0f, 20.0f, 16.0f, 12.0f };
	const float gap = 90.0f;

	for (int i = 0; i < 6; i++) {
		const float lowerY = 700.0f - lowerHalf[i];
		const float lowerTop = lowerY - lowerHalf[i];
		const float upperY = lowerTop - gap - upperHalf[i];

		addNormal({ pairX[i], lowerY }, { lowerHalf[i], lowerHalf[i] }, { 0.0f, 0.0f },
			kNormalPalette[i % 5]);

		addNormal({ pairX[i], upperY }, { upperHalf[i], upperHalf[i] }, { 0.0f, 0.0f },
			kNormalPalette[(i + 2) % 5]);
	}

	addFast(kPlaygroundBulletStart, kBulletHalfSize,
		sf::Vector2f{ bulletSpeed, 0.0f }, kBulletColor);
}

void World::buildStackScene() {
	addRoom();

	for (int layer = 0; layer < 10; layer++) {
		const float y = 660.0f - 60.0f * static_cast<float>(layer);

		addNormal({ 650.0f, y }, { 30.0f, 20.0f }, { 0.0f, 0.0f },
			kNormalPalette[layer % 5]);
	}

	const float pyramidStartY[4] = { 660.0f, 500.0f, 380.0f, 260.0f };

	for (int row = 0; row < 4; row++) {
		const int count = 4 - row;
		const float y = pyramidStartY[row];
		const float startX = 800.0f + 30.0f * static_cast<float>(row);

		for (int index = 0; index < count; index++) {
			const float x = startX + 60.0f * static_cast<float>(index);

			addNormal({ x, y }, { 30.0f, 20.0f }, { 0.0f, 0.0f },
				kNormalPalette[(row + index) % 5]);
		}
	}
}

void World::setMode(SimulationMode newMode) { mode = newMode; }

void World::setScene(SceneType newScene) {
	scene = newScene;
	reset();
}

void World::setRestitution(float newRestitution) {
	restitution = std::clamp(newRestitution, 0.0f, 1.0f);
}

void World::setBulletSpeed(float newSpeed) {
	bulletSpeed = std::max(0.0f, newSpeed);

	for (std::size_t i = 0; i < fastBodies.size(); i++) {
		const float spawnDirection =
			(fastSpawns[i].velocity.x >= 0.0f) ? 1.0f : -1.0f;
		fastSpawns[i].velocity.x = spawnDirection * bulletSpeed;

		const float currentDirection =
			(fastBodies[i].velocity.x >= 0.0f) ? 1.0f : -1.0f;
		fastBodies[i].velocity.x = currentDirection * bulletSpeed;
	}
}

void World::step(float dt) {
	switch (mode) {
	case SimulationMode::Discrete:
		stepDiscrete(dt);
		break;
	case SimulationMode::CCD:
		stepCCD(dt);
		break;
	case SimulationMode::MultiRate:
		stepMultiRate(dt);
		break;
	}

	stepCount++;
}

void World::stepDiscrete(float dt) {
	for (Body& body : normalBodies) {
		body.velocity.y += config::kGravity * dt;
		body.position += body.velocity * dt;
	}

	for (Body& body : fastBodies) {
		body.velocity.y += config::kGravity * dt;
		body.position += body.velocity * dt;
	}

	for (int iteration = 0; iteration < config::kSolverIterations; iteration++) {
		resolveGroupVsStatic(normalBodies);
		resolveGroupVsStatic(fastBodies);
		resolveGroupInternal(normalBodies);
		resolveGroupInternal(fastBodies);
		resolveGroupCross(normalBodies, fastBodies);
	}
}

void World::stepCCD(float dt) {
	for (Body& body : normalBodies) {
		body.velocity.y += config::kGravity * dt;
		body.position += body.velocity * dt;
	}

	for (Body& body : fastBodies) {
		body.velocity.y += config::kGravity * dt;
	}

	for (int iteration = 0; iteration < config::kSolverIterations; iteration++) {
		resolveGroupVsStatic(normalBodies);
		resolveGroupInternal(normalBodies);
	}

	for (std::size_t i = 0; i < fastBodies.size(); i++) {
		stepBodyCCD(fastBodies[i], dt);
	}

	for (int iteration = 0; iteration < config::kSolverIterations; iteration++) {
		resolveGroupVsStatic(fastBodies);
	}

	resolveGroupCross(fastBodies, normalBodies);
}

void World::stepMultiRate(float dt) {
	for (Body& body : normalBodies) {
		body.velocity.y += config::kGravity * dt;
		body.position += body.velocity * dt;
	}

	for (int iteration = 0; iteration < config::kSolverIterations; iteration++) {
		resolveGroupVsStatic(normalBodies);
		resolveGroupInternal(normalBodies);
	}

	const int subSteps =
		std::max(1, static_cast<int>(dt / config::kFastDt + 0.5f));
	const float fastDt = dt / static_cast<float>(subSteps);

	for (int sub = 0; sub < subSteps; sub++) {
		for (Body& body : fastBodies) {
			body.velocity.y += config::kGravity * fastDt;
			body.position += body.velocity * fastDt;
		}

		for (int iteration = 0; iteration < config::kSolverIterations;
			iteration++) {
			resolveGroupVsStatic(fastBodies);
			resolveGroupCross(fastBodies, normalBodies);
		}

		fastStepCount++;
	}
}

void World::stepBodyCCD(Body& body, float dt) {
	float remaining = dt;

	for (int iteration = 0; iteration < config::kCCDIterations; iteration++) {
		SweepHit earliest;

		for (const Body& obstacle : staticBodies) {
			SweepHit hit = sweepAABB(body, obstacle, remaining);
			if (hit.found && (!earliest.found || hit.time < earliest.time)) {
				earliest = hit;
			}
		}

		if (!earliest.found) {
			body.position += body.velocity * remaining;
			return;
		}

		body.position += body.velocity * earliest.time;
		remaining -= earliest.time;

		reflectVelocity(body, earliest.normal, restitution);
		body.position += earliest.normal * config::kCCDPushOut;

		if (remaining <= config::kCCDEpsilon) {
			return;
		}
	}

	body.position += body.velocity * remaining;
}

void World::resolveGroupVsStatic(std::vector<Body>& group) {
	for (std::size_t i = 0; i < group.size(); i++) {
		for (std::size_t j = 0; j < staticBodies.size(); j++) {
			if (overlaps(group[i], staticBodies[j])) {
				resolveCollision(group[i], staticBodies[j], restitution);
			}
		}
	}
}

void World::resolveGroupInternal(std::vector<Body>& group) {
	for (std::size_t i = 0; i < group.size(); i++) {
		for (std::size_t j = i + 1; j < group.size(); j++) {
			if (overlaps(group[i], group[j])) {
				resolveCollision(group[i], group[j], restitution);
			}
		}
	}
}

void World::resolveGroupCross(std::vector<Body>& a, std::vector<Body>& b) {
	for (std::size_t i = 0; i < a.size(); i++) {
		for (std::size_t j = 0; j < b.size(); j++) {
			if (overlaps(a[i], b[j])) {
				resolveCollision(a[i], b[j], restitution);
			}
		}
	}
}