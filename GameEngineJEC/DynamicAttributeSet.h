#pragma once
#include <string>
#include <unordered_map>
#include <cstdint>
#include <algorithm>

/**
 * @file DynamicAttributeSet.h
 * @brief 可変数の属性を名前/IDで管理する最小実装
 */
class DynamicAttributeSet
{
public:
    struct AttributeValue
    {
        float Base{0.0f};
        float Current{0.0f};
    };

    /** @brief 名前で属性を登録（既存なら何もしない） */
    uint32_t Register(const std::string& name, float baseValue)
    {
        auto it = mNameToId.find(name);
        if (it != mNameToId.end()) return it->second;
        const uint32_t id = ++mNextId;
        AttributeValue v; v.Base = baseValue; v.Current = baseValue;
        mValues.emplace(id, v);
        mNameToId.emplace(name, id);
        mIdToName.emplace(id, name);
        return id;
    }

    /** @brief 名前からID取得（未登録なら0） */
    uint32_t GetId(const std::string& name) const
    {
        auto it = mNameToId.find(name);
        return it != mNameToId.end() ? it->second : 0u;
    }

    /** @brief IDから名前取得 */
    std::string GetName(uint32_t id) const
    {
        auto it = mIdToName.find(id);
        return it != mIdToName.end() ? it->second : std::string();
    }

    /** @brief 値取得（ID） */
    AttributeValue* Get(uint32_t id)
    {
        auto it = mValues.find(id);
        return it != mValues.end() ? &it->second : nullptr;
    }
    const AttributeValue* Get(uint32_t id) const
    {
        auto it = mValues.find(id);
        return it != mValues.end() ? &it->second : nullptr;
    }

    /** @brief 値取得（名前） */
    AttributeValue* GetByName(const std::string& name)
    {
        return Get(GetId(name));
    }
    const AttributeValue* GetByName(const std::string& name) const
    {
        return Get(GetId(name));
    }

    /** @brief Currentに加算 */
    void AddCurrent(uint32_t id, float delta)
    {
        if (auto* v = Get(id)) v->Current += delta;
    }
    void AddCurrentByName(const std::string& name, float delta)
    {
        AddCurrent(GetId(name), delta);
    }

    /** @brief Currentを設定 */
    void SetCurrent(uint32_t id, float value)
    {
        if (auto* v = Get(id)) v->Current = value;
    }
    void SetCurrentByName(const std::string& name, float value)
    {
        SetCurrent(GetId(name), value);
    }

    /** @brief Baseを設定（必要なら再クランプ） */
    void SetBase(uint32_t id, float value)
    {
        if (auto* v = Get(id)) v->Base = value;
    }

    /** @brief 消費（Current >= amount なら減算してtrue） */
    bool Consume(const std::string& name, float amount)
    {
        if (amount <= 0.0f) return true;
        if (auto* v = GetByName(name))
        {
            if (v->Current < amount) return false;
            v->Current -= amount;
            return true;
        }
        return false;
    }

private:
    std::unordered_map<uint32_t, AttributeValue> mValues;
    std::unordered_map<std::string, uint32_t> mNameToId;
    std::unordered_map<uint32_t, std::string> mIdToName;
    uint32_t mNextId{0};
};
