#pragma once

#include <vector>

#include "Body.h"
#include "Config.h"

enum class SimulationMode { Discrete, CCD, MultiRate };

enum class SceneType { Bullet, Playground, Stack };

class World {
public:
	World();

	void reset();
	void step(float dt);

	const std::vector<Body>& getStaticBodies() const { return staticBodies; }

	const std::vector<Body>& getNormalBodies() const { return normalBodies; }

	const std::vector<Body>& getFastBodies() const { return fastBodies; }

	std::size_t getStepCount() const { return stepCount; }

	std::size_t getFastStepCount() const { return fastStepCount; }

	SimulationMode getMode() const { return mode; }

	SceneType getScene() const { return scene; }

	float getRestitution() const { return restitution; }

	float getBulletSpeed() const { return bulletSpeed; }

	void setMode(SimulationMode newMode);
	void setScene(SceneType newScene);
	void setRestitution(float newRestitution);
	void setBulletSpeed(float newSpeed);

private:
	struct BodySpawn {
		sf::Vector2f position{};
		sf::Vector2f velocity{};
	};

	void buildScene();
	void buildBulletScene();
	void buildPlaygroundScene();
	void buildStackScene();
	void addRoom();

	void stepDiscrete(float dt);
	void stepCCD(float dt);
	void stepMultiRate(float dt);
	void stepFastBodiesCCD(float dt);
	void stepBodyCCD(Body& body, float dt);

	void resolveGroupVsStatic(std::vector<Body>& group);
	void resolveGroupInternal(std::vector<Body>& group);
	void resolveGroupCross(std::vector<Body>& a, std::vector<Body>& b);

	void addStatic(sf::Vector2f center, sf::Vector2f halfSize, sf::Color color);
	void addNormal(sf::Vector2f center, sf::Vector2f halfSize,
		sf::Vector2f velocity, sf::Color color);
	void addFast(sf::Vector2f center, sf::Vector2f halfSize,
		sf::Vector2f velocity, sf::Color color);

	std::vector<Body> staticBodies;
	std::vector<Body> normalBodies;
	std::vector<Body> fastBodies;
	std::vector<BodySpawn> fastSpawns;

	std::size_t stepCount = 0;
	std::size_t fastStepCount = 0;
	SimulationMode mode = SimulationMode::Discrete;
	SceneType scene = SceneType::Bullet;

	float restitution = config::kRestitution;
	float bulletSpeed = config::kBulletSpeed;
};