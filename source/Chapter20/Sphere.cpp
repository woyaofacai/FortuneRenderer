#include "Sphere.h"
#include "Disk.h"
#include "SceneObject.h"

Sphere::Sphere(SceneObject* pSceneObject, float R)
	: Primitive(pSceneObject), mRadius(R)
{
	
}


bool Sphere::Intersect(Ray ray, Intersection& isect) const
{
	// rayת������ľֲ��ռ䣺
	Ray r = m_pSceneObject->GetWorldToObject() * ray;

	float A = glm::dot(r.d, r.d);
	float B = 2.0f * glm::dot(r.d, r.o);
	float C = glm::dot(r.o, r.o) - mRadius * mRadius;

	float delta = B * B - 4.0f * A * C;
	if (delta < 0.0f)
		return false;
	
	float sqrtDelta = sqrtf(delta);
	float t1 = (-B - sqrtDelta) / (2.0f * A);
	float t2 = (-B + sqrtDelta) / (2.0f * A);

	// t1 < t2:
	if (t2 < r.mint)
		return false;

	if (t1 > r.maxt)
		return false;

	float t = t1;
	if (t < r.mint)
	{
		t = t2;
		if (t > r.maxt)
			return false;
	}

	Vector3f p = r.o + t * r.d; // ����λ�ã��ֲ��ռ䣩
	Vector3f n = glm::normalize(p); // ���㷨�ߣ��ֲ��ռ䣩

	isect.position = Vector3f(m_pSceneObject->GetObjectToWorld() * Vector4f(p, 1.0f)); // ����λ�ã�����ռ䣩
	isect.normal = glm::normalize(Vector3f(m_pSceneObject->GetObjectToWorld() * Vector4f(n, 0.0f))); // ���㷨�ߣ�����ռ䣩
	isect.shadingNormal = isect.normal;
	isect.t = t;

	float theta = std::acos(n.z);
	float phi = std::atan2(p.y, p.x); // [-pi, pi]
	if (phi < 0)
		phi += 2 * PI; // (0, 2pi)

	isect.uv.x = phi * INV_PI * 0.5f;
	isect.uv.y = theta * INV_PI;

	// dpdu:
	Vector3f dpdu(-p.y, p.x, 0);
	isect.tangent = m_pSceneObject->GetObjectToWorld() * Vector4f(dpdu, 0);
	isect.tangent = glm::normalize(isect.tangent);

	return true;
}

void Sphere::Sample(Vector3f& p, Vector3f& normal, float& pdf) const
{
	p = UniformSampleSphere();
	normal = p;
	p *= mRadius;

	// ת������ռ䣺
	p = Vector3f(m_pSceneObject->GetObjectToWorld() * Vector4f(p, 1.0f));
    normal = glm::normalize(Vector3f(m_pSceneObject->GetObjectToWorld() * Vector4f(normal, 0.0f)));
    pdf = 1.0f / (4.0f * PI * mRadius * mRadius);
}

AABB Sphere::GetBounds() const
{
	const float r = mRadius;
	Vector3f corners[8] = {
		{ -r, -r, -r }, {  r, -r, -r }, { -r,  r, -r }, {  r,  r, -r },
		{ -r, -r,  r }, {  r, -r,  r }, { -r,  r,  r }, {  r,  r,  r },
	};

	Matrix4x4 toWorld = m_pSceneObject->GetObjectToWorld();

	AABB aabb;
	for (const Vector3f& c : corners)
	{
		Vector3f w = Vector3f(toWorld * Vector4f(c, 1.0f));
		aabb.min = glm::min(aabb.min, w);
		aabb.max = glm::max(aabb.max, w);
	}

	return aabb;
}

