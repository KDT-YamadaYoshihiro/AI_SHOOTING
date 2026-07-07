#include "../System.h"
#include "./Enemy.h"

namespace Game {

// ============================================================================
// CEnemy 実装
// ============================================================================

void CEnemy::Initialize() {
    // デフォルトサイズ（半径）
    m_width = 25;
    m_height = 25;
    
    // アクティブ状態
    m_bActive = false;
}

void CEnemy::SetPlayerPosition(int x, int y) {
    // プレイヤー位置をセット
    m_playerX = x;
    m_playerY = y;
}

void CEnemy::Update() {
    // 移動はなし（仕様通り）
    // ただし、プレイヤーとの距離計算には必要
    
    // プレイヤーとの距離を計算しておく
    float dx = (float)(m_x - m_playerX);
    float dy = (float)(m_y - m_playerY);
    float distanceSquared = dx * dx + dy * dy;
    
    // 衝突判定用の距離情報を保持（外部からアクセス可能にするため）
    // 実際には CollisionManager で直接計算する方が効率的
}

void CEnemy::Draw() {
    if (!m_bActive) return;
    
    // エネミーを描画（青色）
    DxSetColor(0, 255, 255, 255);  // シアン
    DxFillCircle(m_x, m_y, m_width / 2);
}

// ============================================================================
// 自動テスト用ヘルパー関数
// ============================================================================

void TestEnemy() {
    std::cout << "=== Enemy テスト ===" << std::endl;
    
    CEnemy enemy;
    enemy.Initialize();
    
    // 初期状態を確認
    std::cout << "初期 Width: " << enemy.m_width 
              << ", Height: " << enemy.m_height << std::endl;
    
    // プレイヤー位置セットテスト
    enemy.SetPlayerPosition(500, 300);
    std::cout << "プレイヤー位置 X: " << enemy.m_playerX 
              << ", Y: " << enemy.m_playerY << std::endl;
    
    std::cout << "=== Enemy テスト完了 ===" << std::endl;
}

} // namespace Game
