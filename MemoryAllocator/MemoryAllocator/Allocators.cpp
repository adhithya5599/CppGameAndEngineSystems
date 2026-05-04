#pragma once

#include <inttypes.h>
#include <malloc.h>
#include <stdio.h>

#include "MemorySystem.h"
#include "FixedAllocator.h"

extern FixedAllocator::FixedAllocator* FAArray[3];
extern HeapManagerProxy::HeapManager* HeapMemory;

void * __cdecl malloc(size_t i_size)
{
	if (i_size <= 16 && FAArray[0] != nullptr)
		return FAArray[0]->alloc();
	if (i_size <= 32 && FAArray[1] != nullptr)
		return FAArray[1]->alloc();
	if (i_size <= 96 && FAArray[2] != nullptr)
		return FAArray[2]->alloc();
	return HeapManagerProxy::alloc(HeapMemory, i_size);
}

void __cdecl free(void * i_ptr)
{
	for (int i = 0; i < 3; i++)
	{
		if (FAArray[i] && FAArray[i]->Contains(i_ptr))
		{
			FAArray[i]->free(i_ptr);
			return;
		}
	}
	HeapManagerProxy::free(HeapMemory, i_ptr);
}

void * operator new(size_t i_size)
{
	return _aligned_malloc(i_size, 4);
}

void operator delete(void * i_ptr)
{

	if (HeapMemory && HeapManagerProxy::IsAllocated(HeapMemory, i_ptr))
	{
		HeapManagerProxy::free(HeapMemory, i_ptr);
		return;
	}
	return _aligned_free(i_ptr);
}

void * operator new[](size_t i_size)
{
	return _aligned_malloc(i_size, 4);
}

void operator delete [](void * i_ptr)
{
	for (int i = 0; i < 3; i++)
	{
		if (FAArray[i] && FAArray[i]->Contains(i_ptr))
		{
			FAArray[i]->free(i_ptr);
			return;
		}
	}
	if (HeapManagerProxy::Contains(HeapMemory, i_ptr))
	{
		HeapManagerProxy::free(HeapMemory, i_ptr);
	}
	else
	{
		return _aligned_free(i_ptr);
	}
}