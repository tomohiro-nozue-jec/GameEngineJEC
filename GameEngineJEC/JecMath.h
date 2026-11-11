// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once

#include <cmath>
#include <memory.h>
#include <limits>

/**
 * @namespace Math
 * @brief 数学定数・関数群
 */
namespace Math
{
	/// 円周率
	const float Pi = 3.1415926535f;
	/// 2π
	const float TwoPi = Pi * 2.0f;
	/// π/2
	const float PiOver2 = Pi / 2.0f;
	/// 正の無限大
	const float Infinity = std::numeric_limits<float>::infinity();
	/// 負の無限大
	const float NegInfinity = -std::numeric_limits<float>::infinity();

	/**
	 * @brief 度をラジアンに変換
	 */
	inline float ToRadians(float degrees)
	{
		return degrees * Pi / 180.0f;
	}

	/**
	 * @brief ラジアンを度に変換
	 */
	inline float ToDegrees(float radians)
	{
		return radians * 180.0f / Pi;
	}

	/**
	 * @brief 値がほぼゼロか判定
	 */
	inline bool NearZero(float val, float epsilon = 0.001f)
	{
		return fabs(val) <= epsilon;
	}

	/**
	 * @brief 2値の大きい方を返す
	 */
	template <typename T>
	T Max(const T& a, const T& b)
	{
		return (a < b ? b : a);
	}

	/**
	 * @brief 2値の小さい方を返す
	 */
	template <typename T>
	T Min(const T& a, const T& b)
	{
		return (a < b ? a : b);
	}

	/**
	 * @brief 値を範囲でクランプ
	 */
	template <typename T>
	T Clamp(const T& value, const T& lower, const T& upper)
	{
		return Min(upper, Max(lower, value));
	}

	/**
	 * @brief 絶対値
	 */
	inline float Abs(float value)
	{
		return fabs(value);
	}

	/**
	 * @brief コサイン
	 */
	inline float Cos(float angle)
	{
		return cosf(angle);
	}

	/**
	 * @brief サイン
	 */
	inline float Sin(float angle)
	{
		return sinf(angle);
	}

	/**
	 * @brief タンジェント
	 */
	inline float Tan(float angle)
	{
		return tanf(angle);
	}

	/**
	 * @brief アークコサイン
	 */
	inline float Acos(float value)
	{
		return acosf(value);
	}
	
	/**
	 * @brief アークタンジェント2
	 */
	inline float Atan2(float y, float x)
	{
		return atan2f(y, x);
	}

	/**
	 * @brief コタンジェント
	 */
	inline float Cot(float angle)
	{
		return 1.0f / Tan(angle);
	}

	/**
	 * @brief 線形補間
	 */
	inline float Lerp(float a, float b, float f)
	{
		return a + f * (b - a);
	}

	/**
	 * @brief 平方根
	 */
	inline float Sqrt(float value)
	{
		return sqrtf(value);
	}
	
	/**
	 * @brief 剰余
	 */
	inline float Fmod(float numer, float denom)
	{
		return fmod(numer, denom);
	}
}

/**
 * @brief 2次元ベクトル
 */
class Vector2
{
public:
	/// X成分
	float x;
	/// Y成分
	float y;

	Vector2()
		: x(0.0f), y(0.0f) {}

	explicit Vector2(float inX, float inY)
		: x(inX), y(inY) {}

	/**
	 * @brief float配列として取得
	 */
	const float* GetAsFloatPtr() const
	{
		return reinterpret_cast<const float*>(&x);
	}

	/**
	 * @brief 両成分を一度に設定
	 */
	void Set(float inX, float inY)
	{
		x = inX;
		y = inY;
	}

	/// ベクトル加算
	friend Vector2 operator+(const Vector2& a, const Vector2& b)
	{
		return Vector2(a.x + b.x, a.y + b.y);
	}

	/// ベクトル減算
	friend Vector2 operator-(const Vector2& a, const Vector2& b)
	{
		return Vector2(a.x - b.x, a.y - b.y);
	}

	/// 成分ごとの乗算
	friend Vector2 operator*(const Vector2& a, const Vector2& b)
	{
		return Vector2(a.x * b.x, a.y * b.y);
	}

	/// スカラー乗算
	friend Vector2 operator*(const Vector2& vec, float scalar)
	{
		return Vector2(vec.x * scalar, vec.y * scalar);
	}

	/// スカラー乗算
	friend Vector2 operator*(float scalar, const Vector2& vec)
	{
		return Vector2(vec.x * scalar, vec.y * scalar);
	}

	/// スカラー乗算代入
	Vector2& operator*=(float scalar)
	{
		x *= scalar;
		y *= scalar;
		return *this;
	}

	/// ベクトル加算代入
	Vector2& operator+=(const Vector2& right)
	{
		x += right.x;
		y += right.y;
		return *this;
	}

	/// ベクトル減算代入
	Vector2& operator-=(const Vector2& right)
	{
		x -= right.x;
		y -= right.y;
		return *this;
	}

	/**
	 * @brief 長さの2乗
	 */
	float LengthSq() const
	{
		return (x * x + y * y);
	}

	/**
	 * @brief 長さ
	 */
	float Length() const
	{
		return (Math::Sqrt(LengthSq()));
	}

	/**
	 * @brief 正規化
	 */
	void Normalize()
	{
		float length = Length();
		x /= length;
		y /= length;
	}

	/**
	 * @brief 正規化ベクトルを返す
	 */
	static Vector2 Normalize(const Vector2& vec)
	{
		Vector2 temp = vec;
		temp.Normalize();
		return temp;
	}

	/**
	 * @brief ドット積
	 */
	static float Dot(const Vector2& a, const Vector2& b)
	{
		return (a.x * b.x + a.y * b.y);
	}

	/**
	 * @brief 線形補間
	 */
	static Vector2 Lerp(const Vector2& a, const Vector2& b, float f)
	{
		return Vector2(a + f * (b - a));
	}
	
	/**
	 * @brief 法線nでvを反射
	 */
	static Vector2 Reflect(const Vector2& v, const Vector2& n)
	{
		return v - 2.0f * Vector2::Dot(v, n) * n;
	}

    // （Vector2 には不要）

	/**
	 * @brief 行列で変換
	 */
	static Vector2 Transform(const Vector2& vec, const class Matrix3& mat, float w = 1.0f);

	/// ゼロベクトル
	static const Vector2 Zero;
	/// X単位ベクトル
	static const Vector2 UnitX;
	/// Y単位ベクトル
	static const Vector2 UnitY;
	/// -X単位ベクトル
	static const Vector2 NegUnitX;
	/// -Y単位ベクトル
	static const Vector2 NegUnitY;
};

/**
 * @brief 3次元ベクトル
 */
class Vector3
{
public:
	/// X成分
	float x;
	/// Y成分
	float y;
	/// Z成分
	float z;

	Vector3()
		: x(0.0f), y(0.0f), z(0.0f) {}

	explicit Vector3(float inX, float inY, float inZ)
		: x(inX), y(inY), z(inZ) {}

	/**
	 * @brief float配列として取得
	 */
	const float* GetAsFloatPtr() const
	{
		return reinterpret_cast<const float*>(&x);
	}

	/**
	 * @brief 3成分を一度に設定
	 */
	void Set(float inX, float inY, float inZ)
	{
		x = inX;
		y = inY;
		z = inZ;
	}

	/// ベクトル加算
	friend Vector3 operator+(const Vector3& a, const Vector3& b)
	{
		return Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
	}

	/// ベクトル減算
	friend Vector3 operator-(const Vector3& a, const Vector3& b)
	{
		return Vector3(a.x - b.x, a.y - b.y, a.z - b.z);
	}

	/// 成分ごとの乗算
	friend Vector3 operator*(const Vector3& left, const Vector3& right)
	{
		return Vector3(left.x * right.x, left.y * right.y, left.z * right.z);
	}

	/// スカラー乗算
	friend Vector3 operator*(const Vector3& vec, float scalar)
	{
		return Vector3(vec.x * scalar, vec.y * scalar, vec.z * scalar);
	}

	/// スカラー乗算
	friend Vector3 operator*(float scalar, const Vector3& vec)
	{
		return Vector3(vec.x * scalar, vec.y * scalar, vec.z * scalar);
	}

	/// スカラー乗算代入
	Vector3& operator*=(float scalar)
	{
		x *= scalar;
		y *= scalar;
		z *= scalar;
		return *this;
	}

	/// ベクトル加算代入
	Vector3& operator+=(const Vector3& right)
	{
		x += right.x;
		y += right.y;
		z += right.z;
		return *this;
	}

	/// ベクトル減算代入
	Vector3& operator-=(const Vector3& right)
	{
		x -= right.x;
		y -= right.y;
		z -= right.z;
		return *this;
	}

	/**
	 * @brief 長さの2乗
	 */
	float LengthSq() const
	{
		return (x * x + y * y + z * z);
	}

	/**
	 * @brief 長さ
	 */
	float Length() const
	{
		return (Math::Sqrt(LengthSq()));
	}

	/**
	 * @brief 正規化
	 */
	void Normalize()
	{
		float length = Length();
		x /= length;
		y /= length;
		z /= length;
	}

	/**
	 * @brief 正規化ベクトルを返す
	 */
	static Vector3 Normalize(const Vector3& vec)
	{
		Vector3 temp = vec;
		temp.Normalize();
		return temp;
	}

	/**
	 * @brief ドット積
	 */
	static float Dot(const Vector3& a, const Vector3& b)
	{
		return (a.x * b.x + a.y * b.y + a.z * b.z);
	}

	/**
	 * @brief クロス積
	 */
	static Vector3 Cross(const Vector3& a, const Vector3& b)
	{
		Vector3 temp;
		temp.x = a.y * b.z - a.z * b.y;
		temp.y = a.z * b.x - a.x * b.z;
		temp.z = a.x * b.y - a.y * b.x;
		return temp;
	}

	/**
	 * @brief 線形補間
	 */
	static Vector3 Lerp(const Vector3& a, const Vector3& b, float f)
	{
		return Vector3(a + f * (b - a));
	}
	
	/**
	 * @brief 法線nでvを反射
	 */
	static Vector3 Reflect(const Vector3& v, const Vector3& n)
	{
		return v - 2.0f * Vector3::Dot(v, n) * n;
	}

	static Vector3 Transform(const Vector3& vec, const class Matrix4& mat, float w = 1.0f);
	static Vector3 TransformWithPerspDiv(const Vector3& vec, const class Matrix4& mat, float w = 1.0f);
	static Vector3 Transform(const Vector3& v, const class Quaternion& q);

	/**
	 * @brief 2ベクトル間の角度をup基準で計算
	 */
	static float CalcAngle(const Vector3& nowDir, const Vector3& targetDir, const Vector3& up)
	{
		auto tDir = targetDir;
		tDir.Normalize();
		auto nDir = nowDir;
		nDir.Normalize();

		auto dot = Vector3::Dot(nDir, tDir);
		auto cross = Vector3::Cross(nDir, tDir);
		auto angle = Math::Acos(dot);
		if (Vector3::Dot(up, cross) < 0.f)
			angle *= -1.f;
		return angle;
	}

	/// ゼロベクトル
	static const Vector3 Zero;
	/// X単位ベクトル
	static const Vector3 UnitX;
	/// Y単位ベクトル
	static const Vector3 UnitY;
	/// Z単位ベクトル
	static const Vector3 UnitZ;
	/// -X単位ベクトル
	static const Vector3 NegUnitX;
	/// -Y単位ベクトル
	static const Vector3 NegUnitY;
	/// -Z単位ベクトル
	static const Vector3 NegUnitZ;
	/// 無限大ベクトル
	static const Vector3 Infinity;
	/// -無限大ベクトル
	static const Vector3 NegInfinity;
	/// 前方向
	static const Vector3 Forward;
	/// 後方向
	static const Vector3 Back;
	/// 左方向
	static const Vector3 Left;
	/// 右方向
	static const Vector3 Right;
	/// 上方向
	static const Vector3 Up;
	/// 下方向
	static const Vector3 Down;
};

/**
 * @brief 3x3行列
 */
class Matrix3
{
public:
	/// 行列本体
	float mat[3][3];

	Matrix3()
	{
		*this = Matrix3::Identity;
	}

	explicit Matrix3(float inMat[3][3])
	{
		memcpy(mat, inMat, 9 * sizeof(float));
	}

	/**
	 * @brief float配列として取得
	 */
	const float* GetAsFloatPtr() const
	{
		return reinterpret_cast<const float*>(&mat[0][0]);
	}

	/// 行列乗算
	friend Matrix3 operator*(const Matrix3& left, const Matrix3& right)
	{
		Matrix3 retVal;
		// row 0
		retVal.mat[0][0] = 
			left.mat[0][0] * right.mat[0][0] +
			left.mat[0][1] * right.mat[1][0] +
			left.mat[0][2] * right.mat[2][0];

		retVal.mat[0][1] = 
			left.mat[0][0] * right.mat[0][1] +
			left.mat[0][1] * right.mat[1][1] +
			left.mat[0][2] * right.mat[2][1];

		retVal.mat[0][2] = 
			left.mat[0][0] * right.mat[0][2] +
			left.mat[0][1] * right.mat[1][2] +
			left.mat[0][2] * right.mat[2][2];
		
		// row 1
		retVal.mat[1][0] = 
			left.mat[1][0] * right.mat[0][0] +
			left.mat[1][1] * right.mat[1][0] +
			left.mat[1][2] * right.mat[2][0];

		retVal.mat[1][1] = 
			left.mat[1][0] * right.mat[0][1] +
			left.mat[1][1] * right.mat[1][1] +
			left.mat[1][2] * right.mat[2][1];

		retVal.mat[1][2] = 
			left.mat[1][0] * right.mat[0][2] +
			left.mat[1][1] * right.mat[1][2] +
			left.mat[1][2] * right.mat[2][2];
		
		// row 2
		retVal.mat[2][0] = 
			left.mat[2][0] * right.mat[0][0] +
			left.mat[2][1] * right.mat[1][0] +
			left.mat[2][2] * right.mat[2][0];

		retVal.mat[2][1] =
			left.mat[2][0] * right.mat[0][1] +
			left.mat[2][1] * right.mat[1][1] +
			left.mat[2][2] * right.mat[2][1];

		retVal.mat[2][2] = 
			left.mat[2][0] * right.mat[0][2] +
			left.mat[2][1] * right.mat[1][2] +
			left.mat[2][2] * right.mat[2][2];

		return retVal;
	}

	/// 行列乗算代入
	Matrix3& operator*=(const Matrix3& right)
	{
		*this = *this * right;
		return *this;
	}

	/**
	 * @brief X,Yスケール行列生成
	 */
	static Matrix3 CreateScale(float xScale, float yScale)
	{
		float temp[3][3] =
		{
			{ xScale, 0.0f, 0.0f },
			{ 0.0f, yScale, 0.0f },
			{ 0.0f, 0.0f, 1.0f },
		};
		return Matrix3(temp);
	}

	/**
	 * @brief ベクトルスケール行列生成
	 */
	static Matrix3 CreateScale(const Vector2& scaleVector)
	{
		return CreateScale(scaleVector.x, scaleVector.y);
	}

	/**
	 * @brief 一様スケール行列生成
	 */
	static Matrix3 CreateScale(float scale)
	{
		return CreateScale(scale, scale);
	}

	/**
	 * @brief Z軸回転行列生成（ラジアン）
	 */
	static Matrix3 CreateRotation(float theta)
	{
		float temp[3][3] =
		{
			{ Math::Cos(theta), Math::Sin(theta), 0.0f },
			{ -Math::Sin(theta), Math::Cos(theta), 0.0f },
			{ 0.0f, 0.0f, 1.0f },
		};
		return Matrix3(temp);
	}

	/**
	 * @brief 平行移動行列生成
	 */
	static Matrix3 CreateTranslation(const Vector2& trans)
	{
		float temp[3][3] =
		{
			{ 1.0f, 0.0f, 0.0f },
			{ 0.0f, 1.0f, 0.0f },
			{ trans.x, trans.y, 1.0f },
		};
		return Matrix3(temp);
	}

	/// 単位行列
	static const Matrix3 Identity;
};

/**
 * @brief 4x4行列
 */
class Matrix4
{
public:
	/// 行列本体
	float mat[4][4];

	Matrix4()
	{
		*this = Matrix4::Identity;
	}

	explicit Matrix4(float inMat[4][4])
	{
		memcpy(mat, inMat, 16 * sizeof(float));
	}

	/**
	 * @brief float配列として取得
	 */
	const float* GetAsFloatPtr() const
	{
		return reinterpret_cast<const float*>(&mat[0][0]);
	}

	/// 行列乗算
	friend Matrix4 operator*(const Matrix4& a, const Matrix4& b)
	{
		Matrix4 retVal;
		// row 0
		retVal.mat[0][0] = 
			a.mat[0][0] * b.mat[0][0] + 
			a.mat[0][1] * b.mat[1][0] + 
			a.mat[0][2] * b.mat[2][0] +
			a.mat[0][3] * b.mat[3][0];

		retVal.mat[0][1] = 
			a.mat[0][0] * b.mat[0][1] + 
			a.mat[0][1] * b.mat[1][1] + 
			a.mat[0][2] * b.mat[2][1] + 
			a.mat[0][3] * b.mat[3][1];

		retVal.mat[0][2] = 
			a.mat[0][0] * b.mat[0][2] + 
			a.mat[0][1] * b.mat[1][2] + 
			a.mat[0][2] * b.mat[2][2] + 
			a.mat[0][3] * b.mat[3][2];
		
		retVal.mat[0][3] = 
			a.mat[0][0] * b.mat[0][3] + 
			a.mat[0][1] * b.mat[1][3] + 
			a.mat[0][2] * b.mat[2][3] + 
			a.mat[0][3] * b.mat[3][3];

		// row 1
		retVal.mat[1][0] = 
			a.mat[1][0] * b.mat[0][0] + 
			a.mat[1][1] * b.mat[1][0] + 
			a.mat[1][2] * b.mat[2][0] + 
			a.mat[1][3] * b.mat[3][0];

		retVal.mat[1][1] = 
			a.mat[1][0] * b.mat[0][1] + 
			a.mat[1][1] * b.mat[1][1] + 
			a.mat[1][2] * b.mat[2][1] + 
			a.mat[1][3] * b.mat[3][1];

		retVal.mat[1][2] = 
			a.mat[1][0] * b.mat[0][2] + 
			a.mat[1][1] * b.mat[1][2] + 
			a.mat[1][2] * b.mat[2][2] + 
			a.mat[1][3] * b.mat[3][2];

		retVal.mat[1][3] = 
			a.mat[1][0] * b.mat[0][3] +
			a.mat[1][1] * b.mat[1][3] +
			a.mat[1][2] * b.mat[2][3] +
			a.mat[1][3] * b.mat[3][3];

		// row 2
		retVal.mat[2][0] = 
			a.mat[2][0] * b.mat[0][0] +
			a.mat[2][1] * b.mat[1][0] +
			a.mat[2][2] * b.mat[2][0] +
			a.mat[2][3] * b.mat[3][0];

		retVal.mat[2][1] = 
			a.mat[2][0] * b.mat[0][1] + 
			a.mat[2][1] * b.mat[1][1] + 
			a.mat[2][2] * b.mat[2][1] + 
			a.mat[2][3] * b.mat[3][1];

		retVal.mat[2][2] = 
			a.mat[2][0] * b.mat[0][2] +
			a.mat[2][1] * b.mat[1][2] + 
			a.mat[2][2] * b.mat[2][2] + 
			a.mat[2][3] * b.mat[3][2];

		retVal.mat[2][3] = 
			a.mat[2][0] * b.mat[0][3] + 
			a.mat[2][1] * b.mat[1][3] + 
			a.mat[2][2] * b.mat[2][3] + 
			a.mat[2][3] * b.mat[3][3];

		// row 3
		retVal.mat[3][0] = 
			a.mat[3][0] * b.mat[0][0] + 
			a.mat[3][1] * b.mat[1][0] + 
			a.mat[3][2] * b.mat[2][0] + 
			a.mat[3][3] * b.mat[3][0];

		retVal.mat[3][1] = 
			a.mat[3][0] * b.mat[0][1] + 
			a.mat[3][1] * b.mat[1][1] + 
			a.mat[3][2] * b.mat[2][1] + 
			a.mat[3][3] * b.mat[3][1];

		retVal.mat[3][2] = 
			a.mat[3][0] * b.mat[0][2] +
			a.mat[3][1] * b.mat[1][2] +
			a.mat[3][2] * b.mat[2][2] +
			a.mat[3][3] * b.mat[3][2];

		retVal.mat[3][3] = 
			a.mat[3][0] * b.mat[0][3] +
			a.mat[3][1] * b.mat[1][3] +
			a.mat[3][2] * b.mat[2][3] +
			a.mat[3][3] * b.mat[3][3];
		
		return retVal;
	}

	/// 行列乗算代入
	Matrix4& operator*=(const Matrix4& right)
	{
		*this = *this * right;
		return *this;
	}

	/**
	 * @brief 行列の逆行列を計算（低速）
	 */
	void Invert();

	/**
	 * @brief 平行移動成分を取得
	 */
	Vector3 GetTranslation() const
	{
		return Vector3(mat[3][0], mat[3][1], mat[3][2]);
	}

	
	/**
	 * @brief X軸ベクトル（forward）を取得
	 */
	Vector3 GetXAxis() const
	{
		return Vector3::Normalize(Vector3(mat[0][0], mat[0][1], mat[0][2]));
	}

	/**
	 * @brief Y軸ベクトル（left）を取得
	 */
	Vector3 GetYAxis() const
	{
		return Vector3::Normalize(Vector3(mat[1][0], mat[1][1], mat[1][2]));
	}

	/**
	 * @brief Z軸ベクトル（up）を取得
	 */
	Vector3 GetZAxis() const
	{
		return Vector3::Normalize(Vector3(mat[2][0], mat[2][1], mat[2][2]));
	}

	/**
	 * @brief スケール成分を抽出
	 */
	Vector3 GetScale() const
	{
		Vector3 retVal;
		retVal.x = Vector3(mat[0][0], mat[0][1], mat[0][2]).Length();
		retVal.y = Vector3(mat[1][0], mat[1][1], mat[1][2]).Length();
		retVal.z = Vector3(mat[2][0], mat[2][1], mat[2][2]).Length();
		return retVal;
	}

	/**
	 * @brief X,Y,Zスケール行列生成
	 */
	static Matrix4 CreateScale(float xScale, float yScale, float zScale)
	{
		float temp[4][4] =
		{
			{ xScale, 0.0f, 0.0f, 0.0f },
			{ 0.0f, yScale, 0.0f, 0.0f },
			{ 0.0f, 0.0f, zScale, 0.0f },
			{ 0.0f, 0.0f, 0.0f, 1.0f }
		};
		return Matrix4(temp);
	}

	/**
	 * @brief ベクトルスケール行列生成
	 */
	static Matrix4 CreateScale(const Vector3& scaleVector)
	{
		return CreateScale(scaleVector.x, scaleVector.y, scaleVector.z);
	}

	/**
	 * @brief 一様スケール行列生成
	 */
	static Matrix4 CreateScale(float scale)
	{
		return CreateScale(scale, scale, scale);
	}

	/**
	 * @brief X軸回転行列生成（ラジアン）
	 */
	static Matrix4 CreateRotationX(float theta)
	{
		float temp[4][4] =
		{
			{ 1.0f, 0.0f, 0.0f , 0.0f },
			{ 0.0f, Math::Cos(theta), Math::Sin(theta), 0.0f },
			{ 0.0f, -Math::Sin(theta), Math::Cos(theta), 0.0f },
			{ 0.0f, 0.0f, 0.0f, 1.0f },
		};
		return Matrix4(temp);
	}

	/**
	 * @brief Y軸回転行列生成（ラジアン）
	 */
	static Matrix4 CreateRotationY(float theta)
	{
		float temp[4][4] =
		{
			{ Math::Cos(theta), 0.0f, -Math::Sin(theta), 0.0f },
			{ 0.0f, 1.0f, 0.0f, 0.0f },
			{ Math::Sin(theta), 0.0f, Math::Cos(theta), 0.0f },
			{ 0.0f, 0.0f, 0.0f, 1.0f },
		};
		return Matrix4(temp);
	}

	/**
	 * @brief Z軸回転行列生成（ラジアン）
	 */
	static Matrix4 CreateRotationZ(float theta)
	{
		float temp[4][4] =
		{
			{ Math::Cos(theta), Math::Sin(theta), 0.0f, 0.0f },
			{ -Math::Sin(theta), Math::Cos(theta), 0.0f, 0.0f },
			{ 0.0f, 0.0f, 1.0f, 0.0f },
			{ 0.0f, 0.0f, 0.0f, 1.0f },
		};
		return Matrix4(temp);
	}

	/**
	 * @brief クォータニオンからの回転行列生成
	 */
	static Matrix4 CreateFromQuaternion(const class Quaternion& q);

	/**
	 * @brief 平行移動行列生成
	 */
	static Matrix4 CreateTranslation(const Vector3& trans)
	{
		float temp[4][4] =
		{
			{ 1.0f, 0.0f, 0.0f, 0.0f },
			{ 0.0f, 1.0f, 0.0f, 0.0f },
			{ 0.0f, 0.0f, 1.0f, 0.0f },
			{ trans.x, trans.y, trans.z, 1.0f }
		};
		return Matrix4(temp);
	}

	/**
	 * @brief 視点行列生成
	 */
	static Matrix4 CreateLookAt(const Vector3& eye, const Vector3& target, const Vector3& up)
	{
		Vector3 zaxis = Vector3::Normalize(target - eye);
		Vector3 xaxis = Vector3::Normalize(Vector3::Cross(up, zaxis));
		Vector3 yaxis = Vector3::Normalize(Vector3::Cross(zaxis, xaxis));
		Vector3 trans;
		trans.x = -Vector3::Dot(xaxis, eye);
		trans.y = -Vector3::Dot(yaxis, eye);
		trans.z = -Vector3::Dot(zaxis, eye);

		float temp[4][4] =
		{
			{ xaxis.x, yaxis.x, zaxis.x, 0.0f },
			{ xaxis.y, yaxis.y, zaxis.y, 0.0f },
			{ xaxis.z, yaxis.z, zaxis.z, 0.0f },
			{ trans.x, trans.y, trans.z, 1.0f }
		};
		return Matrix4(temp);
	}

	/**
	 * @brief 正射影投影行列生成
	 */
	static Matrix4 CreateOrtho(float _width, float _height, float _near, float _far)
	{
		float temp[4][4] =
		{
			{ 2.0f / _width, 0.0f, 0.0f, 0.0f },
			{ 0.0f, 2.0f / _height, 0.0f, 0.0f },
			{ 0.0f, 0.0f, 1.0f / (_far - _near), 0.0f },
			{ 0.0f, 0.0f, _near / (_near - _far), 1.0f }
		};
		return Matrix4(temp);
	}

	/**
	 * @brief 視野角による透視投影行列生成
	 */
	static Matrix4 CreatePerspectiveFOV(float _fovY, float _width, float _height, float _near, float _far)
	{
		float yScale = Math::Cot(_fovY / 2.0f);
		float xScale = yScale * _height / _width;
		float temp[4][4] =
		{
			{ xScale, 0.0f, 0.0f, 0.0f },
			{ 0.0f, yScale, 0.0f, 0.0f },
			{ 0.0f, 0.0f, _far / (_far - _near), 1.0f },
			{ 0.0f, 0.0f, -_near * _far / (_far - _near), 0.0f }
		};
		return Matrix4(temp);
	}

	/**
	 * @brief "シンプル" ビュー・プロジェクション行列生成
	 */
	static Matrix4 CreateSimpleViewProj(float width, float height)
	{
		float temp[4][4] =
		{
			{ 2.0f/width, 0.0f, 0.0f, 0.0f },
			{ 0.0f, 2.0f/height, 0.0f, 0.0f },
			{ 0.0f, 0.0f, 1.0f, 0.0f },
			{ 0.0f, 0.0f, 1.0f, 1.0f }
		};
		return Matrix4(temp);
	}
	
	/// 単位行列
	static const Matrix4 Identity;

	/**
	 * @brief 指定行列の逆行列を返す
	 * @param mat 元の行列
	 * @return 逆行列
	 */
	static Matrix4 CreateInverse(const Matrix4& mat)
	{
		Matrix4 inv = mat;
		inv.Invert();
		return inv;
	}
};

/**
 * @brief 単位クォータニオン
 */
class Quaternion
{
public:
	/// X成分
	float x;
	/// Y成分
	float y;
	/// Z成分
	float z;
	/// W成分
	float w;

	Quaternion()
	{
		*this = Quaternion::Identity;
	}

	explicit Quaternion(float inX, float inY, float inZ, float inW)
	{
		Set(inX, inY, inZ, inW);
	}

	explicit Quaternion(const Vector3& axis, float angle)
	{
		float scalar = Math::Sin(angle / 2.0f);
		x = axis.x * scalar;
		y = axis.y * scalar;
		z = axis.z * scalar;
		w = Math::Cos(angle / 2.0f);
	}

	/**
	 * @brief 成分を直接設定
	 */
	void Set(float inX, float inY, float inZ, float inW)
	{
		x = inX;
		y = inY;
		z = inZ;
		w = inW;
	}

	/**
	 * @brief 共役クォータニオン
	 */
	void Conjugate()
	{
		x *= -1.0f;
		y *= -1.0f;
		z *= -1.0f;
	}

	/**
	 * @brief 長さの2乗
	 */
	float LengthSq() const
	{
		return (x * x + y * y + z * z + w * w);
	}

	/**
	 * @brief 長さ
	 */
	float Length() const
	{
		return Math::Sqrt(LengthSq());
	}

	/**
	 * @brief 正規化
	 */
	void Normalize()
	{
		float length = Length();
		x /= length;
		y /= length;
		z /= length;
		w /= length;
	}

	/**
	 * @brief 正規化クォータニオンを返す
	 */
	static Quaternion Normalize(const Quaternion& q)
	{
		Quaternion retVal = q;
		retVal.Normalize();
		return retVal;
	}

	/**
	 * @brief 線形補間
	 */
	static Quaternion Lerp(const Quaternion& a, const Quaternion& b, float f)
	{
		Quaternion retVal;
		retVal.x = Math::Lerp(a.x, b.x, f);
		retVal.y = Math::Lerp(a.y, b.y, f);
		retVal.z = Math::Lerp(a.z, b.z, f);
		retVal.w = Math::Lerp(a.w, b.w, f);
		retVal.Normalize();
		return retVal;
	}

	/**
	 * @brief ドット積
	 */
	static float Dot(const Quaternion& a, const Quaternion& b)
	{
		return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
	}

	/**
	 * @brief 球面線形補間
	 */
	static Quaternion Slerp(const Quaternion& a, const Quaternion& b, float f)
	{
		float rawCosm = Quaternion::Dot(a, b);

		float cosom = -rawCosm;
		if (rawCosm >= 0.0f)
		{
			cosom = rawCosm;
		}

		float scale0, scale1;

		if (cosom < 0.9999f)
		{
			const float omega = Math::Acos(cosom);
			const float invSin = 1.f / Math::Sin(omega);
			scale0 = Math::Sin((1.f - f) * omega) * invSin;
			scale1 = Math::Sin(f * omega) * invSin;
		}
		else
		{
			scale0 = 1.0f - f;
			scale1 = f;
		}

		if (rawCosm < 0.0f)
		{
			scale1 = -scale1;
		}

		Quaternion retVal;
		retVal.x = scale0 * a.x + scale1 * b.x;
		retVal.y = scale0 * a.y + scale1 * b.y;
		retVal.z = scale0 * a.z + scale1 * b.z;
		retVal.w = scale0 * a.w + scale1 * b.w;
		retVal.Normalize();
		return retVal;
	}

	/**
	 * @brief クォータニオン合成（qの後にpを回転）
	 */
	static Quaternion Concatenate(const Quaternion& q, const Quaternion& p)
	{
		Quaternion retVal;
		Vector3 qv(q.x, q.y, q.z);
		Vector3 pv(p.x, p.y, p.z);
		Vector3 newVec = p.w * qv + q.w * pv + Vector3::Cross(pv, qv);
		retVal.x = newVec.x;
		retVal.y = newVec.y;
		retVal.z = newVec.z;
		retVal.w = p.w * q.w - Vector3::Dot(pv, qv);
		return retVal;
	}

	/// 単位クォータニオン
	static const Quaternion Identity;

	/// クォータニオン乗算（合成）
	friend Quaternion operator*(const Quaternion& left, const Quaternion& right)
	{
		return Concatenate(left, right);
	}

	/// クォータニオン乗算代入（合成）
	Quaternion& operator*=(const Quaternion& right)
	{
		*this = Concatenate(*this, right);
		return *this;
	}

	/// クォータニオン除算（rightの逆元を合成）
	friend Quaternion operator/(const Quaternion& left, const Quaternion& right)
	{
		return Concatenate(left, Inverse(right));
	}

	/// クォータニオン除算代入
	Quaternion& operator/=(const Quaternion& right)
	{
		*this = Concatenate(*this, Inverse(right));
		return *this;
	}

#if 0
	/// クォータニオン加算（互換: 回転合成）
	friend Quaternion operator+(const Quaternion& left, const Quaternion& right)
	{
		return left * right;
	}

	/// クォータニオン減算（互換: rightの逆元を合成）
	friend Quaternion operator-(const Quaternion& left, const Quaternion& right)
	{
		return left / right;
	}

	// 既存コード互換（必要なら残す）
	Quaternion& operator+=(const Quaternion& right)
	{
		return (*this *= right);
	}

	Quaternion& operator-=(const Quaternion& right)
	{
		return (*this /= right);
	}
#endif

	//Matrix4から回転成分を抽出してクォータニオンに変換
	static Quaternion GetRotation(const Matrix4& mat)
	{
		// スケールの抽出（行ベクトル規約：各行が基底軸）
		Vector3 scale(
			Vector3(mat.mat[0][0], mat.mat[0][1], mat.mat[0][2]).Length(),
			Vector3(mat.mat[1][0], mat.mat[1][1], mat.mat[1][2]).Length(),
			Vector3(mat.mat[2][0], mat.mat[2][1], mat.mat[2][2]).Length()
		);
		float sx = Math::NearZero(scale.x) ? 1.0f : scale.x;
		float sy = Math::NearZero(scale.y) ? 1.0f : scale.y;
		float sz = Math::NearZero(scale.z) ? 1.0f : scale.z;

		// スケールを除去した回転行列
		// 行ベクトル規約のため、標準公式（列ベクトル規約）用に転置して読み替える
		float r00 = mat.mat[0][0] / sx, r10 = mat.mat[0][1] / sx, r20 = mat.mat[0][2] / sx;
		float r01 = mat.mat[1][0] / sy, r11 = mat.mat[1][1] / sy, r21 = mat.mat[1][2] / sy;
		float r02 = mat.mat[2][0] / sz, r12 = mat.mat[2][1] / sz, r22 = mat.mat[2][2] / sz;

		Quaternion q;
		float trace = r00 + r11 + r22;
		if (trace > 0.0f)
		{
			float s = Math::Sqrt(trace + 1.0f) * 2.0f; // s = 4*w
			q.w = 0.25f * s;
			q.x = (r21 - r12) / s;
			q.y = (r02 - r20) / s;
			q.z = (r10 - r01) / s;
		}
		else if (r00 > r11 && r00 > r22)
		{
			float s = Math::Sqrt(1.0f + r00 - r11 - r22) * 2.0f; // s = 4*x
			q.w = (r21 - r12) / s;
			q.x = 0.25f * s;
			q.y = (r01 + r10) / s;
			q.z = (r02 + r20) / s;
		}
		else if (r11 > r22)
		{
			float s = Math::Sqrt(1.0f + r11 - r00 - r22) * 2.0f; // s = 4*y
			q.w = (r02 - r20) / s;
			q.x = (r01 + r10) / s;
			q.y = 0.25f * s;
			q.z = (r12 + r21) / s;
		}
		else
		{
			float s = Math::Sqrt(1.0f + r22 - r00 - r11) * 2.0f; // s = 4*z
			q.w = (r10 - r01) / s;
			q.x = (r02 + r20) / s;
			q.y = (r12 + r21) / s;
			q.z = 0.25f * s;
		}

		q.Normalize();
		// 符号の安定化：wを正にして半球を固定
		if (q.w < 0.0f)
		{
			q.x = -q.x;
			q.y = -q.y;
			q.z = -q.z;
			q.w = -q.w;
		}
		const float eps = 1e-5f;
		if (Math::NearZero(q.x, eps)) q.x = 0.0f;
		if (Math::NearZero(q.y, eps)) q.y = 0.0f;
		if (Math::NearZero(q.z, eps)) q.z = 0.0f;
		return q;
	}

	/**
	 * @brief 指定したfrom→to方向を向くMatrixsを生成
	 * @param from 現在位置（カメラ位置など）
	 * @param to ターゲット位置
	 * @param up 上方向ベクトル
	 * @return from→to方向を向くMatrixs
	 */
	static Matrix4 CreateLookAtMatrix(const Vector3& from, const Vector3& to, const Vector3& up)
	{
		// forwardベクトル
		Vector3 forward = Vector3::Normalize(to - from);
		// rightベクトル
		Vector3 right = Vector3::Normalize(Vector3::Cross(up, forward));
		// upベクトル再計算（直交化）
		Vector3 upVec = Vector3::Cross(forward, right);
		float rotMat[4][4] = {
			{ right.x,   right.y,   right.z,   0.0f },
			{ upVec.x,   upVec.y,   upVec.z,   0.0f },
			{ forward.x, forward.y, forward.z, 0.0f },
			{ 0.0f,      0.0f,      0.0f,      1.0f }
		};
		return Matrix4(rotMat);
	}


	/**
	 * @brief 指定したfrom→to方向を向くクォータニオンを生成
	 * @param from 現在位置（カメラ位置など）
	 * @param to ターゲット位置
	 * @param up 上方向ベクトル
	 * @return from→to方向を向くクォータニオン
	 */
	static Quaternion CreateLookAt(const Vector3& from, const Vector3& to, const Vector3& up)
	{
		// forwardベクトル
		Vector3 forward = Vector3::Normalize(to - from);
		// rightベクトル
		Vector3 right = Vector3::Normalize(Vector3::Cross(up, forward));
		// upベクトル再計算（直交化）
		Vector3 upVec = Vector3::Cross(forward, right);

		// 回転行列を作成
		float rotMat[4][4] = {
			{ right.x,   right.y,   right.z,   0.0f },
			{ upVec.x,   upVec.y,   upVec.z,   0.0f },
			{ forward.x, forward.y, forward.z, 0.0f },
			{ 0.0f,      0.0f,      0.0f,      1.0f }
		};
		Matrix4 mat(rotMat);
		return Quaternion::GetRotation(mat);
	}

	/**
	 * @brief 逆クォータニオンを返す
	 * @return 逆クォータニオン
	 */
	static Quaternion Inverse(const Quaternion& q)
	{
		// 共役を計算
		Quaternion conj = q;
		conj.Conjugate();
		float lenSq = q.LengthSq();
		if (!Math::NearZero(lenSq))
		{
			conj.x /= lenSq;
			conj.y /= lenSq;
			conj.z /= lenSq;
			conj.w /= lenSq;
		}
		return conj;
	}

	// Quaternion class 内に追加
	static Quaternion CreateFromForwardUp(
		const Vector3& forward,
		const Vector3& up = Vector3::UnitZ,
		const Vector3& localForwardAxis = Vector3::UnitX)
	{
		if (Math::NearZero(forward.LengthSq()))
		{
			return Quaternion::Identity;
		}

		Vector3 fwd = forward;
		fwd.Normalize();

		Vector3 localFwd = localForwardAxis;
		if (Math::NearZero(localFwd.LengthSq()))
		{
			localFwd = Vector3::UnitX;
		}
		localFwd.Normalize();

		Quaternion baseRot;
		float dot = Vector3::Dot(localFwd, fwd);
		dot = Math::Clamp(dot, -1.0f, 1.0f);

		if (dot > 0.9999f)
		{
			baseRot = Quaternion::Identity;
		}
		else if (dot < -0.9999f)
		{
			baseRot = Quaternion(Vector3::UnitZ, Math::Pi);
		}
		else
		{
			Vector3 axis = Vector3::Cross(localFwd, fwd);
			axis.Normalize();
			baseRot = Quaternion(axis, Math::Acos(dot));
		}

		if (Math::NearZero(up.LengthSq()))
		{
			baseRot.Normalize();
			return baseRot;
		}

		Vector3 desiredUp = up;
		desiredUp.Normalize();
		desiredUp -= fwd * Vector3::Dot(desiredUp, fwd);
		if (Math::NearZero(desiredUp.LengthSq()))
		{
			baseRot.Normalize();
			return baseRot;
		}
		desiredUp.Normalize();

		Vector3 currentUp = Vector3::Transform(Vector3::UnitZ, baseRot);
		currentUp -= fwd * Vector3::Dot(currentUp, fwd);
		if (Math::NearZero(currentUp.LengthSq()))
		{
			baseRot.Normalize();
			return baseRot;
		}
		currentUp.Normalize();

		float cosTheta = Vector3::Dot(currentUp, desiredUp);
		cosTheta = Math::Clamp(cosTheta, -1.0f, 1.0f);
		if (cosTheta > 0.9999f)
		{
			baseRot.Normalize();
			return baseRot;
		}

		float angle = Math::Acos(cosTheta);
		float sign = Vector3::Dot(Vector3::Cross(currentUp, desiredUp), fwd) < 0.0f ? -1.0f : 1.0f;
		Quaternion twist(fwd, angle * sign);

		Quaternion out = Quaternion::Concatenate(baseRot, twist);
		out.Normalize();
		return out;
	}
};

/**
 * @namespace Color
 * @brief 標準色定数
 */
namespace Color
{
	/// 黒
	static const Vector3 Black(0.0f, 0.0f, 0.0f);
	/// 白
	static const Vector3 White(1.0f, 1.0f, 1.0f);
	/// 赤
	static const Vector3 Red(1.0f, 0.0f, 0.0f);
	/// 緑
	static const Vector3 Green(0.0f, 1.0f, 0.0f);
	/// 青
	static const Vector3 Blue(0.0f, 0.0f, 1.0f);
	/// 黄
	static const Vector3 Yellow(1.0f, 1.0f, 0.0f);
	/// 明るい黄
	static const Vector3 LightYellow(1.0f, 1.0f, 0.88f);
	/// 明るい青
	static const Vector3 LightBlue(0.68f, 0.85f, 0.9f);
	/// 明るいピンク
	static const Vector3 LightPink(1.0f, 0.71f, 0.76f);
	/// 明るい緑
	static const Vector3 LightGreen(0.56f, 0.93f, 0.56f);
}
