#include "Light.h"
#include "SceneObject.h"
#include "Texture.h"

Color DirectionalLight::GetRadiance(const Vector3f& p, const Vector3f& n, Vector3f& sourcePos, float& pdf) const
{
	sourcePos = p - mDirection * 100000.0f; // 假设光源在无限远处，沿着光线方向
	pdf = 1.0f;
	return mRadiance;
}

Color PointLight::GetRadiance(const Vector3f& p, const Vector3f& n, Vector3f& sourcePos, float& pdf) const
{
	sourcePos = mPosition;
	float R = glm::length(p - mPosition);
	float attenuation = 1.0f / (mAttenuations.z + mAttenuations.y * R + mAttenuations.x * R * R);
	pdf = 1.0f;
	return mIntensity * attenuation;
}

Color SpotLight::GetRadiance(const Vector3f& p, const Vector3f& n, Vector3f& sourcePos, float& pdf) const
{
	sourcePos = mPosition;
	// 距离衰减, k1
	float R = glm::length(p - mPosition);
	float k1 = 1.0f / (mAttenuations.z + mAttenuations.y * R + mAttenuations.x * R * R);

	// 角度衰减, k2
	Vector3f L = glm::normalize(p - mPosition);
	float cosTheta = glm::dot(L, mDirection);

	float k2 = (cosTheta - mCosOuterAngle) / (mCosInnerAngle - mCosOuterAngle);
	pdf = 1.0f;

	return mIntensity * k1 * glm::clamp(k2, 0.0f, 1.0f);
}

Color AreaLight::GetRadiance(const Vector3f& p, const Vector3f& n, Vector3f& sourcePos, float& pdf) const
{
	Vector3f A;
	Vector3f normalA;
	float pdf_A;
	m_pSceneObject->Sample(A, normalA, pdf_A);

	sourcePos = A;

	Vector3f d = p - A;
	float R = glm::length(d);
	d /= std::max(1e-5f, R);

	float cosThetaA = glm::dot(d, normalA);
	if (cosThetaA < 1e-5f)
	{
		pdf = 0.0f;
		return Color(0.0f);
	}

	pdf = R * R * pdf_A / cosThetaA;
	return m_pSceneObject->GetEmissive();
}

Color EnvironmentalLight::GetRadiance(const Vector3f& p, const Vector3f& n, Vector3f& sourcePos, float& pdf) const
{
	Vector3f w = UniformSampleSphere();
	if (glm::dot(w, n) < 0)
	{
		w = -w;
	}

	Color radiance = Sample(w);
	sourcePos = p + w * 100000.0f;
	pdf = 1.0f / (2 * PI);
	return radiance;
}

Color EnvironmentalLight::Sample(const Vector3f& w) const
{
	if (m_pEnvMap == nullptr)
		return mIntensity;

	float theta = std::acosf(glm::clamp(w.y, -1.0f, 1.0f));
	float phi = std::atan2f(w.x, w.z); // [-pi, pi]
	if (phi < 0)
		phi += 2 * PI; // (0, 2pi)

	float u = phi / (2 * PI);
	float v = theta / PI;

	return m_pEnvMap->Sample<Color>(Vector2f(u, v)) * mIntensity;
}
