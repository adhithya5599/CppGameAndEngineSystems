#pragma once

#include <Windows.h>
#include <assert.h>
#include <iostream>

#include "MemorySystem.h"
#include "FixedAllocator.h"


HeapManagerProxy::HeapManager* FAHeapManager;

namespace FixedAllocator
{

	FixedAllocator::FixedAllocator(size_t i_sizeBlock, size_t i_numBlock, void* i_memory)
		:m_sizeBlock(i_sizeBlock), m_numBlock(i_numBlock), m_FAmemPool(i_memory), 
		m_FABitArray(i_numBlock)
	{
		assert(m_sizeBlock > 0 && m_numBlock > 0 && m_FAmemPool != nullptr);
	}

	FixedAllocator::~FixedAllocator()
	{
#ifdef DEBUG
		for (size_t i = 0; i < numBlock; i++)
		{
			if (FABitArray.IsBitSet(i))
			{
				printf("Detected Memory leak at BitArray index : %d!!!!\n",i);
			}
		}
#endif

		delete[] reinterpret_cast<char*>(m_FAmemPool);
		m_FAmemPool = nullptr;
	}

	void* FixedAllocator::alloc()
	{
		size_t firstAvailableBlock;
		if (m_FABitArray.GetFirstClearBit(firstAvailableBlock))
		{
			m_FABitArray.SetBits(firstAvailableBlock);
			return static_cast<char*>(m_FAmemPool) + firstAvailableBlock * m_sizeBlock;
		}
		return nullptr;
	}
	void FixedAllocator::free(void* i_ptr)
	{
		if (Contains(i_ptr))
		{
			size_t bitIndex = (reinterpret_cast<uintptr_t>(i_ptr) -
				reinterpret_cast<uintptr_t>(m_FAmemPool))/m_sizeBlock;
			m_FABitArray.ClearBits(bitIndex);
		}
	}
	bool FixedAllocator::Contains(void* i_ptr) const
	{
		auto begin = reinterpret_cast<uintptr_t>(m_FAmemPool);
		auto end = begin + m_sizeBlock * m_numBlock;
		auto address = reinterpret_cast<uintptr_t>(i_ptr);

		if (address < begin || address >= end)
			return false;

		size_t index = (address - begin) / m_sizeBlock;
		return m_FABitArray.IsBitSet(index);
	}

	void Destroy(FixedAllocator* i_FA)
	{
		delete i_FA;
		i_FA = nullptr;
	}
}
