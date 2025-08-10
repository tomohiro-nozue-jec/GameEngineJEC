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

#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <SDL/SDL.h>
#include "JecMath.h"

/**
 * @brief 平行光源の情報
 */
struct DirectionalLight
{
    /**
     * @brief 光の方向
     */
    Vector3 mDirection;
    /**
     * @brief 拡散光の色
     */
    Vector3 mDiffuseColor;
    /**
     * @brief 鏡面光の色
     */
    Vector3 mSpecColor;
};

/**
 * @brief レンダリング全般を管理するクラス
 */
class Renderer
{
public:
    /**
     * @brief コンストラクタ
     * @param game ゲームインスタンス
     */
    Renderer(class Game* game);

    /**
     * @brief デストラクタ
     */
    ~Renderer();

    /**
     * @brief レンダラーの初期化
     * @param screenWidth 画面幅
     * @param screenHeight 画面高さ
     * @param fov 視野角
     * @return 初期化成功ならtrue
     */
    bool Initialize(float screenWidth, float screenHeight, float fov = 60.f);

    /**
     * @brief レンダラーの終了処理
     */
    void Shutdown();

    /**
     * @brief 全データのアンロード
     */
    void UnloadData();

    /**
     * @brief 指定テクスチャのアンロード
     * @param fileName ファイル名
     */
    void UnloadTextureData(const std::string& fileName);

    /**
     * @brief 指定メッシュのアンロード
     * @param fileName ファイル名
     */
    void UnloadMeshData(const std::string& fileName);

    /**
     * @brief 描画処理
     */
    void Draw();

    /**
     * @brief スプライトを追加
     * @param sprite 追加するスプライト
     */
    void AddSprite(class SpriteComponent* sprite);

    /**
     * @brief スプライトを削除
     * @param sprite 削除するスプライト
     */
    void RemoveSprite(class SpriteComponent* sprite);

    /**
     * @brief メッシュコンポーネントを追加
     * @param mesh 追加するメッシュ
     */
    void AddMeshComp(class MeshComponent* mesh);

    /**
     * @brief メッシュコンポーネントを削除
     * @param mesh 削除するメッシュ
     */
    void RemoveMeshComp(class MeshComponent* mesh);

    /**
     * @brief 点光源を追加
     * @param light 追加する点光源
     */
    void AddPointLight(class PointLightComponent* light);

    /**
     * @brief 点光源を削除
     * @param light 削除する点光源
     */
    void RemovePointLight(class PointLightComponent* light);

    /**
     * @brief テクスチャ取得
     * @param fileName ファイル名
     * @return テクスチャポインタ
     */
    class Texture* GetTexture(const std::string& fileName);

    /**
     * @brief メッシュ取得
     * @param fileName ファイル名
     * @return メッシュポインタ
     */
    class Mesh* GetMesh(const std::string& fileName);

    /**
     * @brief ビュー行列を設定
     * @param view ビュー行列
     */
    void SetViewMatrix(const Matrix4& view) { mView = view; }

    /**
     * @brief デプスシャドウ用視点を設定
     * @param eye 視点
     */
    void SetDepthShadowEye(const Vector3& eye) { mDepthShadowEye = eye; }

    /**
     * @brief 環境光を設定
     * @param ambient 環境光
     */
    void SetAmbientLight(const Vector3& ambient) { mAmbientLight = ambient; }

    /**
     * @brief 平行光源情報を取得
     * @return 平行光源
     */
    DirectionalLight& GetDirectionalLight() { return mDirLight; }

    /**
     * @brief スクリーン座標をワールド座標に変換
     * @param screenPoint スクリーン座標
     * @return ワールド座標
     */
    Vector3 Unproject(const Vector3& screenPoint) const;

    /**
     * @brief スクリーンベクトルの始点と方向を取得
     * @param outStart 始点
     * @param outDir 方向
     */
    void GetScreenDirection(Vector3& outStart, Vector3& outDir) const;

    /**
     * @brief 画面幅を取得
     * @return 画面幅
     */
    float GetScreenWidth() const { return mScreenWidth; }

    /**
     * @brief 画面高さを取得
     * @return 画面高さ
     */
    float GetScreenHeight() const { return mScreenHeight; }

    /**
     * @brief ミラー用ビュー行列を設定
     * @param view ビュー行列
     */
    void SetMirrorView(const Matrix4& view) { mMirrorView = view; }

    /**
     * @brief ミラーテクスチャ取得
     * @return ミラーテクスチャ
     */
    class Texture* GetMirrorTexture();

    /**
     * @brief Gバッファ取得
     * @return Gバッファ
     */
    class GBuffer* GetGBuffer();

    /**
     * @brief デプスシャドウテクスチャ取得
     * @return デプスシャドウテクスチャ
     */
    class Texture* GetDepthShadowTexture();

    /**
     * @brief デプスシャドウテクスチャ2取得
     * @return デプスシャドウテクスチャ2
     */
    class Texture* GetDepthShadowTexture2();

    /**
     * @brief デプスシャドウ有効フラグ設定
     * @param isDepthShadow 有効/無効
     */
    void SetIsDepthShadow(bool isDepthShadow) { mIsDepthShadow = isDepthShadow; }

private:
    /**
     * @brief 3Dシーン描画
     * @param framebuffer フレームバッファ
     * @param view ビュー行列
     * @param proj プロジェクション行列
     * @param viewPortScale ビューポートスケール
     * @param lit ライティング有効
     */
    void Draw3DScene(unsigned int framebuffer, const Matrix4& view, const Matrix4& proj,
        float viewPortScale = 1.0f, bool lit = true);

    /**
     * @brief ミラーターゲット作成
     * @return 成功ならtrue
     */
    bool CreateMirrorTarget();

    /**
     * @brief デプスシャドウ作成
     * @return 成功ならtrue
     */
    bool CreateDepthShadow();

    /**
     * @brief Gバッファから描画
     */
    void DrawFromGBuffer();

    /**
     * @brief シェーダーのロード
     * @return 成功ならtrue
     */
    bool LoadShaders();

    /**
     * @brief スプライト用頂点配列作成
     */
    void CreateSpriteVerts();

    /**
     * @brief ライト情報をシェーダーに設定
     * @param shader シェーダー
     * @param view ビュー行列
     */
    void SetLightUniforms(class Shader* shader, const Matrix4& view);

    /**
     * @brief 読み込まれたテクスチャのマップ
     */
    std::unordered_map<std::string, class Texture*> mTextures;

    /**
     * @brief 読み込まれたメッシュのマップ
     */
    std::unordered_map<std::string, class Mesh*> mMeshes;

    /**
     * @brief 描画対象スプライト一覧
     */
    std::vector<class SpriteComponent*> mSprites;

    /**
     * @brief 描画対象メッシュコンポーネント一覧
     */
    std::vector<class MeshComponent*> mMeshComps;

    /**
     * @brief 描画対象スケルタルメッシュ一覧
     */
    std::vector<class SkeletalMeshComponent*> mSkeletalMeshes;

    /**
     * @brief ゲームインスタンス
     */
    class Game* mGame;

    /**
     * @brief スプライト用シェーダー
     */
    class Shader* mSpriteShader;

    /**
     * @brief スプライト用頂点配列
     */
    class VertexArray* mSpriteVerts;

    /**
     * @brief メッシュ用シェーダー
     */
    class Shader* mMeshShader;

    /**
     * @brief スキンメッシュ用シェーダー
     */
    class Shader* mSkinnedShader;

    /**
     * @brief ビュー行列
     */
    Matrix4 mView;

    /**
     * @brief プロジェクション行列
     */
    Matrix4 mProjection;

    /**
     * @brief 環境光
     */
    Vector3 mAmbientLight;

    /**
     * @brief 平行光源
     */
    DirectionalLight mDirLight;

    /**
     * @brief SDLウィンドウ
     */
    SDL_Window* mWindow;

    /**
     * @brief OpenGLコンテキスト
     */
    SDL_GLContext mContext;

    /**
     * @brief 画面幅
     */
    float mScreenWidth;

    /**
     * @brief 画面高さ
     */
    float mScreenHeight;

    /**
     * @brief 視野角
     */
    float mFov;

    /**
     * @brief ミラーバッファ
     */
    unsigned int mMirrorBuffer;

    /**
     * @brief ミラーテクスチャ
     */
    class Texture* mMirrorTexture;

    /**
     * @brief ミラー用ビュー行列
     */
    Matrix4 mMirrorView;

    /**
     * @brief Gバッファ
     */
    class GBuffer* mGBuffer;

    /**
     * @brief Gバッファ用グローバルシェーダー
     */
    class Shader* mGGlobalShader;

    /**
     * @brief Gバッファ用点光源シェーダー
     */
    class Shader* mGPointLightShader;

    /**
     * @brief 点光源コンポーネント一覧
     */
    std::vector<class PointLightComponent*> mPointLights;

    /**
     * @brief 点光源用メッシュ
     */
    class Mesh* mPointLightMesh;

    /**
     * @brief デプスシャドウ有効フラグ
     */
    bool mIsDepthShadow;

    /**
     * @brief デプスシャドウ用シェーダー
     */
    class Shader* mDepthShadowShader;

    /**
     * @brief デプスシャドウ用スキンシェーダー
     */
    class Shader* mDepthShadowSkinnedShader;

    /**
     * @brief デプスバイアススクリーン行列
     */
    Matrix4 mDepthBiasScreen;

    /**
     * @brief デプスシャドウバッファ
     */
    unsigned int mDepthShadowBuffer;

    /**
     * @brief デプスシャドウテクスチャ
     */
    class Texture* mDepthShadowTexture;

    /**
     * @brief デプスシャドウ用視点
     */
    Vector3 mDepthShadowEye;

    /**
     * @brief デプスシャドウ用ビュー行列
     */
    Matrix4 mDepthShadowView;

    /**
     * @brief デプスシャドウ用プロジェクション行列
     */
    Matrix4 mDepthShadowProjection;

    /**
     * @brief デプスシャドウバッファ2
     */
    unsigned int mDepthShadowBuffer2;

    /**
     * @brief デプスシャドウテクスチャ2
     */
    class Texture* mDepthShadowTexture2;

    /**
     * @brief デプスシャドウ用プロジェクション行列2
     */
    Matrix4 mDepthShadowProjection2;
};
