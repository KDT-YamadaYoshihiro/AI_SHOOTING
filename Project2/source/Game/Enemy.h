#pragma once

// エネミークラスヘッダ

#include <DxLib.h>

namespace Game {

// エネミー定義
class CEnemy {
public:
    // 初期化
    void Initialize();
    
    // 毎フレームの更新処理（移動はなし）
    void Update();
    
    // 描画処理
    void Draw();
    
    // プレイヤー位置をセット
    void SetPlayerPosition(int x, int y);

private:
    // 位置情報
    int m_x;      // X 座標
    int m_y;      // Y 座標
    
    // サイズ
    int m_width;  // 幅（半径）
    int m_height; // 高さ（半径）
    
    // プレイヤー位置
    int m_playerX;
    int m_playerY;
    
    // 状態フラグ
    bool m_bActive;   // アクティブフラグ
};

} // namespace Game
