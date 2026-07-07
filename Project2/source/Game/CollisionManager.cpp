#include "../System.h"
#include "./CollisionManager.h"
#include "./Player.h"
#include "./Bullet.h"
#include "./Enemy.h"

namespace Game {

// ============================================================================
// CCollisionManager 実装
// ============================================================================

CCollisionManager& CCollisionManager::Instance() {
    static CCollisionManager instance;
    return instance;
}

void CCollisionManager::Initialize() {
    // 初期化処理（特に必要ないが、拡張性を考慮）
}

ECollisionResult CCollisionManager::CheckBulletEnemyCollision(
    const CBullet* pBullet, 
    const CEnemy* pEnemy)
{
    if (!pBullet || !pEnemy || !pBullet->m_bActive || !pEnemy->m_bActive) {
        return ECollisionResult::NONE;
    }
    
    // 距離の二乗を計算（ルート計算を避けるため）
    float dx = (float)(pBullet->m_x - pEnemy->m_x);
    float dy = (float)(pBullet->m_y - pEnemy->m_y);
    float distanceSquared = dx * dx + dy * dy;
    
    // 半径の和の二乗と比較
    float radiusSum = (pBullet->m_width / 2.0f) + (pEnemy->m_height / 2.0f);
    float radiusSumSquared = radiusSum * radiusSum;
    
    if (distanceSquared <= radiusSumSquared) {
        // 衝突あり！
        return ECollisionResult::HIT;
    }
    
    return ECollisionResult::NONE;
}

ECollisionResult CCollisionManager::CheckPlayerBulletCollision(
    const CPlayer* pPlayer, 
    const CBullet* pBullet)
{
    if (!pPlayer || !pBullet || !pBullet->m_bActive) {
        return ECollisionResult::NONE;
    }
    
    // 距離の二乗を計算
    float dx = (float)(pBullet->m_x - pPlayer->m_x);
    float dy = (float)(pBullet->m_y - pPlayer->m_y);
    float distanceSquared = dx * dx + dy * dy;
    
    // 半径の和の二乗と比較
    float radiusSum = (pBullet->m_width / 2.0f) + (pPlayer->m_height / 2.0f);
    float radiusSumSquared = radiusSum * radiusSum;
    
    if (distanceSquared <= radiusSumSquared) {
        // プレイヤーに命中！
        return ECollisionResult::PLAYER_HIT;
    }
    
    return ECollisionResult::NONE;
}

// ============================================================================
// 自動テスト用ヘルパー関数
// ============================================================================

void TestCollisionManager() {
    std::cout << "=== CollisionManager テスト ===" << std::endl;
    
    CCollisionManager& mgr = Instance();
    
    // --- テスト 1: 弾丸とエネミーの衝突判定 ---
    std::cout << "\n--- テスト 1: 弾丸 vs エネミー ---" << std::endl;
    
    CBullet bullet;
    CEnemy enemy;
    
    // 初期位置を近づける（衝突させる）
    bullet.Shoot(100, 100, 0);
    enemy.m_x = 125;  // 弾丸の中心に近い位置
    enemy.m_y = 125;
    enemy.Initialize();
    
    ECollisionResult result = mgr.CheckBulletEnemyCollision(&bullet, &enemy);
    std::cout << "衝突結果: ";
    switch (result) {
        case ECollisionResult::NONE:
            std::cout << "NONE";
            break;
        case ECollisionResult::HIT:
            std::cout << "HIT";
            break;
        case ECollisionResult::PLAYER_HIT:
            std::cout << "PLAYER_HIT";
            break;
    }
    std::cout << std::endl;
    
    // --- テスト 2: プレイヤーと弾丸の衝突判定 ---
    std::cout << "\n--- テスト 2: プレイヤー vs 弾丸 ---" << std::endl;
    
    CPlayer player;
    CBullet bullet2;
    
    // プレイヤー位置をセット
    player.Initialize();
    bullet2.Shoot(100, 100, 0);
    
    result = mgr.CheckPlayerBulletCollision(&player, &bullet2);
    std::cout << "衝突結果: ";
    switch (result) {
        case ECollisionResult::NONE:
            std::cout << "NONE";
            break;
        case ECollisionResult::HIT:
            std::cout << "HIT";
            break;
        case ECollisionResult::PLAYER_HIT:
            std::cout << "PLAYER_HIT";
            break;
    }
    std::cout << std::endl;
    
    // --- テスト 3: 初期化処理 ---
    std::cout << "\n--- テスト 3: 初期化処理 ---" << std::endl;
    mgr.Initialize();
    std::cout << "初期化完了" << std::endl;
    
    std::cout << "\n=== CollisionManager テスト完了 ===" << std::endl;
}

} // namespace Game
