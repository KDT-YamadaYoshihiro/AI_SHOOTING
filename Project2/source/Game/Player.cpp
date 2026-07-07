#include "../System.h"
#include "./Player.h"

namespace Game {

// ============================================================================
// CPlayer 実装
// ============================================================================

void CPlayer::Initialize() {
    // デフォルト位置（画面中央）
    m_x = DxGetScreenWidth() / 2;
    m_y = DxGetScreenHeight() / 2;
    
    // サイズ
    m_width = 30;
    m_height = 30;
    
    // 速度
    m_speedX = 5;
    m_speedY = 5;
    
    // 発射準備フラグ
    m_bReadyToShoot = false;
}

void CPlayer::Reset() {
    Initialize();
}

void CPlayer::HandleInput() {
    // キー入力処理（System.h からインポート）
    if (System::KeyManager::IsKeyDown(DK_LEFT)) {
        m_x -= m_speedX;
    }
    else if (System::KeyManager::IsKeyDown(DK_RIGHT)) {
        m_x += m_speedX;
    }
    
    // Y 軸移動（オプション）
    if (System::KeyManager::IsKeyDown(DK_UP)) {
        m_y -= m_speedY;
    }
    else if (System::KeyManager::IsKeyDown(DK_DOWN)) {
        m_y += m_speedY;
    }
    
    // 画面外に出ないように制限
    int screenWidth = DxGetScreenWidth();
    int screenHeight = DxGetScreenHeight();
    
    if (m_x < 0) m_x = 0;
    else if (m_x > screenWidth - m_width) m_x = screenWidth - m_width;
    
    if (m_y < 0) m_y = 0;
    else if (m_y > screenHeight - m_height) m_y = screenHeight - m_height;
}

void CPlayer::Update() {
    HandleInput();
}

void CPlayer::Draw() {
    // プレイヤーを描画（円形）
    DxSetColor(0, 255, 0, 255);  // グリーン
    DxFillCircle(m_x + m_width / 2, m_y + m_height / 2, m_width / 2);
}

// ============================================================================
// 自動テスト用ヘルパー関数
// ============================================================================

void TestPlayer() {
    std::cout << "=== Player テスト ===" << std::endl;
    
    CPlayer player;
    player.Initialize();
    
    // 初期位置を確認
    std::cout << "初期 X: " << player.m_x 
              << ", Y: " << player.m_y 
              << ", Width: " << player.m_width 
              << ", Height: " << player.m_height << std::endl;
    
    // リセットテスト
    player.Reset();
    std::cout << "リセット後 X: " << player.m_x 
              << ", Y: " << player.m_y << std::endl;
    
    std::cout << "=== Player テスト完了 ===" << std::endl;
}

} // namespace Game
