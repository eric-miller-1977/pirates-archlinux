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

// Precompiled Header
#include "NiPortalPCH.h"

#include <NiAccumulator.h>
#include <NiCamera.h>
#include "NiPortal.h"
#include "NiRoomGroup.h"

NiImplementRTTI(NiRoomGroup,NiNode);

//---------------------------------------------------------------------------
void NiRoomGroup::Display (NiCamera* pCamera)
{
    // get room which contains the camera (or NULL if outside)
    NiRoom* pRoom = WhichRoom(pCamera->GetWorldLocation(), m_spLastRoom);

    if ( pRoom )
    {
        m_spLastRoom = pRoom;
        pRoom->CullShow(pCamera);
    }
    else if ( m_spShell )
    {
        m_spLastRoom = pRoom;
        m_spShell->CullShow(pCamera);
    }
    else
    {
        // DO NOT change the m_spLastRoom in this case.  When there is no
        // shell, we just continue drawing the last room.  This behavior
        // limits the issues with rooms that do not quite overlap.
        if (m_spLastRoom)
            m_spLastRoom->CullShow(pCamera);
    }
}
//---------------------------------------------------------------------------
void NiRoomGroup::UpdateChildArray()
{
    for(unsigned int i=0; i < GetArrayCount(); i++)
        DetachChildAt(i);

    m_kChildren.RemoveAll();

    if(m_spShell)
        AttachChild(m_spShell);

    NiTListIterator pIter = m_kRooms.GetHeadPos();

    while(pIter)
    {
        AttachChild(m_kRooms.GetNext(pIter));
    }
}
//---------------------------------------------------------------------------
void NiRoomGroup::AttachShell (NiAVObject* pShell)
{
    m_spShell = pShell;

    UpdateChildArray();
}
//---------------------------------------------------------------------------
NiAVObjectPtr NiRoomGroup::DetachShell ()
{
    NiAVObjectPtr pShell = m_spShell;
    
    m_spShell = 0;

    UpdateChildArray();

    return pShell;
}
//---------------------------------------------------------------------------
void NiRoomGroup::AttachRoom (NiRoom* pRoom)
{
    //
    // Assign to a smart pointer to ensure a ref count of at least 1
    // to prevent the return from IsInList from deleting pRoom if there
    // are no other references to it.
    //
    NiRoomPtr spRoom = pRoom;

    if(!m_kRooms.FindPos(pRoom))
    {
        m_kRooms.AddHead(pRoom);
        UpdateChildArray();
    }
}
//---------------------------------------------------------------------------
NiRoomPtr NiRoomGroup::DetachRoom (NiRoom* pRoom)
{
    if(m_kRooms.FindPos(pRoom))
    {
        m_kRooms.Remove(pRoom);
        UpdateChildArray();

        return pRoom;
    }
    else
        return 0;
}
//---------------------------------------------------------------------------
NiRoomPtr NiRoomGroup::WhichRoom (const NiPoint3& point) const
{
    NiTListIterator pIter = m_kRooms.GetHeadPos();

    while(pIter)
    {
        NiRoom* pRoom = m_kRooms.GetNext(pIter);
        if ( pRoom && pRoom->ContainsPoint(point) )
            return pRoom;
    }

    return 0;
}
//---------------------------------------------------------------------------
NiRoomPtr NiRoomGroup::WhichRoom (const NiPoint3& point, 
                                         NiRoom* pLastRoom) const
{
    if ( pLastRoom && pLastRoom->ContainsPoint(point) )
        return pLastRoom;
    else    // later, should do a BFS on "cache miss"?
        return WhichRoom(point);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiRoomGroup::CreateObject()
{
    return new NiRoomGroup;
}
//---------------------------------------------------------------------------
void NiRoomGroup::LoadBinary (NiStream& kStream)
{
    NiNode::LoadBinary(kStream);

    kStream.ReadLinkID();    // m_spShell

    kStream.ReadMultipleLinkIDs();   // m_kRooms
}
//---------------------------------------------------------------------------
void NiRoomGroup::LinkObject (NiStream& kStream)
{
    NiNode::LinkObject(kStream);

    // link contained objects - shell objects
    m_spShell = (NiAVObject*)kStream.GetObjectFromLinkID();

    // link contained objects - room objects
    // link room objects in reverse order (for IsEqual to work properly)
    unsigned int uiRooms = kStream.GetNumberOfLinkIDs();

    if (kStream.GetFileVersion() < NiStream::GetVersion(4, 1, 0, 8))
    {
        while (uiRooms--)
        {
            m_kRooms.AddTail((NiRoom*)kStream.GetObjectFromLinkID());
        }
    }
    else
    {
        while (uiRooms--)
        {
            m_kRooms.AddHead((NiRoom*)kStream.GetObjectFromLinkID());
        }
    }
}
//---------------------------------------------------------------------------
bool NiRoomGroup::RegisterStreamables (NiStream& kStream)
{
    if(!NiNode::RegisterStreamables(kStream))
        return false;

    // register contained objects - shell objects
    if(m_spShell)
        m_spShell->RegisterStreamables(kStream);

    // register contained objects - room objects
    NiTListIterator pList = m_kRooms.GetHeadPos();
    while ( pList )
    {
        NiRoom* pRoom = m_kRooms.GetNext(pList);
        if(pRoom)
            pRoom->RegisterStreamables(kStream);

    }

    return true;
}
//---------------------------------------------------------------------------
void NiRoomGroup::SaveBinary (NiStream& kStream)
{
    NiNode::SaveBinary(kStream);

    // pointer types

    // contained objects - shell objects
    kStream.SaveLinkID(m_spShell);

    // contained objects - room objects
    int iListSize = m_kRooms.GetSize();
    NiStreamSaveBinary(kStream, iListSize);
    if (iListSize > 0)
    {
        // save in reverse order because rooms will link faster that way
        NiRoom** ppkRoom = new NiRoom*[iListSize];
        int i = 0;
        NiTListIterator pList = m_kRooms.GetHeadPos();
        while (pList)
        {
            ppkRoom[i++] = m_kRooms.GetNext(pList);
        }
        for (i = iListSize - 1; i >= 0; i--)
            kStream.SaveLinkID(ppkRoom[i]);
        delete[] ppkRoom;
    }
}
//---------------------------------------------------------------------------
bool NiRoomGroup::IsEqual (NiObject* pObject)
{
    if(!NiNode::IsEqual(pObject))
        return false;

    NiRoomGroup* pRoomGroup = (NiRoomGroup*)pObject;

    // contained objects - shell objects
    NiAVObject* pShell0 = m_spShell;
    NiAVObject* pShell1 = pRoomGroup->m_spShell;
    if((pShell0 && !pShell1)||(!pShell0 && pShell1))
        return false;
    if(pShell0 && !pShell0->IsEqual(pShell1))
        return false;

    // contained objects - room objects
    unsigned int uiCount0 = m_kRooms.GetSize();
    unsigned int uiCount1 = pRoomGroup->m_kRooms.GetSize();
    if(uiCount0 != uiCount1)
        return false;

    if(uiCount0 > 0)
    {
        NiTListIterator pList0 = m_kRooms.GetHeadPos();
        NiTListIterator pList1 = pRoomGroup->m_kRooms.GetHeadPos();
        while(pList0)
        {
            NiRoom* pRoom0 = m_kRooms.GetNext(pList0);
            NiRoom* pRoom1 = pRoomGroup->m_kRooms.GetNext(pList1);
            if((pRoom0 && !pRoom1)||(!pRoom0 && pRoom1))
                return false;
            if(pRoom0 && !pRoom0->IsEqual(pRoom1))
                return false;
        }
    }

    return true;
}
//---------------------------------------------------------------------------
