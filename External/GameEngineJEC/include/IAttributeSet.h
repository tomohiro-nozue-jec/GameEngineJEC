#pragma once
#include "GameplayEffect.h"

// Interface for game-defined attribute sets (UE5-like fixed fields)
class IAttributeSet
{
public:
    virtual ~IAttributeSet() = default;
    // UE5-like: AS is a data container; ASC performs calculations and writes back.
    virtual float Get(uint32_t attr) const = 0;
    virtual void Set(uint32_t attr, float value) = 0;
};
