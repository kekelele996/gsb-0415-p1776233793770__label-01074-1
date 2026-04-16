#include "EnemyFactory.h"
#include <random>
#include <stdexcept>

EnemyFactory& EnemyFactory::instance()
{
    static EnemyFactory instance;
    return instance;
}

EnemyFactory::EnemyFactory()
{
    registerDefaultStrategies();
}

void EnemyFactory::registerDefaultStrategies()
{
    registerStrategy<SmallEnemyStrategy>(EnemyType::Small);
    registerStrategy<MediumEnemyStrategy>(EnemyType::Medium);
    registerStrategy<LargeEnemyStrategy>(EnemyType::Large);
    registerStrategy<BossEnemyStrategy>(EnemyType::Boss);
}

std::unique_ptr<Enemy> EnemyFactory::createEnemy(EnemyType type, const QPointF& pos) const
{
    auto it = m_strategyCreators.find(type);
    if (it == m_strategyCreators.end()) {
        throw std::runtime_error("Unknown enemy type");
    }
    
    const EnemyStrategy* strategy = it->second();
    return std::make_unique<Enemy>(pos, strategy);
}

const EnemyStrategy* EnemyFactory::getStrategy(EnemyType type) const
{
    auto it = m_strategyCreators.find(type);
    if (it == m_strategyCreators.end()) {
        throw std::runtime_error("Unknown enemy type");
    }
    return it->second();
}

EnemyType EnemyFactory::getRandomEnemyType(float levelMultiplier) const
{
    static std::mt19937 rng(std::random_device{}());
    std::uniform_real_distribution<float> dist(0, 1);
    float rand = dist(rng);
    
    float largeChance = 0.15f * levelMultiplier;
    float mediumChance = 0.25f;
    
    if (rand < 1.0f - mediumChance - largeChance) {
        return EnemyType::Small;
    } else if (rand < 1.0f - largeChance) {
        return EnemyType::Medium;
    } else {
        return EnemyType::Large;
    }
}
