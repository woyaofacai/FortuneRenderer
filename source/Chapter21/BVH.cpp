#include "BVH.h"
#include "Scene.h"
#include "MemoryPool.h"
static constexpr int MaxPrimitivesPerNode = 3;

BVH::BVH(Scene* pScene, SplitMethod splitMethod)
	: mSplitMethod(splitMethod)
{
	for (SceneObject* pSceneObject : pScene->GetSceneObjects())
	{
		//for (Primitive* pPrimitive : pSceneObject->GetPrimitives())
		//{
		//	mPrimitives.push_back(pPrimitive);
		//}

		const std::vector<Primitive*>& primitives = pSceneObject->GetPrimitives();
		mPrimitives.insert(mPrimitives.end(), primitives.begin(), primitives.end());
	}

	mRootNode = BuildNode(0, mPrimitives.size());
}

BVH::~BVH()
{
	ReleaseNode(mRootNode);
}

BVH::Node* BVH::BuildNode(int start, int count)
{
	void* mem = MemoryPool::GetInstance().Allocate(sizeof(Node));
	Node* pNode = new (mem) Node();
	pNode->start = start;
	pNode->count = count;
	pNode->aabb = ComputePrimitivesBounds(start, count);

	if (count <= MaxPrimitivesPerNode)
	{
		return pNode;
	}

	// 选择分割轴：
	int axis = 0;
	Vector3f aabbSize = pNode->aabb.max - pNode->aabb.min;
	if (aabbSize.y > aabbSize.x)
		axis = 1;
	if (aabbSize.z > aabbSize[axis])
		axis = 2;

	// Partition算法：

	if (mSplitMethod == SplitMethod_Middle)
	{
		float middle = (pNode->aabb.max[axis] + pNode->aabb.min[axis]) * 0.5f;
		auto split = std::partition(mPrimitives.begin() + start, mPrimitives.begin() + start + count,
			[axis, middle](const Primitive* pPrimitive) {
				float center = pPrimitive->GetCenter()[axis];
				return center < middle;
			});

		int leftCount = split - (mPrimitives.begin() + start);
		int rightCount = count - leftCount;

		if (leftCount > 0 && rightCount > 0)
		{
			pNode->pLeftChild = BuildNode(start, leftCount);
            pNode->pRightChild = BuildNode(start + leftCount, rightCount);
			return pNode;
		}
	}


	{
		int leftCount = count / 2;
		std::nth_element(mPrimitives.begin() + start, mPrimitives.begin() + start + leftCount,
			mPrimitives.begin() + start + count, [axis](const Primitive* p1, const Primitive* p2) {

				Vector3f c1 = p1->GetCenter();
				Vector3f c2 = p2->GetCenter();
				return c1[axis] < c2[axis];
			});

		pNode->pLeftChild = BuildNode(start, leftCount);
		pNode->pRightChild = BuildNode(start + leftCount, count - leftCount);

	}
	
	return pNode;
}

AABB BVH::ComputePrimitivesBounds(int start, int count) const
{
	AABB aabb;
	for (int i = start; i < start + count; i++)
	{
		const Primitive* pPrimitive = mPrimitives[i];
		AABB bounds = pPrimitive->GetBounds();
		aabb.max = glm::max(aabb.max, bounds.max);
		aabb.min = glm::min(aabb.min, bounds.min);
	}

	return aabb;
}


Primitive* BVH::RayIntersect(Ray ray, Intersection& isect) const
{
	return RayNodeIntersect(mRootNode, ray, isect);
}

Primitive* BVH::RayNodeIntersect(Node* pNode, Ray& ray, Intersection& isect) const
{
	if (!RayAabbIntersect(ray, pNode->aabb))
	{
		return nullptr;
	}

	// 叶子节点：
	if (pNode->pLeftChild == nullptr && pNode->pRightChild == nullptr)
	{
		Primitive* pHitPrimitive = nullptr;

		for (int i = pNode->start; i < pNode->start + pNode->count; i++)
		{
			Primitive* pPrimitive = mPrimitives[i];
			if (pPrimitive->Intersect(ray, isect))
			{
				ray.maxt = isect.t;
				pHitPrimitive = pPrimitive;
			}
		}

		return pHitPrimitive;
	}

	// 中间节点：
	Primitive* pLeftHit = RayNodeIntersect(pNode->pLeftChild, ray, isect);
	Primitive* pRightHit = RayNodeIntersect(pNode->pRightChild, ray, isect);

	if (pRightHit)
		return pRightHit;

	return pLeftHit;
}

void BVH::ReleaseNode(Node* pNode)
{
	if (pNode->pLeftChild)
	{
		ReleaseNode(pNode->pLeftChild);
	}

	if (pNode->pRightChild)
	{
		ReleaseNode(pNode->pRightChild);
	}

	//delete pNode;
	pNode->~Node();
}
