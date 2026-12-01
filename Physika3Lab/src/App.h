#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/System/Clock.hpp>
#include <optional>

#include "World.h"

class App {
public:
	App();
	void run();

private:
	void processEvents();
	void update(double frameTime);
	void render();
	void drawHud();
	const char* getModeName() const;
	const char* getSceneName() const;

	sf::RenderWindow window;
	World world;

	sf::Clock frameClock;
	sf::Clock titleClock;

	double accumulator = 0.0;
	double smoothedFrameSeconds = 0;
	bool paused = false;

	int physicsHz = 60;
	double physicsDt = 1.0 / 60.0;

	sf::Font hudFont;
	std::optional<sf::Text> hudText;
	bool hudEnabled = false;
};