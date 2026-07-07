#pragma once

// システム共通ヘッダ

#include <DxLib.h>

namespace System {

// キー入力管理
class KeyManager {
public:
    static void Initialize();
    static bool IsKeyDown(int key);
    static bool IsKeyUp(int key);
    static int GetKeyState(int key);
};

} // namespace System

