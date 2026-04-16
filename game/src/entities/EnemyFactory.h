#ifndef ENEMYFACTORY_H
#define ENEMYFACTORY_H

#include <QString>
#include <QPointF>
#include <memory>
#include <unordered_map>
#include <functional>
#include "Enemy.h"
#include "EnemyStrategy.h"

class EnemyFactory {
public:
    static EnemyFactory& instance();
    
    std::unique_ptr<Enemy> createEnemy(EnemyType type, const QPointF& pos) const;
    
    const EnemyStrategy* getStrategy(EnemyType type) const;
    
    EnemyType getRandomEnemyType(float levelMultiplier = 1.0f) const;
    
    template<typename T>
    void registerStrategy(EnemyType type) {
        m_strategyCreators[type] = []() {
            return &T::instance();
        };
    }
    
private:
    EnemyFactory();
    void registerDefaultStrategies();
    
    std::unordered_map<EnemyType, std::function<const EnemyStrategy*()>> m_strategyCreators;
};

#endif
