#include "stdafx.h"

#include "GameCore.h"
#include "TileMap.h"

//GameCore Stickworld;
unsigned gridSize = 16;
sf::Vector2u maxSize = sf::Vector2u(512, 512);
unsigned layers = 5;

int main()
{
    GameCore game;

    game.run();

    return 0;
}

/*#include "stdafx.h"
#include <SFML/Graphics.hpp>

int main()
{
    sf::RenderWindow* wd = new sf::RenderWindow(sf::VideoMode({ 200, 200 }), "SFML works!");

    sf::CircleShape shape(100.f);
    shape.setFillColor(sf::Color::Green);

    while (wd->isOpen())
    {
        while (const std::optional event = wd->pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                wd->close();
        }

        wd->clear();
        wd->draw(shape);
        wd->display();
    }
}*/