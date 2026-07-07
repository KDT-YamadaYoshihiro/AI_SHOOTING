#pragma once

// 弾丸クラスヘッダ

#include <DxLib.h>

namespace Game {

// 弾丸定義
class CBullet {
public:
    // 初期化
    void Initialize();
    
    // 毎フレームの更新処理
    void Update();
    
    // 描画処理
    void Draw();
    
    // プレイヤーから指定方向へ発射する
    void Shoot(int startX, int startY, int angle);
    
    // プレイヤー位置をセット（リセット時など）
    void SetPlayerPosition(int x, int y);

private:
    // 位置情報
    int m_x;      // X 座標
    int m_y;      // Y 座標
    
    // サイズ
    int m_width;  // 幅（半径）
    int m_height; // 高さ（半径）
    
    // 速度・角度
    float m_speed;     // 移動速度
    float m_angle;     // 進行方向の角度（ラジアン）
    
    // 状態フラグ
    bool m_bActive;   // アクティブフラグ
};

} // namespace Game
