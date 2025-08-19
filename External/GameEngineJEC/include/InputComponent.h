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

/**
 * @brief 入力処理を担当するコンポーネント
 * RxCppによるリアクティブな入力バインディングを提供
 */
class InputComponent : public Component
{
public:
	/**
	 * @brief コンストラクタ
	 * @param owner アクターインスタンスのポインタ
	 * @param updateOrder 更新処理の優先順位
	 */
	InputComponent(class Actor* owner, int updateOrder = 0);

	/**
	 * @brief デストラクタ
	 */
	virtual ~InputComponent();

	/**
	 * @brief 初回処理
	 */
	void Start() override;

	/**
	 * @brief 更新処理
	 * @param deltaTime 1フレームあたりの時間経過（秒）
	 */
	void Update(float deltaTime) override;

	/**
	 * @brief 更新後処理
	 * @param deltaTime 1フレームあたりの時間経過（秒）
	 */
	void UpdateAfter(float deltaTime) override;

	/**
	 * @brief インプット情報の処理
	 */
	void ProcessInput() override;

	/**
	 * @brief ワールド行列更新時に呼ばれる
	 */
	void OnUpdateWorldTransform() override;

public:
	/**
	 * @brief 軸入力のリアクティブオブザーバブル
	 * キー:軸名, 値:float型のobservable
	 */
	std::map<std::string, Rx::observable<float>> mRxObservableAxisValues;

	/**
	 * @brief アクション押下のリアクティブオブザーバブル
	 * キー:アクション名, 値:bool型のobservable
	 */
	std::map<std::string, Rx::observable<bool>> mRxObservableActionPresseds;

	/**
	 * @brief アクション解放のリアクティブオブザーバブル
	 * キー:アクション名, 値:bool型のobservable
	 */
	std::map<std::string, Rx::observable<bool>> mRxObservableActionRelased;

	/**
	 * @brief アクションホールドのリアクティブオブザーバブル
	 * キー:アクション名, 値:bool型のobservable
	 */
	std::map<std::string, Rx::observable<bool>> mRxObservableActionHeld;

	/**
	 * @brief 軸入力バインド
	 * @param name 軸名
	 * @param func 軸値を受け取るコールバック
	 */
	void BindAxis(std::string name, std::function<void(float)> func);

	/**
	 * @brief アクション入力バインド
	 * @param name アクション名
	 * @param state ボタン状態
	 * @param func 状態を受け取るコールバック
	 */
	void BindAction(std::string name, enum ButtonState state, std::function<void(bool)> func);

	/**
	 * @brief 軸入力バインド解除
	 * @param name 軸名
	 */
	void RemoveBindAxis(std::string name);

	/**
	 * @brief アクション入力バインド解除
	 * @param name アクション名
	 */
	void RemoveBindAction(std::string name);

	/**
	 * @brief バインドされた軸入力コールバック呼び出し
	 */
	void CallAxisBinding();

	/**
	 * @brief バインドされたアクション入力コールバック呼び出し
	 */
	void CallActionBinding();

protected:
	/**
	 * @brief 軸入力のRxCppサブジェクト
	 * キー:軸名, 値:float型のsubjectポインタ
	 */
	std::map<std::string, Rx::subjects::subject<float>*> mRxAxisValues;

	/**
	 * @brief アクション押下のRxCppサブジェクト
	 * キー:アクション名, 値:bool型のsubjectポインタ
	 */
	std::map<std::string, Rx::subjects::subject<bool>*> mRxActionPresseds;

	/**
	 * @brief アクション解放のRxCppサブジェクト
	 * キー:アクション名, 値:bool型のsubjectポインタ
	 */
	std::map<std::string, Rx::subjects::subject<bool>*> mRxActionRelaseds;

	/**
	 * @brief アクションホールドのRxCppサブジェクト
	 * キー:アクション名, 値:bool型のsubjectポインタ
	 */
	std::map<std::string, Rx::subjects::subject<bool>*> mRxActionHelds;
};