//#include "Spawner.h"
//#include "GameManager.h"
//#include <SFML/Graphics.hpp>
//SpawnerManager::SpawnerManager(float cooldownDuration)
//    : cooldownDuration(cooldownDuration)
//{
//}
//
//void SpawnerManager::addSpawner(sf::Vector2f position)
//{
//    Spawner spawner;
//    spawner.position = position;
//    spawner.cooldown = 0.f;
//    spawners.push_back(spawner);
//}
//
//void SpawnerManager::update(float dt)
//{
//    for (Spawner& spawner : spawners)
//        if (spawner.cooldown > 0.f)
//            spawner.cooldown -= dt;
//}
//
//bool SpawnerManager::useRandomSpawner(sf::Vector2f& outPosition)
//{
//    std::vector<size_t> available;
//    for (size_t i = 0; i < spawners.size(); i++)
//        if (spawners[i].cooldown <= 0.f)
//            available.push_back(i);
//
//    if (available.empty())
//        return false;
//
//    int index = rand() % available.size();
//    Spawner& chosen = spawners[available[index]];
//    chosen.cooldown = cooldownDuration;
//    outPosition = chosen.position;
//    return true;
//}