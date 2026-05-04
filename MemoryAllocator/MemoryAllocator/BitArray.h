#pragma once

#include<inttypes.h>

class BitArray
{
#if win32
	typedef uint32_t t_BitData;
#else
	typedef uint64_t t_BitData;
#endif

public:
	
	explicit BitArray(size_t i_numBits);
	~BitArray();

	inline bool IsBitSet(size_t i_bitNumber) const;

	void SetBits(size_t i_bitNumber);
	void ClearBits(size_t i_bitNumber);

	bool GetFirstClearBit(size_t& o_bitNumber) const;
	bool GetFirstSetBit(size_t& o_bitNumber) const;

	void ClearAllBits();
	void SetAllBits();

private:
	static constexpr size_t m_bitsPerElement = sizeof(t_BitData) * 8;

	t_BitData m_pBits[m_bitsPerElement];
	size_t m_numBits;
	size_t m_numElements;

};