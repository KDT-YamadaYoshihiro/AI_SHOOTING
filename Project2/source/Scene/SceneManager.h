#pragma once

// シーンマネージャーヘッダ

#include <DxLib.h>
#include <string>
#include <vector>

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

namespace Scene {

// シーン定義
enum class ESceneType : int {
    TITLE = 0,
    BATTLE = 1,
    GAMEOVER = 2
};

// シーンベースクラス
class CScene {
public:
    virtual ~CScene() {}
    
    // シーンの初期化
    virtual void Initialize() {}
    
    // 毎フレームの更新処理
    virtual void Update() {}
    
    // 描画処理
    virtual void Draw() {}
    
    // シーン終了時の処理
    virtual void Terminate() {}
    
    // シーン名を取得（デバッグ用）
    const std::string& GetSceneName() const { return m_szName; }

protected:
    std::string m_szName = "Unknown";
};

// シーンマネージャー
class CSceneManager {
public:
    static CSceneManager& Instance();
    
    // 初期化
    void Initialize();
    
    // シーンの作成と登録
    void CreateScene(ESceneType type);
    
    // 現在のシーンを取得
    CScene* GetCurrentScene() const { return m_pCurrentScene; }
    
    // シーンを切り替える
    void ChangeScene(ESceneType newType);
    
    // ゲーム終了時に呼ぶ
    void Terminate();

private:
    CSceneManager() : m_pCurrentScene(nullptr) {}
    ~CSceneManager() = default;
    
    CScene* m_pCurrentScene;  // 現在のシーンポインタ
    
    // シーン作成時のヘルパー関数
    static CScene* CreateTitleScene();
    static CScene* CreateBattleScene();
    static CScene* CreateGameOverScene();
};

} // namespace Scene
