#pragma once
#include "Component.h"

#include <string>
#include <map>
#include <functional>

//RxCPP
#include "rx.hpp"
namespace Rx {
	using namespace rxcpp;
	using namespace rxcpp::sources;
	using namespace rxcpp::operators;
	using namespace rxcpp::util;
}

class InputComponent : public Component
{
public:
	/**
	* コンストラクタ
	*
	* @param[out] owner アクターインスタンスのポインタ
	* @param[in] updateOrder 更新処理の優先順位
	*/
	InputComponent(class Actor* owner, int updateOrder = 100);

	/**
	* デストラクタ
	*
	*/
	virtual ~InputComponent();

	/**
	* 初回処理
	*
	*/
	void Start() override;

	/**
	* 更新処理
	*
	* @param[out] deltaTime 1フレームあたりの時間経過（秒）
	*/
	void Update(float deltaTime) override;

	/**
	* 更新後処理
	*
	* @param[out] deltaTime 1フレームあたりの時間経過（秒）
	*/
	void UpdateAfter(float deltaTime) override;

	/**
	* インプット情報
	*
	* @param[in] state インプット情報
	*/
	void ProcessInput(const struct InputState& state) override;

	/**
	* ワールド行列更新時に呼ばれる
	*
	*/
	void OnUpdateWorldTransform() override;

public:
	std::map<std::string, Rx::observable<float>> mRxObservableAxisValues;

	//std::map<std::string, Rx::observable<float>> mRxObservableActionNones;
	std::map<std::string, Rx::observable<bool>> mRxObservableActionPresseds;
	//std::map<std::string, Rx::observable<float>> mRxObservableActionRelased;
	//std::map<std::string, Rx::observable<float>> mRxObservableActionHeld;

	void BindAxis(std::string name, std::function<void(float)> func);
	void BindAction(std::string name, std::function<void(bool)> func);

protected:
	std::map<std::string, Rx::subjects::subject<float>*> mRxAxisValues;
	//std::map<std::string, Rx::subjects::subject<float>*> mRxActionNones;
	std::map<std::string, Rx::subjects::subject<bool>*> mRxActionPresseds;
	//std::map<std::string, Rx::subjects::subject<float>*> mRxActionRelaseds;
	//std::map<std::string, Rx::subjects::subject<float>*> mRxActionHelds;


};
