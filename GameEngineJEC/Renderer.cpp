// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE.txt for full details.
// 
// Add SceneManager By Tomohiro Nozue
// Add Effekseer By Tomohiro Nozue
// Add DepthShadow By Tomohiro Nozue
// ----------------------------------------------------------------

#include "Renderer.h"
#include "Texture.h"
#include "Mesh.h"
#include <algorithm>
#include "Shader.h"
#include "VertexArray.h"
#include "SpriteComponent.h"
#include "MeshComponent.h"
#include "UIScreen.h"
#include "Game.h"
#include <GL/glew.h>
#include "SkeletalMeshComponent.h"
#include "GBuffer.h"
#include "PointLightComponent.h"
#include "EffectSystem.h"
#include "Font.h"
#include "PrintString.h"

/**
 * @brief Rendererのコンストラクタ
 * @param game ゲームインスタンス
 */
Renderer::Renderer(Game* game)
    : mGame(game)
    , mSpriteShader(nullptr)
    , mMeshShader(nullptr)
    , mSkinnedShader(nullptr)
    , mMirrorBuffer(0)
    , mMirrorTexture(nullptr)
    , mGBuffer(nullptr)
    , mGGlobalShader(nullptr)
    , mGPointLightShader(nullptr)
    , mIsDepthShadow(false)
    , mDepthShadowShader(nullptr)
    , mDepthShadowSkinnedShader(nullptr)
    , mDepthShadowBuffer(0)
    , mDepthShadowTexture(nullptr)
    , mDepthShadowEye(Vector3::Zero)
    , mDepthShadowBuffer2(0)
    , mDepthShadowTexture2(nullptr)
{
}

/**
 * @brief Rendererのデストラクタ
 */
Renderer::~Renderer() = default;

/**
 * @brief レンダラーの初期化
 * @param screenWidth 画面幅
 * @param screenHeight 画面高さ
 * @param fov 視野角
 * @return 初期化成功ならtrue
 */
bool Renderer::Initialize(float screenWidth, float screenHeight, float fov)
{
    mScreenWidth = screenWidth;
    mScreenHeight = screenHeight;
    mFov = fov;

    // OpenGL属性の設定
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_RED_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_ALPHA_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_ACCELERATED_VISUAL, 1);

    mWindow = SDL_CreateWindow("GameEngineJEC Ver0.0", 100, 100,
        static_cast<int>(mScreenWidth), static_cast<int>(mScreenHeight), SDL_WINDOW_OPENGL);
    if (!mWindow)
    {
        SDL_Log("Failed to create window: %s", SDL_GetError());
        return false;
    }

    mContext = SDL_GL_CreateContext(mWindow);

    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK)
    {
        SDL_Log("Failed to initialize GLEW.");
        return false;
    }
    glGetError();

    if (!LoadShaders())
    {
        SDL_Log("Failed to load shaders.");
        return false;
    }

    CreateSpriteVerts();

    if (!CreateDepthShadow())
    {
        SDL_Log("Failed to create render target for depthshadow.");
        return false;
    }

    if (!CreateMirrorTarget())
    {
        SDL_Log("Failed to create render target for mirror.");
        return false;
    }

    mGBuffer = new GBuffer();
    int width = static_cast<int>(mScreenWidth);
    int height = static_cast<int>(mScreenHeight);
    if (!mGBuffer->Create(width, height))
    {
        SDL_Log("Failed to create G-buffer.");
        return false;
    }

    mPointLightMesh = GetMesh("Assets/PointLight.gpmesh");

    return true;
}

/**
 * @brief レンダラーの終了処理
 */
void Renderer::Shutdown()
{
    if (mDepthShadowTexture != nullptr)
    {
        glDeleteFramebuffers(1, &mDepthShadowBuffer);
        mDepthShadowTexture->Unload();
        delete mDepthShadowTexture;
    }

    if (mMirrorTexture != nullptr)
    {
        glDeleteFramebuffers(1, &mMirrorBuffer);
        mMirrorTexture->Unload();
        delete mMirrorTexture;
    }
    if (mGBuffer != nullptr)
    {
        mGBuffer->Destroy();
        delete mGBuffer;
    }
    while (!mPointLights.empty())
    {
        delete mPointLights.back();
        mPointLights.pop_back();
    }
    delete mSpriteVerts;
    mSpriteShader->Unload();
    delete mSpriteShader;
    mMeshShader->Unload();
    delete mMeshShader;
    mDepthShadowShader->Unload();
    delete mDepthShadowShader;
    mDepthShadowSkinnedShader->Unload();
    delete mDepthShadowSkinnedShader;
    SDL_GL_DeleteContext(mContext);
    SDL_DestroyWindow(mWindow);
}

/**
 * @brief 全データのアンロード
 */
void Renderer::UnloadData()
{
    for (auto i : mTextures)
    {
        i.second->Unload();
        delete i.second;
    }
    mTextures.clear();

    for (auto i : mMeshes)
    {
        i.second->Unload();
        delete i.second;
    }
    mMeshes.clear();
    mPointLightMesh = nullptr;
}

/**
 * @brief 指定テクスチャのアンロード
 * @param fileName ファイル名
 */
void Renderer::UnloadTextureData(const std::string& fileName)
{
    auto iter = mTextures.begin();
    while (iter != mTextures.end()) {
        if (iter->first == fileName) {
            iter->second->Unload();
            delete iter->second;
            iter = mTextures.erase(iter);
        }
        else
        {
            ++iter;
        }
    }
}

/**
 * @brief 指定メッシュのアンロード
 * @param fileName ファイル名
 */
void Renderer::UnloadMeshData(const std::string& fileName)
{
    auto iter = mMeshes.begin();
    while (iter != mMeshes.end()) {
        if (iter->first == fileName) {
            iter->second->Unload();
            delete iter->second;
            iter = mMeshes.erase(iter);
        }
        else
        {
            ++iter;
        }
    }
}

/**
 * @brief 描画処理
 */
void Renderer::Draw()
{
    // 深度シャドウマップ（高解像度）への描画
    if (mIsDepthShadow)
    {
        // 深度シャドウマップのクリア
        glBindFramebuffer(GL_FRAMEBUFFER, mDepthShadowBuffer);
        glViewport(0, 0, mDepthShadowTexture->GetHeight(), mDepthShadowTexture->GetWidth());
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glDepthMask(GL_TRUE);
        glEnable(GL_DEPTH_TEST);
        glClear(GL_DEPTH_BUFFER_BIT);

        // 深度シャドウマップの描画
        mDepthShadowShader->SetActive();
        mDepthShadowView = Matrix4::CreateLookAt(mDepthShadowEye + mDirLight.mDirection * (-256.f), mDepthShadowEye + mDirLight.mDirection, Vector3::UnitZ);
        mDepthShadowShader->SetMatrixUniform("uDepthVP", mDepthShadowView * mDepthShadowProjection);
        for (auto mc : mMeshComps)
        {
            if (mc->GetVisible())
            {
                mc->Draw(mDepthShadowShader);
            }
        }

        // スケルタルメッシュの描画
        mDepthShadowSkinnedShader->SetActive();
        mDepthShadowSkinnedShader->SetMatrixUniform("uDepthVP", mDepthShadowView * mDepthShadowProjection);
        for (auto sk : mSkeletalMeshes)
        {
            if (sk->GetVisible())
            {
                sk->Draw(mDepthShadowSkinnedShader);
            }
        }
    }

    // 深度シャドウマップ2（低解像度）への描画
    if (mIsDepthShadow)
    {
        // 深度シャドウマップ2のクリア
        glBindFramebuffer(GL_FRAMEBUFFER, mDepthShadowBuffer2);
        glViewport(0, 0, mDepthShadowTexture2->GetHeight(), mDepthShadowTexture2->GetWidth());
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glDepthMask(GL_TRUE);
        glEnable(GL_DEPTH_TEST);
        glClear(GL_DEPTH_BUFFER_BIT);

        // 深度シャドウマップ2の描画
        mDepthShadowShader->SetActive();
        mDepthShadowShader->SetMatrixUniform("uDepthVP", mDepthShadowView * mDepthShadowProjection2);
        for (auto mc : mMeshComps)
        {
            if (mc->GetVisible())
            {
                mc->Draw(mDepthShadowShader);
            }
        }

        // スケルタルメッシュの描画
        mDepthShadowSkinnedShader->SetActive();
        mDepthShadowSkinnedShader->SetMatrixUniform("uDepthVP", mDepthShadowView * mDepthShadowProjection2);
        for (auto sk : mSkeletalMeshes)
        {
            if (sk->GetVisible())
            {
                sk->Draw(mDepthShadowSkinnedShader);
            }
        }
    }


    // ミラーへの描画
    Draw3DScene(mMirrorBuffer, mMirrorView, mProjection, 0.25f);

    // Gバッファへの描画
    Draw3DScene(mGBuffer->GetBufferID(), mView, mProjection, 1.0f, false);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    DrawFromGBuffer();

    // スプライト描画
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendEquationSeparate(GL_FUNC_ADD, GL_FUNC_ADD);
    glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ZERO);
    // スプライトの描画
    mSpriteShader->SetActive();
    mSpriteVerts->SetActive();
    for (auto sprite : mSprites)
    {
        if (sprite->GetVisible())
        {
            sprite->Draw(mSpriteShader);
        }
    }

    // UIの描画
    mSpriteShader->SetActive();
    mSpriteVerts->SetActive();
    for (auto ui : mGame->GetUIStack())
    {
        ui->Draw(mSpriteShader);
    }

    // PrintStringの描画
    mSpriteShader->SetActive();
    mSpriteVerts->SetActive();
    for (auto ps : mGame->GetPrintStrings())
    {
        ps->Draw(mSpriteShader);
    }

    SDL_GL_SwapWindow(mWindow);
}

/**
 * @brief スプライトを追加
 * @param sprite 追加するスプライト
 */
void Renderer::AddSprite(SpriteComponent* sprite)
{
    int myDrawOrder = sprite->GetDrawOrder();
    auto iter = mSprites.begin();
    for (; iter != mSprites.end(); ++iter)
    {
        if (myDrawOrder < (*iter)->GetDrawOrder())
        {
            break;
        }
    }
    mSprites.insert(iter, sprite);
}

/**
 * @brief スプライトを削除
 * @param sprite 削除するスプライト
 */
void Renderer::RemoveSprite(SpriteComponent* sprite)
{
    auto iter = std::find(mSprites.begin(), mSprites.end(), sprite);
    if (iter != mSprites.end())
    {
        mSprites.erase(iter);
    }
}

/**
 * @brief メッシュコンポーネントを追加
 * @param mesh 追加するメッシュ
 */
void Renderer::AddMeshComp(MeshComponent* mesh)
{
    if (mesh->GetIsSkeletal())
    {
        SkeletalMeshComponent* sk = static_cast<SkeletalMeshComponent*>(mesh);
        mSkeletalMeshes.emplace_back(sk);
    }
    else
    {
        mMeshComps.emplace_back(mesh);
    }
}

/**
 * @brief メッシュコンポーネントを削除
 * @param mesh 削除するメッシュ
 */
void Renderer::RemoveMeshComp(MeshComponent* mesh)
{
    if (mesh->GetIsSkeletal())
    {
        SkeletalMeshComponent* sk = static_cast<SkeletalMeshComponent*>(mesh);
        auto iter = std::find(mSkeletalMeshes.begin(), mSkeletalMeshes.end(), sk);
        if (iter != mSkeletalMeshes.end())
            mSkeletalMeshes.erase(iter);
    }
    else
    {
        auto iter = std::find(mMeshComps.begin(), mMeshComps.end(), mesh);
        if (iter != mMeshComps.end())
            mMeshComps.erase(iter);
    }
}

/**
 * @brief 点光源を追加
 * @param light 追加する点光源
 */
void Renderer::AddPointLight(PointLightComponent* light)
{
    mPointLights.emplace_back(light);
}

/**
 * @brief 点光源を削除
 * @param light 削除する点光源
 */
void Renderer::RemovePointLight(PointLightComponent* light)
{
    auto iter = std::find(mPointLights.begin(), mPointLights.end(), light);
    if (iter != mPointLights.end())
    {
        mPointLights.erase(iter);
    }
}

/**
 * @brief テクスチャ取得
 * @param fileName ファイル名
 * @return テクスチャポインタ
 */
Texture* Renderer::GetTexture(const std::string& fileName)
{
    Texture* tex = nullptr;
    auto iter = mTextures.find(fileName);
    if (iter != mTextures.end())
    {
        tex = iter->second;
    }
    else
    {
        tex = new Texture();
        if (tex->Load(fileName))
        {
            mTextures.emplace(fileName, tex);
        }
        else
        {
            delete tex;
            tex = nullptr;
        }
    }
    return tex;
}

/**
 * @brief メッシュ取得
 * @param fileName ファイル名
 * @return メッシュポインタ
 */
Mesh* Renderer::GetMesh(const std::string& fileName)
{
    Mesh* m = nullptr;
    auto iter = mMeshes.find(fileName);
    if (iter != mMeshes.end())
    {
        m = iter->second;
    }
    else
    {
        m = new Mesh();
        if (m->Load(fileName, this))
        {
            mMeshes.emplace(fileName, m);
        }
        else
        {
            delete m;
            m = nullptr;
        }
    }
    return m;
}

/**
 * @brief 3Dシーン描画
 * @param framebuffer フレームバッファ
 * @param view ビュー行列
 * @param proj プロジェクション行列
 * @param viewPortScale ビューポートスケール
 * @param lit ライティング有効
 */
void Renderer::Draw3DScene(unsigned int framebuffer, const Matrix4& view, const Matrix4& proj, float viewPortScale, bool lit)
{
    glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
    glViewport(0, 0,
        static_cast<int>(mScreenWidth * viewPortScale),
        static_cast<int>(mScreenHeight * viewPortScale)
    );
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glDepthMask(GL_TRUE);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glEnable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);

    // Draw static meshes
    mMeshShader->SetActive();
    mMeshShader->SetMatrixUniform("uViewProj", view * proj);
    mMeshShader->SetMatrixUniform("uDepthVP", mDepthShadowView * mDepthShadowProjection * mDepthBiasScreen);
    mDepthShadowTexture->SetActive(1);
    mMeshShader->SetMatrixUniform("uDepthVP2", mDepthShadowView * mDepthShadowProjection2 * mDepthBiasScreen);
    mDepthShadowTexture2->SetActive(2);

    if (lit)
    {
        SetLightUniforms(mMeshShader, view);
    }
    for (auto mc : mMeshComps)
    {
        if (mc->GetVisible())
        {
            mc->Draw(mMeshShader);
        }
    }

    // Draw skeletal meshes
    mSkinnedShader->SetActive();
    mSkinnedShader->SetMatrixUniform("uViewProj", view * proj);
    mSkinnedShader->SetMatrixUniform("uDepthVP", mDepthShadowView * mDepthShadowProjection * mDepthBiasScreen);
    mDepthShadowTexture->SetActive(1);
    mMeshShader->SetMatrixUniform("uDepthVP2", mDepthShadowView * mDepthShadowProjection2 * mDepthBiasScreen);
    mDepthShadowTexture2->SetActive(2);

    // Skeletal mesh用ライティング情報セット
    if (lit)
    {
        SetLightUniforms(mSkinnedShader, view);
    }

    // Draw skeletal meshes
    for (auto sk : mSkeletalMeshes)
    {
        if (sk->GetVisible())
        {
            sk->Draw(mSkinnedShader);
        }
    }

    // Effekseer描画
    mGame->GetEffectSystem()->SetProjectionMatrix(proj);
    mGame->GetEffectSystem()->SetCameraMatrix(view);
    mGame->GetEffectSystem()->Draw();
}

/**
 * @brief ミラーターゲット作成
 * @return 成功ならtrue
 */
bool Renderer::CreateMirrorTarget()
{
    int width = static_cast<int>(mScreenWidth) / 4;
    int height = static_cast<int>(mScreenHeight) / 4;

    glGenFramebuffers(1, &mMirrorBuffer);
    glBindFramebuffer(GL_FRAMEBUFFER, mMirrorBuffer);

    mMirrorTexture = new Texture();
    mMirrorTexture->CreateForRendering(width, height, GL_RGB);

    GLuint depthBuffer;
    glGenRenderbuffers(1, &depthBuffer);
    glBindRenderbuffer(GL_RENDERBUFFER, depthBuffer);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, width, height);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, depthBuffer);

    glFramebufferTexture(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, mMirrorTexture->GetTextureID(), 0);

    GLenum drawBuffers[] = { GL_COLOR_ATTACHMENT0 };
    glDrawBuffers(1, drawBuffers);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
        glDeleteFramebuffers(1, &mMirrorBuffer);
        mMirrorTexture->Unload();
        delete mMirrorTexture;
        mMirrorTexture = nullptr;
        return false;
    }
    return true;
}

/**
 * @brief デプスシャドウ作成
 * @return 成功ならtrue
 */
bool Renderer::CreateDepthShadow()
{
    // 高解像度深度シャドウマップ作成
    {
        int width = 512 * 2;
        int height = 512 * 2;

        glGenFramebuffers(1, &mDepthShadowBuffer);
        glBindFramebuffer(GL_FRAMEBUFFER, mDepthShadowBuffer);

        mDepthShadowTexture = new Texture();
        mDepthShadowTexture->CreateForDepthShadowRendering(width, height, GL_DEPTH_COMPONENT16);

        GLuint depthBuffer;
        glGenRenderbuffers(1, &depthBuffer);
        glBindRenderbuffer(GL_RENDERBUFFER, depthBuffer);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, width, height);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, depthBuffer);

        glFramebufferTexture(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, mDepthShadowTexture->GetTextureID(), 0);

        glDrawBuffer(GL_NONE);

        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        {
            glDeleteFramebuffers(1, &mDepthShadowBuffer);
            mDepthShadowTexture->Unload();
            delete mDepthShadowTexture;
            mDepthShadowTexture = nullptr;
            return false;
        }
    }

    // 低解像度深度シャドウマップ2作成
    {
        int width = 512 * 2;
        int height = 512 * 2;

        glGenFramebuffers(1, &mDepthShadowBuffer2);
        glBindFramebuffer(GL_FRAMEBUFFER, mDepthShadowBuffer2);

        mDepthShadowTexture2 = new Texture();
        mDepthShadowTexture2->CreateForDepthShadowRendering(width, height, GL_DEPTH_COMPONENT16);

        GLuint depthBuffer;
        glGenRenderbuffers(1, &depthBuffer);
        glBindRenderbuffer(GL_RENDERBUFFER, depthBuffer);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, width, height);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, depthBuffer);

        glFramebufferTexture(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, mDepthShadowTexture2->GetTextureID(), 0);

        glDrawBuffer(GL_NONE);

        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        {
            glDeleteFramebuffers(1, &mDepthShadowBuffer2);
            mDepthShadowTexture2->Unload();
            delete mDepthShadowTexture2;
            mDepthShadowTexture2 = nullptr;
            return false;
        }
    }

    return true;
}

/**
 * @brief Gバッファから描画
 */
void Renderer::DrawFromGBuffer()
{
    glDisable(GL_DEPTH_TEST);
    mGGlobalShader->SetActive();
    mSpriteVerts->SetActive();
    mGBuffer->SetTexturesActive();
    SetLightUniforms(mGGlobalShader, mView);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);

    if (mPointLightMesh) {
        glBindFramebuffer(GL_READ_FRAMEBUFFER, mGBuffer->GetBufferID());
        int width = static_cast<int>(mScreenWidth);
        int height = static_cast<int>(mScreenHeight);
        glBlitFramebuffer(0, 0, width, height,
            0, 0, width, height,
            GL_DEPTH_BUFFER_BIT, GL_NEAREST);

        glEnable(GL_DEPTH_TEST);
        glDepthMask(GL_FALSE);

        mGPointLightShader->SetActive();
        mPointLightMesh->GetVertexArray()->SetActive();
        mGPointLightShader->SetMatrixUniform("uViewProj", mView * mProjection);
        mGBuffer->SetTexturesActive();

        glEnable(GL_BLEND);
        glBlendFunc(GL_ONE, GL_ONE);

        for (PointLightComponent* p : mPointLights)
        {
            p->Draw(mGPointLightShader, mPointLightMesh);
        }
    }
}

/**
 * @brief シェーダーのロード
 * @return 成功ならtrue
 */
bool Renderer::LoadShaders()
{
    // スプライトシェーダーのロード
    mSpriteShader = new Shader();
    if (!mSpriteShader->Load("Shaders/Sprite.vert", "Shaders/Sprite.frag"))
    {
        return false;
    }

    // スプライトシェーダーのアクティブ化とビュー投影行列の設定
    mSpriteShader->SetActive();
    Matrix4 spriteViewProj = Matrix4::CreateSimpleViewProj(mScreenWidth, mScreenHeight);
    mSpriteShader->SetMatrixUniform("uViewProj", spriteViewProj);

    // デプスシャドウシェーダーのロード
    mDepthShadowShader = new Shader();
    if (!mDepthShadowShader->Load("Shaders/DepthShadow.vert", "Shaders/DepthShadow.frag"))
    {
        return false;
    }
    mDepthShadowShader->SetActive();
    mDepthShadowView = Matrix4::CreateLookAt(mDepthShadowEye + mDirLight.mDirection * (-256.f), mDepthShadowEye + mDirLight.mDirection, Vector3::UnitZ);
    mDepthShadowProjection = Matrix4::CreateOrtho(1024 * 2, 1024 * 2, 0, 1024*2);
    mDepthBiasScreen = Matrix4::CreateTranslation(Vector3(0.5f, 0.5f, 0.5f));
    mDepthBiasScreen.mat[0][0] = 0.5f;
    mDepthBiasScreen.mat[1][1] = 0.5f;
    mDepthBiasScreen.mat[2][2] = 0.5f;

    // デプスシャドウスキン付きシェーダーのロード
    mDepthShadowSkinnedShader = new Shader();
    if (!mDepthShadowSkinnedShader->Load("Shaders/DepthShadowSkinned.vert", "Shaders/DepthShadow.frag"))
    {
        return false;
    }
    mDepthShadowSkinnedShader->SetActive();

    // 低解像度深度シャドウマップ用投影行列の設定
    mDepthShadowProjection2 = Matrix4::CreateOrtho(1024 * 12, 1024 * 12, 0, 1024 * 12);
    
    mMeshShader = new Shader();
    if (!mMeshShader->Load("Shaders/Phong.vert", "Shaders/GBufferWrite.frag"))
    {
        return false;
    }
    mMeshShader->SetActive();
    mMeshShader->SetIntUniform("uTexture", 0);
    mMeshShader->SetIntUniform("uShadowMap", 1);
    mMeshShader->SetIntUniform("uShadowMap2", 2);
    mView = Matrix4::CreateLookAt(Vector3::Zero, Vector3::UnitX, Vector3::UnitZ);
    mProjection = Matrix4::CreatePerspectiveFOV(Math::ToRadians(mFov), mScreenWidth, mScreenHeight, 10.0f, 10000.0f);

    mSkinnedShader = new Shader();
    if (!mSkinnedShader->Load("Shaders/Skinned.vert", "Shaders/GBufferWrite.frag"))
    {
        return false;
    }
    mSkinnedShader->SetActive();
    mSkinnedShader->SetIntUniform("uTexture", 0);
    mSkinnedShader->SetIntUniform("uShadowMap", 1);
    mSkinnedShader->SetIntUniform("uShadowMap2", 2);

    mGGlobalShader = new Shader();
    if (!mGGlobalShader->Load("Shaders/GBufferGlobal.vert", "Shaders/GBufferGlobal.frag"))
    {
        return false;
    }
    mGGlobalShader->SetActive();
    mGGlobalShader->SetIntUniform("uGDiffuse", 0);
    mGGlobalShader->SetIntUniform("uGNormal", 1);
    mGGlobalShader->SetIntUniform("uGWorldPos", 2);
    mGGlobalShader->SetMatrixUniform("uViewProj", spriteViewProj);
    Matrix4 gbufferWorld = Matrix4::CreateScale(mScreenWidth, -mScreenHeight, 1.0f);
    mGGlobalShader->SetMatrixUniform("uWorldTransform", gbufferWorld);

    mGPointLightShader = new Shader();
    if (!mGPointLightShader->Load("Shaders/BasicMesh.vert", "Shaders/GBufferPointLight.frag"))
    {
        return false;
    }
    mGPointLightShader->SetActive();
    mGPointLightShader->SetIntUniform("uGDiffuse", 0);
    mGPointLightShader->SetIntUniform("uGNormal", 1);
    mGPointLightShader->SetIntUniform("uGWorldPos", 2);
    mGPointLightShader->SetVector2Uniform("uScreenDimensions", Vector2(mScreenWidth, mScreenHeight));

    return true;
}

void Renderer::CreateSpriteVerts()
{
    float vertices[] = {
        -0.5f, 0.5f, 0.f, 0.f, 0.f, 0.0f, 0.f, 0.f, // top left
        0.5f, 0.5f, 0.f, 0.f, 0.f, 0.0f, 1.f, 0.f, // top right
        0.5f,-0.5f, 0.f, 0.f, 0.f, 0.0f, 1.f, 1.f, // bottom right
        -0.5f,-0.5f, 0.f, 0.f, 0.f, 0.0f, 0.f, 1.f  // bottom left
    };

    unsigned int indices[] = {
        0, 1, 2,
        2, 3, 0
    };

    mSpriteVerts = new VertexArray(vertices, 4, VertexArray::PosNormTex, indices, 6);
}

void Renderer::SetLightUniforms(Shader* shader, const Matrix4& view)
{
    // Camera position is from inverted view
    Matrix4 invView = view;
    invView.Invert();
    shader->SetVectorUniform("uCameraPos", invView.GetTranslation());
    // Ambient light
    shader->SetVectorUniform("uAmbientLight", mAmbientLight);
    // Directional light
    shader->SetVectorUniform("uDirLight.mDirection",
        mDirLight.mDirection);
    shader->SetVectorUniform("uDirLight.mDiffuseColor",
        mDirLight.mDiffuseColor);
    shader->SetVectorUniform("uDirLight.mSpecColor",
        mDirLight.mSpecColor);
}

Vector3 Renderer::Unproject(const Vector3& screenPoint) const
{
    // Convert screenPoint to device coordinates (between -1 and +1)
    Vector3 deviceCoord = screenPoint;
    deviceCoord.x /= (mScreenWidth) * 0.5f;
    deviceCoord.y /= (mScreenHeight) * 0.5f;

    // Transform vector by unprojection matrix
    Matrix4 unprojection = mView * mProjection;
    unprojection.Invert();
    return Vector3::TransformWithPerspDiv(deviceCoord, unprojection);
}

void Renderer::GetScreenDirection(Vector3& outStart, Vector3& outDir) const
{
    // Get start point (in center of screen on near plane)
    Vector3 screenPoint(0.0f, 0.0f, 0.0f);
    outStart = Unproject(screenPoint);
    // Get end point (in center of screen, between near and far)
    screenPoint.z = 0.9f;
    Vector3 end = Unproject(screenPoint);
    // Get direction vector
    outDir = end - outStart;
    outDir.Normalize();
}

Texture* Renderer::GetMirrorTexture()
{
    return mMirrorTexture;
}

GBuffer* Renderer::GetGBuffer()
{
    return mGBuffer;
}

Texture* Renderer::GetDepthShadowTexture()
{
    return mDepthShadowTexture;
}

Texture* Renderer::GetDepthShadowTexture2()
{
    return mDepthShadowTexture2;
}