#pragma once
#include "IAttributeSet.h"
#include <cstdint>

class PlayerAttributeSet : public IAttributeSet
{
public:
    explicit PlayerAttributeSet(float mpInit = 50.0f, float maxMpInit = 50.0f,
                                float hpInit = 100.0f, float maxHpInit = 100.0f)
        : MP(mpInit), MaxMP(maxMpInit), HP(hpInit), MaxHP(maxHpInit) {}

    enum : uint32_t { Attr_MP = 1, Attr_MaxMP = 2, Attr_HP = 3, Attr_MaxHP = 4 };

    void Set(uint32_t attr, float value) override
    {
        float* target = nullptr;
        float* clampMax = nullptr;
        switch (attr)
        {
        case Attr_MP:     target = &MP;     clampMax = &MaxMP; break;
        case Attr_MaxMP:  target = &MaxMP;  break;
        case Attr_HP:     target = &HP;     clampMax = &MaxHP; break;
        case Attr_MaxHP:  target = &MaxHP;  break;
        default: return;
        }
        if (!target) return;
        if (clampMax)
        {
            if (value < 0.0f) value = 0.0f;
            if (value > *clampMax) value = *clampMax;
        }
        *target = value;
    }

    float Get(uint32_t attr) const override
    {
        switch (attr)
        {
        case Attr_MP:    return MP;
        case Attr_MaxMP: return MaxMP;
        case Attr_HP:    return HP;
        case Attr_MaxHP: return MaxHP;
        default: return 0.0f;
        }
    }

    float MP{0.0f};
    float MaxMP{0.0f};
    float HP{0.0f};
    float MaxHP{0.0f};
};
