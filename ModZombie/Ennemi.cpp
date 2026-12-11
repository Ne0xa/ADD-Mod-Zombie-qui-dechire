#include "Ennemi.h"
#include <SFML/Graphics.hpp>
#include <cmath>
#include "GameManager.h"
#include <iostream>
#include "VFX/VFXManager.h"
#include <SFML/Audio.hpp>

Ennemi::Ennemi(sf::Vector2f position, EnemiType type)
{
    buffer.loadFromFile("SFX/Muahaha.mp3");

    float radius = 15.f;
    sf::Color color = sf::Color::Green;
    _type = type;
    int rdm = rand() % 2;
    switch (type)
    {
    case EnemiType::Tank:
        radius = 60.f;
        color = sf::Color::Red;
        speed = 80.f;
        hp = 500.f;
        scoreReward = 100.f;
        break;

    case EnemiType::Fast:
        radius = 20.f;
        color = sf::Color(173, 255, 47);
        speed = 400.f;
        hp = 30.f;
        scoreReward = 30.f;
       
        break;

    case EnemiType::Boss:
        if (rdm == 0)buffer.loadFromFile("SFX/Muahaha.mp3");
        else buffer.loadFromFile("SFX/Zeub-le-zombie-arrive.mp3");
        radius = 540.f;
        color = sf::Color(57,255,20);
        speed = 15.f;
        hp = 3000.f;
        isBoss = true;

        for (int i = 0; i < 8; ++i)
        {
            sounds.emplace_back(buffer);
            sounds.back().setVolume(500);
            sounds.back().play();
        }
        break;
    case EnemiType::Muk:
        if (rdm==0)buffer.loadFromFile("SFX/Muk-le-mutant-arrive-sous-steroide.mp3");
        else buffer.loadFromFile("SFX/Elon-muk-le-mutant.mp3");
        radius = 45.f;
        color = sf::Color(70, 70, 70);
        speed = 302.f;
        hp = 1000.f;
        isBoss = true;
        isMuk = true;
        name = "Muk le Mutant";
        for (int i = 0; i < 8; ++i)
        {
            sounds.emplace_back(buffer);
            sounds.back().setVolume(500);
            sounds.back().play();
        }
        break;

    case EnemiType::Small:
        radius = 15.f;
        color = sf::Color::Blue;
        speed = 250.f;
        hp = 60.f;
        scoreReward = 10.f;
        break;

    case EnemiType::Zombie:
    default:
        radius = 30.f;
        color = sf::Color(0, 225, 0);
        speed = 120.f;
        hp = 100.f;
        break;

    }
    isMuk = (type == EnemiType::Muk);
    maxHp = hp;
    
    
    shape.setRadius(radius);
    shape.setFillColor(color);
    shape.setOrigin({ radius, radius });
    shape.setPosition(position);
}

Ennemi::~Ennemi()
{
}

void Ennemi::update(float dt, const sf::Vector2f& positionJoueur) {
    
    if (isBoss && !isMuk)
    {
        shape.move({ -speed * dt, 0.f });

        if (shape.getPosition().x < -shape.getRadius() * 2.f)
            hp = 0;

        return;
    }

    
    if (isMuk)
    {
        for (size_t i = 0; i < trail.size(); )
        {
            trail[i].life -= dt;
            if (trail[i].life <= 0.f)
                trail.erase(trail.begin() + i);
            else
                i++;
        }
        sf::Vector2f direction = positionJoueur - shape.getPosition();
        float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);

        if (length > 1.f)
        {
            direction /= length;
            shape.move(direction * speed * dt);

            teleportTimer += dt;
            if (teleportTimer >= 2.f)
            {
                teleportTimer = 0.f;

                sf::Vector2f side(-direction.y, direction.x);
                if (rand() % 2 == 0)
                    side = -side;

                sf::Vector2f startPos = shape.getPosition();
                sf::Vector2f jump = side * 250.f;
                for (int i = 0; i < 8; i++)
                {
                    Trail g;
                    g.position = startPos + jump * (i / 8.f);
                    g.life = 0.4f;
                    trail.push_back(g);
                }

                shape.move(side * 250.f);

                sf::Vector2f p = shape.getPosition();
                if (p.x < 0.f) p.x = 0.f;
                if (p.x > 1920.f) p.x = 1920.f;
                if (p.y < 0.f) p.y = 0.f;
                if (p.y > 1080.f) p.y = 1080.f;
                shape.setPosition(p);
            }
        }
        return;
    }

    
    sf::Vector2f direction = positionJoueur - shape.getPosition();
    float longueur = std::sqrt(direction.x * direction.x + direction.y * direction.y);

    if (longueur > 1.f) {
        direction /= longueur;
        shape.move(direction * speed * dt);
    }
}
void Ennemi::draw(sf::RenderWindow& window) {

    for (size_t i = 0; i < trail.size(); i++)
    {
        float ratio = trail[i].life / 0.4f;   

        sf::CircleShape ghost(shape.getRadius() * ratio);
        ghost.setOrigin({ ghost.getRadius(), ghost.getRadius() });
        ghost.setPosition(trail[i].position);
        ghost.setFillColor(sf::Color(70, 70, 70, (std::uint8_t)(150 * ratio)));
        window.draw(ghost);
    }
    window.draw(shape);

    if (!isBoss) return;

    if (isMuk)
    {
        
        sf::Vector2f wc = shape.getPosition();
        float wr = shape.getRadius();

        sf::RectangleShape glasses({ wr * 1.4f, wr * 0.3f });
        glasses.setFillColor(sf::Color::Black);
        glasses.setOutlineColor(sf::Color::White);
        glasses.setOutlineThickness(2.f);
        glasses.setOrigin({ wr * 0.7f, wr * 0.15f });
        glasses.setPosition({ wc.x, wc.y - wr * 0.2f });
        window.draw(glasses);
        return;   
    }

    sf::Vector2f c = shape.getPosition();
    float r = shape.getRadius();

    float eyeRadius = r * 0.22f;
    float pupilRadius = eyeRadius * 0.5f;
    float eyeOffsetX = r * 0.38f;
    float eyeOffsetY = -r * 0.15f;

    for (int side = -1; side <= 1; side += 2) {

        sf::Vector2f eyePos(c.x + side * eyeOffsetX, c.y + eyeOffsetY);

        sf::CircleShape eye(eyeRadius);
        eye.setFillColor(sf::Color::White);
        eye.setOrigin({ eyeRadius , eyeRadius });
        eye.setPosition(eyePos);
        window.draw(eye);

        sf::CircleShape pupil(pupilRadius);
        pupil.setFillColor(sf::Color::Red);
        pupil.setOrigin({ pupilRadius, pupilRadius });
        pupil.setPosition({ eyePos.x - eyeRadius * 0.3f, eyePos.y });
        window.draw(pupil);

        sf::RectangleShape brow({ eyeRadius * 2.6f, r * 0.07f });
        brow.setFillColor(sf::Color::Black);
        brow.setOrigin({ eyeRadius * 1.3f, r * 0.035f });
        brow.setPosition({ eyePos.x, eyePos.y - eyeRadius * 1.1f});
        brow.setRotation(sf::degrees(side * -25.f));
        window.draw(brow);    

       
        float mouthWidth = r * 1.1f;
        float mouthHeight = r * 0.35f;
        sf::Vector2f mouthCenter(c.x, c.y + r * 0.45f);

        sf::RectangleShape mouth({ mouthWidth, mouthHeight });
        mouth.setFillColor(sf::Color(40, 0, 0));
        mouth.setOrigin({ mouthWidth / 2.f, mouthHeight / 2.f });
        mouth.setPosition(mouthCenter);
        window.draw(mouth);

       
        int teethCount = 6;
        float toothWidth = mouthWidth / teethCount;
        float toothHeight = mouthHeight * 0.7f;

        for (int i = 0; i < teethCount; i++)
        {
            float left = mouthCenter.x - mouthWidth / 2.f + i * toothWidth;
            float top = mouthCenter.y - mouthHeight / 2.f;
            float bottom = mouthCenter.y + mouthHeight / 2.f;

            
            sf::ConvexShape upper(3);
            upper.setPoint(0, { left, top });
            upper.setPoint(1, { left + toothWidth, top });
            upper.setPoint(2, { left + toothWidth / 2.f, top + toothHeight });
            upper.setFillColor(sf::Color(245, 245, 220));
            window.draw(upper);

            float lowLeft = left + toothWidth / 2.f;
            if (i < teethCount - 1)
            {
                sf::ConvexShape lower(3);
                lower.setPoint(0, { lowLeft, bottom });
                lower.setPoint(1, { lowLeft + toothWidth, bottom });
                lower.setPoint(2, { lowLeft + toothWidth / 2.f, bottom - toothHeight });
                lower.setFillColor(sf::Color(245, 245, 220));
                window.draw(lower);
            }
        }
    }
}

sf::Vector2f Ennemi::getPosition() const {
    return shape.getPosition();
}

void Ennemi::takeDamage(float dmg)
{
    hp -= dmg;
}

void Ennemi::spawnEnnemi(sf::Vector2f position, EnemiType type)
{
    GameManager::getInstance()->ennemis.emplace_back(position, type);
}


