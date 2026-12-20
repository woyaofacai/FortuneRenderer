#include "Triangle.h"
#include "SceneObject.h"

Triangle::Triangle(SceneObject* pSceneObject, const Vector3f positions[], 
	const Vector2f uvs[], const Vector3f normals[])
	: Primitive(pSceneObject)
{
	Matrix4x4 worldMatrix = pSceneObject->GetObjectToWorld();

	for (int i = 0; i < 3; i++)
	{
		mPositions[i] = Vector3f(worldMatrix * Vector4f(positions[i], 1.0f));
		mTexCoords[i] = uvs[i];

		
	}

	// 计算三角形的法线：
	Vector3f edge1 = mPositions[1] - mPositions[0];
	Vector3f edge2 = mPositions[2] - mPositions[0];
	mNormal = glm::normalize(glm::cross(edge1, edge2));
	mArea = 0.5f * glm::length(glm::cross(edge1, edge2));

	// 求dp/du
	float du1 = mTexCoords[1].x - mTexCoords[0].x;
	float dv1 = mTexCoords[1].y - mTexCoords[0].y;
	float du2 = mTexCoords[2].x - mTexCoords[0].x;
    float dv2 = mTexCoords[2].y - mTexCoords[0].y;

	float det = du1 * dv2 - du2 * dv1;
	if (fabs(det) < 1e-10f)
	{
		mTangent = Vector3f(1.0f, 0, 0);
	}
	else
	{
		mTangent = (dv2 * edge1 - dv1 * edge2) / det;
		mTangent = glm::normalize(mTangent);
	}

	for (int i = 0; i < 3; i++)
	{
		if (glm::dot(normals[i], normals[i]) < 1e-8f)
		{
			mNormals[i] = mNormal;
		}
		else
		{
			mNormals[i] = glm::normalize(Vector3f(worldMatrix * Vector4f(normals[i], 0)));
		}
	}
}

bool Triangle::Intersect(Ray ray, Intersection& isect) const
{
	Vector3f p0 = mPositions[0];
	Vector3f p1 = mPositions[1];
	Vector3f p2 = mPositions[2];

	Vector3f e1 = p1 - p0;
	Vector3f e2 = p2 - p0;
	Vector3f s = ray.o - p0;

	Vector3f s1 = cross(ray.d, e2);
	Vector3f s2 = cross(s, e1);

	float det = dot(s1, e1);
	if (fabs(det) < 1e-6f) // 射线与三角形所在平面平行，无交点
		return false;

	float invDet = 1.0f / det;
	float b1 = dot(s1, s) * invDet;
	float b2 = dot(s2, ray.d) * invDet;
	float t = dot(s2, e2) * invDet;

	if (t < ray.mint || t > ray.maxt) // 交点不在射线的有效范围内
		return false;

	float b0 = 1.0f - b1 - b2;
	if (b1 < 0.0f || b2 < 0.0f || b0 < 0.0f) // 交点在三角形外
		return false;

	isect.position = ray.o + t * ray.d; // 交点位置
	isect.normal = mNormal; // 交点法线
	isect.shadingNormal = glm::normalize(b0 * mNormals[0] + b1 * mNormals[1] + b2 * mNormals[2]);

	isect.tangent = mTangent; // 交点处的切线
	isect.uv = b0 * mTexCoords[0] + b1 * mTexCoords[1] + b2 * mTexCoords[2];
	isect.t = t;
	
	return true;
}

void Triangle::Sample(Vector3f& p, Vector3f& normal, float& pdf) const
{
	p = UniformSampleTriangle(mPositions[0], mPositions[1], mPositions[2]);
	normal = mNormal;
	pdf = 1.0f / mArea;
}

AABB Triangle::GetBounds() const
{
	AABB aabb;
	aabb.min = glm::min(mPositions[0], glm::min(mPositions[1], mPositions[2]));
	aabb.max = glm::max(mPositions[0], glm::max(mPositions[1], mPositions[2]));
    return aabb;
}

Vector3f Triangle::GetCenter() const
{
	return (mPositions[0] + mPositions[1] + mPositions[2]) / 3.0f;
}
