#pragma once

#include <SFML/Graphics.hpp>
#include <limits>

#include "Config.h"

enum class BodyType { Static, Normal, Fast };

struct Body {
	sf::Vector2f position{};
	sf::Vector2f halfSize{ 10.0f, 10.0f };
	sf::Vector2f velocity{};
	BodyType type = BodyType::Normal;
	sf::Color color = sf::Color::White;

	bool isStatic() const { return type == BodyType::Static; }

	float getArea() const { return (halfSize.x * 2.0f) * (halfSize.y * 2.0f); }

	float getMass() const {
		if (isStatic()) {
			return std::numeric_limits<float>::infinity();
		}

		return getArea() * config::kDensity;
	}

	float getInvMass() const {
		if (isStatic()) {
			return 0.0f;
		}

		const float mass = getMass();
		return mass > 0.0f ? 1.0f / mass : 0.0f;
	}

	sf::FloatRect getBounds() const {
		return sf::FloatRect(position - halfSize, halfSize * 2.0f);
	}
};