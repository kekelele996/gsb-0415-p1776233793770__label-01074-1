#ifndef ENEMY_H
#define ENEMY_H

#include "GameObject.h"
#include "GameConfig.h"
#include "EnemyStrategy.h"
#include <memory>

// 前向声明（保持向后兼容）
enum class EnemyType;

/**
 * 敌机类
 * 使用策略模式，将具体行为委托给 EnemyStrategy 实现
 * 
 * 【重要】新增敌机时，不需要修改此类！
 * 只需要：
 * 1. 在 EnemyStrategy.cpp 中添加新策略类
 * 2. 在 EnemyStrategy.h 中添加工厂函数声明
 * 3. 在 EnemyFactory.cpp 中注册新类型
 */
class Enemy : public GameObject {
public:
    // 工厂使用的构造函数：同时接受类型和策略
    Enemy(const QPointF& pos, EnemyType type, std::unique_ptr<EnemyStrategy> strategy);
    
    ~Enemy() override = default;
    
    // GameObject接口实现
    void update(float deltaTime) override;
    void render(QPainter& painter) override;
    
    // 属性访问（通过策略获取）
    EnemyType type() const;  // 保留以保持向后兼容
    int scoreValue() const { return m_strategy->scoreValue(); }
    float speedMultiplier() const { return m_speedMultiplier; }
    float time() const { return m_time; }
    float startX() const { return m_startX; }
    int maxHealth() const { return m_maxHealth; }
    
    // 射击系统
    bool canFire() const;
    void resetFireTimer();
    
    // 速度调整
    void setSpeedMultiplier(float multiplier);
    
    // 血量设置（供工厂使用）
    void setMaxHealth(int maxHealth) { m_maxHealth = maxHealth; }
    
    // 供策略类使用的设置方法
    void setBossPhase(int phase) { m_bossPhase = phase; }
    void setBossPatternTimer(float timer) { m_bossPatternTimer = timer; }
    int bossPhase() const { return m_bossPhase; }
    float bossPatternTimer() const { return m_bossPatternTimer; }

private:
    void initFromStrategy();
    void renderHealthBar(QPainter& painter);
    
    std::unique_ptr<EnemyStrategy> m_strategy;
    EnemyType m_type;  // 保留用于向后兼容
    
    // 通用状态
    float m_speedMultiplier;
    float m_time;
    float m_startX;
    int m_maxHealth;
    
    // 射击
    float m_fireTimer;
    
    // Boss专用状态
    int m_bossPhase;
    float m_bossPatternTimer;
};

#endif // ENEMY_H
