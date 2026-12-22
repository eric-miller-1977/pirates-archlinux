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

#include "NiConnectivityTraversal.h"
#include "NiTriBasedGeom.h"

//---------------------------------------------------------------------------
NiConnectivityTraversal::NiConnectivityTraversal(
    NiTriBasedGeomConnectivity* pkConn)
{
    m_pkConn = pkConn;
    m_uiVerts = m_pkConn->GetTotalVertexCount();
    m_uiCompleted = 0;
    m_pkVertData = new VertexInfo[m_uiVerts];

    m_pkFrontier = NULL;
    m_pkFrontierFree = NULL;
    m_bReverse = false;
}
//---------------------------------------------------------------------------
NiConnectivityTraversal::~NiConnectivityTraversal()
{
    // DO NOT delete m_pkConn - it may be shared

    delete[] m_pkVertData;

    while (m_pkFrontier)
    {
        FrontierVert* pkTemp = m_pkFrontier;
        m_pkFrontier = m_pkFrontier->m_pkNext;

        delete pkTemp;
    }

    while (m_pkFrontierFree)
    {
        FrontierVert* pkTemp = m_pkFrontierFree;
        m_pkFrontierFree = m_pkFrontierFree->m_pkNext;

        delete pkTemp;
    }
}
//---------------------------------------------------------------------------
void NiConnectivityTraversal::Reset()
{
    unsigned int i;
    for (i = 0; i < m_uiVerts; i++)
    {
        m_pkVertData[i].m_bCompleted = false;
        m_pkVertData[i].m_bDiscovered = false;
    }

    m_uiCompleted = 0;
}
//---------------------------------------------------------------------------
NiConnectivityTraversal::FrontierVert* NiConnectivityTraversal::AddSeedPoint(
    int iIndex)
{
    if (iIndex < 0)
        iIndex = NiRand() % m_pkConn->GetTotalVertexCount();

    // Check for vertex on Frontier
    if (m_pkVertData[iIndex].m_bCompleted || 
        m_pkVertData[iIndex].m_bDiscovered)
    {
        return NULL;
    }

    if (!m_pkFrontierFree)
    {
        m_pkFrontierFree = new FrontierVert;
    }

    FrontierVert* pkNew = m_pkFrontierFree;
    m_pkFrontierFree = m_pkFrontierFree->m_pkNext;
   
    // Parent is self - this is a seed vertex
    pkNew->m_pkVert = pkNew->m_pkParentVert 
        = &(m_pkConn->GetAdjacentVerts(iIndex));
    pkNew->m_pkNext = m_pkFrontier;
    m_pkFrontier = pkNew;
    m_pkVertData[iIndex].m_bDiscovered = true;

    return pkNew;
}
//---------------------------------------------------------------------------
void NiConnectivityTraversal::AdvanceFrontier()
{
    // Mark all current Frontier vertices as completed, so they don't get
    // added to list in the process
    FrontierVert* pkVert = m_pkFrontier;
    while (pkVert)
    {
        m_pkVertData[pkVert->m_pkVert->m_uiArrayIndex].m_bCompleted = true;
        m_uiCompleted++;
        pkVert = pkVert->m_pkNext;
    }

    // Keep the old list in side storage
    FrontierVert* pkOldFrontier = m_pkFrontier;

    // Empty the Frontier
    m_pkFrontier = NULL;

    // For each old (now completed) Frontier verts, add their neighbors, if
    // the neighbors are not completed
    pkVert = pkOldFrontier;
    while (pkVert)
    {
        const NiTriBasedGeomConnectivity::AdjacencyHeader* pkHeader
            = pkVert->m_pkVert;

        const NiTriBasedGeomConnectivity::AdjacencyHeader* pkIter = pkHeader;
        do {
            NiTriBasedGeomConnectivity::AdjacencyHeader* const * ppkNeighbors 
                = pkIter->m_ppkAdjArray;
            const unsigned int uiNeighborCount 
                = pkIter->m_uiAdjCount;

            unsigned int i;
            for (i = 0; i < uiNeighborCount; i++)
            {
                NiTriBasedGeomConnectivity::AdjacencyHeader& kNeighbors 
                    = **ppkNeighbors;

                FrontierVert* pkNewFront 
                    = AddSeedPoint(kNeighbors.m_uiArrayIndex);

                // If the Add succeeded, then we need to set the parent
                // pointer to be the source vertex
                if (pkNewFront)
                    pkNewFront->m_pkParentVert = pkHeader;
                ppkNeighbors++;
            }

            pkIter = pkIter->m_pkEquivNext;
        } while (pkIter != pkHeader); // loop ends when we get to the start

        pkVert = pkVert->m_pkNext;
    }

    while (pkOldFrontier)
    {
        FrontierVert* pkTemp = pkOldFrontier;
        pkOldFrontier = pkOldFrontier->m_pkNext;

        pkTemp->m_pkNext = m_pkFrontierFree;
        m_pkFrontierFree = pkTemp;
    }
}
//---------------------------------------------------------------------------
void NiConnectivityTraversal::AdvanceFrontierNoSplit()
{
    // This is similar to the function above, but does not add all adjacent
    // vertices to the frontier - only one random frontier vertex per source

    // Mark all current Frontier vertices as completed, so they don't get
    // added to list in the process
    FrontierVert* pkVert = m_pkFrontier;
    while (pkVert)
    {
        m_pkVertData[pkVert->m_pkVert->m_uiArrayIndex].m_bCompleted = true;
        m_uiCompleted++;
        pkVert = pkVert->m_pkNext;
    }

    // Keep the old list in side storage
    FrontierVert* pkOldFrontier = m_pkFrontier;

    // Empty the Frontier
    m_pkFrontier = NULL;

    // For each old (now completed) Frontier verts, add a random neighbor 
    // that is not yet completed or started
    pkVert = pkOldFrontier;
    while (pkVert)
    {
        const NiTriBasedGeomConnectivity::AdjacencyHeader* pkHeader
            = pkVert->m_pkVert;

        bool bFoundNext = false;

        const NiTriBasedGeomConnectivity::AdjacencyHeader* pkIter = pkHeader;
        do {
            NiTriBasedGeomConnectivity::AdjacencyHeader* const * ppkNeighbors 
                = pkIter->m_ppkAdjArray;
            const unsigned int uiNeighborCount 
                = pkIter->m_uiAdjCount;

            unsigned int i;
            for (i = 0; i < uiNeighborCount; i++)
            {
                NiTriBasedGeomConnectivity::AdjacencyHeader& kNeighbors 
                    = **ppkNeighbors;

                FrontierVert* pkNewFront
                    = AddSeedPoint(kNeighbors.m_uiArrayIndex);

                if (pkNewFront)
                {
                    pkNewFront->m_pkParentVert = pkHeader;
                    bFoundNext = true;
                }
                ppkNeighbors++;
            }

            pkIter = pkIter->m_pkEquivNext;
        } while ((pkIter != pkHeader) && !bFoundNext); // loop ends when we get to the start

        pkVert = pkVert->m_pkNext;
    }

    while (pkOldFrontier)
    {
        FrontierVert* pkTemp = pkOldFrontier;
        pkOldFrontier = pkOldFrontier->m_pkNext;

        pkTemp->m_pkNext = m_pkFrontierFree;
        m_pkFrontierFree = pkTemp;
    }
}
//---------------------------------------------------------------------------
