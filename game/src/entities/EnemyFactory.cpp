#include "EnemyFactory.h"
#include <QRandomGenerator>

EnemyFactory& EnemyFactory::instance() {
    static EnemyFactory factory;
    return factory;
}

EnemyFactory::EnemyFactory() {
    registerAllTypes();
}

void EnemyFactory::registerType(EnemyType type, std::function<std::unique_ptr<EnemyStrategy>()> creator) {
    m_creators[type] = std::move(creator);
}

std::unique_ptr<Enemy> EnemyFactory::create(EnemyType type, const QPointF& pos) const {
    auto it = m_creators.find(type);
    if (it != m_creators.end()) {
        return std::make_unique<Enemy>(pos, type, it->second());
    }
    return nullptr;
}

std::unique_ptr<Enemy> EnemyFactory::create(EnemyType type, const QPointF& pos, int bossHealth) const {
    auto enemy = create(type, pos);
    if (enemy && type == EnemyType::Boss) {
        enemy->setHealth(bossHealth);
        enemy->setMaxHealth(bossHealth);
    }
    return enemy;
}

EnemyType EnemyFactory::selectEnemyType(int /*level*/) const {
    float rand = QRandomGenerator::global()->generateDouble();
    if (rand < 0.6f) {
        return EnemyType::Small;
    } else if (rand < 0.85f) {
        return EnemyType::Medium;
    } else {
        return EnemyType::Large;
    }
}

std::vector<EnemyType> EnemyFactory::registeredTypes() const {
    std::vector<EnemyType> types;
    for (const auto& pair : m_creators) {
        types.push_back(pair.first);
    }
    return types;
}

// ============================================================================
//  新增敌机只需要在这里添加一行注册代码！
// ============================================================================
void EnemyFactory::registerAllTypes() {
    registerType(EnemyType::Small, createSmallEnemyStrategy);
    registerType(EnemyType::Medium, createMediumEnemyStrategy);
    registerType(EnemyType::Large, createLargeEnemyStrategy);
    registerType(EnemyType::Boss, createBossEnemyStrategy);
}
