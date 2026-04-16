#include "EnemyStrategy.h"
#include "Enemy.h"
#include <QPainter>
#include <QPainterPath>
#include <cmath>

const SmallEnemyStrategy& SmallEnemyStrategy::instance()
{
    static SmallEnemyStrategy instance;
    return instance;
}

SmallEnemyStrategy::SmallEnemyStrategy()
{
    m_config.size = QSizeF(GameConfig::Enemy::Small::WIDTH, GameConfig::Enemy::Small::HEIGHT);
    m_config.health = GameConfig::Enemy::Small::HEALTH;
    m_config.score = GameConfig::Enemy::Small::SCORE;
    m_config.speed = GameConfig::Enemy::Small::SPEED;
    m_config.movementPattern = MovementPattern::Straight;
    m_config.canFire = false;
    m_config.fireRate = 0;
    m_config.amplitude = 0;
    m_config.frequency = 0;
}

void SmallEnemyStrategy::init(Enemy* enemy) const
{
    Q_UNUSED(enemy)
}

void SmallEnemyStrategy::updateMovement(Enemy* enemy, float deltaTime, float speedMultiplier) const
{
    float actualSpeed = m_config.speed * speedMultiplier;
    enemy->setY(enemy->y() + actualSpeed);
}

void SmallEnemyStrategy::render(Enemy* enemy, QPainter& painter) const
{
    float width = enemy->width();
    float height = enemy->height();
    
    QPainterPath path;
    path.moveTo(0, height / 2);
    path.lineTo(-width / 2, -height / 2);
    path.lineTo(width / 2, -height / 2);
    path.closeSubpath();
    
    QLinearGradient gradient(0, -height / 2, 0, height / 2);
    gradient.setColorAt(0, QColor(255, 150, 150));
    gradient.setColorAt(1, GameConfig::Colors::ENEMY_SMALL);
    
    painter.setPen(QPen(QColor(255, 200, 200), 1));
    painter.setBrush(gradient);
    painter.drawPath(path);
    
    painter.setBrush(QColor(100, 50, 50));
    painter.drawEllipse(QPointF(0, 0), 6, 6);
}

void SmallEnemyStrategy::onUpdate(Enemy* enemy, float deltaTime) const
{
    Q_UNUSED(enemy)
    Q_UNUSED(deltaTime)
}

bool SmallEnemyStrategy::canFire(const Enemy* enemy) const
{
    Q_UNUSED(enemy)
    return false;
}

const EnemyConfig& SmallEnemyStrategy::config() const
{
    return m_config;
}

const MediumEnemyStrategy& MediumEnemyStrategy::instance()
{
    static MediumEnemyStrategy instance;
    return instance;
}

MediumEnemyStrategy::MediumEnemyStrategy()
{
    m_config.size = QSizeF(GameConfig::Enemy::Medium::WIDTH, GameConfig::Enemy::Medium::HEIGHT);
    m_config.health = GameConfig::Enemy::Medium::HEALTH;
    m_config.score = GameConfig::Enemy::Medium::SCORE;
    m_config.speed = GameConfig::Enemy::Medium::SPEED;
    m_config.movementPattern = MovementPattern::Zigzag;
    m_config.canFire = false;
    m_config.fireRate = 0;
    m_config.amplitude = GameConfig::Enemy::Medium::AMPLITUDE;
    m_config.frequency = GameConfig::Enemy::Medium::FREQUENCY;
}

void MediumEnemyStrategy::init(Enemy* enemy) const
{
    enemy->setStartX(enemy->x());
}

void MediumEnemyStrategy::updateMovement(Enemy* enemy, float deltaTime, float speedMultiplier) const
{
    float actualSpeed = m_config.speed * speedMultiplier;
    enemy->setY(enemy->y() + actualSpeed);
    enemy->setX(enemy->startX() + m_config.amplitude * sin(enemy->time() * m_config.frequency));
}

void MediumEnemyStrategy::render(Enemy* enemy, QPainter& painter) const
{
    float width = enemy->width();
    float height = enemy->height();
    
    QPainterPath path;
    path.moveTo(0, height / 2);
    path.lineTo(-width / 2, 0);
    path.lineTo(-width / 3, -height / 2);
    path.lineTo(width / 3, -height / 2);
    path.lineTo(width / 2, 0);
    path.closeSubpath();
    
    QLinearGradient gradient(0, -height / 2, 0, height / 2);
    gradient.setColorAt(0, QColor(255, 200, 100));
    gradient.setColorAt(1, GameConfig::Colors::ENEMY_MEDIUM);
    
    painter.setPen(QPen(QColor(255, 220, 150), 1));
    painter.setBrush(gradient);
    painter.drawPath(path);
    
    painter.setBrush(QColor(200, 100, 50));
    painter.drawRect(QRectF(-width / 2 - 5, -5, 10, 10));
    painter.drawRect(QRectF(width / 2 - 5, -5, 10, 10));
    
    painter.setBrush(QColor(100, 80, 50));
    painter.drawEllipse(QPointF(0, -5), 8, 8);
}

void MediumEnemyStrategy::onUpdate(Enemy* enemy, float deltaTime) const
{
    Q_UNUSED(enemy)
    Q_UNUSED(deltaTime)
}

bool MediumEnemyStrategy::canFire(const Enemy* enemy) const
{
    Q_UNUSED(enemy)
    return false;
}

const EnemyConfig& MediumEnemyStrategy::config() const
{
    return m_config;
}

const LargeEnemyStrategy& LargeEnemyStrategy::instance()
{
    static LargeEnemyStrategy instance;
    return instance;
}

LargeEnemyStrategy::LargeEnemyStrategy()
{
    m_config.size = QSizeF(GameConfig::Enemy::Large::WIDTH, GameConfig::Enemy::Large::HEIGHT);
    m_config.health = GameConfig::Enemy::Large::HEALTH;
    m_config.score = GameConfig::Enemy::Large::SCORE;
    m_config.speed = GameConfig::Enemy::Large::SPEED;
    m_config.movementPattern = MovementPattern::Sine;
    m_config.canFire = true;
    m_config.fireRate = GameConfig::Enemy::Large::FIRE_RATE;
    m_config.amplitude = 30;
    m_config.frequency = 2;
}

void LargeEnemyStrategy::init(Enemy* enemy) const
{
    enemy->setStartX(enemy->x());
}

void LargeEnemyStrategy::updateMovement(Enemy* enemy, float deltaTime, float speedMultiplier) const
{
    float actualSpeed = m_config.speed * speedMultiplier;
    enemy->setY(enemy->y() + actualSpeed);
    enemy->setX(enemy->startX() + m_config.amplitude * sin(enemy->time() * m_config.frequency));
}

void LargeEnemyStrategy::render(Enemy* enemy, QPainter& painter) const
{
    float width = enemy->width();
    float height = enemy->height();
    
    QPainterPath path;
    path.moveTo(0, height / 2);
    path.lineTo(-width / 3, height / 3);
    path.lineTo(-width / 2, 0);
    path.lineTo(-width / 2, -height / 3);
    path.lineTo(-width / 4, -height / 2);
    path.lineTo(width / 4, -height / 2);
    path.lineTo(width / 2, -height / 3);
    path.lineTo(width / 2, 0);
    path.lineTo(width / 3, height / 3);
    path.closeSubpath();
    
    QLinearGradient gradient(0, -height / 2, 0, height / 2);
    gradient.setColorAt(0, QColor(255, 150, 200));
    gradient.setColorAt(1, GameConfig::Colors::ENEMY_LARGE);
    
    painter.setPen(QPen(QColor(255, 180, 200), 2));
    painter.setBrush(gradient);
    painter.drawPath(path);
    
    painter.setBrush(QColor(100, 50, 80));
    painter.drawEllipse(QPointF(-width / 4, height / 4), 8, 8);
    painter.drawEllipse(QPointF(width / 4, height / 4), 8, 8);
    
    painter.setBrush(QColor(150, 100, 100));
    painter.drawEllipse(QPointF(0, -height / 4), 12, 12);
}

void LargeEnemyStrategy::onUpdate(Enemy* enemy, float deltaTime) const
{
    Q_UNUSED(enemy)
    Q_UNUSED(deltaTime)
}

bool LargeEnemyStrategy::canFire(const Enemy* enemy) const
{
    return enemy->fireTimer() >= m_config.fireRate;
}

const EnemyConfig& LargeEnemyStrategy::config() const
{
    return m_config;
}

const BossEnemyStrategy& BossEnemyStrategy::instance()
{
    static BossEnemyStrategy instance;
    return instance;
}

BossEnemyStrategy::BossEnemyStrategy()
{
    m_config.size = QSizeF(GameConfig::Enemy::Boss::WIDTH, GameConfig::Enemy::Boss::HEIGHT);
    m_config.health = GameConfig::Enemy::Boss::HEALTH;
    m_config.score = GameConfig::Enemy::Boss::SCORE;
    m_config.speed = GameConfig::Enemy::Boss::SPEED;
    m_config.movementPattern = MovementPattern::Sine;
    m_config.canFire = true;
    m_config.fireRate = GameConfig::Enemy::Boss::FIRE_RATE;
    m_config.amplitude = 150;
    m_config.frequency = 0.8f;
}

void BossEnemyStrategy::init(Enemy* enemy) const
{
    Q_UNUSED(enemy)
}

void BossEnemyStrategy::updateMovement(Enemy* enemy, float deltaTime, float speedMultiplier) const
{
    float actualSpeed = m_config.speed * speedMultiplier;
    if (enemy->y() < 100) {
        enemy->setY(enemy->y() + actualSpeed);
    } else {
        enemy->setX(240 + m_config.amplitude * sin(enemy->time() * m_config.frequency));
    }
}

void BossEnemyStrategy::render(Enemy* enemy, QPainter& painter) const
{
    float width = enemy->width();
    float height = enemy->height();
    int health = enemy->health();
    int maxHealth = enemy->maxHealth();
    float time = enemy->time();
    
    QPainterPath path;
    path.moveTo(0, height / 2);
    path.lineTo(-width / 4, height / 3);
    path.lineTo(-width / 2, height / 4);
    path.lineTo(-width / 2, -height / 4);
    path.lineTo(-width / 3, -height / 2);
    path.lineTo(width / 3, -height / 2);
    path.lineTo(width / 2, -height / 4);
    path.lineTo(width / 2, height / 4);
    path.lineTo(width / 4, height / 3);
    path.closeSubpath();
    
    QColor baseColor = GameConfig::Colors::BOSS;
    if (health < maxHealth / 3) {
        baseColor = QColor(255, 100, 100);
    } else if (health < maxHealth * 2 / 3) {
        baseColor = QColor(255, 180, 100);
    }
    
    QLinearGradient gradient(0, -height / 2, 0, height / 2);
    gradient.setColorAt(0, baseColor.lighter(150));
    gradient.setColorAt(0.5, baseColor);
    gradient.setColorAt(1, baseColor.darker(150));
    
    painter.setPen(QPen(baseColor.lighter(170), 3));
    painter.setBrush(gradient);
    painter.drawPath(path);
    
    painter.setBrush(baseColor.darker(120));
    QRectF leftWing(-width / 2 - 15, -height / 6, 20, height / 3);
    QRectF rightWing(width / 2 - 5, -height / 6, 20, height / 3);
    painter.drawRoundedRect(leftWing, 5, 5);
    painter.drawRoundedRect(rightWing, 5, 5);
    
    painter.setBrush(QColor(100, 80, 120));
    painter.drawEllipse(QPointF(-width / 3, 0), 10, 10);
    painter.drawEllipse(QPointF(width / 3, 0), 10, 10);
    painter.drawEllipse(QPointF(0, height / 4), 12, 12);
    
    QRadialGradient coreGradient(0, -height / 4, 20);
    coreGradient.setColorAt(0, QColor(255, 255, 255, 200));
    coreGradient.setColorAt(0.5, baseColor.lighter(120));
    coreGradient.setColorAt(1, baseColor);
    painter.setBrush(coreGradient);
    painter.drawEllipse(QPointF(0, -height / 4), 18, 18);
    
    float pulse = 0.5f + 0.5f * sin(time * 3);
    painter.setBrush(QColor(255, 255, 255, int(pulse * 100)));
    painter.drawEllipse(QPointF(0, -height / 4), 10, 10);
}

void BossEnemyStrategy::onUpdate(Enemy* enemy, float deltaTime) const
{
    Q_UNUSED(deltaTime)
}

bool BossEnemyStrategy::canFire(const Enemy* enemy) const
{
    return enemy->fireTimer() >= m_config.fireRate;
}

const EnemyConfig& BossEnemyStrategy::config() const
{
    return m_config;
}
