#include "Enemy.h"
#include "EnemyFactory.h"
#include <QPainter>
#include <cmath>

Enemy::Enemy(const QPointF& pos, const EnemyStrategy* strategy)
    : GameObject(pos, QSizeF(30, 30))
    , m_type(strategy->type())
    , m_strategy(strategy)
    , m_speedMultiplier(1.0f)
    , m_time(0)
    , m_startX(pos.x())
    , m_fireTimer(0)
{
    initByStrategy();
}

Enemy::Enemy(const QPointF& pos, EnemyType type)
    : GameObject(pos, QSizeF(30, 30))
    , m_type(type)
    , m_speedMultiplier(1.0f)
    , m_time(0)
    , m_startX(pos.x())
    , m_fireTimer(0)
{
    m_strategy = EnemyFactory::instance().getStrategy(type);
    initByStrategy();
}

void Enemy::initByStrategy()
{
    const EnemyConfig& config = m_strategy->config();
    m_size = config.size;
    m_health = config.health;
    m_maxHealth = m_health;
    m_strategy->init(this);
}

void Enemy::update(float deltaTime)
{
    m_time += deltaTime;
    m_fireTimer += deltaTime;
    
    m_strategy->updateMovement(this, deltaTime, m_speedMultiplier);
    m_strategy->onUpdate(this, deltaTime);
}

void Enemy::render(QPainter& painter)
{
    painter.save();
    painter.translate(m_position);
    
    m_strategy->render(this, painter);
    
    if (m_type != EnemyType::Small) {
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
    
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(50, 50, 50, 200));
    painter.drawRoundedRect(QRectF(x, y, barWidth, barHeight), 2, 2);
    
    float healthPercent = float(m_health) / float(m_maxHealth);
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

bool Enemy::canFire() const
{
    return m_strategy->canFire(this);
}

void Enemy::resetFireTimer()
{
    m_fireTimer = 0;
}

void Enemy::setSpeedMultiplier(float multiplier)
{
    m_speedMultiplier = multiplier;
}
