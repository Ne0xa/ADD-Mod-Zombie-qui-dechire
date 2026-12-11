#pragma once
#include <SFML/Graphics.hpp>
#include <utility>
#include <iostream>
#include <SFML/Audio.hpp>

class Weapon
{
public:
	Weapon(sf::Vector2f size, sf::Vector2f WeaponOffset, float cd, float dmg,
		sf::Color color, sf::Vector2f parentOrigin, std::string soundPath)
		: WeaponOffset(WeaponOffset), cd(cd), dmg(dmg)
	{
		shape.setSize(size);
		shape.setFillColor(color);
		shape.setOrigin({ -WeaponOffset.x, -WeaponOffset.y });
		shape.setPosition(parentOrigin);
		buffer.loadFromFile(soundPath);

		for (int i = 0; i < 8; ++i)
			sounds.emplace_back(buffer);

	}
	virtual void shoot(sf::Angle angle, sf::Color color, sf::Vector2f parentOrigin, float dt) = 0;
	sf::RectangleShape shape;

	virtual void decrementCd(float dt) {
			_cd -= dt;
	};
	float _cd = 0.f;
	float dmg;
	void playShootSound()
	{
		float pitch = 0.9f + (std::rand() % 21) / 100.f; 

		for (auto& s : sounds)
		{
			if (s.getStatus() != sf::SoundSource::Status::Playing)
			{
				s.setPitch(pitch);
				s.play();
				return;
			}
		}

		sounds.front().setPitch(pitch);
		sounds.front().play();
	}

private:
	sf::SoundBuffer buffer;
	std::vector<sf::Sound> sounds;
	sf::Vector2f bulletOffset;
	float cd;
	sf::Vector2f scale;
	sf::Vector2f WeaponOffset;
};



class Pistolet :public Weapon 
{
public:
	 void shoot(sf::Angle angle, sf::Color color, sf::Vector2f parentOrigin, float dt) override;
	 sf::RectangleShape shape;

	 Pistolet(sf::Color color, sf::Vector2f parentOrigin)
		 : Weapon({ 10.f, 4.f }, 
				  { 0.f, 10.f }, 
			      1.f,
			      40.f,
			      color, 
			      parentOrigin, 
				  "SFX/Pistolet.mp3")
	 {

	 };

	 float _cd = 0.f;

	 void decrementCd(float dt) override {
		 _cd -= dt;
	 };
	float dmg = 40;
private:
	sf::Vector2f bulletOffset = sf::Vector2f({20.f, 12.f});
	float cd = 1.f;
	sf::Vector2f scale;
	sf::Vector2f WeaponOffset = sf::Vector2f({10,0});
};



class Shotgun :public Weapon 
{
public:
	void shoot(sf::Angle angle, sf::Color color, sf::Vector2f parentOrigin, float dt) override;
	sf::RectangleShape shape;
	float _cd = 0.f;
	Shotgun(sf::Color color, sf::Vector2f parentOrigin)
		: Weapon({ 15.f, 8.f },
			{ 0.f, 10.f },
			1.25f,
			30.f,
			color,
			parentOrigin,
			"SFX/Boom.mp3")
	{

	};

	void decrementCd(float dt) {
		_cd -= dt;
	};
	float dmg = 30;
private:
	sf::Vector2f bulletOffset = sf::Vector2f({15.f, 14.f});
	float cd = 1.25;
	sf::Vector2f scale;
	sf::Vector2f WeaponOffset;
};



class MP5 :public Weapon 
{
public:
	void shoot(sf::Angle angle, sf::Color color, sf::Vector2f parentOrigin, float dt) override;
	sf::RectangleShape shape;
	float _cd = 0.f;
	MP5(sf::Color color, sf::Vector2f parentOrigin)
		: Weapon({ 15.f, 2.f },
			{ 0.f, 10.f },
			.25f,
			10.f,
			color,
			parentOrigin,
			"SFX/PIOU.mp3")
	{

	};virtual void decrementCd(float dt) {
		_cd -= dt;
	};
	float dmg = 25;
private:
	sf::Vector2f bulletOffset = sf::Vector2f({15.f, 11.f});
	float cd = .25f;
	sf::Vector2f scale;
	sf::Vector2f WeaponOffset;
};


class AR :public Weapon 
{
public:
	void shoot(sf::Angle angle, sf::Color color, sf::Vector2f parentOrigin, float dt) override;
	sf::RectangleShape shape;
	float _cd = 0.f;
	AR(sf::Color color, sf::Vector2f parentOrigin)
		: Weapon({ 25.f, 4.f },
			{ 0.f, 10.f },
			.333f,
			60.f,
			color,
			parentOrigin,
			"SFX/Bruit d'eau AR.mp3")
	{

	};virtual void decrementCd(float dt) {
		_cd -= dt;
	};
	float dmg = 34;
private:
	sf::Vector2f bulletOffset = sf::Vector2f({ 25.f, 2.f });
	float cd = .3f;
	sf::Vector2f scale;
	sf::Vector2f WeaponOffset;
};


class Minigun :public Weapon 
{
public:
	Minigun(sf::Color color, sf::Vector2f parentOrigin)
	: Weapon({ 60.f, 10.f },
		{ -5.f, 10.f },
		.3f,
		34.f,
		color,
		parentOrigin,
		"SFX/Vibro.mp3")
{

};virtual void decrementCd(float dt) {
	_cd -= dt;
};
	void shoot(sf::Angle angle, sf::Color color, sf::Vector2f parentOrigin, float dt) override;
	sf::RectangleShape shape;
	float _cd = 0.f;
	float dmg = 10;

private:
	sf::Vector2f bulletOffset = sf::Vector2f({ 55.f, 15.f });
	float cd = .001f;
	sf::Vector2f scale;
	sf::Vector2f WeaponOffset;
};



class Tambour :public Weapon
{
public:
	Tambour(sf::Color color, sf::Vector2f parentOrigin)
		: Weapon({ 20.f, 8.f },
			{ -5.f, 10.f },
			.3f,
			34.f,
			color,
			parentOrigin,
			"SFX/Tambour.mp3")

	{

	};virtual void decrementCd(float dt) {
		_cd -= dt;
	};
	void shoot(sf::Angle angle, sf::Color color, sf::Vector2f parentOrigin, float dt) override;
	sf::RectangleShape shape;
	float _cd = 0.f;
	float dmg = 30;

private:
	sf::Vector2f bulletOffset = sf::Vector2f({ 25.f, 14.f });
	float cd = .3f;
	sf::Vector2f scale;
	sf::Vector2f WeaponOffset;
};



class Sniper :public Weapon
{
public:
	Sniper(sf::Color color, sf::Vector2f parentOrigin)
		: Weapon({ 50.f, 4.f },
			{ -5.f, 10.f },
			3.f,
			300.f,
			color,
			parentOrigin,
			"SFX/Sniper.mp3")

	{

	};virtual void decrementCd(float dt) {
		_cd -= dt;
	};
	void shoot(sf::Angle angle, sf::Color color, sf::Vector2f parentOrigin, float dt) override;
	sf::RectangleShape shape;
	float _cd = 0.f;
	float dmg = 300;

private:
	sf::Vector2f bulletOffset = sf::Vector2f({ 55.f, 12.f });
	float cd = 3.f;
	sf::Vector2f scale;
	sf::Vector2f WeaponOffset;
};