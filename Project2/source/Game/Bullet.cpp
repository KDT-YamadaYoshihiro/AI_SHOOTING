#include "../System.h"
#include "./Bullet.h"

namespace Game {

// ============================================================================
// CBullet 実装
// ============================================================================

void CBullet::Initialize() {
    // デフォルトサイズ（半径）
    m_width = 10;
    m_height = 10;
    
    // 初期速度
    m_speed = 8.0f;
    
    // 初期角度
    m_angle = 0.0f;
    
    // アクティブ状態
    m_bActive = false;
}

void CBullet::SetPlayerPosition(int x, int y) {
    // プレイヤー位置をセット（発射起点）
    // 実際には発射時に使用される
}

void CBullet::Shoot(int startX, int startY, int angleDeg) {
    // 角度をラジアンに変換
    m_angle = (float)angleDeg * 3.14159265f / 180.0f;
    
    // 発射位置（プレイヤーの中心）
    m_x = startX + m_width / 2;
    m_y = startY + m_height / 2;
    
    // アクティブ状態に設定
    m_bActive = true;
}

void CBullet::Update() {
    if (!m_bActive) return;
    
    // 角度から X, Y 方向の速度を計算
    float speedX = (float)m_speed * cosf(m_angle);
    float speedY = (float)m_speed * sinf(m_angle);
    
    // 位置を更新
    m_x += speedX;
    m_y += speedY;
}

void CBullet::Draw() {
    if (!m_bActive) return;
    
    // 弾丸を描画（赤色）
    DxSetColor(255, 0, 0, 255);  // レッド
    DxFillCircle(m_x, m_y, m_width / 2);
}

// ============================================================================
// 自動テスト用ヘルパー関数
// ============================================================================

void TestBullet() {
    std::cout << "=== Bullet テスト ===" << std::endl;
    
    CBullet bullet;
    bullet.Initialize();
    
    // 初期状態を確認
    std::cout << "初期 Width: " << bullet.m_width 
              << ", Height: " << bullet.m_height 
              << ", Speed: " << bullet.m_speed << std::endl;
    
    // 発射テスト（角度 45 度）
    bullet.Shoot(100, 100, 45);
    std::cout << "発射後 X: " << bullet.m_x 
              << ", Y: " << bullet.m_y 
              << ", Angle: " << (bullet.m_angle * 180.0f / 3.14159265f) << "度" << std::endl;
    
    // 更新処理を一度実行
    bullet.Update();
    std::cout << "更新後 X: " << bullet.m_x 
              << ", Y: " << bullet.m_y << std::endl;
    
    std::cout << "=== Bullet テスト完了 ===" << std::endl;
}

} // namespace Game
