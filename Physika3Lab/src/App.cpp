#include "App.h"

#include <SFML/Window/Keyboard.hpp>
#include <chrono>
#include <iostream>
#include <optional>
#include <sstream>

#include "Config.h"

App::App()
	: window(sf::VideoMode({ config::kWindowWidth, config::kWindowHeight }),
		"Physics Lab", sf::Style::Titlebar | sf::Style::Close),
	physicsHz(static_cast<int>(1.0f / config::kFixedDt + 0.5f)),
	physicsDt(1.0 / static_cast<double>(physicsHz)) {
	window.setVerticalSyncEnabled(true);
	window.setKeyRepeatEnabled(false);

	hudFont.openFromFile("assets/arial.ttf");
	hudText.emplace(hudFont);
	hudText->setCharacterSize(14);
	hudText->setFillColor(sf::Color(230, 235, 245));
	hudText->setLineSpacing(1.25f);
	hudEnabled = true;
}

void App::run() {
	while (window.isOpen()) {
		const double frameTime =
			static_cast<double>(frameClock.restart().asSeconds());

		processEvents();
		if (!window.isOpen()) {
			break;
		}

		update(frameTime);
		render();
	}
}

void App::processEvents() {
	while (const std::optional<sf::Event> event = window.pollEvent()) {
		if (event->is<sf::Event::Closed>()) {
			window.close();
			continue;
		}

		if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
			switch (key->code) {
			case sf::Keyboard::Key::Escape:
				window.close();
				break;
			case sf::Keyboard::Key::Space:
				paused = !paused;
				break;
			case sf::Keyboard::Key::R:
				world.reset();
				accumulator = 0.0;
				break;
			case sf::Keyboard::Key::Num1:
				world.setMode(SimulationMode::Discrete);
				accumulator = 0.0;
				break;
			case sf::Keyboard::Key::Num2:
				world.setMode(SimulationMode::CCD);
				accumulator = 0.0;
				break;
			case sf::Keyboard::Key::Num3:
				world.setMode(SimulationMode::MultiRate);
				accumulator = 0.0;
				break;
			case sf::Keyboard::Key::T:
				if (world.getScene() == SceneType::Bullet) {
					world.setScene(SceneType::Playground);
				}
				else if (world.getScene() == SceneType::Playground) {
					world.setScene(SceneType::Stack);
				}
				else {
					world.setScene(SceneType::Bullet);
				}
				accumulator = 0.0;
				break;
			case sf::Keyboard::Key::F:
				if (physicsHz == 30) {
					physicsHz = 60;
				}
				else if (physicsHz == 60) {
					physicsHz = 120;
				}
				else if (physicsHz == 120) {
					physicsHz = 240;
				}
				else {
					physicsHz = 30;
				}
				physicsDt = 1.0 / static_cast<double>(physicsHz);
				accumulator = 0.0;
				break;
			case sf::Keyboard::Key::S: {
				float newSpeed = world.getBulletSpeed();
				if (key->shift) {
					newSpeed = std::max(500.0f, newSpeed - 500.0f);
				}
				else {
					newSpeed = std::min(newSpeed + 500.f, 4000.0f);
				}
				world.setBulletSpeed(newSpeed);
				break;
			}
			case sf::Keyboard::Key::E: {
				float newRestitution = world.getRestitution();
				if (key->shift) {
					newRestitution = std::max(0.0f, newRestitution - 0.1f);
				}
				else {
					newRestitution = std::min(1.0f, newRestitution + 0.1f);
				}
				world.setRestitution(newRestitution);
				break;
			}
			case sf::Keyboard::Key::N:
				if (paused) {
					world.step(static_cast<float>(physicsDt));
					accumulator = 0.0;
				}
				break;
			case sf::Keyboard::Key::H:
				if (hudText.has_value()) {
					hudEnabled = !hudEnabled;
				}
				break;
			default:
				break;
			}
		}
	}
}

void App::update(double frameTime) {
	const double rawFrameTime = frameTime;

	frameTime = std::min(frameTime, config::kMaxFrameTime);
	smoothedFrameSeconds = smoothedFrameSeconds * 0.98 + frameTime * 0.02;

	if (paused) {
		return;
	}

	const std::size_t fastBefore = world.getFastStepCount();
	const auto physicsStart = std::chrono::steady_clock::now();

	accumulator += frameTime;
	int physicsSteps = 0;

	while (accumulator >= physicsDt) {
		world.step(static_cast<float>(physicsDt));
		accumulator -= physicsDt;
		physicsSteps++;
	}

	const auto physicsEnd = std::chrono::steady_clock::now();

	const std::size_t fastAfter = world.getFastStepCount();

}

void App::render() {
	window.clear(sf::Color(16, 18, 26));

	sf::VertexArray grid(sf::PrimitiveType::Lines);
	const sf::Color gridColor(32, 36, 50);
	const float width = static_cast<float>(config::kWindowWidth);
	const float height = static_cast<float>(config::kWindowHeight);

	for (float x = 0.0f; x <= width; x += config::kGridStep) {
		grid.append(sf::Vertex{ { x, 0.0f }, gridColor });
		grid.append(sf::Vertex{ { x, height }, gridColor });
	}
	for (float y = 0.0f; y <= height; y += config::kGridStep) {
		grid.append(sf::Vertex{ { 0.0f, y }, gridColor });
		grid.append(sf::Vertex{ { width, y }, gridColor });
	}

	window.draw(grid);

	auto drawGroup = [this](const std::vector<Body>& group) {
		for (const Body& body : group) {
			sf::RectangleShape shape(
				sf::Vector2f{ body.halfSize.x * 2.0f, body.halfSize.y * 2.0f });
			shape.setPosition(body.position - body.halfSize);
			shape.setFillColor(body.color);
			shape.setOutlineThickness(1.0f);
			shape.setOutlineColor(sf::Color(0, 0, 0, 90));
			window.draw(shape);
		}
		};

	drawGroup(world.getStaticBodies());
	drawGroup(world.getNormalBodies());
	drawGroup(world.getFastBodies());

	drawHud();

	window.display();
}

void App::drawHud() {
	if (!hudEnabled || !hudText.has_value()) {
		return;
	}

	const double fps =
		(smoothedFrameSeconds > 0.0) ? (1.0 / smoothedFrameSeconds) : 0.0;

	std::ostringstream hud;
	hud.setf(std::ios::fixed);
	hud.precision(3);
	hud << "mode " << getModeName() << " | scene " << getSceneName() << "\n";
	hud << "physics " << physicsHz << " Hz"
		<< " | bullet " << static_cast<int>(world.getBulletSpeed()) << " px/s"
		<< " | g " << static_cast<int>(config::kGravity) << "\n";
	hud << "restitution " << world.getRestitution() << " | steps "
		<< world.getStepCount() << " | 240Hz " << world.getFastStepCount()
		<< "\n";
	hud << static_cast<int>(fps + 0.5) << " FPS\n";
	hud << "1/2/3 mode  F freq  S speed  E bounce\n";
	hud << "Space pause  N step  R reset  H hud  T scene";

	const std::string hudString = hud.str();
	hudText->setString(hudString);

	const sf::FloatRect bounds = hudText->getLocalBounds();
	sf::RectangleShape panel(
		sf::Vector2f{ bounds.size.x + 24.0f, bounds.size.y + 20.0f });
	panel.setPosition(sf::Vector2f{ 8.0f, 8.0f });
	panel.setFillColor(sf::Color(8, 10, 16, 200));
	panel.setOutlineThickness(1.0f);
	panel.setOutlineColor(sf::Color(70, 80, 104));

	hudText->setPosition(sf::Vector2f{ 20.0f, 16.0f });

	window.draw(panel);
	window.draw(*hudText);
}

const char* App::getModeName() const {
	switch (world.getMode()) {
	case SimulationMode::Discrete:
		return "discrete";
	case SimulationMode::CCD:
		return "CCD";
	case SimulationMode::MultiRate:
		return "multi-rate";
	}

	return "discrete";
}

const char* App::getSceneName() const {
	switch (world.getScene()) {
	case SceneType::Bullet:
		return "bullet";
	case SceneType::Playground:
		return "playground";
	case SceneType::Stack:
		return "stack";
	}

	return "tunnel";
}