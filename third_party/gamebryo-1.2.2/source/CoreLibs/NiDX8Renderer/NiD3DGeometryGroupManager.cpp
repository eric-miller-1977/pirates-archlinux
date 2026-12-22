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
#include "NiD3DRendererPCH.h"

#include "NiD3DGeometryGroupManager.h"
#include "NiGeometryGroup.h"
#include "NiStaticGeometryGroup.h"
#include "NiUnsharedGeometryGroup.h"
#include "NiDynamicGeometryGroup.h"
#include "NiGeometryBufferData.h"
#include "NiVBSet.h"

#include <NiTriBasedGeomData.h>
#include <NiScreenPolygon.h>
#include <NiScreenTexture.h>
#include <NiSkinInstance.h>

//---------------------------------------------------------------------------
NiD3DGeometryGroupManager::NiD3DGeometryGroupManager() :
    m_pkD3DDevice(NULL),
    m_pkVBManager(NULL),
    m_bHWSkinning(false)
{ /* */ }
//---------------------------------------------------------------------------
NiD3DGeometryGroupManager::~NiD3DGeometryGroupManager()
{
    unsigned int uiSize = m_kGroups.GetSize();

    for (unsigned int i = 0; i < uiSize; i++)
    {
        delete m_kGroups.GetAt(i);
    }

    NiVBSet::DeleteBlocks();

    if (m_pkD3DDevice)
    {
        D3D_POINTER_RELEASE(m_pkD3DDevice);
    }
}
//---------------------------------------------------------------------------
NiD3DGeometryGroupManager* NiD3DGeometryGroupManager::Create(
    D3DDevicePtr pkD3DDevice, NiD3DVBManager* pkVBManager)
{
    NiD3DGeometryGroupManager* pkManager = new NiD3DGeometryGroupManager;
    assert (pkManager);

    pkManager->m_pkD3DDevice = pkD3DDevice;
    D3D_POINTER_REFERENCE(pkManager->m_pkD3DDevice);
    pkManager->m_pkVBManager = pkVBManager;

    return pkManager;
}
//---------------------------------------------------------------------------
NiGeometryGroup* NiD3DGeometryGroupManager::CreateGroup(
    RepackingBehavior eBehavior, unsigned int uiFlags)
{
    NiGeometryGroup* pkGroup = NULL;

    switch (eBehavior)
    {
    case STATIC:
        pkGroup = NiStaticGeometryGroup::Create(uiFlags);
        break;
    case UNSHARED:
        pkGroup = NiUnsharedGeometryGroup::Create(uiFlags);
        break;
    case DYNAMIC:
        pkGroup = NiDynamicGeometryGroup::Create(uiFlags);
        break;
    default:
        assert (false);
        break;
    }
    
    if (pkGroup && m_kGroups.Find(pkGroup) < 0)
    {
        m_kGroups.Add(pkGroup);

        assert (m_pkD3DDevice);
        pkGroup->m_pkD3DDevice = m_pkD3DDevice;
        D3D_POINTER_REFERENCE(pkGroup->m_pkD3DDevice);
    }

    return pkGroup;
}
//---------------------------------------------------------------------------
bool NiD3DGeometryGroupManager::DestroyGroup(NiGeometryGroup* pkGroup)
{
    if (!pkGroup || !IsGroupEmpty(pkGroup))
        return false;

    unsigned int uiIndex = m_kGroups.Find(pkGroup);
    m_kGroups.RemoveAt(uiIndex);

    delete pkGroup;

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DGeometryGroupManager::IsGroupEmpty(NiGeometryGroup* pkGroup) const
{
    return pkGroup->IsEmpty();
}
//---------------------------------------------------------------------------
bool NiD3DGeometryGroupManager::AddObjectToGroup(NiGeometryGroup* pkGroup, 
    NiGeometryData* pkData, NiSkinInstance* pkSkinInstance, 
    unsigned int uiFlags)
{
    return AddObjectToGroup(pkGroup, pkData, pkSkinInstance, uiFlags, 
        m_bHWSkinning, 0, 0);
}
//---------------------------------------------------------------------------
bool NiD3DGeometryGroupManager::AddObjectToGroup(NiGeometryGroup* pkGroup, 
    NiGeometryData* pkData, NiSkinInstance* pkSkinInstance, 
    unsigned int uiFlags, bool bHWSkinning, unsigned int, unsigned int)
{
    // Check for skinned object!
    if (pkSkinInstance && bHWSkinning)
    {
        // Check for partitions, but don't generate them if they are not there.
        NiSkinPartition* pkSkinPartition = pkSkinInstance->GetSkinPartition();
        if (pkSkinPartition)
        {
            // Check to see if object is already in a group
            if (pkSkinPartition->GetPartitions()->m_pkBuffData)
                return false;

            NiSkinPartition::Partition* pkPartitionArray = 
                pkSkinPartition->GetPartitions();

            unsigned int uiNumPartitions = 
                pkSkinPartition->GetPartitionCount();

            // Add each of Partition to group and pack
            for (unsigned int i = 0; i < uiNumPartitions; i++)
            {
                pkGroup->AddObject(pkData, pkSkinInstance, 
                    &pkPartitionArray[i], uiFlags);
            }

            return true;
        }
    }

    // Check to see if object is already in a group
    NiGeometryBufferData* pkBuffData = pkData->GetRendererData();
    if (pkBuffData)
        return false;

    pkGroup->AddObject(pkData, pkSkinInstance, NULL, uiFlags);

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DGeometryGroupManager::RemoveObjectFromGroup(NiGeometryData* pkData, 
    NiSkinInstance* pkSkinInstance)
{
    NiSkinPartition* pkSkinPartition = NULL;
    if (pkSkinInstance)
        pkSkinPartition = pkSkinInstance->GetSkinPartition();

    if (pkSkinPartition == NULL)
    {
        NiGeometryBufferData* pkBuffData = pkData->GetRendererData();
        if (!pkBuffData)
            return false;

        NiGeometryGroup* pkGroup = pkBuffData->GetGeometryGroup();
        assert (pkGroup);
        pkGroup->RemoveObject(pkData);

        if (pkGroup->IsEmpty())
            pkGroup->Purge();

        return true;
    }
    else
    {
        return RemoveSkinPartitionFromGroup(pkSkinPartition);
    }
}
//---------------------------------------------------------------------------
bool NiD3DGeometryGroupManager::AddObjectToGroup(NiGeometryGroup* pkGroup, 
    NiScreenPolygon* pkScreenPoly, unsigned int uiFlags)
{
    // Check to see if object is already in a group
    NiGeometryBufferData* pkBuffData = pkScreenPoly->GetRendererData();
    if (pkBuffData)
        return false;

    pkGroup->AddObject(pkScreenPoly, uiFlags);

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DGeometryGroupManager::RemoveObjectFromGroup(
    NiScreenPolygon* pkScreenPoly)
{
    NiGeometryBufferData* pkBuffData = pkScreenPoly->GetRendererData();
    if (!pkBuffData)
        return false;

    NiGeometryGroup* pkGroup = pkBuffData->GetGeometryGroup();
    assert (pkGroup);
    pkGroup->RemoveObject(pkScreenPoly);

    if (pkGroup->IsEmpty())
        pkGroup->Purge();

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DGeometryGroupManager::AddObjectToGroup(NiGeometryGroup* pkGroup, 
    NiScreenTexture* pkScreenTexture, unsigned int uiFlags) 
{
    // Check to see if object is already in a group
    NiGeometryBufferData* pkBuffData = pkScreenTexture->GetRendererData();
    if (pkBuffData)
        return false;

    pkGroup->AddObject(pkScreenTexture, uiFlags);

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DGeometryGroupManager::RemoveObjectFromGroup(
    NiScreenTexture* pkScreenTexture) 
{
    NiGeometryBufferData* pkBuffData = pkScreenTexture->GetRendererData();
    if (!pkBuffData)
        return false;

    NiGeometryGroup* pkGroup = pkBuffData->GetGeometryGroup();
    assert (pkGroup);
    pkGroup->RemoveObject(pkScreenTexture);

    if (pkGroup->IsEmpty())
        pkGroup->Purge();

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DGeometryGroupManager::RemoveSkinPartitionFromGroup(
    NiSkinPartition* pkSkinPartition)
{
    unsigned int uiPartitionCount = pkSkinPartition->GetPartitionCount();
    NiSkinPartition::Partition* pkPartitions = 
        pkSkinPartition->GetPartitions();

    NiGeometryGroup* pkGroup = pkPartitions->m_pkBuffData->GetGeometryGroup();
    assert (pkGroup);

    bool bReturn = false;

    for (unsigned int ui = 0; ui < uiPartitionCount; ui++)
    {
        NiSkinPartition::Partition& kPartition = pkPartitions[ui];
        NiGeometryBufferData* pkBuffData = kPartition.m_pkBuffData;
        if (pkBuffData)
        {
            NiGeometryGroup* pkPartitionGroup = 
                pkBuffData->GetGeometryGroup();
            assert (pkPartitionGroup);
            pkPartitionGroup->RemoveObject(&kPartition);
            bReturn = true;
        }
    }

    if (bReturn && pkGroup->IsEmpty())
        pkGroup->Purge();

    return bReturn;
}
//---------------------------------------------------------------------------
void NiD3DGeometryGroupManager::SetHWSkinning(bool bHWSkinning)
{
    m_bHWSkinning = bHWSkinning;
}
//---------------------------------------------------------------------------
