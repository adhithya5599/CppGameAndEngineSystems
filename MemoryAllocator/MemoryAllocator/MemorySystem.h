#pragma once
#include "HeapManagerProxy.h"

// InitializeMemorySystem - initialize your memory system including your HeapManager and some FixedSizeAllocators
bool InitializeMemorySystem(void * i_pHeapMemory, size_t i_sizeHeapMemory, unsigned int i_OptionalNumDescriptors);
void InitializeFixedAllocators();

// Collect - coalesce free blocks in attempt to create larger blocks
void Collect();

// DestroyMemorySystem - destroy your memory systems
void DestroyMemorySystem();

void* __cdecl malloc(size_t i_size);
void __cdecl free(void* i_ptr);
void* operator new(size_t i_size);
