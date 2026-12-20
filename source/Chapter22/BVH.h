#pragma once
#include "SceneObject.h"
#include <vector>

class Scene;

class BVH
{
public:
	enum SplitMethod
	{
		SplitMethod_Middle,
        SplitMethod_EqualCount,
	};

	struct Node
	{
		AABB aabb;
		
		int start;
		int count;


		Node* pLeftChild = nullptr;
		Node* pRightChild = nullptr;
	};

public:
	BVH(Scene* pScene, SplitMethod splitMethod);
	~BVH();
	Primitive* RayIntersect(Ray ray, Intersection& isect) const;

private:
	Node* BuildNode(int start, int count);
	AABB ComputePrimitivesBounds(int start, int count) const;
	Primitive* RayNodeIntersect(Node* pNode, Ray& ray, Intersection& isect) const;
	static void ReleaseNode(Node* pNode);

	Node* mRootNode = nullptr;

	std::vector<Primitive*> mPrimitives;

	SplitMethod mSplitMethod;
};

