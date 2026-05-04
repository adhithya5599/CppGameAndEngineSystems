#pragma once

#include<assert.h>
#include<cstring>
#include<iostream>

#include "BitArray.h"

BitArray::BitArray(size_t i_numBits)
    :m_numBits(i_numBits), m_numElements((i_numBits + m_bitsPerElement - 1)/ m_bitsPerElement)
{
    assert(m_pBits && "Memory not allocated");
    ClearAllBits();
  }

BitArray::~BitArray()
{

}

inline bool BitArray::IsBitSet(size_t i_bitNumber) const
{
    assert(i_bitNumber < m_numBits);
    return (m_pBits[i_bitNumber / 8] & (static_cast<unsigned long long>(1) 
        << (i_bitNumber % 8))) != 0;
}

void BitArray::SetBits(size_t i_bitNumber)
{
    assert(i_bitNumber < m_numBits);
    m_pBits[i_bitNumber / 8] |= (static_cast<unsigned long long>(1) 
        << (i_bitNumber % 8));
}

void BitArray::ClearBits(size_t i_bitNumber)
{
    assert(i_bitNumber < m_numBits);
    m_pBits[i_bitNumber / 8] &= ~(static_cast<unsigned long long>(1) 
        << (i_bitNumber % 8));
}

bool BitArray::GetFirstClearBit(size_t& o_bitNumber) const
{
    for (size_t i = 0; i < m_numElements; i++)
    {
        unsigned long currentBit = static_cast<unsigned long>(m_pBits[i]);
        if (currentBit != 0xFF)
        {
            unsigned long bitIndex;
            if (_BitScanForward(&bitIndex, ~currentBit))
            {
                o_bitNumber = i * 64 + bitIndex;
                if (o_bitNumber < m_numBits)
                {
                    return true;
                }
            }
        }
    }
    return false;
}

bool BitArray::GetFirstSetBit(size_t& o_bitNumber) const
{
    for (size_t i = 0; i < m_numBits; i++)
    {
        if (IsBitSet(i))
        {
            o_bitNumber = i;
            return true;
        }
    }
    return false;
}

void BitArray::ClearAllBits()
{
    std::memset(m_pBits, 0, m_numElements);
}

void BitArray::SetAllBits()
{
    std::memset(m_pBits, 0xFF, m_numElements);
}
