#pragma once

// プレイヤークラスヘッダ

#include <DxLib.h>

namespace Game {

// プレイヤー定義
class CPlayer {
public:
    // 初期化
    void Initialize();
    
    // 毎フレームの更新処理
    void Update();
    
    // キー入力処理
    void HandleInput();
    
    // 描画処理
    void Draw();
    
    // プレイヤーをリセット（ゲームオーバー時など）
    void Reset();

private:
    // 位置情報
    int m_x;      // X 座標
    int m_y;      // Y 座標
    
    // サイズ
    int m_width;  // 幅
    int m_height; // 高さ
    
    // 速度
    int m_speedX; // X 方向の移動速度
    int m_speedY; // Y 方向の移動速度
    
    // 発射準備フラグ
    bool m_bReadyToShoot;  // 発射準備完了フラグ
};

} // namespace Game
