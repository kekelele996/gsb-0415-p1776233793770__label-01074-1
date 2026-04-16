#include "EnemyStrategy.h"
#include "Enemy.h"
#include "GameConfig.h"
#include <QPainterPath>
#include <cmath>

// ========== 小型敌机策略 ==========
class SmallEnemyStrategy : public EnemyStrategy {
public:
    QSizeF size() const override {
        return QSizeF(GameConfig::Enemy::Small::WIDTH, GameConfig::Enemy::Small::HEIGHT);
    }
    
    int health() const override { return GameConfig::Enemy::Small::HEALTH; }
    int scoreValue() const override { return GameConfig::Enemy::Small::SCORE; }
    float speed() const override { return GameConfig::Enemy::Small::SPEED; }
    bool canFire() const override { return false; }
    float fireRate() const override { return 0; }
    bool showHealthBar() const override { return false; }
    
    void updateMovement(Enemy& enemy, float deltaTime) const override;
    void render(const Enemy& enemy, QPainter& painter) const override;
};

// ========== 中型敌机策略 ==========
class MediumEnemyStrategy : public EnemyStrategy {
public:
    QSizeF size() const override {
        return QSizeF(GameConfig::Enemy::Medium::WIDTH, GameConfig::Enemy::Medium::HEIGHT);
    }
    
    int health() const override { return GameConfig::Enemy::Medium::HEALTH; }
    int scoreValue() const override { return GameConfig::Enemy::Medium::SCORE; }
    float speed() const override { return GameConfig::Enemy::Medium::SPEED; }
    bool canFire() const override { return false; }
    float fireRate() const override { return 0; }
    
    void updateMovement(Enemy& enemy, float deltaTime) const override;
    void render(const Enemy& enemy, QPainter& painter) const override;
};

// ========== 大型敌机策略 ==========
class LargeEnemyStrategy : public EnemyStrategy {
public:
    QSizeF size() const override {
        return QSizeF(GameConfig::Enemy::Large::WIDTH, GameConfig::Enemy::Large::HEIGHT);
    }
    
    int health() const override { return GameConfig::Enemy::Large::HEALTH; }
    int scoreValue() const override { return GameConfig::Enemy::Large::SCORE; }
    float speed() const override { return GameConfig::Enemy::Large::SPEED; }
    bool canFire() const override { return true; }
    float fireRate() const override { return GameConfig::Enemy::Large::FIRE_RATE; }
    
    void updateMovement(Enemy& enemy, float deltaTime) const override;
    void render(const Enemy& enemy, QPainter& painter) const override;
};

// ========== Boss敌机策略 ==========
class BossEnemyStrategy : public EnemyStrategy {
public:
    QSizeF size() const override {
        return QSizeF(GameConfig::Enemy::Boss::WIDTH, GameConfig::Enemy::Boss::HEIGHT);
    }
    
    int health() const override { return GameConfig::Enemy::Boss::HEALTH; }
    int scoreValue() const override { return GameConfig::Enemy::Boss::SCORE; }
    float speed() const override { return GameConfig::Enemy::Boss::SPEED; }
    bool canFire() const override { return true; }
    float fireRate() const override { return GameConfig::Enemy::Boss::FIRE_RATE; }
    
    void onInit(Enemy& enemy) const override;
    void onUpdate(Enemy& enemy, float deltaTime) const override;
    void updateMovement(Enemy& enemy, float deltaTime) const override;
    void render(const Enemy& enemy, QPainter& painter) const override;
};

// ========== 小型敌机实现 ==========
void SmallEnemyStrategy::updateMovement(Enemy& enemy, float deltaTime) const {
    float actualSpeed = speed() * enemy.speedMultiplier();
    enemy.setPosition(QPointF(enemy.x(), enemy.y() + actualSpeed));
}

void SmallEnemyStrategy::render(const Enemy& enemy, QPainter& painter) const {
    QSizeF size = this->size();
    
    QPainterPath path;
    path.moveTo(0, size.height() / 2);
    path.lineTo(-size.width() / 2, -size.height() / 2);
    path.lineTo(size.width() / 2, -size.height() / 2);
    path.closeSubpath();
    
    QLinearGradient gradient(0, -size.height() / 2, 0, size.height() / 2);
    gradient.setColorAt(0, QColor(255, 150, 150));
    gradient.setColorAt(1, GameConfig::Colors::ENEMY_SMALL);
    
    painter.setPen(QPen(QColor(255, 200, 200), 1));
    painter.setBrush(gradient);
    painter.drawPath(path);
    
    painter.setBrush(QColor(100, 50, 50));
    painter.drawEllipse(QPointF(0, 0), 6, 6);
}

// ========== 中型敌机实现 ==========
void MediumEnemyStrategy::updateMovement(Enemy& enemy, float deltaTime) const {
    float actualSpeed = speed() * enemy.speedMultiplier();
    float newY = enemy.y() + actualSpeed;
    float newX = enemy.startX() + GameConfig::Enemy::Medium::AMPLITUDE * 
                 sin(enemy.time() * GameConfig::Enemy::Medium::FREQUENCY);
    enemy.setPosition(QPointF(newX, newY));
}

void MediumEnemyStrategy::render(const Enemy& enemy, QPainter& painter) const {
    QSizeF size = this->size();
    
    QPainterPath path;
    path.moveTo(0, size.height() / 2);
    path.lineTo(-size.width() / 2, 0);
    path.lineTo(-size.width() / 3, -size.height() / 2);
    path.lineTo(size.width() / 3, -size.height() / 2);
    path.lineTo(size.width() / 2, 0);
    path.closeSubpath();
    
    QLinearGradient gradient(0, -size.height() / 2, 0, size.height() / 2);
    gradient.setColorAt(0, QColor(255, 200, 100));
    gradient.setColorAt(1, GameConfig::Colors::ENEMY_MEDIUM);
    
    painter.setPen(QPen(QColor(255, 220, 150), 1));
    painter.setBrush(gradient);
    painter.drawPath(path);
    
    painter.setBrush(QColor(200, 100, 50));
    painter.drawRect(QRectF(-size.width() / 2 - 5, -5, 10, 10));
    painter.drawRect(QRectF(size.width() / 2 - 5, -5, 10, 10));
    
    painter.setBrush(QColor(100, 80, 50));
    painter.drawEllipse(QPointF(0, -5), 8, 8);
}

// ========== 大型敌机实现 ==========
void LargeEnemyStrategy::updateMovement(Enemy& enemy, float deltaTime) const {
    float actualSpeed = speed() * enemy.speedMultiplier();
    float newY = enemy.y() + actualSpeed;
    float newX = enemy.startX() + 30 * sin(enemy.time() * 2);
    enemy.setPosition(QPointF(newX, newY));
}

void LargeEnemyStrategy::render(const Enemy& enemy, QPainter& painter) const {
    QSizeF size = this->size();
    
    QPainterPath path;
    path.moveTo(0, size.height() / 2);
    path.lineTo(-size.width() / 3, size.height() / 3);
    path.lineTo(-size.width() / 2, 0);
    path.lineTo(-size.width() / 2, -size.height() / 3);
    path.lineTo(-size.width() / 4, -size.height() / 2);
    path.lineTo(size.width() / 4, -size.height() / 2);
    path.lineTo(size.width() / 2, -size.height() / 3);
    path.lineTo(size.width() / 2, 0);
    path.lineTo(size.width() / 3, size.height() / 3);
    path.closeSubpath();
    
    QLinearGradient gradient(0, -size.height() / 2, 0, size.height() / 2);
    gradient.setColorAt(0, QColor(255, 150, 200));
    gradient.setColorAt(1, GameConfig::Colors::ENEMY_LARGE);
    
    painter.setPen(QPen(QColor(255, 180, 200), 2));
    painter.setBrush(gradient);
    painter.drawPath(path);
    
    painter.setBrush(QColor(100, 50, 80));
    painter.drawEllipse(QPointF(-size.width() / 4, size.height() / 4), 8, 8);
    painter.drawEllipse(QPointF(size.width() / 4, size.height() / 4), 8, 8);
    
    painter.setBrush(QColor(150, 100, 100));
    painter.drawEllipse(QPointF(0, -size.height() / 4), 12, 12);
}

// ========== Boss敌机实现 ==========
void BossEnemyStrategy::onInit(Enemy& enemy) const {
    enemy.setBossPhase(0);
    enemy.setBossPatternTimer(0);
}

void BossEnemyStrategy::onUpdate(Enemy& enemy, float deltaTime) const {
    float timer = enemy.bossPatternTimer() + deltaTime;
    if (timer > 5.0f) {
        timer = 0;
        enemy.setBossPhase((enemy.bossPhase() + 1) % 3);
    }
    enemy.setBossPatternTimer(timer);
}

void BossEnemyStrategy::updateMovement(Enemy& enemy, float deltaTime) const {
    float actualSpeed = speed() * enemy.speedMultiplier();
    
    if (enemy.y() < 100) {
        enemy.setPosition(QPointF(enemy.x(), enemy.y() + actualSpeed));
    } else {
        float newX = 240 + 150 * sin(enemy.time() * 0.8f);
        enemy.setPosition(QPointF(newX, enemy.y()));
    }
}

void BossEnemyStrategy::render(const Enemy& enemy, QPainter& painter) const {
    QSizeF size = this->size();
    
    QPainterPath path;
    path.moveTo(0, size.height() / 2);
    path.lineTo(-size.width() / 4, size.height() / 3);
    path.lineTo(-size.width() / 2, size.height() / 4);
    path.lineTo(-size.width() / 2, -size.height() / 4);
    path.lineTo(-size.width() / 3, -size.height() / 2);
    path.lineTo(size.width() / 3, -size.height() / 2);
    path.lineTo(size.width() / 2, -size.height() / 4);
    path.lineTo(size.width() / 2, size.height() / 4);
    path.lineTo(size.width() / 4, size.height() / 3);
    path.closeSubpath();
    
    QColor baseColor = GameConfig::Colors::BOSS;
    if (enemy.health() < enemy.maxHealth() / 3) {
        baseColor = QColor(255, 100, 100);
    } else if (enemy.health() < enemy.maxHealth() * 2 / 3) {
        baseColor = QColor(255, 180, 100);
    }
    
    QLinearGradient gradient(0, -size.height() / 2, 0, size.height() / 2);
    gradient.setColorAt(0, baseColor.lighter(150));
    gradient.setColorAt(0.5, baseColor);
    gradient.setColorAt(1, baseColor.darker(150));
    
    painter.setPen(QPen(baseColor.lighter(170), 3));
    painter.setBrush(gradient);
    painter.drawPath(path);
    
    painter.setBrush(baseColor.darker(120));
    QRectF leftWing(-size.width() / 2 - 15, -size.height() / 6, 20, size.height() / 3);
    QRectF rightWing(size.width() / 2 - 5, -size.height() / 6, 20, size.height() / 3);
    painter.drawRoundedRect(leftWing, 5, 5);
    painter.drawRoundedRect(rightWing, 5, 5);
    
    painter.setBrush(QColor(100, 80, 120));
    painter.drawEllipse(QPointF(-size.width() / 3, 0), 10, 10);
    painter.drawEllipse(QPointF(size.width() / 3, 0), 10, 10);
    painter.drawEllipse(QPointF(0, size.height() / 4), 12, 12);
    
    QRadialGradient coreGradient(0, -size.height() / 4, 20);
    coreGradient.setColorAt(0, QColor(255, 255, 255, 200));
    coreGradient.setColorAt(0.5, baseColor.lighter(120));
    coreGradient.setColorAt(1, baseColor);
    painter.setBrush(coreGradient);
    painter.drawEllipse(QPointF(0, -size.height() / 4), 18, 18);
    
    float pulse = 0.5f + 0.5f * sin(enemy.time() * 3);
    painter.setBrush(QColor(255, 255, 255, int(pulse * 100)));
    painter.drawEllipse(QPointF(0, -size.height() / 4), 10, 10);
}

// ========== 策略工厂 - 创建策略实例 ==========
std::unique_ptr<EnemyStrategy> createSmallEnemyStrategy() {
    return std::make_unique<SmallEnemyStrategy>();
}

std::unique_ptr<EnemyStrategy> createMediumEnemyStrategy() {
    return std::make_unique<MediumEnemyStrategy>();
}

std::unique_ptr<EnemyStrategy> createLargeEnemyStrategy() {
    return std::make_unique<LargeEnemyStrategy>();
}

std::unique_ptr<EnemyStrategy> createBossEnemyStrategy() {
    return std::make_unique<BossEnemyStrategy>();
}
