#include "../System.h"

namespace System {

// ============================================================================
// KeyManager 実装
// ============================================================================

void KeyManager::Initialize() {
    // DxLib のキー状態を初期化（必要に応じて）
}

bool KeyManager::IsKeyDown(int key) {
    return (DxGetKeyState(key) & 0xFF);
}

bool KeyManager::IsKeyUp(int key) {
    return !(DxGetKeyState(key) & 0xFF);
}

int KeyManager::GetKeyState(int key) {
    return DxGetKeyState(key);
}

// ============================================================================
// 自動テスト用ヘルパー関数
// ============================================================================

void TestKeyManager() {
    std::cout << "=== KeyManager テスト ===" << std::endl;
    
    // キー状態を確認（Enter キーなど）
    int state = GetKeyState(DK_ENTER);
    std::cout << "Enter キーの状態: " << (state & 0xFF ? "押下中" : "未押下") << std::endl;
    
    std::cout << "=== KeyManager テスト完了 ===" << std::endl;
}

} // namespace System
