#include "Disk.h"
#include "SceneObject.h"

Disk::Disk(SceneObject* pSceneObject, float radius)
	: Primitive(pSceneObject), mRadius(radius)
{
	
}

bool Disk::Intersect(Ray ray, Intersection& isect) const
{
	// rayת��Բ�̵ľֲ��ռ䣺
	Ray r = m_pSceneObject->GetWorldToObject() * ray;

	// t 
	if (fabs(r.d.z) < 1e-6f) // ������Բ������ƽ��ƽ�У��޽���
		return false;

	float t = -r.o.z / r.d.z; // Բ������ƽ���z=0

	if (t < r.mint || t > r.maxt) // ���㲻�����ߵ���Ч��Χ��
		return false;
	
	Vector3f p = r.o + t * r.d; // ����λ�ã��ֲ��ռ䣩
	// �жϽ����Ƿ���Բ���ڣ� | p | <= radius
	if (glm::dot(p, p) > mRadius * mRadius) // ������Բ����
		return false;

	isect.position = Vector3f(m_pSceneObject->GetObjectToWorld() * Vector4f(p, 1.0f)); // ����λ�ã�����ռ䣩
	isect.normal = glm::normalize(Vector3f(m_pSceneObject->GetObjectToWorld() * Vector4f(0, 0, 1, 0))); // Բ�̵ķ��ߣ�����ռ䣩
	isect.shadingNormal = isect.normal;

	isect.t = t;
	
	float phi = std::atan2(p.y, p.x);
	if (phi < 0)
		phi += 2 * PI;

	isect.uv.x = phi / (2 * PI);
	isect.uv.y = glm::length(p) / mRadius;

	Vector3f dpdu(-p.y, p.x, 0);
	isect.tangent = m_pSceneObject->GetObjectToWorld() * Vector4f(dpdu, 0);
	isect.tangent = glm::normalize(isect.tangent);

	return true;
}

void Disk::Sample(Vector3f& p, Vector3f& normal, float& pdf) const
{
	Vector2f p2 = UniformSampleDisk(mRadius);
	p = Vector3f(p2.x, p2.y, 0);

	// ת���������꣺
	p = Vector3f(m_pSceneObject->GetObjectToWorld() * Vector4f(p, 1.0f));
    normal = glm::normalize(Vector3f(m_pSceneObject->GetObjectToWorld() * Vector4f(0, 0, 1, 0)));
    pdf = 1.0f / (PI * mRadius * mRadius);
}


AABB Disk::GetBounds() const
{
	// Բ���ھֲ��ռ�λ��z=0ƽ���ϣ�ȡ��������ε�4���ǵ�任������ռ�
	const float r = mRadius;
	Vector3f corners[4] = {
		{ -r, -r, 0 }, {  r, -r, 0 }, {  r,  r, 0 }, { -r,  r, 0 },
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
