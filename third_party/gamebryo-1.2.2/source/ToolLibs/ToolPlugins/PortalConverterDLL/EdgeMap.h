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

#ifndef EDGEMAP_H
#define EDGEMAP_H

#include <NiTMapBase.h>
#include <NiPoint3.h>
#include "EdgeKey.h"

// custom allocator for the edge map
class EdgeAllocator
{
public:
    void* Allocate() 
    {
        return new AllocNode;
    }
    void Deallocate (void* pvNode) 
    {
        delete (AllocNode*)pvNode; 
    }

protected:
    class AllocNode 
    {
        public:
            AllocNode* m_pkNext;
            int m_aiV[2];
            NiPoint3 m_kEdge;
    };
};

class EdgeMap : public NiTMapBase<EdgeAllocator, EdgeKey, NiPoint3>
{
public:
    EdgeMap(unsigned int uiHashSize = 37) :
        NiTMapBase<EdgeAllocator, EdgeKey, NiPoint3>(uiHashSize)
    {
        /**/
    }

    virtual ~EdgeMap()
    {
        RemoveAll();
    }

    virtual NiTMapItem<EdgeKey, NiPoint3>* NewItem()
    {
        return (NiTMapItem<EdgeKey, NiPoint3>*)m_kAllocator.Allocate();
    }

    virtual void DeleteItem(NiTMapItem<EdgeKey, NiPoint3>* pkItem)
    {
        m_kAllocator.Deallocate(pkItem);
    }
};

#endif
