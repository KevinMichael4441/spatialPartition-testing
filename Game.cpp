#include "Game.h"
#include <iostream>
#include <map> 
#include <list>

// Our target FPS
static float const FPS{ 60.0f };

////////////////////////////////////////////////////////////
Game::Game()	
	: m_window(sf::VideoMode({ ScreenSize::s_width, ScreenSize::s_height }, 32), "SFML Playground", sf::Style::Default)
{
	init();
}

////////////////////////////////////////////////////////////
void Game::init()
{
	// Really only necessary is our target FPS is greater than 60.
	m_window.setVerticalSyncEnabled(true);

	if (!m_arialFont.openFromFile("BebasNeue.otf"))
	{
		std::cerr << "Error loading font file";
	}

	m_body.setPosition({ 100, 100 });
	m_body.setSize({ 32,32 });
	m_body.setFillColor(sf::Color::Red);

	for (int index = 0; index < 10; index++)
	{
		m_walls[index].setSize({ 32,32 });
		m_walls[index].setPosition({ float(rand() % 500) + 100, float(rand() % 300) + 50});
		m_walls[index].setFillColor(sf::Color::Blue);

		int cellID_TL = floor(m_walls[index].getPosition().x / cellWidth) +
			(floor(m_walls[index].getPosition().y / cellHeight) * numCols);
		int cellID_TR = floor((m_walls[index].getPosition().x + m_walls[index].getSize().x) / cellWidth) +
			(floor(m_walls[index].getPosition().y / cellHeight) * numCols);

		int cellID_BL = floor(m_walls[index].getPosition().x / cellWidth) +
			(floor((m_walls[index].getPosition().y + m_walls[index].getSize().y) / cellHeight) * numCols);
		int cellID_BR = floor((m_walls[index].getPosition().x + m_walls[index].getSize().x) / cellWidth) +
			(floor((m_walls[index].getPosition().y + m_walls[index].getSize().y) / cellHeight) * numCols);

		// Usage: insert a new map entry
		spatialMap[cellID_TL].push_back(m_walls[index]);
		spatialMap[cellID_TR].push_back(m_walls[index]);
		spatialMap[cellID_BL].push_back(m_walls[index]);
		spatialMap[cellID_BR].push_back(m_walls[index]);
	}


#ifdef TEST_FPS
	x_updateFPS.setFont(m_arialFont);
	x_updateFPS.setPosition(sf::Vector2f{ 20.0f, 300.0f });
	x_updateFPS.setCharacterSize(24);
	x_updateFPS.setFillColor(sf::Color::White);
	x_drawFPS.setFont(m_arialFont);
	x_drawFPS.setPosition(sf::Vector2f{ 20.0f, 350.0f });
	x_drawFPS.setCharacterSize(24);
	x_drawFPS.setFillColor(sf::Color::White);
#endif
}

////////////////////////////////////////////////////////////
void Game::run()
{
	sf::Clock clock;
	sf::Time timeSinceLastUpdate = sf::Time::Zero;
	
	sf::Time timePerFrame = sf::seconds(1.0f / FPS); // 60 fps

	


	while (m_window.isOpen())
	{
		processEvents(); // as many as possible
		timeSinceLastUpdate += clock.restart();
		while (timeSinceLastUpdate > timePerFrame)
		{
			timeSinceLastUpdate -= timePerFrame;
			processEvents(); // at least 60 fps
			update(timePerFrame.asMilliseconds()); //60 fps
#ifdef TEST_FPS
			x_secondTime += timePerFrame;
			x_updateFrameCount++;
			if (x_secondTime.asSeconds() > 1)
			{
				std::string updatesPS = "UPS " + std::to_string(x_updateFrameCount - 1);
				x_updateFPS.setString(updatesPS);
				std::string drawsPS = "DPS " + std::to_string(x_drawFrameCount);
				x_drawFPS.setString(drawsPS);
				x_updateFrameCount = 0;
				x_drawFrameCount = 0;
				x_secondTime = sf::Time::Zero;
			}
#endif
		}
		render(); // as many as possible
#ifdef TEST_FPS
		x_drawFrameCount++;
#endif
	}
}

////////////////////////////////////////////////////////////
void Game::processEvents()
{

	// get the next event from the event queue (if there is one)
	while (const std::optional event = m_window.pollEvent())
	{
		// "close requested" event: we close the window
		if (event->is<sf::Event::Closed>())
		{
			m_window.close();
		}
		if (event->is<sf::Event::KeyPressed>())
		{
			processKeyPressed(event);
		}		
	}
}

////////////////////////////////////////////////////////////
void Game::processKeyPressed(const std::optional<sf::Event>& t_event)
{	
	
	sf::Event::KeyPressed const* keyPressed = t_event->getIf<sf::Event::KeyPressed>();
	if (keyPressed != nullptr)
	{
		switch (keyPressed->code)
		{
			case sf::Keyboard::Key::Escape:
				m_window.close();
				break;
			default:
				break;
		}
	}
}

////////////////////////////////////////////////////////////
void Game::update(double dt)
{
	sf::Vector2f pos = m_body.getPosition();

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::W))
	{
		pos.y -= 0.2 * dt;
	}

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::S))
	{
		pos.y += 0.2 * dt;
	}

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::A))
	{
		pos.x -= 0.2 * dt;
	}

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::D))
	{
		pos.x += 0.2 * dt;
	}

	m_body.setPosition(pos);


	// Calculating cell ID of each corner of plyer
	int cellID_TL = floor(m_body.getPosition().x / cellWidth) +
		(floor(m_body.getPosition().y / cellHeight) * numCols);


	int cellID_TR = floor((m_body.getPosition().x + m_body.getSize().x) / cellWidth) +
		(floor(m_body.getPosition().y / cellHeight) * numCols);

	int cellID_BL = floor(m_body.getPosition().x / cellWidth) +
		(floor((m_body.getPosition().y + m_body.getSize().y) / cellHeight) * numCols);


	int cellID_BR = floor((m_body.getPosition().x + m_body.getSize().x) / cellWidth) +
		(floor((m_body.getPosition().y + m_body.getSize().y) / cellHeight) * numCols);


	std::list<sf::RectangleShape>&walls_TL = spatialMap[cellID_TL];
	std::list<sf::RectangleShape>&walls_TR = spatialMap[cellID_TR];
	std::list<sf::RectangleShape>&walls_BL = spatialMap[cellID_BL];
	std::list<sf::RectangleShape>&walls_BR = spatialMap[cellID_BR];

	for (int index = 0; index < 10; index++)
	{
		//m_walls[index].setFillColor(sf::Color::Blue);
	}

	for (auto& wall : walls_TL)
	{
		if (wall.getGlobalBounds().findIntersection(m_body.getGlobalBounds()))
		{
			wall.setFillColor(sf::Color::Green);
			sf::Color color = wall.getFillColor();
			std::cout << "COLLIDED_TL" << std::endl;
		}
	}

	for (sf::RectangleShape& wall : walls_TR)
	{
		if (wall.getGlobalBounds().findIntersection(m_body.getGlobalBounds()))
		{
			wall.setFillColor(sf::Color::Green);
			std::cout << "COLLIDED_TR" << std::endl;
		}
	}

	for (sf::RectangleShape& wall : walls_BL)
	{
		if (wall.getGlobalBounds().findIntersection(m_body.getGlobalBounds()))
		{
			wall.setFillColor(sf::Color::Green);
			std::cout << "COLLIDED_BL" << std::endl;
		}
	}

	for (sf::RectangleShape& wall : walls_BR)
	{
		if (wall.getGlobalBounds().findIntersection(m_body.getGlobalBounds()))
		{
			wall.setFillColor(sf::Color::Green);
			std::cout << "COLLIDED_BR" << std::endl;
		}
	}



}

////////////////////////////////////////////////////////////
void Game::render()
{
	m_window.clear(sf::Color(0, 0, 0, 0));

	for (int row = 0; row < numRows; row++)
	{
		for (int col = 0; col < numCols; col++)
		{
			sf::RectangleShape rect;
			rect.setSize({ 64,64 });
			rect.setPosition({row * 64.0f, col * 64.0f});
			rect.setOutlineColor(sf::Color::Yellow);
			rect.setFillColor(sf::Color::Black);
			rect.setOutlineThickness(2);
			m_window.draw(rect);
		}
	}

	for (auto wall : m_walls)
	{
		m_window.draw(wall);
	}
	m_window.draw(m_body);



#ifdef TEST_FPS
	m_window.draw(x_updateFPS);
	m_window.draw(x_drawFPS);
#endif
	m_window.display();

}














