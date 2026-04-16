#include "EnemyConfig.h"
#include "Enemy.h"
#include <cmath>
#include <QPainterPath>
#include <random>
#include <algorithm>

// 通用移动函数实现
namespace EnemyMovement {
    QPointF straight(const QPointF& pos, float startX, float time, float speed, float deltaTime, EnemyType type) {
        Q_UNUSED(startX);
        Q_UNUSED(time);
        Q_UNUSED(type);
        return QPointF(pos.x(), pos.y() + speed * deltaTime);
    }
    
    QPointF zigzag(const QPointF& pos, float startX, float time, float speed, float deltaTime, EnemyType type) {
        Q_UNUSED(type);
        float y = pos.y() + speed * deltaTime;
        float x = startX + GameConfig::Enemy::Medium::AMPLITUDE * sin(time * GameConfig::Enemy::Medium::FREQUENCY);
        return QPointF(x, y);
    }
    
    QPointF sine(const QPointF& pos, float startX, float time, float speed, float deltaTime, EnemyType type) {
        float y = pos.y() + speed * deltaTime;
        float x;
        
        if (type == EnemyType::Boss) {
            // Boss移动到屏幕上方后左右移动
            if (pos.y() < 100) {
                x = pos.x();
            } else {
                x = 240 + 150 * sin(time * 0.8f);
                y = pos.y(); // 保持在100位置
            }
        } else {
            x = startX + 30 * sin(time * 2);
        }
        
        return QPointF(x, y);
    }
    
    QPointF chase(const QPointF& pos, float startX, float time, float speed, float deltaTime, EnemyType type) {
        Q_UNUSED(startX);
        Q_UNUSED(time);
        Q_UNUSED(type);
        return QPointF(pos.x(), pos.y() + speed * deltaTime);
    }
}

// 通用渲染函数实现
namespace EnemyRender {
    void renderSmall(QPainter& painter, const QSizeF& size, int health, int maxHealth, float time) {
        Q_UNUSED(health);
        Q_UNUSED(maxHealth);
        Q_UNUSED(time);
        
        // 小型敌机 - 三角形设计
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
        
        // 机舱
        painter.setBrush(QColor(100, 50, 50));
        painter.drawEllipse(QPointF(0, 0), 6, 6);
    }
    
    void renderMedium(QPainter& painter, const QSizeF& size, int health, int maxHealth, float time) {
        Q_UNUSED(health);
        Q_UNUSED(maxHealth);
        Q_UNUSED(time);
        
        // 中型敌机 - 菱形设计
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
        
        // 机翼装饰
        painter.setBrush(QColor(200, 100, 50));
        painter.drawRect(QRectF(-size.width() / 2 - 5, -5, 10, 10));
        painter.drawRect(QRectF(size.width() / 2 - 5, -5, 10, 10));
        
        // 机舱
        painter.setBrush(QColor(100, 80, 50));
        painter.drawEllipse(QPointF(0, -5), 8, 8);
    }
    
    void renderLarge(QPainter& painter, const QSizeF& size, int health, int maxHealth, float time) {
        Q_UNUSED(health);
        Q_UNUSED(maxHealth);
        Q_UNUSED(time);
        
        // 大型敌机 - 重型战机设计
        QPainterPath path;
        
        // 主体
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
        
        // 引擎
        painter.setBrush(QColor(100, 50, 80));
        painter.drawEllipse(QPointF(-size.width() / 4, size.height() / 4), 8, 8);
        painter.drawEllipse(QPointF(size.width() / 4, size.height() / 4), 8, 8);
        
        // 机舱
        painter.setBrush(QColor(150, 100, 100));
        painter.drawEllipse(QPointF(0, -size.height() / 4), 12, 12);
    }
    
    void renderBoss(QPainter& painter, const QSizeF& size, int health, int maxHealth, float time) {
        // Boss - 大型战舰设计
        QPainterPath path;
        
        // 主体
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
        
        // 阶段颜色变化
        QColor baseColor = GameConfig::Colors::BOSS;
        if (health < maxHealth / 3) {
            baseColor = QColor(255, 100, 100);  // 低血量红色
        } else if (health < maxHealth * 2 / 3) {
            baseColor = QColor(255, 180, 100);  // 中等血量橙色
        }
        
        QLinearGradient gradient(0, -size.height() / 2, 0, size.height() / 2);
        gradient.setColorAt(0, baseColor.lighter(150));
        gradient.setColorAt(0.5, baseColor);
        gradient.setColorAt(1, baseColor.darker(150));
        
        painter.setPen(QPen(baseColor.lighter(170), 3));
        painter.setBrush(gradient);
        painter.drawPath(path);
        
        // 侧翼
        painter.setBrush(baseColor.darker(120));
        QRectF leftWing(-size.width() / 2 - 15, -size.height() / 6, 20, size.height() / 3);
        QRectF rightWing(size.width() / 2 - 5, -size.height() / 6, 20, size.height() / 3);
        painter.drawRoundedRect(leftWing, 5, 5);
        painter.drawRoundedRect(rightWing, 5, 5);
        
        // 炮台
        painter.setBrush(QColor(100, 80, 120));
        painter.drawEllipse(QPointF(-size.width() / 3, 0), 10, 10);
        painter.drawEllipse(QPointF(size.width() / 3, 0), 10, 10);
        painter.drawEllipse(QPointF(0, size.height() / 4), 12, 12);
        
        // 核心
        QRadialGradient coreGradient(0, -size.height() / 4, 20);
        coreGradient.setColorAt(0, QColor(255, 255, 255, 200));
        coreGradient.setColorAt(0.5, baseColor.lighter(120));
        coreGradient.setColorAt(1, baseColor);
        painter.setBrush(coreGradient);
        painter.drawEllipse(QPointF(0, -size.height() / 4), 18, 18);
        
        // 呼吸灯效果
        float pulse = 0.5f + 0.5f * sin(time * 3);
        painter.setBrush(QColor(255, 255, 255, int(pulse * 100)));
        painter.drawEllipse(QPointF(0, -size.height() / 4), 10, 10);
    }
}

// 注册所有敌机配置
EnemyRegistry::EnemyRegistry() {
    using namespace EnemyMovement;
    using namespace EnemyRender;
    
    // 小型敌机配置
    registerConfig(EnemyType::Small, {
        .size = QSizeF(GameConfig::Enemy::Small::WIDTH, GameConfig::Enemy::Small::HEIGHT),
        .health = GameConfig::Enemy::Small::HEALTH,
        .scoreValue = GameConfig::Enemy::Small::SCORE,
        .speed = GameConfig::Enemy::Small::SPEED,
        .movementPattern = MovementPattern::Straight,
        .movementFunc = straight,
        .renderFunc = renderSmall,
        .canFire = false,
        .fireRate = 0.0f,
        .showHealthBar = false,
        .spawnConfig = {
            .spawnWeight = 0.6f,
            .minLevel = 1,
            .maxLevel = -1,
            .isBoss = false
        }
    });
    
    // 中型敌机配置
    registerConfig(EnemyType::Medium, {
        .size = QSizeF(GameConfig::Enemy::Medium::WIDTH, GameConfig::Enemy::Medium::HEIGHT),
        .health = GameConfig::Enemy::Medium::HEALTH,
        .scoreValue = GameConfig::Enemy::Medium::SCORE,
        .speed = GameConfig::Enemy::Medium::SPEED,
        .movementPattern = MovementPattern::Zigzag,
        .movementFunc = zigzag,
        .renderFunc = renderMedium,
        .canFire = false,
        .fireRate = 0.0f,
        .showHealthBar = true,
        .spawnConfig = {
            .spawnWeight = 0.25f,
            .minLevel = 1,
            .maxLevel = -1,
            .isBoss = false
        }
    });
    
    // 大型敌机配置
    registerConfig(EnemyType::Large, {
        .size = QSizeF(GameConfig::Enemy::Large::WIDTH, GameConfig::Enemy::Large::HEIGHT),
        .health = GameConfig::Enemy::Large::HEALTH,
        .scoreValue = GameConfig::Enemy::Large::SCORE,
        .speed = GameConfig::Enemy::Large::SPEED,
        .movementPattern = MovementPattern::Sine,
        .movementFunc = sine,
        .renderFunc = renderLarge,
        .canFire = true,
        .fireRate = GameConfig::Enemy::Large::FIRE_RATE,
        .showHealthBar = true,
        .spawnConfig = {
            .spawnWeight = 0.15f,
            .minLevel = 1,
            .maxLevel = -1,
            .isBoss = false
        }
    });
    
    // Boss配置
    registerConfig(EnemyType::Boss, {
        .size = QSizeF(GameConfig::Enemy::Boss::WIDTH, GameConfig::Enemy::Boss::HEIGHT),
        .health = GameConfig::Enemy::Boss::HEALTH,
        .scoreValue = GameConfig::Enemy::Boss::SCORE,
        .speed = GameConfig::Enemy::Boss::SPEED,
        .movementPattern = MovementPattern::Sine,
        .movementFunc = sine,
        .renderFunc = renderBoss,
        .canFire = true,
        .fireRate = GameConfig::Enemy::Boss::FIRE_RATE,
        .showHealthBar = true,
        .spawnConfig = {
            .spawnWeight = 0.0f,
            .minLevel = GameConfig::GameProgress::BOSS_INTERVAL,
            .maxLevel = -1,
            .isBoss = true
        }
    });
}

// 全局随机数生成器
namespace {
    std::random_device rd;
    std::mt19937 gen(rd());
    
    float randomFloat(float min, float max) {
        std::uniform_real_distribution<float> dist(min, max);
        return dist(gen);
    }
}

std::unique_ptr<Enemy> EnemyRegistry::createEnemy(EnemyType type, const QPointF& pos) const {
    return std::make_unique<Enemy>(pos, type);
}

EnemyType EnemyRegistry::getRandomEnemyType(int level) const {
    std::vector<EnemyType> availableTypes = getAvailableEnemyTypes(level);
    if (availableTypes.empty()) {
        return EnemyType::Small; // 默认返回小型敌机
    }
    
    // 计算总权重
    float totalWeight = 0.0f;
    for (EnemyType type : availableTypes) {
        totalWeight += getConfig(type).spawnConfig.spawnWeight;
    }
    
    // 随机选择
    float rand = randomFloat(0, totalWeight);
    float currentWeight = 0.0f;
    
    for (EnemyType type : availableTypes) {
        currentWeight += getConfig(type).spawnConfig.spawnWeight;
        if (rand <= currentWeight) {
            return type;
        }
    }
    
    return availableTypes.front(); // 兜底
}

EnemyType EnemyRegistry::getBossType() const {
    // 查找第一个Boss类型
    for (const auto& pair : m_configs) {
        if (pair.second.spawnConfig.isBoss) {
            return pair.first;
        }
    }
    return EnemyType::Boss; // 默认返回Boss类型
}

std::vector<EnemyType> EnemyRegistry::getAllEnemyTypes() const {
    std::vector<EnemyType> types;
    for (const auto& pair : m_configs) {
        types.push_back(pair.first);
    }
    return types;
}

std::vector<EnemyType> EnemyRegistry::getAvailableEnemyTypes(int level) const {
    std::vector<EnemyType> types;
    for (const auto& pair : m_configs) {
        const SpawnConfig& config = pair.second.spawnConfig;
        // 排除Boss类型，且等级符合要求
        if (!config.isBoss && level >= config.minLevel && 
            (config.maxLevel == -1 || level <= config.maxLevel)) {
            types.push_back(pair.first);
        }
    }
    return types;
}

