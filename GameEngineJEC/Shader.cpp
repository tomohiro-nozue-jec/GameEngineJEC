// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "Shader.h"
#include "Texture.h"
#include <SDL/SDL.h>
#include <fstream>
#include <sstream>

/**
 * @file Shader.cpp
 * @brief シェーダ管理クラスの実装
 */

/**
 * @brief Shaderのコンストラクタ
 */
Shader::Shader()
	: mShaderProgram(0)
	, mVertexShader(0)
	, mFragShader(0)
{
}

/**
 * @brief Shaderのデストラクタ
 */
Shader::~Shader()
{
}

/**
 * @brief シェーダのロード
 * @param vertName 頂点シェーダファイル名
 * @param fragName フラグメントシェーダファイル名
 * @return 成功時true
 */
bool Shader::Load(const std::string& vertName, const std::string& fragName)
{
	if (!CompileShader(vertName, GL_VERTEX_SHADER, mVertexShader) ||
		!CompileShader(fragName, GL_FRAGMENT_SHADER, mFragShader))
	{
		return false;
	}

	mShaderProgram = glCreateProgram();
	glAttachShader(mShaderProgram, mVertexShader);
	glAttachShader(mShaderProgram, mFragShader);
	glLinkProgram(mShaderProgram);

	if (!IsValidProgram())
	{
		return false;
	}

	return true;
}

/**
 * @brief シェーダのアンロード
 */
void Shader::Unload()
{
	glDeleteProgram(mShaderProgram);
	glDeleteShader(mVertexShader);
	glDeleteShader(mFragShader);
}

/**
 * @brief このシェーダをアクティブにする
 */
void Shader::SetActive()
{
	glUseProgram(mShaderProgram);
}

/**
 * @brief 行列ユニフォームを設定
 * @param name ユニフォーム名
 * @param matrix 行列
 */
void Shader::SetMatrixUniform(const char* name, const Matrix4& matrix)
{
	GLuint loc = glGetUniformLocation(mShaderProgram, name);
	glUniformMatrix4fv(loc, 1, GL_TRUE, matrix.GetAsFloatPtr());
}

/**
 * @brief 行列配列ユニフォームを設定
 * @param name ユニフォーム名
 * @param matrices 行列配列
 * @param count 行列数
 */
void Shader::SetMatrixUniforms(const char* name, Matrix4* matrices, unsigned count)
{
	GLuint loc = glGetUniformLocation(mShaderProgram, name);
	glUniformMatrix4fv(loc, count, GL_TRUE, matrices->GetAsFloatPtr());
}

/**
 * @brief ベクトルユニフォームを設定
 * @param name ユニフォーム名
 * @param vector ベクトル
 */
void Shader::SetVectorUniform(const char* name, const Vector3& vector)
{
	GLuint loc = glGetUniformLocation(mShaderProgram, name);
	glUniform3fv(loc, 1, vector.GetAsFloatPtr());
}

/**
 * @brief 2次元ベクトルユニフォームを設定
 * @param name ユニフォーム名
 * @param vector ベクトル
 */
void Shader::SetVector2Uniform(const char* name, const Vector2& vector)
{
	GLuint loc = glGetUniformLocation(mShaderProgram, name);
	glUniform2fv(loc, 1, vector.GetAsFloatPtr());
}

/**
 * @brief floatユニフォームを設定
 * @param name ユニフォーム名
 * @param value 値
 */
void Shader::SetFloatUniform(const char* name, float value)
{
	GLuint loc = glGetUniformLocation(mShaderProgram, name);
	glUniform1f(loc, value);
}

/**
 * @brief intユニフォームを設定
 * @param name ユニフォーム名
 * @param value 値
 */
void Shader::SetIntUniform(const char* name, int value)
{
	GLuint loc = glGetUniformLocation(mShaderProgram, name);
	glUniform1i(loc, value);
}

/**
 * @brief シェーダのコンパイル
 * @param fileName ファイル名
 * @param shaderType シェーダタイプ
 * @param outShader 出力シェーダID
 * @return 成功時true
 */
bool Shader::CompileShader(const std::string& fileName, GLenum shaderType, GLuint& outShader)
{
	std::ifstream shaderFile(fileName);
	if (shaderFile.is_open())
	{
		std::stringstream sstream;
		sstream << shaderFile.rdbuf();
		std::string contents = sstream.str();
		const char* contentsChar = contents.c_str();

		outShader = glCreateShader(shaderType);
		glShaderSource(outShader, 1, &(contentsChar), nullptr);
		glCompileShader(outShader);

		if (!IsCompiled(outShader))
		{
			SDL_Log("Failed to compile shader %s", fileName.c_str());
			return false;
		}
	}
	else
	{
		SDL_Log("Shader file not found: %s", fileName.c_str());
		return false;
	}

	return true;
}

/**
 * @brief シェーダがコンパイル済みか判定
 * @param shader シェーダID
 * @return コンパイル済みならtrue
 */
bool Shader::IsCompiled(GLuint shader)
{
	GLint status;
	glGetShaderiv(shader, GL_COMPILE_STATUS, &status);

	if (status != GL_TRUE)
	{
		char buffer[512];
		memset(buffer, 0, 512);
		glGetShaderInfoLog(shader, 511, nullptr, buffer);
		SDL_Log("GLSL Compile Failed:\n%s", buffer);
		return false;
	}

	return true;
}

/**
 * @brief プログラムが有効か判定
 * @return 有効ならtrue
 */
bool Shader::IsValidProgram()
{
	GLint status;
	glGetProgramiv(mShaderProgram, GL_LINK_STATUS, &status);
	if (status != GL_TRUE)
	{
		char buffer[512];
		memset(buffer, 0, 512);
		glGetProgramInfoLog(mShaderProgram, 511, nullptr, buffer);
		SDL_Log("GLSL Link Status:\n%s", buffer);
		return false;
	}

	return true;
}
