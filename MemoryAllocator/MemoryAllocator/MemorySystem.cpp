#pragma once

#include "MemorySystem.h"
#include "FixedAllocator.h"
#include <cassert>

HeapManagerProxy::HeapManager* HeapMemory = nullptr;
FixedAllocator::FixedAllocator* FAArray[3] = { nullptr, nullptr, nullptr };

bool InitializeMemorySystem(void * i_pHeapMemory, size_t i_sizeHeapMemory, 
	unsigned int i_OptionalNumDescriptors)
{
	// create your HeapManager and FixedSizeAllocators
	HeapMemory = HeapManagerProxy::CreateHeapManager(i_pHeapMemory, i_sizeHeapMemory, 
		i_OptionalNumDescriptors);

	InitializeFixedAllocators();
	
	return true;
}

void InitializeFixedAllocators()
{
	void* _16Block = HeapManagerProxy::alloc(HeapMemory, 16 * 100);
	assert(_16Block);
	FAArray[0] = new FixedAllocator::FixedAllocator(16, 100, _16Block);

	void* _32Block = HeapManagerProxy::alloc(HeapMemory, 32 * 200);
	assert(_32Block);
	FAArray[1] = new FixedAllocator::FixedAllocator(32, 200, _32Block);

	void* _96Block = HeapManagerProxy::alloc(HeapMemory, 96 * 400);
	assert(_96Block);
	FAArray[2] = new FixedAllocator::FixedAllocator(96, 400, _96Block);
}

void Collect()
{
	// coalesce free blocks
	// you may or may not need to do this depending on how you've implemented your HeapManager
	HeapManagerProxy::Collect(HeapMemory);
}

void DestroyMemorySystem()
{
	// Destroy your HeapManager and FixedSizeAllocators
	for (int i = 0; i < 3; i++)
	{
		FixedAllocator::Destroy(FAArray[i]);
	}

	HeapManagerProxy::Destroy(HeapMemory);
}

