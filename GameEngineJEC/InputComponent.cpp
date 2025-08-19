#include "InputComponent.h"
#include "Actor.h"
#include "Game.h"
#include "InputSystem.h"

/**
 * @brief 入力コンポーネントのコンストラクタ
 */
InputComponent::InputComponent(Actor* owner, int updateOrder)
    :Component(owner, updateOrder)
{
}

/**
 * @brief デストラクタ
 */
InputComponent::~InputComponent()
{
    for (auto it = mRxAxisValues.begin(); it != mRxAxisValues.end(); ++it) {
        std::string name = it->first;
        if (mRxAxisValues[name])
            delete mRxAxisValues[name];
    }
    for (auto it = mRxActionPresseds.begin(); it != mRxActionPresseds.end(); ++it) {
        std::string name = it->first;
        if (mRxActionPresseds[name])
            delete mRxActionPresseds[name];
    }
    for (auto it = mRxActionRelaseds.begin(); it != mRxActionRelaseds.end(); ++it) {
        std::string name = it->first;
        if (mRxActionRelaseds[name])
            delete mRxActionRelaseds[name];
    }
    for (auto it = mRxActionHelds.begin(); it != mRxActionHelds.end(); ++it) {
        std::string name = it->first;
        if (mRxActionHelds[name])
            delete mRxActionHelds[name];
    }
}

/**
 * @brief 初回処理
 */
void InputComponent::Start()
{
}

/**
 * @brief 更新処理
 */
void InputComponent::Update(float deltaTime)
{
}

/**
 * @brief 更新後処理
 */
void InputComponent::UpdateAfter(float deltaTime)
{
}

/**
 * @brief 入力処理
 */
void InputComponent::ProcessInput()
{
}

/**
 * @brief ワールド行列更新時に呼ばれる
 */
void InputComponent::OnUpdateWorldTransform()
{
}

/**
 * @brief 軸バインド
 */
void InputComponent::BindAxis(std::string name, std::function<void(float)> func)
{
    auto it = mRxAxisValues.find(name);
    if (it == mRxAxisValues.end()) {
        mRxAxisValues[name] = new Rx::subjects::subject<float>;
        mRxObservableAxisValues[name] = mRxAxisValues[name]->get_observable();
    }
    mRxObservableAxisValues[name].subscribe(func);
}

/**
 * @brief アクションバインド
 */
void InputComponent::BindAction(std::string name, ButtonState state, std::function<void(bool)> func)
{
    switch (state) {
    case EPressed:
    {
        auto it = mRxActionPresseds.find(name);
        if (it == mRxActionPresseds.end()) {
            mRxActionPresseds[name] = new Rx::subjects::subject<bool>;
            mRxObservableActionPresseds[name] = mRxActionPresseds[name]->get_observable();
            mRxObservableActionPresseds[name].subscribe(func);
        }
    }
    break;
    case EReleased:
    {
        auto it = mRxActionRelaseds.find(name);
        if (it == mRxActionRelaseds.end()) {
            mRxActionRelaseds[name] = new Rx::subjects::subject<bool>;
            mRxObservableActionRelased[name] = mRxActionRelaseds[name]->get_observable();
            mRxObservableActionRelased[name].subscribe(func);
        }
    }
    break;
    case EHeld:
    {
        auto it = mRxActionHelds.find(name);
        if (it == mRxActionHelds.end()) {
            mRxActionHelds[name] = new Rx::subjects::subject<bool>;
            mRxObservableActionHeld[name] = mRxActionHelds[name]->get_observable();
            mRxObservableActionHeld[name].subscribe(func);
        }
    }
    break;
    }
}

/**
 * @brief 軸バインド解除
 */
void InputComponent::RemoveBindAxis(std::string name)
{
    auto it = mRxAxisValues.find(name);
    if (it != mRxAxisValues.end()) {
        mRxAxisValues.erase(it);
    }
}

/**
 * @brief アクションバインド解除
 */
void InputComponent::RemoveBindAction(std::string name)
{
    auto it = mRxActionPresseds.find(name);
    if (it != mRxActionPresseds.end()) {
        mRxActionPresseds.erase(it);
    }
    auto it2 = mRxActionRelaseds.find(name);
    if (it2 != mRxActionRelaseds.end()) {
        mRxActionRelaseds.erase(it2);
    }
    auto it3 = mRxActionHelds.find(name);
    if (it3 != mRxActionHelds.end()) {
        mRxActionHelds.erase(it3);
    }
}

/**
 * @brief 軸バインド呼び出し
 */
void InputComponent::CallAxisBinding()
{
    for (auto it = mRxAxisValues.begin(); it != mRxAxisValues.end(); ++it) {
        std::string name = it->first;
        mRxAxisValues[name]->get_subscriber().on_next(mOwner->GetGame()->GetInputSystem()->GetAxisMapingValue(name));
    }
}

/**
 * @brief アクションバインド呼び出し
 */
void InputComponent::CallActionBinding()
{
    for (auto it = mRxActionPresseds.begin(); it != mRxActionPresseds.end(); ++it) {
        std::string name = it->first;
        if (mOwner->GetGame()->GetInputSystem()->GetActionMapingState(name) == EPressed)
            mRxActionPresseds[name]->get_subscriber().on_next(true);
    }
    for (auto it = mRxActionRelaseds.begin(); it != mRxActionRelaseds.end(); ++it) {
        std::string name = it->first;
        if (mOwner->GetGame()->GetInputSystem()->GetActionMapingState(name) == EReleased)
            mRxActionRelaseds[name]->get_subscriber().on_next(true);
    }
    for (auto it = mRxActionHelds.begin(); it != mRxActionHelds.end(); ++it) {
        std::string name = it->first;
        if (mOwner->GetGame()->GetInputSystem()->GetActionMapingState(name) == EHeld)
            mRxActionHelds[name]->get_subscriber().on_next(true);
    }
}

