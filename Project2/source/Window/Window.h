#pragma once

// ウィンドウ管理ヘッダ

#include <DxLib.h>

namespace System {

// ウィンドウ管理マネージャークラス
class WindowManager {
public:
    static WindowManager& Instance();
    
    // 初期化
    void Initialize();
    
    // ゲーム終了時に呼ぶ
    void Terminate();

private:
    WindowManager() = default;
    ~WindowManager() = default;
};

} // namespace System
