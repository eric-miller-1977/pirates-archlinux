// NUMERICAL DESIGN LIMITED PROPRIETARY INFORMATION
//
// This software is supplied under the terms of a license agreement or
// nondisclosure agreement with Numerical Design Limited and may not 
// be copied or disclosed except in accordance with the terms of that 
// agreement.
//
//      Copyright (c) 1996-2005 Numerical Design Limited.
//      All Rights Reserved.
//
// Numerical Design Limited, Chapel Hill, North Carolina 27514
// http://www.ndl.com

#ifndef NIPS2ALLOCATOR_H
#define NIPS2ALLOCATOR_H

// To override all memory allocations and frees on the PS2, it is not
// sufficient to just override new, new[], delete, and delete[]. You must also
// derive a class from NiPS2Allocator, override the virtual functions MemAlign
// and Free, and use NiPS2Allocator::SetAllocator to set the global allocator 
// pointer to point to an instance of your class. The PS2 code uses
// NiPS2Allocator::GetAllocator()->MemAlign() when it needs to allocate a
// buffer with an alignment requirement that is stricter than a 16-byte
// boundary. For example, memory that is accessed through an uncached address
// is always allocated on a 64-byte boundary (i.e. a cache line boundary). The
// default implementations of MemAlign and Free simply call memalign and free,
// respectively.

class NiPS2Allocator
{
public:
    virtual void* MemAlign(unsigned int uiAlignment, unsigned int uiBytes);
    virtual void Free(void* pvMem);

    static NiPS2Allocator* GetAllocator();
    static void SetAllocator(NiPS2Allocator* pkAllocator);

protected:
    static NiPS2Allocator ms_kDefaultAllocator;
    static NiPS2Allocator* ms_pkAllocator;
};

#include "NiPS2Allocator.inl"

#endif // NIPS2ALLOCATOR_H
