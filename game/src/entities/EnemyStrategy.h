#ifndef ENEMYSTRATEGY_H
#define ENEMYSTRATEGY_H

#include <QSizeF>
#include <QPointF>
#include <QPainter>
#include <memory>
#include "GameConfig.h"

class Enemy;

enum class EnemyType {
    Small,
    Medium,
    Large,
    Boss
};

enum class MovementPattern {
    Straight,
    Zigzag,
    Sine,
    Chase
};

struct EnemyConfig {
    QSizeF size;
    int health;
    int score;
    float speed;
    MovementPattern movementPattern;
    bool canFire;
    float fireRate;
    float amplitude;
    float frequency;
};

class EnemyStrategy {
public:
    virtual ~EnemyStrategy() = default;
    
    virtual EnemyType type() const = 0;
    virtual void init(Enemy* enemy) const = 0;
    virtual void updateMovement(Enemy* enemy, float deltaTime, float speedMultiplier) const = 0;
    virtual void render(Enemy* enemy, QPainter& painter) const = 0;
    virtual void onUpdate(Enemy* enemy, float deltaTime) const = 0;
    virtual bool canFire(const Enemy* enemy) const = 0;
    virtual const EnemyConfig& config() const = 0;
};

class SmallEnemyStrategy : public EnemyStrategy {
public:
    static const SmallEnemyStrategy& instance();
    
    EnemyType type() const override { return EnemyType::Small; }
    void init(Enemy* enemy) const override;
    void updateMovement(Enemy* enemy, float deltaTime, float speedMultiplier) const override;
    void render(Enemy* enemy, QPainter& painter) const override;
    void onUpdate(Enemy* enemy, float deltaTime) const override;
    bool canFire(const Enemy* enemy) const override;
    const EnemyConfig& config() const override;
    
private:
    SmallEnemyStrategy();
    EnemyConfig m_config;
};

class MediumEnemyStrategy : public EnemyStrategy {
public:
    static const MediumEnemyStrategy& instance();
    
    EnemyType type() const override { return EnemyType::Medium; }
    void init(Enemy* enemy) const override;
    void updateMovement(Enemy* enemy, float deltaTime, float speedMultiplier) const override;
    void render(Enemy* enemy, QPainter& painter) const override;
    void onUpdate(Enemy* enemy, float deltaTime) const override;
    bool canFire(const Enemy* enemy) const override;
    const EnemyConfig& config() const override;
    
private:
    MediumEnemyStrategy();
    EnemyConfig m_config;
};

class LargeEnemyStrategy : public EnemyStrategy {
public:
    static const LargeEnemyStrategy& instance();
    
    EnemyType type() const override { return EnemyType::Large; }
    void init(Enemy* enemy) const override;
    void updateMovement(Enemy* enemy, float deltaTime, float speedMultiplier) const override;
    void render(Enemy* enemy, QPainter& painter) const override;
    void onUpdate(Enemy* enemy, float deltaTime) const override;
    bool canFire(const Enemy* enemy) const override;
    const EnemyConfig& config() const override;
    
private:
    LargeEnemyStrategy();
    EnemyConfig m_config;
};

class BossEnemyStrategy : public EnemyStrategy {
public:
    static const BossEnemyStrategy& instance();
    
    EnemyType type() const override { return EnemyType::Boss; }
    void init(Enemy* enemy) const override;
    void updateMovement(Enemy* enemy, float deltaTime, float speedMultiplier) const override;
    void render(Enemy* enemy, QPainter& painter) const override;
    void onUpdate(Enemy* enemy, float deltaTime) const override;
    bool canFire(const Enemy* enemy) const override;
    const EnemyConfig& config() const override;
    
private:
    BossEnemyStrategy();
    EnemyConfig m_config;
    mutable int m_bossPhase;
    mutable float m_bossPatternTimer;
};

#endif
