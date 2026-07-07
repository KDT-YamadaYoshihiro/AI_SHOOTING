#pragma once

// 衝突判定マネージャークラスヘッダ

#include <DxLib.h>

namespace Game {

// 衝突結果定義
enum class ECollisionResult : int {
    NONE = 0,      // 衝突なし
    HIT = 1,       // エネミーに命中
    PLAYER_HIT = 2 // プレイヤーに命中
};

// 衝突判定マネージャークラス
class CCollisionManager {
public:
    static CCollisionManager& Instance();
    
    // 初期化
    void Initialize();
    
    // 弾丸とエネミーの衝突判定
    ECollisionResult CheckBulletEnemyCollision(
        const CBullet* pBullet, 
        const CEnemy* pEnemy);
    
    // プレイヤーと弾丸の衝突判定（ゲームオーバー用）
    ECollisionResult CheckPlayerBulletCollision(
        const CPlayer* pPlayer, 
        const CBullet* pBullet);

private:
    CCollisionManager() = default;
    ~CCollisionManager() = default;
};

} // namespace Game
