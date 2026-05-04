#pragma once
#include "BitArray.h"

namespace FixedAllocator
{
	struct FixedAllocator
	{
		size_t m_sizeBlock;
		size_t m_numBlock;
		void* m_FAmemPool;
		BitArray m_FABitArray;

		FixedAllocator(size_t i_sizeBlock, size_t i_numBlock, void* i_memory);
		~FixedAllocator();

		void* alloc();
		void free(void* i_ptr);
		bool Contains(void* i_ptr) const;
	};
	
	void Destroy(FixedAllocator* i_FA);

	//void CreateAllocators(void* i_pHeapMemory, size_t i_sizeHeapMemory, 
	//	unsigned int i_OptionalDescriptors);
	//void* CreateFixedAllocators(size_t i_sizeBlock, size_t i_numBlock, 
	//	HeapManagerProxy::HeapManager* pDefaultHeap);
	//FixedAllocator* FindAllocator(size_t i_size);
}