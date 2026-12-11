#include "GameManager.h"
#include <SFML/System/Vector2.hpp>
#include "Bullet.h"
#include "Ennemi.h"
#include <algorithm>
#include <iostream>
#include "UIManager.h"
#include <cmath>
#include "Player.h"
#include "ScreenShaker.h"
#include "VFX/VFXManager.h"

GameManager* GameManager::instance = nullptr;

GameManager* GameManager::getInstance()
{
    if (instance == nullptr) 
    {
        instance = new GameManager;

        instance->buffer.loadFromFile("SFX/Bruit de zombie qui meurt.mp3");
        
        for (int i = 0; i < 8; ++i)
        {
            instance->sounds.emplace_back(instance->buffer);
            instance->sounds.back().setVolume(200);
        }
        
    }
    return instance;
}

void GameManager::update(float dt, sf::Vector2f v) 
{ 
    for (Bullet &ba : balles)
    {
        ba.update(dt);
    }



    for (Bullet& bullet : balles) {
        if (!bullet.alive) continue;                

        for (Ennemi& ennemi : ennemis) {
            if (ennemi.hp <= 0) continue;           

            if (collides(bullet.shape, ennemi.shape) && (bullet.lastHit != &ennemi))
            {
                if (ennemi.isMuk && rand() % 2 == 0)
                {
                    bullet.alive = false;        
                    ennemi.teleportTimer = 15.f; 
                    break;
                }
                VFXManager::getManager()->playBulletImpact(bullet.shape.getPosition(),sf::Color::Yellow );
                ennemi.takeDamage(bullet.dmg);
                ScreenShaker::shakeStart(5.f, 0.2f, 0.05f);
                bullet.alive = false;   
                
                    if (ennemi.hp <= 0) 

                bullet.alive = !bullet.destroyOnHit;
                bullet.lastHit = &ennemi;
                if (ennemi.hp <= 0)
                {
                    VFXManager::getManager()->playExplosion(ennemi.shape.getPosition(), sf::Color::Red);

                    float pitch = 0.9f + (std::rand() % 21) / 100.f;

                    sf::Sound* chosen = &sounds.front();
                    for (auto& s : sounds)
                    {
                        if (s.getStatus() != sf::SoundSource::Status::Playing)
                        {
                            chosen = &s;
                            break;                   
                        }
                    }
                    chosen->setPitch(pitch);
                    chosen->play();

                    score += ennemi.scoreReward;
                    hasUpdated = false;
                }
                break;
            }
        }
    }
    separateEnemies();



    balles.erase(
        std::remove_if(balles.begin(), balles.end(),
            [](const Bullet& b) { return !b.alive; }),
        balles.end());

    ennemis.erase(
        std::remove_if(ennemis.begin(), ennemis.end(),
            [](const Ennemi& e) { return e.hp <= 0; }),
        ennemis.end());

    if (score >= nextEventScore)
    {
        nextEventScore += 1000;

        int roll = rand() % 3;

        if (roll == 0 && !isBossAlive())
        {
            
            ennemis.clear();
            ennemis.emplace_back(sf::Vector2f(2400.f, 540.f), EnemiType::Boss);

            Ennemi& zob = ennemis.back();
            zob.hp += 1000.f * (playerCount - 1) + score;
            zob.maxHp = zob.hp;
            std::cout << "Zob hp: " << zob.hp << " (players: " << playerCount << ")\n";
            bossSpawned = true;
        }
        else if (roll == 1 && !isBossAlive())
        {
            ennemis.clear();
            ennemis.emplace_back(sf::Vector2f(1800.f, 540.f), EnemiType::Muk);
            bossSpawned = true;
        }
        else
        {
            spawnWave();
        }
    }
}

void GameManager::updateEnemies(float dt, std::map<unsigned int, Player>& players)
{
    if (!players.empty())
    {
        playerCount = (int)players.size();
    }

    if (players.empty()) return;

    for (Ennemi& enemy : ennemis)
    {
        sf::Vector2f target = players.begin()->second.getPosition();
        float best = 1e30f;

        for (std::pair<const unsigned int, Player>& entry : players)
        {
            sf::Vector2f p = entry.second.getPosition();
            sf::Vector2f d = p - enemy.getPosition();
            float dist = d.x * d.x + d.y * d.y;
            if (dist < best)
            {
                best = dist;
                target = p;
            }
        }

        enemy.update(dt, target);
    }

   
}

void GameManager::draw(sf::RenderWindow& window)
{
    for (Bullet &ba : balles)
    {
        window.draw(ba.shape);
    }

    for (Ennemi& enemy : ennemis)
        enemy.draw(window);


    for (Ennemi& enemy : ennemis)
    {
        if (!enemy.isBoss) continue;

        float barWidth = 800.f;
        float barHeight = 22.f;
        float x = (1920.f - barWidth) / 2.f;
        float y = 980.f;
        float ratio = enemy.hp / enemy.maxHp;
        if (ratio < 0.f) ratio = 0.f;
        if (ratio > 1.f) ratio = 1.f;
        
        sf::RectangleShape background({ barWidth, barHeight });
        background.setPosition({ x, y });
        background.setFillColor(sf::Color(30, 0, 0));
        background.setOutlineColor(sf::Color::White);
        background.setOutlineThickness(3.f);
        window.draw(background);

     
        sf::RectangleShape fill({ barWidth * ratio, barHeight });
        fill.setPosition({ x, y });
        fill.setFillColor(sf::Color(200, 0, 0));
        window.draw(fill);

        sf::Text text(UIManager::getInstance()->font, enemy.name, 28);
        text.setFillColor(sf::Color::White);
        text.setOutlineColor(sf::Color::Red);
        text.setOutlineThickness(2.f);

        sf::FloatRect b = text.getLocalBounds();
        text.setOrigin({ b.position.x + b.size.x / 2.f, b.position.y + b.size.y });
        text.setPosition({ 960.f, y - 10.f });

        window.draw(text);
    }
    std::string next;

    if      (score < 300)  next = "Shotgun : 300";
    else if (score < 800)  next = "MP5 : 800";
    else if (score < 1500) next = "AR : 1500";
    else if (score < 2500) next = "Sniper : 2500";
    else if (score < 5000) next = "Tambour : 5000";
    else if (score < 7500) next = "Minigun : 7500";
    else                   next = "Toutes les armes débloquées";



    UIManager::getInstance()->draw(window, score, next);
}

int GameManager::checkScore()
{
    return score ;
}


bool GameManager::collides(const sf::CircleShape& a, const sf::CircleShape& b)
{
    sf::Vector2f ca = a.getPosition();
    sf::Vector2f cb = b.getPosition();

    sf::Vector2f d = ca - cb;
    float r = a.getRadius() * a.getScale().x + b.getRadius() * b.getScale().x;
    return d.x * d.x + d.y * d.y <= r * r;
}


void GameManager::separateEnemies()
{
    for (std::list<Ennemi>::iterator itA = ennemis.begin(); itA != ennemis.end(); ++itA)
    {
        std::list<Ennemi>::iterator itB = itA;
        ++itB;
        for (; itB != ennemis.end(); ++itB)
        {
            Ennemi& a = *itA;
            Ennemi& b = *itB;
            if (a.isBoss || b.isBoss) continue;
            sf::Vector2f diff = b.getPosition() - a.getPosition();
            float distance = std::sqrt(diff.x * diff.x + diff.y * diff.y);
            float minDistance = a.getRadius() + b.getRadius();

            if (distance < minDistance)
            {
                if (distance < 0.01f)
                {
                    diff = sf::Vector2f((float)(rand() % 100 - 50), (float)(rand() % 100 - 50));
                    distance = std::sqrt(diff.x * diff.x + diff.y * diff.y);
                    if (distance < 0.01f) continue;
                }

                sf::Vector2f direction = diff / distance;
                float overlap = minDistance - distance;

                a.move(-direction * (overlap / 2.f));
                b.move(direction * (overlap / 2.f));
            }
        }
    }
}

sf::Vector2f GameManager::checkCollide(const sf::CircleShape& a)
{
    for (Ennemi& ennemi : ennemis) 
    {
        if (collides(a, ennemi.shape)) 
        {
            return ennemi.shape.getPosition();
        }
    }
    return a.getPosition();
}


bool GameManager::isBossAlive()
{
    if (!bossSpawned) return false;
    for (Ennemi& e : ennemis)
        if (e.isBoss) {
            return true;

        }
    return false;
}

void GameManager::spawnWave()
{
    for (int i = 0; i < 30; i++)
    {
        float x = 0.f;
        float y = 0.f;
        int side = rand() % 4;

        if (side == 0) { x = (float)(rand() % 1920); y = -100.f; }
        else if (side == 1) { x = (float)(rand() % 1920); y = -1180.f; }
        else if (side == 2) { x = -100.f; y = (float)(rand() % 1000); }
        else { x = 2020.f; y = (float)(rand() % 1000); }
        ;
        ennemis.emplace_back(sf::Vector2f(x, y), EnemiType::Zombie);
        ennemis.back().scoreReward = 5;
    }
}
