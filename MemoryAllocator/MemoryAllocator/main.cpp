#pragma once

#include <iostream>
#include <malloc.h>
#include "HeapManagerProxy.h"

using namespace HeapManagerProxy;

int main()
{
	std::cout<< HeapManager_UnitTest();
	return 0;
}