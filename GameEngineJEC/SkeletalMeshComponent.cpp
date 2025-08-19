// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "SkeletalMeshComponent.h"
#include "Shader.h"
#include "Mesh.h"
#include "Actor.h"
#include "Game.h"
#include "Renderer.h"
#include "Texture.h"
#include "VertexArray.h"
#include "Animation.h"
#include "Skeleton.h"

/**
 * @brief スケルタルメッシュコンポーネントのコンストラクタ
 */
SkeletalMeshComponent::SkeletalMeshComponent(Actor* owner, int updateOrder, SceneComponent* parent)
    : MeshComponent(owner, updateOrder, parent)
    , mSkeleton(nullptr)
    , mAnimation(nullptr)
    , mAnimPlayRate(0.f)
    , mAnimTime(0.f)
    , mIsLoop(true)
{
    mIsSkeletal = true;
}

/**
 * @brief メッシュ描画
 */
void SkeletalMeshComponent::Draw(Shader* shader)
{
    if (mMesh)
    {
        shader->SetMatrixUniform("uWorldTransform", mWorldTransform);
        shader->SetMatrixUniforms("uMatrixPalette", &mPalette.mEntry[0], MAX_SKELETON_BONES);
        shader->SetFloatUniform("uSpecPower", mMesh->GetSpecPower());
        Texture* t = mMesh->GetTexture(mTextureIndex);
        if (t)
        {
            t->SetActive();
        }
        VertexArray* va = mMesh->GetVertexArray();
        va->SetActive();
        glDrawElements(GL_TRIANGLES, va->GetNumIndices(), GL_UNSIGNED_INT, nullptr);
    }
}

/**
 * @brief 更新処理
 */
void SkeletalMeshComponent::Update(float deltaTime)
{
    if (mAnimation && mSkeleton)
    {
        mAnimTime += deltaTime * mAnimPlayRate;
        if (mIsLoop)
        {
            while (mAnimTime > mAnimation->GetDuration())
            {
                mAnimTime -= mAnimation->GetDuration();
            }
        }
        else
        {
            if (mAnimTime > mAnimation->GetDuration())
                mAnimTime = mAnimation->GetDuration();
        }
        ComputeMatrixPalette();
    }
}

/**
 * @brief アニメーション再生
 */
float SkeletalMeshComponent::PlayAnimation(const Animation* anim, float playRate)
{
    mAnimation = anim;
    mAnimTime = 0.0f;
    mAnimPlayRate = playRate;

    if (!mAnimation) { return 0.0f; }

    ComputeMatrixPalette();

    return mAnimation->GetDuration();
}

/**
 * @brief マトリクスパレット計算
 */
void SkeletalMeshComponent::ComputeMatrixPalette()
{
    const std::vector<Matrix4>& globalInvBindPoses = mSkeleton->GetGlobalInvBindPoses();
    std::vector<Matrix4> currentPoses;
    mAnimation->GetGlobalPoseAtTime(currentPoses, mSkeleton, mAnimTime);

    for (size_t i = 0; i < mSkeleton->GetNumBones(); i++)
    {
        mPalette.mEntry[i] = globalInvBindPoses[i] * currentPoses[i];
    }
}
