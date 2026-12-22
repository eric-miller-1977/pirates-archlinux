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

#ifndef TERMINATORDATAMAP_H
#define TERMINATORDATAMAP_H

#include <NiTMapBase.h>
#include <NiPoint3.h>
#include "TerminatorData.h"

// custom allocator for TerminatorDataMap
class TerminatorDataAllocator
{
public:
    void* Allocate() 
    {
        return new AllocNode;
    }
    void Deallocate(void* pvNode) 
    {
        delete (AllocNode*)pvNode; 
    }

protected:
    class AllocNode 
    {
        public:
            AllocNode* m_pkNext;
            int m_iVIndex;
            TerminatorData m_kData;
    };
};

class TerminatorDataMap :
    public NiTMapBase<TerminatorDataAllocator, int, TerminatorData>
{
public:
    TerminatorDataMap(unsigned int uiHashSize = 37) :
        NiTMapBase<TerminatorDataAllocator, int, TerminatorData>(uiHashSize)
    {
        /**/
    }

    virtual ~TerminatorDataMap()
    {
        RemoveAll();
    }

    virtual NiTMapItem<int, TerminatorData>* NewItem()
    {
        return (NiTMapItem<int, TerminatorData>*)m_kAllocator.Allocate();
    }

    virtual void DeleteItem(NiTMapItem<int, TerminatorData>* pkItem)
    {
        m_kAllocator.Deallocate(pkItem);
    }
};

#endif
