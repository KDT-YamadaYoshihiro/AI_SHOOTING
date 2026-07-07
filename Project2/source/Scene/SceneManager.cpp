#include "../System.h"
#include "./SceneManager.h"
#include <iostream>

namespace Scene {

// ============================================================================
// CScene 実装
// ============================================================================

void CScene::Initialize() {}

void CScene::Terminate() {}

// ============================================================================
// CSceneManager 実装
// ============================================================================

CSceneManager& CSceneManager::Instance() {
    static CSceneManager instance;
    return instance;
}

void CSceneManager::Initialize() {
    m_pCurrentScene = nullptr;
}

// シーン作成ヘルパー関数
CScene* CSceneManager::CreateTitleScene() {
    // タイトルシーンのインスタンスを返す
    // 実際にはタイトル画面のロジックが必要
    return new CScene();
}

CScene* CSceneManager::CreateBattleScene() {
    // バトルシーンのインスタンスを返す
    // 実際にはバトルロジックが必要
    return new CScene();
}

CScene* CSceneManager::CreateGameOverScene() {
    // ゲームオーバーシーンのインスタンスを返す
    return new CScene();
}

// ============================================================================
// WindowManager 実装
// ============================================================================

System::WindowManager& System::WindowManager::Instance() {
    static System::WindowManager instance;
    return instance;
}

void System::WindowManager::Initialize() {
    // 初期化処理（特に必要ないが、拡張性を考慮）
}

void System::WindowManager::Terminate() {
    // クリーンアップ処理
}

// ============================================================================
// CSceneManager 実装（続き）
// ============================================================================

void CSceneManager::CreateScene(ESceneType type) {
    switch (type) {
        case ESceneType::TITLE:
            m_pCurrentScene = CreateTitleScene();
            break;
        case ESceneType::BATTLE:
            m_pCurrentScene = CreateBattleScene();
            break;
        case ESceneType::GAMEOVER:
            m_pCurrentScene = CreateGameOverScene();
            break;
    }
}

void CSceneManager::ChangeScene(ESceneType newType) {
    // 現在のシーンが登録されているか確認
    if (m_pCurrentScene != nullptr) {
        // 古いシーンの Terminate を呼ぶ
        m_pCurrentScene->Terminate();
        
        // メモリを解放
        delete m_pCurrentScene;
        m_pCurrentScene = nullptr;
    }
    
    // 新しいシーンを作成して登録
    CreateScene(newType);
}

void CSceneManager::Terminate() {
    if (m_pCurrentScene != nullptr) {
        m_pCurrentScene->Terminate();
        delete m_pCurrentScene;
        m_pCurrentScene = nullptr;
    }
}

// ============================================================================
    std::cout << "=== SceneManager テスト ===" << std::endl;
    
    CSceneManager& mgr = Instance();
    mgr.Initialize();
    
    // タイトルシーンへ遷移
    mgr.ChangeScene(ESceneType::TITLE);
    std::cout << "現在のシーン: " << mgr.GetCurrentScene()->GetSceneName() << std::endl;
    
    // バトルシーンへ遷移
    mgr.ChangeScene(ESceneType::BATTLE);
    std::cout << "現在のシーン: " << mgr.GetCurrentScene()->GetSceneName() << std::endl;
    
    // ゲームオーバーシーンへ遷移
    mgr.ChangeScene(ESceneType::GAMEOVER);
    std::cout << "現在のシーン: " << mgr.GetCurrentScene()->GetSceneName() << std::endl;
    
    // 終了処理
    mgr.Terminate();
    std::cout << "=== テスト完了 ===" << std::endl;
}

} // namespace Scene
