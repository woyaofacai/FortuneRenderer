#include "Scene.h"
#include "Octree.h"
#include "BVH.h"

SceneObject* Scene::CreateSceneObject(const Vector3f& position, const Vector3f& euler, float scale)
{
	SceneObject* pSceneObject = new SceneObject(position, euler, scale);
	mSceneObjects.push_back(pSceneObject);
	return pSceneObject;
}

Texture* Scene::GetOrCreateTexture(const std::string& filePath)
{
	if (mTextures.find(filePath) != mTextures.end())
    {
        return mTextures[filePath];
    }
    
    Texture* pTexture = Texture::CreateFromFile(filePath);
	if (pTexture == nullptr)
		return nullptr;

	mTextures[filePath] = pTexture;
	return pTexture;
}

AABB Scene::GetBounds() const
{
	AABB aabb;
	for (SceneObject* pSceneObject : mSceneObjects)
	{
		AABB objectBounds = pSceneObject->GetBounds();
		aabb.min = glm::min(aabb.min, objectBounds.min);
		aabb.max = glm::max(aabb.max, objectBounds.max);
	}
	return aabb;
}

void Scene::BuildOctree()
{
	mOctree = new Octree(this);
}

void Scene::BuildBVH()
{
	mBVH = new BVH(this, BVH::SplitMethod_Middle);
}

Scene::~Scene()
{
	if (mOctree)
	{
		delete mOctree;
	}

	if (mBVH)
	{
		delete mBVH;
	}

	for (SceneObject* pSceneObject : mSceneObjects)
		delete pSceneObject;

	for (Light* pLight : mLights)
		delete pLight;

	// 删除材质
	for (auto& pair : mMaterials)
	{
		delete pair.second;
	}

	// 删除纹理
	for (auto& pair : mTextures)
	{
		delete pair.second;
	}
}

SceneObject* Scene::Intersect(Ray ray, Intersection& isect) const
{
	SceneObject* pHitObject = nullptr;
	if (mOctree)
	{
		Primitive* pHitPrimitive = mOctree->RayIntersect(ray, isect);
		if (pHitPrimitive)
		{
			pHitObject = pHitPrimitive->GetSceneObject();
		}
	}
	else if (mBVH)
	{
		Primitive* pHitPrimitive = mBVH->RayIntersect(ray, isect);
		if (pHitPrimitive)
		{
			pHitObject = pHitPrimitive->GetSceneObject();
		}
	}
	else
	{
		for (const auto pSceneObject : mSceneObjects)
		{
			if (pSceneObject->Intersect(ray, isect))
			{
				ray.maxt = isect.t;
				pHitObject = pSceneObject;
			}
		}
	}
	
	return pHitObject;
}