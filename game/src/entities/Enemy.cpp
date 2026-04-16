#include "Enemy.h"
#include <QPainter>
#include <QPainterPath>
#include <cmath>

Enemy::Enemy(const QPointF& pos, EnemyType type)
    : GameObject(pos, QSizeF(30, 30))
    , m_type(type)
    , m_config(EnemyRegistry::instance().getConfig(type))
    , m_maxHealth(m_config.health)
    , m_speedMultiplier(1.0f)
    , m_time(0)
    , m_startX(pos.x())
    , m_fireTimer(0)
    , m_bossPhase(0)
    , m_bossPatternTimer(0)
{
    m_size = m_config.size;
    m_health = m_config.health;
}

void Enemy::update(float deltaTime)
{
    m_time += deltaTime;
    m_fireTimer += deltaTime;
    
    // 调用配置的移动逻辑
    float actualSpeed = m_config.speed * m_speedMultiplier;
    m_position = m_config.movementFunc(m_position, m_startX, m_time, actualSpeed, deltaTime, m_type);
    
    // Boss阶段切换
    if (m_type == EnemyType::Boss) {
        m_bossPatternTimer += deltaTime;
        if (m_bossPatternTimer > 5.0f) {
            m_bossPatternTimer = 0;
            m_bossPhase = (m_bossPhase + 1) % 3;
        }
    }
}

void Enemy::render(QPainter& painter)
{
    painter.save();
    painter.translate(m_position);
    
    // 调用配置的渲染逻辑
    m_config.renderFunc(painter, m_size, m_health, m_config.health, m_time);
    
    // 显示血条
    if (m_config.showHealthBar) {
        renderHealthBar(painter);
    }
    
    painter.restore();
}

void Enemy::renderHealthBar(QPainter& painter)
{
    float barWidth = m_size.width() * 0.8f;
    float barHeight = 4;
    float x = -barWidth / 2;
    float y = -m_size.height() / 2 - 10;
    
    // 背景
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(50, 50, 50, 200));
    painter.drawRoundedRect(QRectF(x, y, barWidth, barHeight), 2, 2);
    
    // 血量
    float healthPercent = float(m_health) / float(m_config.health);
    QColor healthColor;
    if (healthPercent > 0.6f) {
        healthColor = QColor(100, 255, 100);
    } else if (healthPercent > 0.3f) {
        healthColor = QColor(255, 200, 100);
    } else {
        healthColor = QColor(255, 100, 100);
    }
    
    painter.setBrush(healthColor);
    painter.drawRoundedRect(QRectF(x, y, barWidth * healthPercent, barHeight), 2, 2);
}

void Enemy::resetFireTimer()
{
    m_fireTimer = 0;
}

void Enemy::setSpeedMultiplier(float multiplier)
{
    m_speedMultiplier = multiplier;
}

void Enemy::setHealth(int health)
{
    m_health = std::max(0, health);
}

void Enemy::setMaxHealth(int maxHealth)
{
    m_maxHealth = std::max(1, maxHealth);
    // 同步当前血量，保持比例
    if (m_health > m_maxHealth) {
        m_health = m_maxHealth;
    }
}
