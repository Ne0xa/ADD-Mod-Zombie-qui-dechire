#include <SFML/Graphics.hpp>
#include <iostream>
#include <ctime>
#include "VFX/VFXManager.h"

int main()
{
	std::srand(std::time(0));

	sf::RenderWindow window(sf::VideoMode({ 1280, 720 }), "Test VFX");
	window.setFramerateLimit(60);

	VFXManager* vfx = VFXManager::getManager();

	sf::RectangleShape player({ 30.f, 30.f });
	player.setOrigin({ 15.f, 15.f });
	player.setFillColor(sf::Color(80, 200, 255));
	bool playerExists = false;

	std::cout << "Test VFX" << std::endl;
	std::cout << "1 : Spawn du joueur" << std::endl;
	std::cout << "2 : Muzzle flash" << std::endl;
	std::cout << "3 : Impact de balle" << std::endl;
	std::cout << "4 : Mort enemie" << std::endl;
	std::cout << "5 : Player Hit" << std::endl;
	std::cout << "Echap : quitter" << std::endl;

	while (window.isOpen()) {
		float dt = 1.f / 60.f;

		sf::Vector2i mousePixel = sf::Mouse::getPosition(window);
		sf::Vector2f mouse(mousePixel.x, mousePixel.y);

		while (const std::optional event = window.pollEvent()) {
			if (event->is<sf::Event::Closed>()) window.close();

			if (const auto* key = event->getIf<sf::Event::KeyPressed>())
			{
				if (key->code == sf::Keyboard::Key::Escape)
					window.close();

				// 1 : spawn
				if (key->code == sf::Keyboard::Key::Num1)
				{
					player.setPosition(mouse);
					playerExists = true;
					vfx->playSpawn(mouse, sf::Color(80, 200, 255));
				}

				//// 2 : muzzle flash
				//if (key->code == sf::Keyboard::Key::Num2)
				//	vfx.playMuzzleFlash(mouse, sf::Vector2f(1.f, 0.f));

				//// 3 : impact
				//if (key->code == sf::Keyboard::Key::Num3)
				//	vfx.playBulletImpact(mouse, sf::Vector2f(1.f, 0.f));

				// 4 : Mort enemie
				if (key->code == sf::Keyboard::Key::Num4)
					vfx->playExplosion(mouse, sf::Color(80, 200, 255));

				//// 5 : Player Hit
				//if (key->code == sf::Keyboard::Key::Num5)
				//{
				//	vfx.playPlayerHit(mouse, sf::Color::Red);
				//	playerExists = false;
				//}
			}
		}

		vfx->update(dt);

		if (playerExists)
		{
			player.setScale({ vfx->playerScale(), vfx->playerScale() });
		}

		window.clear(sf::Color(20, 20, 30));

		if (playerExists) window.draw(player);

		vfx->draw(window);
		window.display();
	}
	return 0;
}