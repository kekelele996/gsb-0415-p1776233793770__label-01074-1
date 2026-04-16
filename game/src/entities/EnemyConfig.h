#ifndef ENEMYCONFIG_H
#define ENEMYCONFIG_H

#include <QPointF>
#include <QSizeF>
#include <QPainter>
#include <functional>
#include <unordered_map>
#include <memory>
#include <QtGlobal>
#include "GameConfig.h"

#include <QPointF>
#include <QSizeF>
#include <QPainter>

class Enemy;
enum class EnemyType;
enum class MovementPattern;

/**
 * 敌机移动逻辑函数签名
 * 参数：当前位置、起始X位置、时间、速度、deltaTime、敌机类型
 * 返回：新的位置
 */
using MovementFunc = std::function<QPointF(const QPointF&, float, float, float, float, EnemyType)>;

/**
 * 敌机渲染逻辑函数签名
 * 参数：Painter引用、尺寸、血量、最大血量、时间
 */
using RenderFunc = std::function<void(QPainter&, const QSizeF&, int, int, float)>;

/**
 * 敌机刷怪配置
 * 控制敌机生成的概率、出现条件等
 */
struct SpawnConfig {
    float spawnWeight;      // 生成权重（相对概率）
    int minLevel;           // 最小出现等级
    int maxLevel;           // 最大出现等级（-1表示不限制）
    bool isBoss;            // 是否是Boss类型
};

/**
 * 敌机配置结构体
 * 所有敌机类型的属性和行为都集中在这里定义
 */
struct EnemyConfig {
    QSizeF size;
    int health;
    int scoreValue;
    float speed;
    MovementPattern movementPattern;
    MovementFunc movementFunc;
    RenderFunc renderFunc;
    bool canFire;
    float fireRate;
    bool showHealthBar;
    SpawnConfig spawnConfig; // 刷怪配置
};

/**
 * 敌机配置注册表
 * 集中管理所有敌机类型的配置，新增敌机只需在这里注册
 */
class EnemyRegistry {
public:
    static EnemyRegistry& instance() {
        static EnemyRegistry instance;
        return instance;
    }
    
    // 注册敌机配置
    void registerConfig(EnemyType type, const EnemyConfig& config) {
        m_configs[type] = config;
    }
    
    // 获取敌机配置
    const EnemyConfig& getConfig(EnemyType type) const {
        return m_configs.at(type);
    }
    
    // 检查类型是否已注册
    bool hasConfig(EnemyType type) const {
        return m_configs.find(type) != m_configs.end();
    }
    
    // 工厂方法：创建敌机实例
    std::unique_ptr<Enemy> createEnemy(EnemyType type, const QPointF& pos) const;
    
    // 工厂方法：根据当前等级随机选择普通敌机类型（非Boss）
    EnemyType getRandomEnemyType(int level) const;
    
    // 工厂方法：获取Boss类型
    EnemyType getBossType() const;
    
    // 获取所有已注册的敌机类型
    std::vector<EnemyType> getAllEnemyTypes() const;
    
    // 获取指定等级下所有可生成的普通敌机类型
    std::vector<EnemyType> getAvailableEnemyTypes(int level) const;
    
private:
    EnemyRegistry();
    ~EnemyRegistry() = default;
    EnemyRegistry(const EnemyRegistry&) = delete;
    EnemyRegistry& operator=(const EnemyRegistry&) = delete;
    
    std::unordered_map<EnemyType, EnemyConfig> m_configs;
};

#endif // ENEMYCONFIG_H
