#pragma once

// キー入力管理ヘッダ

#include <DxLib.h>

namespace System {

// キー入力管理クラス
class KeyManager {
public:
    // 初期化
    static void Initialize();
    
    // キーが押されているか確認
    static bool IsKeyDown(int key);
    
    // キーが押されていないか確認
    static bool IsKeyUp(int key);
    
    // キー状態を取得
    static int GetKeyState(int key);

private:
    KeyManager() = default;
};

} // namespace System
