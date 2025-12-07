#pragma once
#include "IAttributeSet.h"

class PlayerAttributeSet : public IAttributeSet
{
public:
    explicit PlayerAttributeSet(float mpInit = 50.0f, float maxMpInit = 50.0f,
                                float hpInit = 100.0f, float maxHpInit = 100.0f)
        : MP(mpInit), MaxMP(maxMpInit), HP(hpInit), MaxHP(maxHpInit) {}

    void Apply(GEAttributeId attr, GEAttributeOp op, float magnitude) override
    {
        float* target = nullptr;
        float* clampMax = nullptr;
        switch (attr)
        {
        case GEAttributeId::MP:     target = &MP;     clampMax = &MaxMP; break;
        case GEAttributeId::MaxMP:  target = &MaxMP;  break;
        case GEAttributeId::HP:     target = &HP;     clampMax = &MaxHP; break;
        case GEAttributeId::MaxHP:  target = &MaxHP;  break;
        default: return;
        }
        if (!target) return;
        switch (op)
        {
        case GEAttributeOp::Add:      *target += magnitude; break;
        case GEAttributeOp::Multiply: *target *= magnitude; break;
        case GEAttributeOp::Override: *target  = magnitude; break;
        }
        if (clampMax)
        {
            if (*target < 0.0f) *target = 0.0f;
            if (*target > *clampMax) *target = *clampMax;
        }
    }

    float Get(GEAttributeId attr) const override
    {
        switch (attr)
        {
        case GEAttributeId::MP:    return MP;
        case GEAttributeId::MaxMP: return MaxMP;
        case GEAttributeId::HP:    return HP;
        case GEAttributeId::MaxHP: return MaxHP;
        default: return 0.0f;
        }
    }

    float MP{0.0f};
    float MaxMP{0.0f};
    float HP{0.0f};
    float MaxHP{0.0f};
};
