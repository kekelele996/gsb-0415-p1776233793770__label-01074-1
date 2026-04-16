#ifndef ENEMY_H
#define ENEMY_H

#include "GameObject.h"
#include "GameConfig.h"
#include "EnemyStrategy.h"

class Enemy : public GameObject {
public:
    Enemy(const QPointF& pos, const EnemyStrategy* strategy);
    Enemy(const QPointF& pos, EnemyType type);
    ~Enemy() override = default;
    
    void update(float deltaTime) override;
    void render(QPainter& painter) override;
    
    EnemyType type() const { return m_type; }
    int scoreValue() const { return m_strategy->config().score; }
    
    bool canFire() const;
    void resetFireTimer();
    
    void setSpeedMultiplier(float multiplier);
    void setStartX(float x) { m_startX = x; }
    void setHealth(int health, bool updateMax = false) { m_health = health; if (updateMax) m_maxHealth = health; }
    int maxHealth() const { return m_maxHealth; }
    
    float startX() const { return m_startX; }
    float time() const { return m_time; }
    float fireTimer() const { return m_fireTimer; }
    
    void renderHealthBar(QPainter& painter);

private:
    void initByStrategy();
    
    EnemyType m_type;
    const EnemyStrategy* m_strategy;
    
    int m_maxHealth;
    float m_speedMultiplier;
    float m_time;
    float m_startX;
    
    float m_fireTimer;
};

#endif
