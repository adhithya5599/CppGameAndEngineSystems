#include "HeapManagerProxy.h"
#include <Windows.h>
#include <iostream>
#include <assert.h>
#include <algorithm>
#include <vector>
#include <cstdlib>

//#define SUPPORTS_ALIGNMENT
#define SUPPORTS_SHOWFREEBLOCKS
#define SUPPORTS_SHOWOUTSTANDINGALLOCATIONS

namespace HeapManagerProxy
{

	HeapManager TheHeap;
	HeapManager* FreeList = &TheHeap;
	HeapManager* freeBlock = nullptr;
	HeapManager* trackBlock = nullptr;

	HeapManager* CreateHeapManager(void* i_HeapMemory, size_t i_size, unsigned int i_numDescriptors)
	{
		TheHeap.mBaseAddress = i_HeapMemory;
		TheHeap.m_size = i_size;
		TheHeap.m_numDescriptors = i_numDescriptors;

		InitializeMemoryBlocks(TheHeap.mBaseAddress, TheHeap.m_size);

		return &TheHeap;
	}

	void Destroy(HeapManager* i_pManager)
	{
		i_pManager = nullptr;
		FreeList = i_pManager;
		freeBlock = i_pManager;
		trackBlock = i_pManager;
	}

	void* alloc(HeapManager* i_pManager, size_t i_size)
	{
		//Change the size to be 4 bytes aligned
		SizeAlignment(i_size);

		HeapManager* pMemory = i_pManager;
		GetFreeBlocks(pMemory);
		HeapManager* pFreeBlock = FreeList;

		while (pFreeBlock)
		{
			if (pFreeBlock->m_size > i_size)
				break;
			pFreeBlock = pFreeBlock->m_nextBlock;
		}
		if (!pFreeBlock)
		{
			return nullptr;
		}
		//assert(pFreeBlock);
		pMemory->mBaseAddress = pFreeBlock->mBaseAddress;
		pMemory->m_size = i_size;

		TrackOutstandingAllocations(pMemory);

		pFreeBlock->mBaseAddress = static_cast<char*>(pFreeBlock->mBaseAddress) - i_size;
		pFreeBlock->m_size -= i_size;

		return pMemory->mBaseAddress;
	}

	void SizeAlignment(size_t& i_size)
	{
		switch (i_size % 4)
		{
		case 1:
			i_size += 3;
			break;
		case 2:
			i_size += 2;
			break;
		case 3:
			i_size += 1;
			break;
		}
	}

	bool free(HeapManager* i_pManager, void* i_ptr)
	{
		HeapManager* pMemory = i_pManager;
		pMemory	= RemoveOutStandingAllocations(i_ptr);
		if (!pMemory)
		{
			return false;
		}
		pMemory->m_nextBlock = FreeList;
		FreeList = pMemory;
		return true;
	}

	//void Collect(HeapManager* i_pManager)
	//{
	//}

	//bool HeapManagerProxy::Contains(const HeapManager* i_pManager, void* i_ptr)
	//{
	//	return false;
	//}

	//bool IsAllocated(const HeapManager* i_pManager, void* i_ptr)
	//{
	//	return false;
	//}

	//size_t GetLargestFreeBlock(const HeapManager* i_pManager)
	//{
	//	return size_t();
	//}

	//size_t GetTotalFreeMemory(const HeapManager* i_pManager)
	//{
	//	return size_t();
	//}

	void ShowFreeBlocks(const HeapManager* i_pManager)
	{
		long int totalBlocks = 0;
		size_t totalSize = 0;
		i_pManager = FreeList;
		while (i_pManager != nullptr)
		{
			totalBlocks++;
			totalSize += i_pManager->m_size;
			i_pManager = i_pManager->m_nextBlock;
		}
		std::cout << "\nTotal free blocks " << totalBlocks;
		std::cout << "\nTotal size of the free blocks " << totalSize;
	}

	void ShowOutstandingAllocations(const HeapManager* i_pManager)
	{
		long int totalBlocks = 0;
		size_t totalSize = 0;
		i_pManager = trackBlock;
		while (i_pManager != nullptr)
		{
			totalBlocks++;
			totalSize += i_pManager->m_size;
			i_pManager = i_pManager->m_nextBlock;
		}
		std::cout << "\nTotal used blocks " << totalBlocks;
		std::cout << "\nTotal size of the used blocks " << totalSize;
	}

	void GetFreeBlocks(HeapManager*& i_pManager)
	{
		assert(freeBlock != nullptr);
		i_pManager = freeBlock;
		freeBlock = freeBlock->m_nextBlock;
	}

	void TrackOutstandingAllocations(HeapManager*& i_pManager)
	{
		i_pManager->m_nextBlock = trackBlock;
		trackBlock = i_pManager;
	}

	HeapManager* RemoveOutStandingAllocations(const void* i_ptr)
	{
		if (trackBlock)
		{
			HeapManager* temp = trackBlock;
			HeapManager* prev = temp;
			while (temp != nullptr)
			{
				if (temp->mBaseAddress == i_ptr)
				{
					if (temp->m_nextBlock == NULL)
					{
						prev->m_nextBlock = NULL;
					}
					else if (temp == trackBlock)
					{
						trackBlock = temp->m_nextBlock;
						temp->m_nextBlock = NULL;
					}
					else
					{
						prev->m_nextBlock = temp->m_nextBlock;
						temp->m_nextBlock = NULL;
					}
					return temp;
				}
				prev = temp;
				temp = temp->m_nextBlock;
			}
		}
		return nullptr;
	}

	void InitializeMemoryBlocks(void* i_BlockMemory, size_t i_BlockSize)
	{
		assert((i_BlockMemory != nullptr) && (i_BlockSize > sizeof(HeapManager)));
		freeBlock = reinterpret_cast<HeapManager*>(i_BlockMemory);
		const size_t NumberOfBlocks = i_BlockSize / sizeof(HeapManager);

		HeapManager* currentBlock = freeBlock;
		for (size_t i = 0; i < (NumberOfBlocks - 1); i++, currentBlock++)
		{
			currentBlock->mBaseAddress = nullptr;
			currentBlock->m_size = 0;
			currentBlock->m_nextBlock = currentBlock + 1;
		}
		currentBlock->mBaseAddress = nullptr;
		currentBlock->m_size = 0;
		currentBlock->m_nextBlock = nullptr;
	}

	bool HeapManager_UnitTest()
	{
		const size_t 		sizeHeap = 1024 * 1024;
		const unsigned int 	numDescriptors = 2048;

#ifdef USE_HEAP_ALLOC
		void* pHeapMemory = HeapAlloc(GetProcessHeap(), 0, sizeHeap);
#else
		//Get SYSTEM_INFO, which includes the memory page size
		SYSTEM_INFO SysInfo;
		GetSystemInfo(&SysInfo);
		//round our size to a multiple of memory page size
		assert(SysInfo.dwPageSize > 0);
		size_t sizeHeapInPageMultiples = SysInfo.dwPageSize * ((sizeHeap + SysInfo.dwPageSize) / SysInfo.dwPageSize);
		void* pHeapMemory = VirtualAlloc(NULL, sizeHeapInPageMultiples, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
#endif
		assert(pHeapMemory);

		//Create a heap manager for my test heap.
		HeapManager* pHeapManager = CreateHeapManager(pHeapMemory, sizeHeap, numDescriptors);
		assert(pHeapManager);

		if (pHeapManager == nullptr)
			return false;

#ifdef TEST_SINGLE_LARGE_ALLOCATION
		// This is a test I wrote to check to see if using the whole block if it was almost consumed by 
		// an allocation worked. Also helped test my ShowFreeBlocks() and ShowOutstandingAllocations().
		{
#ifdef SUPPORTS_SHOWFREEBLOCKS
			ShowFreeBlocks(pHeapManager);
#endif // SUPPORTS_SHOWFREEBLOCKS

			size_t largestBeforeAlloc = GetLargestFreeBlock(pHeapManager);
			void* pPtr = alloc(pHeapManager, largestBeforeAlloc - HeapManager::s_MinumumToLeave);

			if (pPtr)
			{
#if defined(SUPPORTS_SHOWFREEBLOCKS) || defined(SUPPORTS_SHOWOUTSTANDINGALLOCATIONS)
				printf("After large allocation:\n");
#ifdef SUPPORTS_SHOWFREEBLOCKS
				ShowFreeBlocks(pHeapManager);
#endif // SUPPORTS_SHOWFREEBLOCKS
#ifdef SUPPORTS_SHOWOUTSTANDINGALLOCATIONS
				ShowOutstandingAllocations(pHeapManager);
#endif // SUPPORTS_SHOWOUTSTANDINGALLOCATIONS
				printf("\n");
#endif

				size_t largestAfterAlloc = GetLargestFreeBlock(pHeapManager);
				bool success = Contains(pHeapManager, pPtr) && IsAllocated(pHeapManager, pPtr);
				assert(success);

				success = free(pHeapManager, pPtr);
				assert(success);

				Collect(pHeapManager);

#if defined(SUPPORTS_SHOWFREEBLOCKS) || defined(SUPPORTS_SHOWOUTSTANDINGALLOCATIONS)
				printf("After freeing allocation and garbage collection:\n");
#ifdef SUPPORTS_SHOWFREEBLOCKS
				ShowFreeBlocks(pHeapManager);
#endif // SUPPORTS_SHOWFREEBLOCKS
#ifdef SUPPORTS_SHOWOUTSTANDINGALLOCATIONS
				ShowOutstandingAllocations(pHeapManager);
#endif // SUPPORTS_SHOWOUTSTANDINGALLOCATIONS
				printf("\n");
#endif

				size_t largestAfterCollect = GetLargestFreeBlock(pHeapManager);
			}
		}
#endif

		std::vector<void*> AllocatedAddresses;

		long	numAllocs = 0;
		long	numFrees = 0;
		//long	numCollects = 0;

		// allocate memory of random sizes up to 1024 bytes from the heap manager
		// until it runs out of memory
		do
		{
			const size_t		maxTestAllocationSize = 1024;

			size_t			sizeAlloc = 1 + (rand() & (maxTestAllocationSize - 1));

#ifdef SUPPORTS_ALIGNMENT
			// pick an alignment
			const unsigned int	alignments[] = { 4, 8, 16, 32, 64 };

			const unsigned int	index = rand() % (sizeof(alignments) / sizeof(alignments[0]));

			const unsigned int	alignment = alignments[index];

			void* pPtr = alloc(pHeapManager, sizeAlloc, alignment);

			// check that the returned address has the requested alignment
			assert((reinterpret_cast<uintptr_t>(pPtr) & (alignment - 1)) == 0);
#else
			const unsigned int	alignment = 4;
			void* pPtr = alloc(pHeapManager, sizeAlloc);
			assert((reinterpret_cast<uintptr_t>(pPtr) & (alignment - 1)) == 0);
#endif // SUPPORT_ALIGNMENT

			// if allocation failed see if garbage collecting will create a large enough block
			if (pPtr == nullptr)
			{
				//Collect(pHeapManager);

#ifdef SUPPORTS_ALIGNMENT
				pPtr = alloc(pHeapManager, sizeAlloc, alignment);
#else
				pPtr = alloc(pHeapManager, sizeAlloc);
#endif // SUPPORT_ALIGNMENT

				// if not we're done. go on to cleanup phase of test
				if (pPtr == nullptr)
					break;
			}

			AllocatedAddresses.push_back(pPtr);
			numAllocs++;

			// randomly free and/or garbage collect during allocation phase
			const unsigned int freeAboutEvery = 10;
			//const unsigned int garbageCollectAboutEvery = 40;

			if (!AllocatedAddresses.empty() && ((rand() % freeAboutEvery) == 0))
			{
				void* p_Ptr = AllocatedAddresses.back();
				AllocatedAddresses.pop_back();

			//	bool success = Contains(pHeapManager, pPtr) && IsAllocated(pHeapManager, pPtr);
			//	assert(success);

				bool success = free(pHeapManager, p_Ptr);
				assert(success);

				numFrees++;
			}

			//if ((rand() % garbageCollectAboutEvery) == 0)
			//{
			//	Collect(pHeapManager);

			//	numCollects++;
			//}

		} while (1);

#if defined(SUPPORTS_SHOWFREEBLOCKS) || defined(SUPPORTS_SHOWOUTSTANDINGALLOCATIONS)
		printf("After exhausting allocations:\n");
#ifdef SUPPORTS_SHOWFREEBLOCKS
		ShowFreeBlocks(pHeapManager);
#endif // SUPPORTS_SHOWFREEBLOCKS
#ifdef SUPPORTS_SHOWOUTSTANDINGALLOCATIONS
		ShowOutstandingAllocations(pHeapManager);
#endif // SUPPORTS_SHOWOUTSTANDINGALLOCATIONS
		printf("\n");
#endif

		// now free those blocks in a random order
		if (!AllocatedAddresses.empty())
		{
			// randomize the addresses
			std::random_shuffle(AllocatedAddresses.begin(), AllocatedAddresses.end());

			// return them back to the heap manager
			while (!AllocatedAddresses.empty())
			{
				void* p_Ptr = AllocatedAddresses.back();
				AllocatedAddresses.pop_back();

				//bool success = Contains(pHeapManager, pPtr) && IsAllocated(pHeapManager, pPtr);
				//assert(success);

				bool success = free(pHeapManager, p_Ptr);
				assert(success);
			}

#if defined(SUPPORTS_SHOWFREEBLOCKS) || defined(SUPPORTS_SHOWOUTSTANDINGALLOCATIONS)
			printf("After freeing allocations:\n");
#ifdef SUPPORTS_SHOWFREEBLOCKS
			ShowFreeBlocks(pHeapManager);
#endif // SUPPORTS_SHOWFREEBLOCKS

#ifdef SUPPORTS_SHOWOUTSTANDINGALLOCATIONS
			ShowOutstandingAllocations(pHeapManager);
#endif // SUPPORTS_SHOWOUTSTANDINGALLOCATIONS
			printf("\n");
#endif

			// do garbage collection
			//Collect(pHeapManager);
			// our heap should be one single block, all the memory it started with

#if defined(SUPPORTS_SHOWFREEBLOCKS) || defined(SUPPORTS_SHOWOUTSTANDINGALLOCATIONS)
			printf("After garbage collection:\n");
#ifdef SUPPORTS_SHOWFREEBLOCKS
			ShowFreeBlocks(pHeapManager);
#endif // SUPPORTS_SHOWFREEBLOCKS

#ifdef SUPPORTS_SHOWOUTSTANDINGALLOCATIONS
			ShowOutstandingAllocations(pHeapManager);
#endif // SUPPORTS_SHOWOUTSTANDINGALLOCATIONS
			printf("\n");
#endif

			// do a large test allocation to see if garbage collection worked
			//void* pPtr = alloc(pHeapManager, sizeHeap / 2);
			//assert(pPtr);

			//if (pPtr)
			//{
			//	//bool success = Contains(pHeapManager, pPtr) && IsAllocated(pHeapManager, pPtr);
			//	//assert(success);

			//	bool success = free(pHeapManager, pPtr);
			//	assert(success);

			//}
		}

		Destroy(pHeapManager);
		pHeapManager = nullptr;

		if (pHeapMemory)
		{
#ifdef USE_HEAP_ALLOC
			HeapFree(GetProcessHeap(), 0, pHeapMemory);
#else
			VirtualFree(pHeapMemory, 0, MEM_RELEASE);
#endif
		}

		//we succeeded
		return true;
	}
}
