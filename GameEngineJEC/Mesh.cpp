// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
//
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "Mesh.h"
#include "Renderer.h"
#include "Texture.h"
#include "VertexArray.h"
#include <fstream>
#include <sstream>
#include <rapidjson/document.h>
#include <SDL/SDL_log.h>
#include "JecMath.h"
#include <algorithm>
#include <array>

/**
 * @brief 軸平行境界ボックス（AABB）
 */
AABB::AABB(const Vector3& min, const Vector3& max)
    : mMin(min)
    , mMax(max)
{
}

/**
 * @brief 指定点でAABBの最小・最大値を更新
 * @param point 比較点
 */
void AABB::UpdateMinMax(const Vector3& point)
{
    mMin.x = Math::Min(mMin.x, point.x);
    mMin.y = Math::Min(mMin.y, point.y);
    mMin.z = Math::Min(mMin.z, point.z);

    mMax.x = Math::Max(mMax.x, point.x);
    mMax.y = Math::Max(mMax.y, point.y);
    mMax.z = Math::Max(mMax.z, point.z);
}

namespace
{
    union Vertex
    {
        float f;
        uint8_t b[4];
    };
}

/**
 * @brief Meshクラスのコンストラクタ
 */
Mesh::Mesh()
    : mBox(Vector3::Infinity, Vector3::NegInfinity)
    , mVertexArray(nullptr)
    , mRadius(0.0f)
    , mSpecPower(100.0f)
{
}

/**
 * @brief Meshクラスのデストラクタ
 */
Mesh::~Mesh()
{
    Unload();
}

/**
 * @brief メッシュデータのロード
 * @param fileName ファイル名
 * @param renderer レンダラー
 * @return 成功時true
 */
bool Mesh::Load(const std::string& fileName, Renderer* renderer)
{
    std::ifstream file(fileName);
    if (!file.is_open())
    {
        SDL_Log("File not found: Mesh %s", fileName.c_str());
        return false;
    }

    std::stringstream fileStream;
    fileStream << file.rdbuf();
    std::string contents = fileStream.str();
    rapidjson::StringStream jsonStr(contents.c_str());
    rapidjson::Document doc;
    doc.ParseStream(jsonStr);

    if (!doc.IsObject())
    {
        SDL_Log("Mesh %s is not valid json", fileName.c_str());
        return false;
    }

    int ver = doc["version"].GetInt();
    if (ver != 1)
    {
        SDL_Log("Mesh %s not version 1", fileName.c_str());
        return false;
    }

    mShaderName = doc["shader"].GetString();

    VertexArray::Layout layout = VertexArray::PosNormTex;
    size_t vertSize = 8;
    std::string vertexFormat = doc["vertexformat"].GetString();
    if (vertexFormat == "PosNormSkinTex")
    {
        layout = VertexArray::PosNormSkinTex;
        vertSize = 10;
    }

    // テクスチャロード
    const auto& textures = doc["textures"];
    if (!textures.IsArray() || textures.Size() < 1)
    {
        SDL_Log("Mesh %s has no textures, there should be at least one", fileName.c_str());
        return false;
    }

    mSpecPower = static_cast<float>(doc["specularPower"].GetDouble());

    for (rapidjson::SizeType i = 0; i < textures.Size(); i++)
    {
        std::string texName = textures[i].GetString();
        Texture* t = renderer->GetTexture(texName);
        if (!t)
        {
            t = renderer->GetTexture("Assets/Default.png");
        }
        mTextures.emplace_back(t);
    }

    // 頂点データロード
    const auto& vertsJson = doc["vertices"];
    if (!vertsJson.IsArray() || vertsJson.Size() < 1)
    {
        SDL_Log("Mesh %s has no vertices", fileName.c_str());
        return false;
    }

    std::vector<Vertex> vertices;
    vertices.reserve(vertsJson.Size() * vertSize);
    mRadius = 0.0f;
    for (rapidjson::SizeType i = 0; i < vertsJson.Size(); i++)
    {
        const auto& vert = vertsJson[i];
        if (!vert.IsArray())
        {
            SDL_Log("Unexpected vertex format for %s", fileName.c_str());
            return false;
        }

        Vector3 pos((float)vert[0].GetDouble(), (float)vert[1].GetDouble(), (float)vert[2].GetDouble());
        mRadius = Math::Max(mRadius, pos.LengthSq());
        mBox.UpdateMinMax(pos);

        if (layout == VertexArray::PosNormTex)
        {
            Vertex v;
            for (rapidjson::SizeType j = 0; j < vert.Size(); j++)
            {
                v.f = static_cast<float>(vert[j].GetDouble());
                vertices.emplace_back(v);
            }
        }
        else
        {
            Vertex v;
            for (rapidjson::SizeType j = 0; j < 6; j++)
            {
                v.f = static_cast<float>(vert[j].GetDouble());
                vertices.emplace_back(v);
            }
            for (rapidjson::SizeType j = 6; j < 14; j += 4)
            {
                v.b[0] = vert[j].GetUint();
                v.b[1] = vert[j + 1].GetUint();
                v.b[2] = vert[j + 2].GetUint();
                v.b[3] = vert[j + 3].GetUint();
                vertices.emplace_back(v);
            }
            for (rapidjson::SizeType j = 14; j < vert.Size(); j++)
            {
                v.f = (float)vert[j].GetDouble();
                vertices.emplace_back(v);
            }
        }
    }
    mRadius = Math::Sqrt(mRadius);

    // インデックスデータロード
    const auto& indJson = doc["indices"];
    if (!indJson.IsArray() || indJson.Size() < 1)
    {
        SDL_Log("Mesh %s has no indices", fileName.c_str());
        return false;
    }

    std::vector<unsigned int> indices;
    indices.reserve(indJson.Size() * 3);
    for (rapidjson::SizeType i = 0; i < indJson.Size(); i++)
    {
        const auto& ind = indJson[i];
        if (!ind.IsArray() || ind.Size() != 3)
        {
            SDL_Log("Invalid indices for %s", fileName.c_str());
            return false;
        }

        indices.emplace_back(ind[0].GetUint());
        indices.emplace_back(ind[1].GetUint());
        indices.emplace_back(ind[2].GetUint());
    }

    mVertexArray = new VertexArray(vertices.data(), static_cast<unsigned>(vertices.size()) / vertSize,
        layout, indices.data(), static_cast<unsigned>(indices.size()));
    return true;
}

/**
 * @brief メッシュデータのアンロード
 */
void Mesh::Unload()
{
    delete mVertexArray;
    mVertexArray = nullptr;
}

/**
 * @brief 指定インデックスのテクスチャ取得
 * @param index インデックス
 * @return Texture* またはnullptr
 */
Texture* Mesh::GetTexture(size_t index)
{
    if (index < mTextures.size())
    {
        return mTextures[index];
    }
    else
    {
        return nullptr;
    }
}
