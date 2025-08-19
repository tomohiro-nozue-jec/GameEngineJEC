// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "Font.h"
#include "Texture.h"
#include <vector>
#include "Game.h"
#include <windows.h>

#define BUFSIZE  256

/**
 * @brief SJIS文字列をUTF-8へ変換
 * @param szSJIS 入力SJIS文字列
 * @param bufUTF8 出力バッファ
 * @param size バッファサイズ
 * @return 変換後のUTF-8文字列
 */
static char* SJIStoUTF8(const char* szSJIS, char* bufUTF8, int size) {
    wchar_t bufUnicode[BUFSIZE];
    int lenUnicode = MultiByteToWideChar(CP_ACP, 0, szSJIS, strlen(szSJIS) + 1, bufUnicode, BUFSIZE);
    WideCharToMultiByte(CP_UTF8, 0, bufUnicode, lenUnicode, bufUTF8, size, NULL, NULL);
    return bufUTF8;
}

/**
 * @brief UTF-8文字列をSJISへ変換
 * @param szUTF8 入力UTF-8文字列
 * @param bufSJIS 出力バッファ
 * @param size バッファサイズ
 * @return 変換後のSJIS文字列
 */
static char* UTF8toSJIS(const char* szUTF8, char* bufSJIS, int size) {
    wchar_t bufUnicode[BUFSIZE];
    int lenUnicode = MultiByteToWideChar(CP_UTF8, 0, szUTF8, strlen(szUTF8) + 1, bufUnicode, BUFSIZE);
    WideCharToMultiByte(CP_ACP, 0, bufUnicode, lenUnicode, bufSJIS, size, NULL, NULL);
    return bufSJIS;
}

/**
 * @brief Fontのコンストラクタ
 * @param game ゲームインスタンス
 */
Font::Font(class Game* game)
    : mGame(game)
{
}

/**
 * @brief Fontのデストラクタ
 */
Font::~Font()
{
}

/**
 * @brief フォントファイルのロード
 * @param fileName フォントファイル名
 * @return 成功時true
 */
bool Font::Load(const std::string& fileName)
{
    std::vector<int> fontSizes = {
        8, 9, 10, 11, 12, 14, 16, 18,
        20, 22, 24, 26, 28,
        30, 32, 34, 36, 38,
        40, 42, 44, 46, 48,
        52, 56, 60, 64, 68, 72
    };

    for (auto size : fontSizes)
    {
        TTF_Font* font = TTF_OpenFont(fileName.c_str(), size);
        if (font == nullptr)
        {
            SDL_Log("Failed to load font %s in size %d", fileName.c_str(), size);
            return false;
        }
        mFontData.emplace(size, font);
    }
    return true;
}

/**
 * @brief フォントデータのアンロード
 */
void Font::Unload()
{
    for (auto& [_, font] : mFontData)
    {
        TTF_CloseFont(font);
    }
}

/**
 * @brief テキストをテクスチャ化
 * @param textKey テキストキー
 * @param color 色
 * @param pointSize フォントサイズ
 * @return テクスチャ
 */
Texture* Font::RenderText(const std::string& textKey,
                          const Vector3& color /*= Color::White*/,
                          int pointSize /*= 24*/)
{
    Texture* texture = nullptr;
    SDL_Color sdlColor{
        static_cast<Uint8>(color.x * 255),
        static_cast<Uint8>(color.y * 255),
        static_cast<Uint8>(color.z * 255),
        255
    };

    auto iter = mFontData.find(pointSize);
    if (iter != mFontData.end())
    {
        TTF_Font* font = iter->second;
        const std::string& actualText = mGame->GetText(textKey);
        SDL_Surface* surf = TTF_RenderUTF8_Blended(font, actualText.c_str(), sdlColor);
        if (surf != nullptr)
        {
            texture = new Texture();
            texture->CreateFromSurface(surf);
            SDL_FreeSurface(surf);
        }
    }
    else
    {
        SDL_Log("Point size %d is unsupported", pointSize);
    }
    return texture;
}

/**
 * @brief 任意テキストをテクスチャ化
 * @param actualText テキスト
 * @param color 色
 * @param pointSize フォントサイズ
 * @return テクスチャ
 */
Texture* Font::RenderTextEx(const std::string& actualText,
    const Vector3& color /*= Color::White*/,
    int pointSize /*= 24*/)
{
    Texture* texture = nullptr;
    SDL_Color sdlColor{
        static_cast<Uint8>(color.x * 255),
        static_cast<Uint8>(color.y * 255),
        static_cast<Uint8>(color.z * 255),
        255
    };

    auto iter = mFontData.find(pointSize);
    if (iter != mFontData.end())
    {
        TTF_Font* font = iter->second;
#if 0
        SDL_Surface* surf = TTF_RenderUTF8_Blended(font, actualText.c_str(), sdlColor);
#else
        const char* szSJIS = actualText.c_str();
        char buf[256];
        char* szUTF8 = SJIStoUTF8(szSJIS, buf, 255);
        SDL_Surface* surf = TTF_RenderUTF8_Blended(font, szUTF8, sdlColor);
#endif
        if (surf != nullptr)
        {
            texture = new Texture();
            texture->CreateFromSurface(surf);
            SDL_FreeSurface(surf);
        }
    }
    else
    {
        SDL_Log("Point size %d is unsupported", pointSize);
    }
    return texture;
}

