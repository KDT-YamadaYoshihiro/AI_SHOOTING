#include "../System.h"

namespace System {

// ============================================================================
// WindowManager 実装（Window.cpp）
// ============================================================================

System::WindowManager& System::WindowManager::Instance() {
    static System::WindowManager instance;
    return instance;
}

void WindowManager::Initialize() {
    // ウィンドウ管理の初期化
}

void WindowManager::Terminate() {
    // クリーンアップ処理
}

// ============================================================================
// 自動テスト用ヘルパー関数
// ============================================================================

void TestWindowManager() {
    std::cout << "=== WindowManager テスト ===" << std::endl;
    
    WindowManager& mgr = Instance();
    mgr.Initialize();
    std::cout << "初期化完了" << std::endl;
    
    mgr.Terminate();
    std::cout << "終了処理完了" << std::endl;
    
    std::cout << "=== WindowManager テスト完了 ===" << std::endl;
}

} // namespace System
