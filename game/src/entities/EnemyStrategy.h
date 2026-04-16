#ifndef ENEMYSTRATEGY_H
#define ENEMYSTRATEGY_H

#include <QSizeF>
#include <QPointF>
#include <QPainter>
#include <memory>

class Enemy;

/**
 * 敌机策略接口
 * 定义敌机的属性和行为，新增敌机只需实现此接口
 */
class EnemyStrategy {
public:
    virtual ~EnemyStrategy() = default;
    
    // ========== 属性配置（新增敌机只需修改这里） ==========
    virtual QSizeF size() const = 0;
    virtual int health() const = 0;
    virtual int scoreValue() const = 0;
    virtual float speed() const = 0;
    virtual bool canFire() const = 0;
    virtual float fireRate() const = 0;
    
    // ========== 行为逻辑 ==========
    virtual void updateMovement(Enemy& enemy, float deltaTime) const = 0;
    virtual void render(const Enemy& enemy, QPainter& painter) const = 0;
    
    // ========== 钩子方法 - 特殊敌机可重写 ==========
    virtual void onInit(Enemy& /*enemy*/) const {}
    virtual void onUpdate(Enemy& /*enemy*/, float /*deltaTime*/) const {}
    virtual bool showHealthBar() const { return true; }
};

// 策略工厂函数 - 新增敌机时只需在这里添加一行声明
std::unique_ptr<EnemyStrategy> createSmallEnemyStrategy();
std::unique_ptr<EnemyStrategy> createMediumEnemyStrategy();
std::unique_ptr<EnemyStrategy> createLargeEnemyStrategy();
std::unique_ptr<EnemyStrategy> createBossEnemyStrategy();

#endif // ENEMYSTRATEGY_H
