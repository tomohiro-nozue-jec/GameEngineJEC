#pragma once
#include "GameplayEffect.h"

// Interface for game-defined attribute sets (UE5-like fixed fields)
class IAttributeSet
{
public:
    virtual ~IAttributeSet() = default;
    virtual void Apply(GEAttributeId attr, GEAttributeOp op, float magnitude) = 0;
    virtual float Get(GEAttributeId attr) const = 0;
};
