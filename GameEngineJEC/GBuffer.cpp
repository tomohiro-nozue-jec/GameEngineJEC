// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "GBuffer.h"
#include <GL/glew.h>
#include "Texture.h"

/**
 * @brief GBufferのコンストラクタ
 *        フレームバッファIDを0で初期化
 */
GBuffer::GBuffer()
    : mBufferID(0)
{
}

/**
 * @brief GBufferのデストラクタ
 */
GBuffer::~GBuffer()
{
}

/**
 * @brief Gバッファを作成する
 * @param width バッファの幅
 * @param height バッファの高さ
 * @return 作成に成功した場合true
 */
bool GBuffer::Create(int width, int height)
{
    // フレームバッファオブジェクトの生成
    glGenFramebuffers(1, &mBufferID);
    glBindFramebuffer(GL_FRAMEBUFFER, mBufferID);

    // デプスバッファの追加
    GLuint depthBuffer;
    glGenRenderbuffers(1, &depthBuffer);
    glBindRenderbuffer(GL_RENDERBUFFER, depthBuffer);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, width, height);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, depthBuffer);

    // Gバッファ用の各種テクスチャ生成
    for (int i = 0; i < NUM_GBUFFER_TEXTURES; i++)
    {
        Texture* tex = new Texture();
        // 32bit float × 3成分のテクスチャ
        tex->CreateForRendering(width, height, GL_RGB32F);
        mTextures.emplace_back(tex);
        // カラー出力にアタッチ
        glFramebufferTexture(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0 + i, tex->GetTextureID(), 0);
    }

    // カラーアタッチメントのリスト作成
    std::vector<GLenum> attachments;
    for (int i = 0; i < NUM_GBUFFER_TEXTURES; i++)
    {
        attachments.emplace_back(GL_COLOR_ATTACHMENT0 + i);
    }

    // 描画先バッファの設定
    glDrawBuffers(static_cast<GLsizei>(attachments.size()), attachments.data());

    // フレームバッファの完全性チェック
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
        Destroy();
        return false;
    }

    return true;
}

/**
 * @brief Gバッファの破棄
 */
void GBuffer::Destroy()
{
    glDeleteFramebuffers(1, &mBufferID);
    for (Texture* t : mTextures)
    {
        t->Unload();
        delete t;
    }
    mTextures.clear();
}

/**
 * @brief 指定タイプのGバッファテクスチャを取得
 * @param type テクスチャタイプ
 * @return テクスチャポインタ（存在しない場合nullptr)
 */
Texture* GBuffer::GetTexture(Type type)
{
    if (mTextures.size() > 0)
    {
        return mTextures[type];
    }
    else
    {
        return nullptr;
    }
}

/**
 * @brief 全Gバッファテクスチャをアクティブ化
 */
void GBuffer::SetTexturesActive()
{
    for (int i = 0; i < NUM_GBUFFER_TEXTURES; i++)
    {
        mTextures[i]->SetActive(i);
    }
}
