#ifndef ENEMYFACTORY_H
#define ENEMYFACTORY_H

#include "Enemy.h"
#include "EnemyStrategy.h"
#include <QPointF>
#include <memory>
#include <functional>
#include <unordered_map>

/**
 * 敌机类型枚举（保留以保持向后兼容）
 */
enum class EnemyType {
    Small,      // 小型敌机
    Medium,     // 中型敌机
    Large,      // 大型敌机
    Boss        // Boss
};

/**
 * 敌机工厂类
 * 统一管理敌机类型选择、策略分配和创建
 * 
 * 新增敌机步骤：
 * 1. 在 EnemyStrategy.cpp 中实现新的策略类
 * 2. 在 EnemyStrategy.h 中添加工厂函数声明
 * 3. 在 EnemyFactory.cpp 的 registerAllTypes() 中注册新类型
 * 
 * 就这么简单！不需要修改 Enemy 类。
 */
class EnemyFactory {
public:
    // 获取单例实例
    static EnemyFactory& instance();
    
    // 注册敌机类型（内部使用）
    void registerType(EnemyType type, std::function<std::unique_ptr<EnemyStrategy>()> creator);
    
    // 创建敌机（基础版本）
    std::unique_ptr<Enemy> create(EnemyType type, const QPointF& pos) const;
    
    // 创建敌机（带 Boss 血量参数）
    std::unique_ptr<Enemy> create(EnemyType type, const QPointF& pos, int bossHealth) const;
    
    // 根据关卡难度随机选择敌机类型
    EnemyType selectEnemyType(int level) const;
    
    // 获取所有已注册的类型
    std::vector<EnemyType> registeredTypes() const;
    
private:
    EnemyFactory();
    void registerAllTypes();  // 在这里注册所有敌机类型
    
    std::unordered_map<EnemyType, std::function<std::unique_ptr<EnemyStrategy>()>> m_creators;
};

#endif // ENEMYFACTORY_H
