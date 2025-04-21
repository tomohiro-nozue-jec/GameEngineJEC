#include "InputComponent.h"
#include "Actor.h"
#include "Game.h"
#include "InputSystem.h"

//コンストラクタ
InputComponent::InputComponent(Actor* owner, int updateOrder)
	:Component(owner, updateOrder)
{
}

//デストラクタ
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

//初回処理
void InputComponent::Start()
{
}

//更新処理
void InputComponent::Update(float deltaTime)
{
}

//更新後処理
void InputComponent::UpdateAfter(float deltaTime)
{
}

//インプット情報
void InputComponent::ProcessInput()
{
}

//ワールド行列更新時に呼ばれる
void InputComponent::OnUpdateWorldTransform()
{
}

void InputComponent::BindAxis(std::string name, std::function<void(float)> func)
{
	// すでに登録されているか確認
	{
		auto it = mRxAxisValues.find(name);
		// 存在する場合
		if (it == mRxAxisValues.end()) {
			std::cout << name << " は登録されていません。新規で登録します。" << std::endl;
			mRxAxisValues[name] = new Rx::subjects::subject<float>;
			mRxObservableAxisValues[name] = mRxAxisValues[name]->get_observable();
		}
	}
	mRxObservableAxisValues[name].subscribe(func);
}

void InputComponent::BindAction(std::string name, ButtonState state, std::function<void(bool)> func)
{
	// すでに登録されているか確認
	switch (state) {
	case EPressed:
	{
		auto it = mRxActionPresseds.find(name);
		if (it == mRxActionPresseds.end()) {
			std::cout << name << " は登録されていません。新規で登録します。" << std::endl;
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
			std::cout << name << " は登録されていません。新規で登録します。" << std::endl;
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
			std::cout << name << " は登録されていません。新規で登録します。" << std::endl;
			mRxActionHelds[name] = new Rx::subjects::subject<bool>;
			mRxObservableActionHeld[name] = mRxActionHelds[name]->get_observable();
			mRxObservableActionHeld[name].subscribe(func);
		}
	}
	break;
	}
}

void InputComponent::RemoveBindAxis(std::string name)
{
	auto it = mRxAxisValues.find(name);
	if (it != mRxAxisValues.end()) {
		//mRxAxisValues[name]->get_subscriber().on_completed();
		//mRxAxisValues[name]->get_subscriber().unsubscribe();
		mRxAxisValues.erase(it);
	}
}

void InputComponent::RemoveBindAction(std::string name)
{
	auto it = mRxActionPresseds.find(name);
	if (it != mRxActionPresseds.end()) {
		//mRxAxisValues[name]->get_subscriber().on_completed();
		//mRxAxisValues[name]->get_subscriber().unsubscribe();
		mRxActionPresseds.erase(it);
	}

	auto it2 = mRxActionRelaseds.find(name);
	if (it2 != mRxActionRelaseds.end()) {
		//mRxActionRelaseds[name]->get_subscriber().on_completed();
		//mRxActionRelaseds[name]->get_subscriber().unsubscribe();
		mRxActionRelaseds.erase(it2);
	}

	auto it3 = mRxActionHelds.find(name);
	if (it3 != mRxActionHelds.end()) {
		//mRxActionHelds[name]->get_subscriber().on_completed();
		//mRxActionHelds[name]->get_subscriber().unsubscribe();
		mRxActionHelds.erase(it3);
	}
}

void InputComponent::CallAxisBinding()
{
	for (auto it = mRxAxisValues.begin(); it != mRxAxisValues.end(); ++it) {
		std::string name = it->first;
		mRxAxisValues[name]->get_subscriber().on_next(mOwner->GetGame()->GetInputSystem()->GetAxisMapingValue(name));
	}
}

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

