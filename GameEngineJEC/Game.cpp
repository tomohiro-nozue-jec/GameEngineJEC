// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
//
// Add SceneManager By Tomohiro Nozue
// ----------------------------------------------------------------

#include "Game.h"
#include "Renderer.h"
#include "AudioSystem.h"
#include "EffectSystem.h"
#include "PhysWorldEx.h"
#include "PhysBox2D.h"
#include "Actor.h"
#include "UIScreen.h"
#include "HUD.h"
#include "PauseMenu.h"
#include "Font.h"
#include "Skeleton.h"
#include "Animation.h"
#include "PointLightComponent.h"
#include "InputSystem.h"
#include "PrintString.h"
#include <algorithm>
#include <SDL/SDL.h>
#include <SDL/SDL_ttf.h>
#include <fstream>
#include <sstream>
#include <rapidjson/document.h>

/**
 * @brief Gameクラスのコンストラクタ
 */
Game::Game()
    : mRenderer(nullptr)
    , mAudioSystem(nullptr)
    , mPhysWorldEx(nullptr)
    , mGameState(EGameplay)
    , mUpdatingActors(false)
    , mEffectSystem(nullptr)
    , mHUD(nullptr)
    , mNowScene(nullptr)
{
    // メンバ変数の初期化はここで行う
}

/**
 * @brief ゲームの初期化処理
 * @return 初期化成功時はtrue、失敗時はfalse
 */
bool Game::Initialize()
{
    // SDLライブラリの初期化
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMECONTROLLER) != 0)
    {
        SDL_Log("Unable to initialize SDL: %s", SDL_GetError());
        return false;
    }

    // 描画の初期化
    mRenderer = new Renderer(this);
    if (!mRenderer->Initialize(1024.0f, 768.0f))
    {
        SDL_Log("Failed to initialize renderer");
        delete mRenderer;
        mRenderer = nullptr;
        return false;
    }

    // オーディオの初期化
    mAudioSystem = new AudioSystem(this);
    if (!mAudioSystem->Initialize())
    {
        SDL_Log("Failed to initialize audio system");
        mAudioSystem->Shutdown();
        delete mAudioSystem;
        mAudioSystem = nullptr;
        return false;
    }

    // エフェクトシステムの初期化
    mEffectSystem = new EffectSystem(this);
    if (!mEffectSystem->Initialize())
    {
        SDL_Log("Failed to initialize effect system");
        mEffectSystem->Shutdown();
        delete mEffectSystem;
        mEffectSystem = nullptr;
        return false;
    }

    // 物理エンジンの初期化
    mPhysWorldEx = new PhysWorldEx(this);
    if (!mPhysWorldEx->Initialize())
    {
        SDL_Log("Failed to initialize bullet system");
        mPhysWorldEx->Shutdown();
        delete mPhysWorldEx;
        mPhysWorldEx = nullptr;
        return false;
    }

    // Box2Dエンジンの初期化
    mPhysBox2D = new PhysBox2D(this);
    if (!mPhysBox2D->Initialize())
    {
        SDL_Log("Failed to initialize Box2D system");
        mPhysBox2D->Shutdown();
        delete mPhysBox2D;
        mPhysBox2D = nullptr;
        return false;
    }

    // インプットシステムの初期化
    mInputSystem = new InputSystem();
    if (!mInputSystem->Initialize())
    {
        SDL_Log("Failed to initialize input system");
        return false;
    }

    // TrueTypeフォントAPIの初期化
    if (TTF_Init() != 0)
    {
        SDL_Log("Failed to initialize SDL_ttf");
        return false;
    }

    // デフォルトのMesh読み込み
    for (const auto& mesh : {
        "Assets/xyz_arrow_100.gpmesh",
        "Assets/3dpg_cube.gpmesh",
        "Assets/3dpg_cylinder.gpmesh",
        "Assets/3dpg_sphere.gpmesh",
        "Assets/3dpg_plane.gpmesh"
    }) {
        GetRenderer()->GetMesh(mesh);
    }

    // 英語テキストのロード
    LoadText("Assets/English.gptext");

    return true;
}

/**
 * @brief ゲームのメインループ
 */
void Game::RunLoop()
{
    while (mGameState != EQuit)
    {
        ProcessInput();
        if (mNowScene)
        {
            mNowScene->UpdateGame();
            mNowScene->UpdateAfterGame();
            mNowScene->GenerateOutput();
        }
    }
}

/**
 * @brief 入力処理
 */
void Game::ProcessInput()
{
    mInputSystem->PrepareForUpdate();

    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        switch (event.type)
        {
        case SDL_KEYDOWN:
            if (!event.key.repeat)
            {
                if (mGameState == EGameplay)
                {
                    HandleKeyPress(event.key.keysym.sym);
                }
                else if (!mUIStack.empty())
                {
                    mUIStack.back()->HandleKeyPress(event.key.keysym.sym);
                }
            }
            break;
        case SDL_MOUSEBUTTONDOWN:
            if (mGameState == EGameplay)
            {
                HandleKeyPress(event.button.button);
            }
            else if (!mUIStack.empty())
            {
                mUIStack.back()->HandleKeyPress(event.button.button);
            }
            break;
        case SDL_MOUSEWHEEL:
            mInputSystem->ProcessEvent(event);
            break;
        default:
            break;
        }
    }

    mInputSystem->Update();
    const InputState& state = mInputSystem->GetState();

    if (!mUIStack.empty())
    {
        mUIStack.back()->ProcessInput(state);
    }
}

/**
 * @brief キー入力時の処理
 * @param key 入力されたキー
 */
void Game::HandleKeyPress(int key)
{
    switch (key)
    {
    case SDLK_ESCAPE:
        new PauseMenu(this);
        break;
    case '-':
    {
        float volume = mAudioSystem->GetBusVolume("bus:/");
        volume = Math::Max(0.0f, volume - 0.1f);
        mAudioSystem->SetBusVolume("bus:/", volume);
        break;
    }
    case '=':
    {
        float volume = mAudioSystem->GetBusVolume("bus:/");
        volume = Math::Min(1.0f, volume + 0.1f);
        mAudioSystem->SetBusVolume("bus:/", volume);
        break;
    }
    case '1':
        LoadText("Assets/English.gptext");
        break;
    case '2':
        LoadText("Assets/Japanese.gptext");
        break;
    case SDL_BUTTON_LEFT:
        break;
    default:
        break;
    }
}

/**
 * @brief ゲームの終了処理
 */
void Game::Shutdown()
{
    // デフォルトのMeshデータ削除
    for (const auto& mesh : {
        "Assets/xyz_arrow_100.gpmesh",
        "Assets/3pg_cube.gpmesh",
        "Assets/3pg_cylinder.gpmesh",
        "Assets/3pg_sphere.gpmesh",
        "Assets/3pg_plane.gpmesh"
    }) {
        GetRenderer()->UnloadMeshData(mesh);
    }

    if (mNowScene)
    {
        mNowScene->UnloadData();
    }

    TTF_Quit();

    if (mInputSystem)
    {
        mInputSystem->Shutdown();
        delete mInputSystem;
        mInputSystem = nullptr;
    }

    if (mPhysBox2D)
    {
        mPhysBox2D->Shutdown();
        delete mPhysBox2D;
        mPhysBox2D = nullptr;
    }

    if (mPhysWorldEx)
    {
        mPhysWorldEx->Shutdown();
        delete mPhysWorldEx;
        mPhysWorldEx = nullptr;
    }

    if (mEffectSystem)
    {
        mEffectSystem->Shutdown();
        delete mEffectSystem;
        mEffectSystem = nullptr;
    }

    if (mRenderer)
    {
        mRenderer->Shutdown();
        delete mRenderer;
        mRenderer = nullptr;
    }

    if (mAudioSystem)
    {
        mAudioSystem->Shutdown();
        delete mAudioSystem;
        mAudioSystem = nullptr;
    }

    SDL_Quit();

    mTransformDataPool.Clear();
    mVelocityDataPool.Clear();
    mLifetimeDataPool.Clear();
    mEntityRegistry.Clear();
}

/**
 * @brief Entityを生成する
 * @return 生成されたEntity
 */
Entity Game::SpawnEntity()
{
    return mEntityRegistry.Create();
}

/**
 * @brief Entityを破棄する
 * @param entity 破棄対象Entity
 * @return 破棄に成功したか
 */
bool Game::DestroyEntity(const Entity& entity)
{
    if (!mEntityRegistry.Destroy(entity))
    {
        return false;
    }

    mTransformDataPool.Remove(entity);
    mVelocityDataPool.Remove(entity);
    mLifetimeDataPool.Remove(entity);
    return true;
}

/**
 * @brief アクターを追加する
 * @param actor 追加するアクター
 */
void Game::AddActor(Actor* actor)
{
    mLayer[actor->GetLayer()].emplace_back(actor);

    if (mUpdatingActors)
    {
        mPendingActors.emplace_back(actor);
    }
    else
    {
        mActors.emplace_back(actor);
        mStartActors.emplace_back(actor);
    }
}

/**
 * @brief アクターを削除する
 * @param actor 削除するアクター
 */
void Game::RemoveActor(Actor* actor)
{
    auto layer = actor->GetLayer();
    auto& layerVec = mLayer[layer];
    auto iter = std::find(layerVec.begin(), layerVec.end(), actor);
    if (iter != layerVec.end())
    {
        std::iter_swap(iter, layerVec.end() - 1);
        layerVec.pop_back();
    }

    auto removeFromVec = [actor](auto& vec) {
        auto it = std::find(vec.begin(), vec.end(), actor);
        if (it != vec.end())
        {
            std::iter_swap(it, vec.end() - 1);
            vec.pop_back();
        }
    };
    removeFromVec(mPendingActors);
    removeFromVec(mStartActors);
    removeFromVec(mActors);
}

/**
 * @brief 名前でアクターを検索する
 * @param name アクター名
 * @return 見つかったアクター、なければnullptr
 */
Actor* Game::FindActor(std::string name) const
{
    for (const auto* actor : mActors)
    {
        if (actor->GetName() == name)
        {
			return const_cast<Actor*>(actor);
        }
    }
    return nullptr;
}

/**
 * @brief UI画面をスタックに追加
 * @param screen 追加するUIScreen
 */
void Game::PushUI(UIScreen* screen)
{
    mUIStack.emplace_back(screen);
}

/**
 * @brief PrintStringインスタンスを生成
 * @return 生成されたPrintString
 */
PrintString* Game::CreatePrintString(void)
{
    return new PrintString(this);
}

/**
 * @brief PrintStringを追加
 * @param printString 追加するPrintString
 */
void Game::AddPrintString(PrintString* printString)
{
    mPrintStrings.emplace_back(printString);
}

/**
 * @brief PrintStringを削除
 * @param printString 削除するPrintString
 */
void Game::RemovePrintString(PrintString* printString)
{
    auto iter = std::find(mPrintStrings.begin(), mPrintStrings.end(), printString);
    if (iter != mPrintStrings.end())
    {
        std::iter_swap(iter, mPrintStrings.end() - 1);
        mPrintStrings.pop_back();
    }
}

/**
 * @brief フォントを取得
 * @param fileName フォントファイル名
 * @return 取得したFont
 */
Font* Game::GetFont(const std::string& fileName)
{
    auto iter = mFonts.find(fileName);
    if (iter != mFonts.end())
    {
        return iter->second;
    }
    else
    {
        Font* font = new Font(this);
        if (font->Load(fileName))
        {
            mFonts.emplace(fileName, font);
        }
        else
        {
            font->Unload();
            delete font;
            font = nullptr;
        }
        return font;
    }
}

/**
 * @brief テキストデータをロード
 * @param fileName テキストファイル名
 */
void Game::LoadText(const std::string& fileName)
{
    mText.clear();
    std::ifstream file(fileName);
    if (!file.is_open())
    {
        SDL_Log("Text file %s not found", fileName.c_str());
        return;
    }
    std::stringstream fileStream;
    fileStream << file.rdbuf();
    std::string contents = fileStream.str();
    rapidjson::StringStream jsonStr(contents.c_str());
    rapidjson::Document doc;
    doc.ParseStream(jsonStr);
    if (!doc.IsObject())
    {
        SDL_Log("Text file %s is not valid JSON", fileName.c_str());
        return;
    }
    const rapidjson::Value& actions = doc["TextMap"];
    for (auto itr = actions.MemberBegin(); itr != actions.MemberEnd(); ++itr)
    {
        if (itr->name.IsString() && itr->value.IsString())
        {
            mText.emplace(itr->name.GetString(), itr->value.GetString());
        }
    }
}

/**
 * @brief テキストデータを取得
 * @param key キー
 * @return 対応するテキスト
 */
const std::string& Game::GetText(const std::string& key)
{
    static std::string errorMsg("**KEY NOT FOUND**");
    auto iter = mText.find(key);
    if (iter != mText.end())
    {
        return iter->second;
    }
    else
    {
        return errorMsg;
    }
}

/**
 * @brief スケルトンデータを取得
 * @param fileName ファイル名
 * @return 取得したSkeleton
 */
Skeleton* Game::GetSkeleton(const std::string& fileName)
{
    auto iter = mSkeletons.find(fileName);
    if (iter != mSkeletons.end())
    {
        return iter->second;
    }
    else
    {
        Skeleton* sk = new Skeleton();
        if (sk->Load(fileName))
        {
            mSkeletons.emplace(fileName, sk);
        }
        else
        {
            delete sk;
            sk = nullptr;
        }
        return sk;
    }
}

/**
 * @brief アニメーションデータを取得
 * @param fileName ファイル名
 * @return 取得したAnimation
 */
Animation* Game::GetAnimation(const std::string& fileName)
{
    auto iter = mAnims.find(fileName);
    if (iter != mAnims.end())
    {
        return iter->second;
    }
    else
    {
        Animation* anim = new Animation();
        if (anim->Load(fileName))
        {
            mAnims.emplace(fileName, anim);
        }
        else
        {
            delete anim;
            anim = nullptr;
        }
        return anim;
    }
}

/**
 * @brief スケルトンデータをアンロード
 * @param fileName ファイル名
 */
void Game::UnloadSkeletonData(const std::string& fileName)
{
    auto iter = mSkeletons.begin();
    while (iter != mSkeletons.end()) {
        if (iter->first == fileName) {
            delete iter->second;
            iter = mSkeletons.erase(iter);
        }
        else
        {
            ++iter;
        }
    }
}

/**
 * @brief アニメーションデータをアンロード
 * @param fileName ファイル名
 */
void Game::UnloadAnimationData(const std::string& fileName)
{
    auto iter = mAnims.begin();
    while (iter != mAnims.end()) {
        if (iter->first == fileName) {
            delete iter->second;
            iter = mAnims.erase(iter);
        }
        else
        {
            ++iter;
        }
    }
}
