#pragma once
#include <vector>

class MemoryPool
{
public:

	static constexpr size_t ChunkSize = 4096;

	void* Allocate(size_t size)
	{
		if (mChunks.empty() || mCurrentPosition + size > ChunkSize)
		{
			uint8_t* mem = (uint8_t*)std::malloc(ChunkSize);
			mChunks.push_back(mem);
			mCurrentPosition = 0;
		}

		void* allocatedMemory = mChunks.back() + mCurrentPosition;
		mCurrentPosition += size;
		return allocatedMemory;
	}

	~MemoryPool()
	{
		for (uint8_t* pChunk : mChunks)
		{
			std::free(pChunk);
		}
	}

	static MemoryPool& GetInstance()
    {
        static MemoryPool instance;
        return instance;
    }

private:
	// chunk
	std::vector<uint8_t*>	mChunks;
	int mCurrentPosition = 0;
};

