// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include <GL/glew.h>
#include <string>
#include "JecMath.h"

/**
 * @brief シェーダ管理クラス
 */
class Shader
{
public:
    /**
     * @brief コンストラクタ
     */
    Shader();

    /**
     * @brief デストラクタ
     */
    ~Shader();

    /**
     * @brief シェーダのロード
     * @param vertName 頂点シェーダファイル名
     * @param fragName フラグメントシェーダファイル名
     * @return 成功時true
     */
    bool Load(const std::string& vertName, const std::string& fragName);

    /**
     * @brief シェーダのアンロード
     */
    void Unload();

    /**
     * @brief このシェーダをアクティブにする
     */
    void SetActive();

    /**
     * @brief 行列ユニフォームを設定
     * @param name ユニフォーム名
     * @param matrix 行列
     */
    void SetMatrixUniform(const char* name, const Matrix4& matrix);

    /**
     * @brief 行列配列ユニフォームを設定
     * @param name ユニフォーム名
     * @param matrices 行列配列
     * @param count 行列数
     */
    void SetMatrixUniforms(const char* name, Matrix4* matrices, unsigned count);

    /**
     * @brief ベクトルユニフォームを設定
     * @param name ユニフォーム名
     * @param vector ベクトル
     */
    void SetVectorUniform(const char* name, const Vector3& vector);

    /**
     * @brief 2次元ベクトルユニフォームを設定
     * @param name ユニフォーム名
     * @param vector ベクトル
     */
    void SetVector2Uniform(const char* name, const Vector2& vector);

    /**
     * @brief floatユニフォームを設定
     * @param name ユニフォーム名
     * @param value 値
     */
    void SetFloatUniform(const char* name, float value);

    /**
     * @brief intユニフォームを設定
     * @param name ユニフォーム名
     * @param value 値
     */
    void SetIntUniform(const char* name, int value);

private:
    /**
     * @brief シェーダのコンパイル
     * @param fileName ファイル名
     * @param shaderType シェーダタイプ
     * @param outShader 出力シェーダID
     * @return 成功時true
     */
    bool CompileShader(const std::string& fileName, GLenum shaderType, GLuint& outShader);

    /**
     * @brief シェーダのコンパイル成否
     * @param shader シェーダID
     * @return 成功時true
     */
    bool IsCompiled(GLuint shader);

    /**
     * @brief プログラムのリンク成否
     * @return 成功時true
     */
    bool IsValidProgram();

    /**
     * @brief 頂点シェーダID
     */
    GLuint mVertexShader{0};
    /**
     * @brief フラグメントシェーダID
     */
    GLuint mFragShader{0};
    /**
     * @brief シェーダプログラムID
     */
    GLuint mShaderProgram{0};
};
