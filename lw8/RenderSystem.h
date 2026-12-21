#pragma once

#include "Position.h"
#include "Registry.h"
#include "RenderTag.h"
#include <SFML/Graphics.hpp>

class RenderSystem
{
public:
	RenderSystem(Registry& registry)
		: m_window(sf::VideoMode({ 800, 600 }), "My window")
		, m_registry(registry)
		, m_updateAction([&](RenderTag& _, Position& position) {
			position.x += m_flag ? m_dt / 100 : - m_dt/100;
			m_flag = !m_flag;
			sf::RectangleShape rect({ 100, 100 });
			rect.setFillColor(sf::Color::Green);
			rect.setPosition({ position.x, position.y });
			m_window.draw(rect);
		})
		, m_signature(0b011)
	{
	}

	void Update(float dt)
	{
		m_dt += dt;
		m_window.clear();
		while (const std::optional event = m_window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
				m_window.close();
		}
		m_registry.ForEach(m_signature, m_updateAction);
		m_window.display();
	}

private:
	sf::RenderWindow m_window;
	Registry& m_registry;
	bool m_flag = false;
	float m_dt = 0;
	std::function<void(RenderTag& tag, Position&)> m_updateAction;
	Signature m_signature;
};