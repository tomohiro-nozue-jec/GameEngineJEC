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

		if(mRxAxisValues[name])
			delete mRxAxisValues[name];
	}
}

//初回処理
void InputComponent::Start()
{
}

//更新処理
void InputComponent::Update(float deltaTime)
{
	for (auto it = mRxAxisValues.begin(); it != mRxAxisValues.end(); ++it) {
		std::string name = it->first;
		mRxAxisValues[name]->get_subscriber().on_next(mOwner->GetGame()->GetInputSystem()->GetAxisMapingValue(name));
	}

	for (auto it = mRxActionPresseds.begin(); it != mRxActionPresseds.end(); ++it) {
		std::string name = it->first;
		if(mOwner->GetGame()->GetInputSystem()->GetActionMapingState(name) == EPressed)
			mRxActionPresseds[name]->get_subscriber().on_next(true);
	}

}

//更新後処理
void InputComponent::UpdateAfter(float deltaTime)
{
}

//インプット情報
void InputComponent::ProcessInput(const InputState& state)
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
		if (it != mRxAxisValues.end()) {
			std::cout << name << " は登録されています。" << std::endl;
			// 値の利用: it->second
		}
		else {
			std::cout << name << " は登録されていません。新規で登録します。" << std::endl;
			mRxAxisValues[name] = new Rx::subjects::subject<float>;
			mRxObservableAxisValues[name] = mRxAxisValues[name]->get_observable();
		}
	}
	mRxObservableAxisValues[name].subscribe( func);
}


void InputComponent::BindAction(std::string name, std::function<void(bool)> func)
{
	// すでに登録されているか確認
	{
		auto it = mRxActionPresseds.find(name);
		// 存在する場合
		if (it != mRxActionPresseds.end()) {
			std::cout << name << " は登録されています。" << std::endl;
			// 値の利用: it->second
		}
		else {
			std::cout << name << " は登録されていません。新規で登録します。" << std::endl;
			mRxActionPresseds[name] = new Rx::subjects::subject<bool>;
			mRxObservableActionPresseds[name] = mRxActionPresseds[name]->get_observable();
		}
	}
	mRxObservableActionPresseds[name].subscribe(func);

}
