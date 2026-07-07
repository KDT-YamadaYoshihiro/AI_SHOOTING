// メインプログラム（シューティングゲーム）

#include <DxLib.h>
#include "./System.h"
#include "./Scene/SceneManager.h"
#include "./Game/Player.h"
#include "./Game/Bullet.h"
#include "./Game/Enemy.h"
#include "./Game/CollisionManager.h"

// グローバル変数（ゲーム状態）
namespace Game {

// シーンマネージャークラスのインスタンス
Scene::CSceneManager& g_sceneMgr = Scene::CSceneManager::Instance();

// プレイヤー
Game::CPlayer g_player;

// 弾丸リスト
std::vector<Game::CBullet> g_bullets;

// エネミーリスト
std::vector<Game::CEnemy> g_enemies;

// ゲーム状態フラグ
bool g_bGameOver = false;      // ゲームオーバーフラグ
int g_iScore = 0;              // スコア

} // namespace Game

// ============================================================================
// メイン関数
// ============================================================================

int main() {
    // DxLib の初期化
    if (!DxInit(800, 600, "ShootingGame", DX_SAVEFILE)) {
        std::cout << "DxLib 初期化失敗" << std::endl;
        return -1;
    }

    // システムの初期化
    System::KeyManager::Initialize();
    
    // シーンマネージャークラスの初期化
    g_sceneMgr.Initialize();

    // プレイヤーの初期化
    g_player.Initialize();

    // 弾丸リストをクリア
    g_bullets.clear();

    // エネミーリストをクリア
    g_enemies.clear();

    // ゲームオーバーフラグをリセット
    g_bGameOver = false;

    // スコアをリセット
    g_iScore = 0;

    // ========================================================================
    // メインゲームループ
    // ========================================================================
    
    while (!DxIsEscapePressed() && !g_bGameOver) {
        
        // --- 0. DxLib のメッセージ処理（最適化）---
        // リファレンス標準：フレームごとにメッセージを処理
        ProcessMessage();
        
        // --- 1. シーンマネージャークラスの Update ---
        
        // タイトルシーン
        if (g_sceneMgr.GetCurrentScene() == nullptr || 
            g_sceneMgr.GetCurrentScene()->GetSceneName().empty()) {
            
            // デフォルトとしてタイトルシーンを設定
            g_sceneMgr.ChangeScene(Scene::ESceneType::TITLE);
        }

        // 現在のシーンの Update を呼ぶ
        if (g_sceneMgr.GetCurrentScene() != nullptr) {
            g_sceneMgr.GetCurrentScene()->Update();
        }

        // --- 2. シーンごとの処理 ---

        // タイトルシーン時の処理
        if (g_sceneMgr.GetCurrentScene() && 
            g_sceneMgr.GetCurrentScene()->GetSceneName().empty()) {
            
            // タイトル画面の描画（簡易版）
            DxSetBackColor(0, 0, 0);
            DxFillRect(0, 0, DxGetScreenWidth(), DxGetScreenHeight());
            
            // タイトル文字
            DxSetColor(255, 255, 255, 255);
            DxPrintStrAt(DxGetScreenWidth() / 2 - 100, 
                         DxGetScreenHeight() / 2, 
                         "SHOOTING GAME");
            
            // サブタイトル
            DxSetColor(255, 255, 255, 255);
            DxPrintStrAt(DxGetScreenWidth() / 2 - 100, 
                         DxGetScreenHeight() / 2 + 60, 
                         "Press SPACE to Start");

        }
        // バトルシーン時の処理
        else if (g_sceneMgr.GetCurrentScene() && 
                 !g_sceneMgr.GetCurrentScene()->GetSceneName().empty()) {
            
            // --- バトルシーンの Update ---
            
            // === Update のバッチ処理（リファレンス準拠）===
            // 一度に複数のオブジェクトを更新・描画
            
            // プレイヤーの更新
            g_player.Update();
            g_player.Draw();

            // 弾丸のバッチ処理
            for (auto& bullet : g_bullets) {
                bullet.Update();
                bullet.Draw();
            }

            // エネミーのバッチ処理
            for (const auto& enemy : g_enemies) {
                enemy.Update();
                enemy.Draw();
            }

            // スコア表示
            DxSetBackColor(0, 0, 0);
            DxFillRect(0, 0, DxGetScreenWidth(), DxGetScreenHeight());
            
            // スコア
            std::string scoreText = "Score: " + std::to_string(g_iScore);
            DxSetColor(255, 255, 255, 255);
            DxPrintStrAt(10, 10, scoreText.c_str());

            // ゲームオーバー表示
            if (g_bGameOver) {
                std::string gameOverText = "GAME OVER\nPress SPACE to Restart";
                DxSetBackColor(0, 0, 0);
                DxFillRect(0, 0, DxGetScreenWidth(), DxGetScreenHeight());
                
                DxSetColor(255, 100, 100, 255);
                DxPrintStrAt(DxGetScreenWidth() / 2 - 150, 
                             DxGetScreenHeight() / 2, 
                             gameOverText.c_str());
            }

        }

        // --- 3. シーンごとの入力処理 ---

        // タイトルシーン時の入力
        if (g_sceneMgr.GetCurrentScene() && 
            g_sceneMgr.GetCurrentScene()->GetSceneName().empty()) {
            
            // スタートキーでバトルシーンへ遷移
            if (System::KeyManager::IsKeyDown(DK_SPACE)) {
                g_sceneMgr.ChangeScene(Scene::ESceneType::BATTLE);
                
                // 初期エネミーを配置
                int screenWidth = DxGetScreenWidth();
                int screenHeight = DxGetScreenHeight();
                
                for (int i = 0; i < 5; i++) {
                    Game::CEnemy enemy;
                    enemy.Initialize();
                    
                    // ランダム位置に配置
                    enemy.m_x = 100 + (i % 3) * 80;
                    enemy.m_y = 50 + (i / 3) * 80;
                    
                    g_enemies.push_back(enemy);
                }
            }

        }
        // バトルシーン時の入力
        else if (g_sceneMgr.GetCurrentScene() && 
                 !g_sceneMgr.GetCurrentScene()->GetSceneName().empty()) {
            
            // スペースキーで弾を発射（発射準備完了後）
            if (System::KeyManager::IsKeyDown(DK_SPACE) && g_player.m_bReadyToShoot) {
                
                // 現在のマウス位置を取得
                int mouseX, mouseY;
                DxGetMousePos(&mouseX, &mouseY);
                
                // プレイヤーから発射
                Game::CBullet bullet;
                bullet.Initialize();
                bullet.Shoot(g_player.m_x, g_player.m_y, 0);
                
                g_bullets.push_back(bullet);
                
                // 発射準備フラグをリセット
                g_player.m_bReadyToShoot = false;
            }

            // スペースキーで弾を発射（簡易版：常に発射可能）
            if (System::KeyManager::IsKeyDown(DK_SPACE)) {
                
                // 現在のマウス位置を取得
                int mouseX, mouseY;
                DxGetMousePos(&mouseX, &mouseY);
                
                // プレイヤーから発射（角度は簡易的に上方向）
                Game::CBullet bullet;
                bullet.Initialize();
                bullet.Shoot(g_player.m_x, g_player.m_y, 90);
                
                g_bullets.push_back(bullet);
                
                // 発射準備フラグをリセット
                g_player.m_bReadyToShoot = false;
            }

            // スペースキーでゲームオーバーからリスタート
            if (System::KeyManager::IsKeyDown(DK_SPACE) && g_bGameOver) {
                // リセット処理
                g_player.Reset();
                
                // 弾丸をクリア
                for (auto& bullet : g_bullets) {
                    delete &bullet;
                }
                g_bullets.clear();
                
                // エネミーをリセット
                g_enemies.clear();
                
                // スコアとフラグをリセット
                g_iScore = 0;
                g_bGameOver = false;
                
                // 初期エネミーを配置
                int screenWidth = DxGetScreenWidth();
                int screenHeight = DxGetScreenHeight();
                
                for (int i = 0; i < 5; i++) {
                    Game::CEnemy enemy;
                    enemy.Initialize();
                    
                    // ランダム位置に配置
                    enemy.m_x = 100 + (i % 3) * 80;
                    enemy.m_y = 50 + (i / 3) * 80;
                    
                    g_enemies.push_back(enemy);
                }
            }

        }

        // --- 4. バトルシーンの共通処理 ---
        
        if (g_sceneMgr.GetCurrentScene() && 
            !g_sceneMgr.GetCurrentScene()->GetSceneName().empty()) {
            
            // === 衝突判定の最適化（リファレンス準拠）===
            // 有効なオブジェクトのみを処理する
            
            // 弾丸とエネミーの衝突判定
            for (auto& bullet : g_bullets) {
                // 既に消えた弾丸はスキップ
                if (!bullet.m_bActive) continue;
                
                for (auto& enemy : g_enemies) {
                    // 既に消えたエネミーはスキップ
                    if (!enemy.m_bActive) continue;
                    
                    ECollisionResult result = 
                        CCollisionManager::Instance()
                            .CheckBulletEnemyCollision(&bullet, &enemy);
                    
                    if (result == ECollisionResult::HIT) {
                        // エネミーに命中！
                        
                        // スコア加算
                        g_iScore += 10;
                        
                        // 弾丸を削除
                        bullet.m_bActive = false;
                        
                        // エネミーを削除（リストから取り除く）
                        auto it = std::find(g_enemies.begin(), 
                                            g_enemies.end(), enemy);
                        if (it != g_enemies.end()) {
                            g_enemies.erase(it);
                        }
                    }
                }
            }
            
            // 弾丸とプレイヤーの衝突判定（ゲームオーバー）
            for (auto& bullet : g_bullets) {
                // 既に消えた弾丸はスキップ
                if (!bullet.m_bActive) continue;
                
                ECollisionResult result = 
                    CCollisionManager::Instance()
                        .CheckPlayerBulletCollision(&g_player, &bullet);
                
                if (result == ECollisionResult::PLAYER_HIT) {
                    // プレイヤーに命中！ゲームオーバー
                    
                    // 弾丸を削除（バッチ処理）
                    bullet.m_bActive = false;
                    
                    // --- バトルシーンの Update ---
            
                    // === Update のバッチ処理（リファレンス準拠）===
                    // 一度に複数のオブジェクトを更新・描画
            
                    // プレイヤーの更新
                    g_player.Update();

                    // 弾丸のバッチ処理
                    for (auto& bullet : g_bullets) {
                        if (!bullet.m_bActive) continue;
                        bullet.Update();
                    }

                    // エネミーのバッチ処理
                    for (const auto& enemy : g_enemies) {
                        if (!enemy.m_bActive) continue;
                        enemy.Update();
                    }

                    // === バトルシーンの Draw ---
            
                    // 現在のシーンの Draw を呼ぶ
                    if (g_sceneMgr.GetCurrentScene() != nullptr) {
                        g_sceneMgr.GetCurrentScene()->Draw();
                    }

                    // === オブジェクトのバッチ描画 ===
            
                    // プレイヤー（既にシーンで描画済み、重複防止のためコメントアウト）
                    // g_player.Draw();

                    // 弾丸のバッチ描画
                    for (auto& bullet : g_bullets) {
                        if (!bullet.m_bActive) continue;
                        bullet.Draw();
                    }

                    // エネミーのバッチ描画
                    for (const auto& enemy : g_enemies) {
                        if (!enemy.m_bActive) continue;
                        enemy.Draw();
                    }

                    // スコア表示
        DxPresent();
    }

    // ========================================================================
    // ゲーム終了処理
    // ========================================================================
    
    // === メモリ管理の最適化（バッチ削除）===
    // 有効なオブジェクトのみを処理する
    
    // 弾丸のバッチ削除
    auto bulletsToRemove = std::vector<Game::CBullet>();
    for (const auto& bullet : g_bullets) {
        if (!bullet.m_bActive) {
            bulletsToRemove.push_back(bullet);
        }
    }
    for (const auto& bullet : bulletsToRemove) {
        delete &bullet;
    }
    
    // エネミーのバッチ削除
    auto enemiesToRemove = std::vector<Game::CEnemy>();
    for (const auto& enemy : g_enemies) {
        if (!enemy.m_bActive) {
            enemiesToRemove.push_back(enemy);
        }
    }
    for (const auto& enemy : enemiesToRemove) {
        delete &enemy;
    }

    // シーンマネージャークラスの Terminate を呼ぶ
    if (g_sceneMgr.GetCurrentScene() != nullptr) {
        g_sceneMgr.GetCurrentScene()->Terminate();
        delete g_sceneMgr.GetCurrentScene();
    }

    // DxLib の終了処理
    DxClose();

    std::cout << "ゲーム終了。最終スコア: " << g_iScore << std::endl;

    return 0;
}
