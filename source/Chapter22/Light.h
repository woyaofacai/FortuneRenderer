#pragma once
#include "Ray.h"

class SceneObject;
class Texture;

class Light
{
public:
	virtual Color GetRadiance(const Vector3f& p, const Vector3f& n, Vector3f& sourcePos, float& pdf) const = 0;
};

// 平行光
class DirectionalLight : public Light
{
public:
	DirectionalLight(const Vector3f& direction, const Color& radiance)
		: mDirection(glm::normalize(direction)), mRadiance(radiance) {}

	Color GetRadiance(const Vector3f& p, const Vector3f& n, Vector3f& sourcePos, float& pdf) const override;

private:
	Vector3f mDirection; // 光线方向，单位向量
	Color mRadiance; // 光照强度
};

// 点光源
class PointLight : public Light
{
public:
	PointLight(const Vector3f& position, const Color& intensity, const Vector3f& attenuations)
		: mPosition(position), mIntensity(intensity), mAttenuations(attenuations) {}

	Color GetRadiance(const Vector3f& p, const Vector3f& n, Vector3f& sourcePos, float& pdf) const override;

private:
	Vector3f	mPosition; // 光源位置
	Color		mIntensity; // 光照强度
	Vector3f	mAttenuations; // 衰减系数，分别为A, B, C
};

// 聚光灯
class SpotLight : public Light
{
public:
	// 构造函数
	SpotLight(const Vector3f& position, const Vector3f& direction, const Color& intensity,
		float innerAngle, float outerAngle, const Vector3f& attenuations)
		: mPosition(position), mDirection(glm::normalize(direction)), mIntensity(intensity),
		mCosInnerAngle(std::cos(innerAngle))
		, mCosOuterAngle(std::cos(outerAngle)),
		mAttenuations(attenuations)
	{
	}

	virtual Color GetRadiance(const Vector3f& p, const Vector3f& n, Vector3f& sourcePos, float& pdf) const override;

private:
	Vector3f	mDirection; // 光线方向，单位向量
	Vector3f	mPosition; // 光源位置
	Color		mIntensity; // 光照强度

	float		mCosInnerAngle; // 内角度，单位为弧度, alpha
	float		mCosOuterAngle; // 外角度，单位为弧度, beta

	Vector3f	mAttenuations; // 衰减系数，分别为A, B, C
};

// 面光源
class AreaLight : public Light
{
public:
	AreaLight(SceneObject* pSceneObject) 
		: m_pSceneObject(pSceneObject) {}

	virtual Color GetRadiance(const Vector3f& p, const Vector3f& n, Vector3f& sourcePos, float& pdf) const override;

private:
	SceneObject* m_pSceneObject;
};

class EnvironmentalLight : public Light
{
public:
	EnvironmentalLight(Texture* pEnvMap, const Color& intensity)
		: m_pEnvMap(pEnvMap), mIntensity(intensity) {}

    virtual Color GetRadiance(const Vector3f& p, const Vector3f& n, Vector3f& sourcePos, float& pdf) const override;

	Color Sample(const Vector3f& w) const;

private:
	Texture*	m_pEnvMap;
	Color		mIntensity;
};