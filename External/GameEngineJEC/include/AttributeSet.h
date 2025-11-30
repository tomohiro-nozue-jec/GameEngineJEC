#pragma once
#include <algorithm>

/**
 * @file AttributeSet.h
 * @brief 所持ステータス（例: MPなど）を管理する最小のAttributeSet
 */
struct AttributeSet
{
    float Mana{0.0f};       /**< 現在MP */
    float MaxMana{0.0f};    /**< 最大MP */

    /** @brief 初期化 */
    void Init(float mana, float maxMana)
    {
        MaxMana = std::max(0.0f, maxMana);
        Mana = std::clamp(mana, 0.0f, MaxMana);
    }

    /** @brief MPを加算（上限でクランプ） */
    void AddMana(float amount)
    {
        Mana = std::clamp(Mana + amount, 0.0f, MaxMana);
    }

    /** @brief MPを消費（0未満にはしない） */
    bool ConsumeMana(float amount)
    {
        if (amount <= 0.0f) return true;
        if (Mana < amount) return false;
        Mana -= amount;
        return true;
    }
};
