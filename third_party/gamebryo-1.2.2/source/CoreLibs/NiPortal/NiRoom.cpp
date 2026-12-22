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

#include <NiCamera.h>
#include "NiPortal.h"
#include "NiRoom.h"

NiImplementRTTI(NiRoom,NiNode);

unsigned int NiRoom::ms_uiCurrentTimestamp = 0;

//---------------------------------------------------------------------------
NiRoom::NiRoom () :
    m_kWalls(0, 1),
    m_kInPortalActive(1,1),
    m_bRenderLock(false)
{
    m_uiLastRenderedTimestamp = 0;
}
//---------------------------------------------------------------------------
NiRoom::~NiRoom ()
{
    unsigned int i;
    const unsigned int uiPlaneCount = m_kWalls.GetSize();
    for (i = 0; i < uiPlaneCount; i++)
    {
        Wall* pkWall = m_kWalls.GetAt(i);
        if (pkWall)
            delete pkWall;
    }
}
//---------------------------------------------------------------------------
void NiRoom::Display (NiCamera* pCamera)
{
    // Prevent infinite recursion if a room has already been visited.  In
    // theory, the portal visitation flags should prevent this, but it is
    // possible to have a malformed room graph that causes the cycle.
    if (m_bRenderLock)
        return;
    m_bRenderLock = true;

    m_uiLastRenderedTimestamp = ms_uiCurrentTimestamp;

    // Disable all the incoming portals to prevent visiting this room again.
    NiTListIterator pkIter = m_kInPortal.GetHeadPos();
    unsigned int iPIndex = 0;
    NiPortal* pkPortal;
    while (pkIter)
    {
        pkPortal = m_kInPortal.GetNext(pkIter);
        if (pkPortal)
        {
            m_kInPortalActive.SetAtGrow(iPIndex, pkPortal->GetActive());
            pkPortal->SetActive(false);
            iPIndex++;
        }
    }

    // Propagate the graph traversal through outgoing portals.
    pkIter = m_kOutPortal.GetHeadPos();
    while (pkIter)
    {
        pkPortal = m_kOutPortal.GetNext(pkIter);
        if (pkPortal)
            pkPortal->CullShow(pCamera);
    }

    // Draw the fixtures.  The default behavior is for the managing room
    // group to defer the drawing to allow building a list of unique
    // fixtures, thus avoiding drawing an object twice.
    pkIter = m_kFixture.GetHeadPos();
    while (pkIter)
    {
        NiAVObject* pkFixture = m_kFixture.GetNext(pkIter);
        if (pkFixture)
            pkFixture->CullShow(pCamera);
    }

    // Restore the previous state of all the incoming portals.
    pkIter = m_kInPortal.GetHeadPos();
    iPIndex = 0;
    while (pkIter)
    {
        pkPortal = m_kInPortal.GetNext(pkIter);
        if (pkPortal)
        {
            pkPortal->SetActive(m_kInPortalActive.GetAt(iPIndex));
            iPIndex++;
        }
    }

    // Allow the room to be visited on the next drawing pass.
    m_bRenderLock = false;
}
//---------------------------------------------------------------------------
void NiRoom::UpdateWorldData()
{
    NiNode::UpdateWorldData();

    // update world plane

    // The model plane has normal N0, constant C0 and is given by
    // Dot(N0,X) = C0.  If Y = s*R*X+T where s is world scale, R is world
    // rotation, and T is world translation for current node, then
    // X = (1/s)*R^t*(Y-T) and
    //     C0 = Dot(N0,X) = Dot(N0,(1/s)*R^t*(Y-T)) = (1/s)*Dot(R*N0,Y-T)
    // so
    //     Dot(R*N0,Y) = s*c0+Dot(R*N0,T)
    // The world plane has
    //     normal N1 = R*N0
    //     constant C1 = s*C0+Dot(R*N0,T) = s*C0+Dot(N1,T)

    unsigned int i;
    const unsigned int uiPlaneCount = m_kWalls.GetSize();
    for (i = 0; i < uiPlaneCount; i++)
    {
        Wall* pkWall = m_kWalls.GetAt(i);
        if (pkWall)
        {
            const NiPlane& kModelPlane = pkWall->m_kModelPlane;
            NiPlane& kWorldPlane = pkWall->m_kWorldPlane;

            kWorldPlane.SetNormal(m_kWorld.m_Rotate * kModelPlane.GetNormal());
            kWorldPlane.SetConstant(m_kWorld.m_fScale * kModelPlane.GetConstant() 
                + kWorldPlane.GetNormal() * m_kWorld.m_Translate);
        }
    }
}
//---------------------------------------------------------------------------
void NiRoom::ApplyTransform (const NiMatrix3& kMat, const NiPoint3& kTrn,
    bool bOnLeft)
{
    if (bOnLeft)
    {
        // We need to commute the matrices again as described in the NiNode
        // version of ApplyTransform.
        NiMatrix3 kM1 = m_kLocal.m_Rotate.TransposeTimes(kMat *
            m_kLocal.m_Rotate);
        NiPoint3 kT1 = ((kMat * m_kLocal.m_Translate + kTrn - 
            m_kLocal.m_Translate) * m_kLocal.m_Rotate) / m_kLocal.m_fScale;


        NiMatrix3 kInvM1;
        kM1.Inverse(kInvM1);

        unsigned int i;
        const unsigned int uiPlaneCount = m_kWalls.GetSize();
        for (i = 0; i < uiPlaneCount; i++)
        {
            Wall* pkWall = m_kWalls.GetAt(i);
            if (pkWall)
            {
                NiPlane& kModelPlane = pkWall->m_kModelPlane;

                kModelPlane.SetNormal(kModelPlane.GetNormal() * kInvM1);
                kModelPlane.SetConstant(kModelPlane.GetConstant() +
                    kModelPlane.GetNormal() * kT1);
            }
        }

        for (i = 0; i < m_kChildren.GetSize(); i++)
        {
            NiAVObject* pkChild = m_kChildren.GetAt(i);
            if (pkChild)
                pkChild->ApplyTransform(kM1,kT1,true);
        }
    }
    else
    {
        NiMatrix3 kInvMat;
        kMat.Inverse(kInvMat);

        unsigned int i;
        const unsigned int uiPlaneCount = m_kWalls.GetSize();
        for (i = 0; i < uiPlaneCount; i++)
        {
            Wall* pkWall = m_kWalls.GetAt(i);
            if (pkWall)
            {
                NiPlane& kModelPlane = pkWall->m_kModelPlane;

                kModelPlane.SetNormal(kModelPlane.GetNormal() * kInvMat);
                kModelPlane.SetConstant(kModelPlane.GetConstant() + 
                    kModelPlane.GetNormal() * kTrn);
            }
        }

        for (i = 0; i < m_kChildren.GetSize(); i++)
        {
            NiAVObject* pkChild = m_kChildren.GetAt(i);
            if (pkChild)
                pkChild->ApplyTransform(kMat,kTrn,true);
        }
    }
}
//---------------------------------------------------------------------------
void NiRoom::UpdateChildArray()
{
    for(unsigned int i = 0; i < m_kChildren.GetSize(); i++)
        DetachChildAt(i);

    // reset size, etc
    m_kChildren.RemoveAll();

    // The following must be in this order to ensure
    // correct drawing of interior datasets

    NiTListIterator pIter = m_kOutPortal.GetHeadPos();
    while ( pIter )
    {
        NiPortal *pPortal = m_kOutPortal.GetNext(pIter);

        if(pPortal)
            AttachChild(pPortal);
    }

    pIter = m_kFixture.GetHeadPos();
    while ( pIter )
    {
        NiAVObject *pFix = m_kFixture.GetNext(pIter);

        if(pFix)
            AttachChild(pFix);
    }
}
//---------------------------------------------------------------------------
void NiRoom::AttachOutgoingPortal (NiPortal* pPortal)
{
    //
    // Assign to a smart pointer to ensure a ref count of at least 1
    // to prevent the return from FindPos from deleting pPortal if there
    // are no other references to it.
    //
    NiPortalPtr spPortal = pPortal;

    if(m_kOutPortal.FindPos(pPortal))
        return;

    m_kOutPortal.AddTail(pPortal);
    UpdateChildArray();
}
//---------------------------------------------------------------------------
NiPortalPtr NiRoom::DetachOutgoingPortal (NiPortal* pPortal)
{
    if(!m_kOutPortal.FindPos(pPortal))
        return 0;

    m_kOutPortal.Remove(pPortal);
    UpdateChildArray();

    return pPortal;
}
//---------------------------------------------------------------------------
void NiRoom::AttachIncomingPortal (NiPortal* pPortal)
{
    //
    // Assign to a smart pointer to ensure a ref count of at least 1
    // to prevent the return from FindPos from deleting pPortal if there
    // are no other references to it.
    //
    NiPortalPtr spPortal = pPortal;

    if(m_kInPortal.FindPos(pPortal))
        return;

    m_kInPortal.AddTail(pPortal);
    UpdateChildArray();
}
//---------------------------------------------------------------------------
NiPortalPtr NiRoom::DetachIncomingPortal (NiPortal* pPortal)
{
    if(!m_kInPortal.FindPos(pPortal))
        return 0;

    m_kInPortal.Remove(pPortal);
    UpdateChildArray();

    return pPortal;
}
//---------------------------------------------------------------------------
void NiRoom::AttachFixture (NiAVObject* pFixture)
{
    //
    // Assign to a smart pointer to ensure a ref count of at least 1
    // to prevent the return from FindPos from deleting pFixture if there
    // are no other references to it.
    //
    NiAVObjectPtr spFixture = pFixture;

    if(m_kFixture.FindPos(pFixture))
        return;

    m_kFixture.AddTail(pFixture);
    UpdateChildArray();
}
//---------------------------------------------------------------------------
NiAVObjectPtr NiRoom::DetachFixture (NiAVObject* pFixture)
{
    if(!m_kFixture.FindPos(pFixture))
        return 0;

    m_kFixture.Remove(pFixture);
    UpdateChildArray();

    return pFixture;
}
//---------------------------------------------------------------------------
bool NiRoom::ContainsPoint (const NiPoint3& point) const
{
    unsigned int i;
    const unsigned int uiArrayCount = m_kWalls.GetSize();

    for (i = 0; i < uiArrayCount; i++)
    {
        Wall* pkWall = m_kWalls.GetAt(i);
        if (pkWall)
        {
            if ( pkWall->m_kWorldPlane.WhichSide(point) 
                == NiPlane::NEGATIVE_SIDE )
            {
                return false;
            }
        }
    }

    return true;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
#ifndef T3D_NO_NIF_CONVERSION
// For conversion of old NiWall objects only
class NIPORTAL_ENTRY  NiOldWall : public NiNode
{
    NiDeclareRTTI;
public:
    // construction
    NiOldWall()  { /* */ }
    virtual ~NiOldWall() { /* */ }

    virtual void LoadBinary(NiStream& kStream)
    {
        NiNode::LoadBinary(kStream);

        // model wall plane equation
        m_kModelPlane.LoadBinary(kStream);
    }

    NiPlane m_kModelPlane;
};

typedef NiPointer<NiOldWall> NiOldWallPtr;

NiImplementRTTI(NiOldWall,NiNode);

//---------------------------------------------------------------------------
NiObject* NiRoom::CreateOldWallObject()
{
    return new NiOldWall;
}
//---------------------------------------------------------------------------
void NiRoom::PostLinkObject(NiStream& kStream)
{
    // Look for and replace NiWall objects with wall planes.
    while (m_kOldWalls.GetSize())
    {
        NiAVObjectPtr spAVObj = m_kOldWalls.RemoveHead();
        NiOldWallPtr spOldWall = NiDynamicCast(NiOldWall, spAVObj);

        if (!spOldWall)
            continue;

        const NiPlane& kOldPlane = spOldWall->m_kModelPlane;
        const NiTransform& kOldXform = spOldWall->GetLocalTransform();

        Wall* pkWall = new Wall;

        pkWall->m_kModelPlane.SetNormal(
            kOldXform.m_Rotate * kOldPlane.GetNormal());
        pkWall->m_kModelPlane.SetConstant(
            kOldXform.m_fScale * kOldPlane.GetConstant() 
            + pkWall->m_kModelPlane.GetNormal() * kOldXform.m_Translate);
        
        m_kWalls.Add(pkWall);
    }
}
#endif
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
NiObject* NiRoom::CreateObject()
{
    return new NiRoom;
}
//---------------------------------------------------------------------------
void NiRoom::LoadBinary (NiStream& stream)
{
    NiNode::LoadBinary(stream);

    // handle old walls, which will be ignored
    if (stream.GetFileVersion() < NiStream::GetVersion(5, 0, 0, 7))
    {
        // load walls
        stream.ReadMultipleLinkIDs();   // m_kWalls
    }
    else
    {
        unsigned int uiWallCount = 0;
        NiStreamLoadBinary(stream,uiWallCount);
        if(uiWallCount > 0)
        {
            m_kWalls.SetSize(uiWallCount);
            unsigned int i;
            for (i = 0; i < uiWallCount; i++)
            {
                Wall* pkWall = new Wall;
                pkWall->m_kModelPlane.LoadBinary(stream);
                m_kWalls.SetAt(i, pkWall);
            }
        }
    }

    // load in portals
    stream.ReadMultipleLinkIDs();   // m_kInPortal

    // load out portals
    stream.ReadMultipleLinkIDs();   // m_kOutPortal

    // load fixtures
    stream.ReadMultipleLinkIDs();   // m_kFixture
}
//---------------------------------------------------------------------------
void NiRoom::LinkObject (NiStream& stream)
{
    NiNode::LinkObject(stream);

    unsigned int uiWalls = 0;
    
    if (stream.GetFileVersion() < NiStream::GetVersion(5, 0, 0, 7))
    {
        // handle old walls, which will be ignored
        uiWalls = stream.GetNumberOfLinkIDs();  // m_kWall
    }

    unsigned int uiInPortals = stream.GetNumberOfLinkIDs();  // m_kInPortal
    unsigned int uiOutPortals = stream.GetNumberOfLinkIDs();  // m_kOutPortal
    unsigned int uiFixtures = stream.GetNumberOfLinkIDs();  // m_kFixture

    // link walls
    // link walls in reverse order (for IsEqual to work properly)
    while(uiWalls--)
    {
#ifndef T3D_NO_NIF_CONVERSION
        // add walls alist, to be converted later
        m_kOldWalls.AddTail((NiAVObject*)stream.GetObjectFromLinkID());
#else
        // handle old walls, which will be ignored
        stream.GetObjectFromLinkID();
#endif
    }

    // link in portals
    // link in portals in reverse order (for IsEqual to work properly)
    while (uiInPortals--)
    {
        m_kInPortal.AddTail((NiPortal*)stream.GetObjectFromLinkID());
    }

    // link out portals
    // link out portals in reverse order (for IsEqual to work properly)
    while(uiOutPortals--)
    {
        m_kOutPortal.AddTail((NiPortal*)stream.GetObjectFromLinkID());
    }

    // link fixtures
    // link fixtures in reverse order (for IsEqual to work properly)
    while(uiFixtures--)
    {
        m_kFixture.AddTail((NiAVObject*)stream.GetObjectFromLinkID());
    }
}
//---------------------------------------------------------------------------
bool NiRoom::RegisterStreamables (NiStream& stream)
{
    if(!NiNode::RegisterStreamables(stream))
        return false;

    // register in portals
    NiTListIterator pos = m_kInPortal.GetHeadPos();
    while (pos)
    {
        NiPortal* pPortal = m_kInPortal.GetNext(pos);
        if(pPortal)
            pPortal->RegisterStreamables(stream);
    }

    // register out portals
    pos = m_kOutPortal.GetHeadPos();
    while (pos)
    {
        NiPortal* pPortal = m_kOutPortal.GetNext(pos);
        if(pPortal)
            pPortal->RegisterStreamables(stream);
    }

    // register fixtures
    pos = m_kFixture.GetHeadPos();
    while (pos)
    {
        NiAVObject* pAVObject = m_kFixture.GetNext(pos);
        if(pAVObject)
            pAVObject->RegisterStreamables(stream);
    }

    return true;
}
//---------------------------------------------------------------------------
void NiRoom::SaveBinary (NiStream& stream)
{
    NiNode::SaveBinary(stream);

    // save walls, but compress out the NULL entries
    unsigned int uiWallsSize = m_kWalls.GetSize();
    unsigned int uiWallCount = 0;
    unsigned int i;
    for (i = 0; i < uiWallsSize; i++)
    {
        if (m_kWalls.GetAt(i))
            uiWallCount++;
    }

    NiStreamSaveBinary(stream,uiWallCount);
    if(uiWallCount > 0)
    {
        for (i = 0; i < uiWallsSize; i++)

        {
            Wall* pkWall = m_kWalls.GetAt(i);
            if(pkWall)
            {
                pkWall->m_kModelPlane.SaveBinary(stream);
            }
        }
    }

    // save in portals
    unsigned int uiListSize = m_kInPortal.GetSize();
    NiStreamSaveBinary(stream,uiListSize);
    if(uiListSize>0)
    {
        NiTListIterator pos = m_kInPortal.GetHeadPos();
        while (pos)
        {
            NiPortal* pPortal = m_kInPortal.GetNext(pos);
            if(pPortal)
                stream.SaveLinkID(pPortal);
        }
    }

    // save out portals
    uiListSize = m_kOutPortal.GetSize();
    NiStreamSaveBinary(stream,uiListSize);
    if(uiListSize>0)
    {
        NiTListIterator pos = m_kOutPortal.GetHeadPos();
        while (pos)
        {
            NiPortal* pPortal = m_kOutPortal.GetNext(pos);
            if(pPortal)
                stream.SaveLinkID(pPortal);
        }
    }

    // save fixtures
    uiListSize = m_kFixture.GetSize();
    NiStreamSaveBinary(stream,uiListSize);
    if(uiListSize>0)
    {
        NiTListIterator pos = m_kFixture.GetHeadPos();
        while (pos)
        {
            NiAVObject* pAVObject = m_kFixture.GetNext(pos);
            if(pAVObject)
                stream.SaveLinkID(pAVObject);
        }
    }
}
//---------------------------------------------------------------------------
bool NiRoom::IsEqual (NiObject* pObject)
{
    if(!NiNode::IsEqual(pObject))
        return false;

    NiRoom* pRoom = (NiRoom*)pObject;

    // check walls
    unsigned int uiCount0 = m_kWalls.GetSize();
    unsigned int uiCount1 = pRoom->m_kWalls.GetSize();
    if(uiCount0 != uiCount1)
        return false;

    if(uiCount0 > 0)
    {
        unsigned int i;
        for (i = 0; i < uiCount0; i++)

        {
            Wall* pWall0 = m_kWalls.GetAt(i);
            Wall* pWall1 = m_kWalls.GetAt(i);
            if((pWall0 && !pWall1)||(!pWall0 && pWall1))
                return false;
            if(pWall0 && !(pWall0->m_kModelPlane != pWall1->m_kModelPlane))
                return false;
        }
    }

    // check in portals
    uiCount0 = m_kInPortal.GetSize();
    uiCount1 = pRoom->m_kInPortal.GetSize();
    if(uiCount0 != uiCount1)
        return false;

    if(uiCount0 > 0)
    {
        NiTListIterator pos0 = m_kInPortal.GetHeadPos();
        NiTListIterator pos1 = pRoom->m_kInPortal.GetHeadPos();
        while (pos0)
        {
            NiPortal* pPortal0 = m_kInPortal.GetNext(pos0);
            NiPortal* pPortal1 = m_kInPortal.GetNext(pos1);
            if((pPortal0 && !pPortal1)||(!pPortal0 && pPortal1))
                return false;
            if(pPortal0 && !pPortal0->IsEqual(pPortal1))
                return false;
        }
    }

    // check out portals
    uiCount0 = m_kOutPortal.GetSize();
    uiCount1 = pRoom->m_kOutPortal.GetSize();
    if(uiCount0 != uiCount1)
        return false;

    if(uiCount0 > 0)
    {
        NiTListIterator pos0 = m_kOutPortal.GetHeadPos();
        NiTListIterator pos1 = pRoom->m_kOutPortal.GetHeadPos();
        while (pos0)
        {
            NiPortal* pPortal0 = m_kOutPortal.GetNext(pos0);
            NiPortal* pPortal1 = m_kOutPortal.GetNext(pos1);
            if((pPortal0 && !pPortal1)||(!pPortal0 && pPortal1))
                return false;
            if(pPortal0 && !pPortal0->IsEqual(pPortal1))
                return false;
        }
    }

    // check fixtures
    uiCount0 = m_kFixture.GetSize();
    uiCount1 = pRoom->m_kFixture.GetSize();
    if(uiCount0 != uiCount1)
        return false;

    if(uiCount0 > 0)
    {
        NiTListIterator pos0 = m_kFixture.GetHeadPos();
        NiTListIterator pos1 = pRoom->m_kFixture.GetHeadPos();
        while (pos0)
        {
            NiAVObject* pAVObject0 = m_kFixture.GetNext(pos0);
            NiAVObject* pAVObject1 = m_kFixture.GetNext(pos1);
            if((pAVObject0 && !pAVObject1)||(!pAVObject0 && pAVObject1))
                return false;
            if(pAVObject0 && !pAVObject0->IsEqual(pAVObject1))
                return false;
        }
    }

    return true;
}
//---------------------------------------------------------------------------
