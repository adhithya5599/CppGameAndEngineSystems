#pragma once

namespace HeapManagerProxy
{
	struct HeapManager
	{
		void* mBaseAddress;
		size_t m_size;
		unsigned int m_numDescriptors;
		HeapManager* m_nextBlock;
	};
	
	HeapManager* CreateHeapManager(void* i_pMemory, size_t i_sizeMemory, unsigned int i_numDescriptors);

	void Destroy(HeapManager* i_pManager);

	void* alloc(HeapManager* i_pManager, size_t i_size);
	void SizeAlignment(size_t& i_size);
	//void* alloc(HeapManager* i_pManager, size_t i_size, unsigned int i_alignment);
	
	bool free(HeapManager* i_pManager, void* i_ptr);

	void Collect(HeapManager* i_pManager);

	bool Contains(const HeapManager* i_pManager, void* i_ptr);
	bool IsAllocated(const HeapManager* i_pManager, void* i_ptr);

	//size_t GetLargestFreeBlock(const HeapManager* i_pManager);
	//size_t GetTotalFreeMemory(const HeapManager* i_pManager);

	void ShowFreeBlocks(const HeapManager* i_pManager);
	void ShowOutstandingAllocations(const HeapManager* i_pManager);

	void ReturnMemoryBlock(HeapManager* i_pFreeBlock);

	void GetFreeBlocks(HeapManager*& i_pManager);
	void TrackOutstandingAllocations(HeapManager* i_pManager);
	HeapManager* RemoveOutStandingAllocations(const void* i_ptr);

	void InitializeMemoryBlocks(void* i_BlockMemory, size_t i_BlockSize);

	bool HeapManager_UnitTest();
}