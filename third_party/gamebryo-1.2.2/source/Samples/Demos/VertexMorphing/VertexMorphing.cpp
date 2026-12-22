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

#include "VertexMorphing.h"

//---------------------------------------------------------------------------
NiApplication* NiApplication::Create ()
{
    return new VertexMorphing;
}
//---------------------------------------------------------------------------
VertexMorphing::VertexMorphing () :
    NiApplication("Vertex Morphing Demo",640,480)
{
    m_fParam = 0.0f;
    m_fStep = 1.0f;
    m_pSphereVertex = 0;
    m_pCubeVertex = 0;

}
//---------------------------------------------------------------------------
NiTriShape* VertexMorphing::MakeMorphObjects (unsigned int uiNumDivisions)
{
    // Creates a stretched sphere by repeatedly subdividing an icosahedron
    // and normalizing each new point back onto the unit sphere - not
    // efficient, but only called once at startup.

    // create an icosahedron
    const float m_fGoldenRatio = 1.618034f;
    NiPoint3 pIcoVerts[12] = 
    {
        NiPoint3( m_fGoldenRatio, 1.0f, 0.0f ),
        NiPoint3( -m_fGoldenRatio, 1.0f, 0.0f ),
        NiPoint3( m_fGoldenRatio, -1.0f, 0.0f ),
        NiPoint3( -m_fGoldenRatio, -1.0f, 0.0f ),
        NiPoint3( 1.0f, 0.0f, m_fGoldenRatio ),
        NiPoint3( 1.0f, 0.0f, -m_fGoldenRatio ),
        NiPoint3( -1.0f, 0.0f, m_fGoldenRatio ),
        NiPoint3( -1.0f, 0.0f, -m_fGoldenRatio ),
        NiPoint3( 0.0f, m_fGoldenRatio, 1.0f ),
        NiPoint3( 0.0f, -m_fGoldenRatio, 1.0f ),
        NiPoint3( 0.0f, m_fGoldenRatio, -1.0f ),
        NiPoint3( 0.0f, -m_fGoldenRatio, -1.0f )
    };

    unsigned short pIcoPolys[] = 
    {
        0, 8, 4,
        0, 5, 10,
        2, 4, 9,
        2, 11, 5,
        1, 6, 8,
        1, 10, 7,
        3, 9, 6,
        3, 7, 11,
        0, 10, 8,
        1, 8, 10,
        2, 9, 11,
        3, 11, 9,
        4, 2, 0,
        5, 0, 2,
        6, 1, 3,
        7, 3, 1,
        8, 6, 4,
        9, 4, 6,
        10, 5, 7,
        11, 7, 5
    };

    unsigned int uiNumVerts = 12;
    unsigned int uiNumTris = 20;
    unsigned int uiTotalVerts = 12;
    unsigned int uiTotalTris = 20;

    // Compute the total number of vertices and tris that will exist when we
    // are done with subdivision.
    unsigned int i;
    for (i = 0; i < uiNumDivisions; i++)
    {
        uiTotalVerts += 3*uiTotalTris;
        uiTotalTris *= 4;
    }

    // Create an array to hold all of the points, and two arrays (one for
    // scratch space) to hold the triangle connectivity.
    NiPoint3* pPoints = new NiPoint3[uiTotalVerts];
    unsigned short* pConn = new unsigned short[uiTotalTris*3];
    unsigned short* pConnTmp = new unsigned short[uiTotalTris*3];

    // starting with an icosahedron, normalize the vertices
    for (i = 0; i < uiNumVerts; i++)
    {
        pIcoVerts[i].Unitize();
        pPoints[i] = pIcoVerts[i];
    }

    // copy the icosahedron connectivity as a starting point
    memcpy(pConn,pIcoPolys,uiNumTris*3*sizeof(unsigned short));

    // subdivide the icosahedron
    for (i = 0; i < uiNumDivisions; i++)
    {
        // Store traversal pointers for the source and destination
        // connectivity arrays.
        unsigned short* pSrc = pConn;
        unsigned short* pDest = pConnTmp;

        // for each tri
        for (unsigned int t = 0; t < uiNumTris; t++)
        {
            // get the indices to the triangle's verts
            unsigned short iI1 = *pSrc++,
                           iI2 = *pSrc++,
                           iI3 = *pSrc++;

            // Compute the three new verts as triangle edge midpoints and
            // normalize the points back onto the sphere.
            pPoints[uiNumVerts] = pPoints[iI1] + pPoints[iI2];
            pPoints[uiNumVerts].Unitize();
            pPoints[uiNumVerts+1] = pPoints[iI2] + pPoints[iI3];
            pPoints[uiNumVerts+1].Unitize();
            pPoints[uiNumVerts+2] = pPoints[iI3] + pPoints[iI1];
            pPoints[uiNumVerts+2].Unitize();

            // create 4 new tris to retesselate the old tri
            *(pDest++) = iI1;
            *(pDest++) = uiNumVerts;
            *(pDest++) = uiNumVerts+2;

            *(pDest++) = iI2;
            *(pDest++) = uiNumVerts+1;
            *(pDest++) = uiNumVerts;

            *(pDest++) = iI3;
            *(pDest++) = uiNumVerts+2;
            *(pDest++) = uiNumVerts+1;

            *(pDest++) = uiNumVerts;
            *(pDest++) = uiNumVerts+1;
            *(pDest++) = uiNumVerts+2;

            // update the number of vertices
            uiNumVerts+=3;
        }

        // swap the two temporary connectivity arrays
        unsigned short* pTmp = pConn;
        pConn = pConnTmp;
        pConnTmp = pTmp;

        // update the number of tris
        uiNumTris *= 4;
    }

    // Add dummy texture coords (they will be filled in later) and scale
    // vertices.
    NiPoint2* pTUVs = new NiPoint2[uiNumVerts];
    for (i = 0; i < uiNumVerts; i++)
    {
        pTUVs[i] = NiPoint2::ZERO;
        pPoints[i] *= 5.0f;
    }

    // create the shape
    NiTriShape* pShape = new NiTriShape(uiNumVerts,pPoints,0,0,pTUVs,
        1, NiGeometryData::NBT_METHOD_NONE, uiNumTris, pConn);

    // free the setup array
    delete[] pConnTmp;

    // Use of NiOptimize::CollapseVertices() would optimize the shape
    // by removing the extra (coincident) vertices, however,
    // this sort of processing should be reserved for off line and to
    // use it here would require linking in the NiOptimization library.

    // go back and fill in texture coords for the reduced set of verts
    uiNumVerts = pShape->GetVertexCount();
    pPoints = pShape->GetVertices();

    // Allocate space for the cube vertex storage and copy current vertex
    // data to it.
    m_pSphereVertex = new NiPoint3[uiNumVerts];
    memcpy(m_pSphereVertex,pPoints,uiNumVerts*sizeof(NiPoint3));
    
    // allocate space for the cube data and a temporary pointer to the data
    m_pCubeVertex = new NiPoint3[uiNumVerts];
    NiPoint3* pTmpVerts = m_pCubeVertex;
    
    // retrieve the texture coord data for updating
    pTUVs = pShape->GetTextures();
    
    for (i = 0; i < uiNumVerts; i++)
    {
        const NiPoint3 &p = *pPoints++;

        pTUVs->x = NiATan2(p.y,p.x);
        pTUVs->y = NiATan2(p.z,NiSqrt(p.x*p.x + p.y*p.y));

        // compute the "L infinity" (max) norm of the vertex
        float fLength = 0.0f;
        float fX = NiAbs(p.x), fY = NiAbs(p.y), fZ = NiAbs(p.z);
        if ( fX > fY )
        {
            fLength = ( fZ > fX ? fZ : fX );
        }
        else
        {
            fLength = ( fZ > fY ? fZ : fY );
        }

        // normalize the vertex to an L infinity norm of 1, which is a cube
        *pTmpVerts++ = p*(2.5f/fLength);

        pTUVs++;
    }

    return pShape;
}
//---------------------------------------------------------------------------
bool VertexMorphing::CreateScene ()
{
    m_spMorph = MakeMorphObjects(3);

    NiTexturingProperty* pkTexProp = 
        new NiTexturingProperty(ConvertMediaFilename("Fire.bmp"));
    pkTexProp->SetApplyMode(NiTexturingProperty::APPLY_REPLACE);
    m_spMorph->AttachProperty(pkTexProp);
    
    // build the scene graph root
    m_spScene = new NiNode;
    m_spScene->AttachChild(m_spMorph);
    m_spScene->SetTranslate(NiPoint3(60.0f,0.0f,0.0f));

    // make scene the default node that user input alters
    m_spObject = m_spScene;

    return true;
}
//---------------------------------------------------------------------------
void VertexMorphing::Terminate ()
{
    m_spObject = 0;
    m_spMorph = 0;
    delete[] m_pSphereVertex;
    delete[] m_pCubeVertex;
    NiApplication::Terminate();
}
//---------------------------------------------------------------------------
void VertexMorphing::MorphVertices ()
{
    m_fParam += m_fStep*m_fDeltaTime;
    
    if ( m_fParam < 0.0f )
    {
        m_fParam = 0.0f;
        m_fStep = -m_fStep;
    }
    else if ( m_fParam > 1.0f )
    {
        m_fParam = 1.0f;
        m_fStep = -m_fStep;
    }

    NiPoint3* pVertex = m_spMorph->GetVertices();
    for (unsigned int i = 0; i < m_spMorph->GetVertexCount(); i++)
    {
        pVertex[i] = m_fParam*m_pCubeVertex[i] +
            (1.0f-m_fParam)*m_pSphereVertex[i];
    }

    NiBound sphere;
    sphere.SetCenterAndRadius(NiPoint3::ZERO,10.0f);
    m_spMorph->SetModelBound(sphere);
    m_spMorph->GetModelData()->MarkAsChanged(NiGeometryData::VERTEX_MASK);

    m_spMorph->Update(0.0f);
}
//---------------------------------------------------------------------------
void VertexMorphing::OnIdle ()
{
    MorphVertices();

    NiApplication::OnIdle();
}
//---------------------------------------------------------------------------
void VertexMorphing::ProcessInput()
{
    HandleKeyboard();
    HandleGamePad();
}
//---------------------------------------------------------------------------
void VertexMorphing::HandleKeyboard()
{
    // Check for the keyboard exists
    NiInputKeyboard* pkKeyboard = GetInputSystem()->GetKeyboard();
    
    if (!pkKeyboard)
        return;
    
    float fFactor = 0.05f*m_spScene->GetWorldBound().GetRadius();
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_1))
    {
        SwitchObject();
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_D))
    {
        ObjectTranslateZ(fFactor);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_A))
    {
        ObjectTranslateZ(-fFactor);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_R))
    {
        ObjectTranslateY(fFactor);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_F))
    {
        ObjectTranslateY(-fFactor);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_S))
    {
        ObjectTranslateX(-fFactor);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_W))
    {
        ObjectTranslateX(fFactor);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_I))
    {
        ObjectRotateZ(-0.1f);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_K))
    {
        ObjectRotateZ(0.1f);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_L))
    {
        ObjectRotateY(0.1f);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_J))
    {
        ObjectRotateY(-0.1f);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_Y))
    {
        ObjectRotateX(0.1f);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_H))
    {
        ObjectRotateX(-0.1f);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_G))
    {
        ObjectScaleDown(1.1f);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_T))
    {
        ObjectScaleUp(1.1f);
    }
    
    // Check for quiting
    if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_Q) ||
        pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_ESCAPE))
    {
        QuitApplication();
    }
    
    m_spObject->Update(0.0f);
}
//---------------------------------------------------------------------------
void VertexMorphing::HandleGamePad()
{
    NiInputGamePad* pkGamePad = GetInputSystem()->GetGamePad(0,0);
    
    // Check the gamepad exists
    if (!pkGamePad)
        return;
    
    float fFactor = 0.05f*m_spScene->GetWorldBound().GetRadius();
    
    if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_LUP))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
            ObjectRotateZ(0.1f);
        else
            ObjectTranslateY(-fFactor);
    }
    
    if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_LDOWN))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
            ObjectRotateZ(-0.1f);
        else
            ObjectTranslateY(fFactor);
    }
    
    if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_LLEFT))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
            ObjectRotateY(0.1f);
        else
            ObjectTranslateZ(fFactor);
    }
    
    if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_LRIGHT))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
            ObjectRotateY(-0.1f);
        else
            ObjectTranslateZ(-fFactor);
    }
    
    if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_L1))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
            ObjectRotateX(-0.1f);
        else
            ObjectTranslateX(-fFactor);
    }
    
    if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_L2))
    {
        if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_R1))
            ObjectRotateX(0.1f);
        else
            ObjectTranslateX(fFactor);
    }
    
    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_A))
        ObjectScaleDown(1.1f);
    
    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_B))
        ObjectScaleUp(1.1f);
    
    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_SELECT))
        SwitchObject( );

    // Check for Quiting
    if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_SELECT) &&
        pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_START))
    {
        QuitApplication();
    }

    m_spObject->Update(0.0f);
}
//---------------------------------------------------------------------------
void VertexMorphing::SwitchObject( void )
{
    if ( m_spObject == NiSmartPointerCast(NiAVObject,m_spCamera) )
        m_spObject = NiSmartPointerCast(NiAVObject,m_spScene);
    else
        m_spObject = NiSmartPointerCast(NiAVObject,m_spCamera);
}
//---------------------------------------------------------------------------
void VertexMorphing::ObjectTranslateX( float fFactor )
{
    NiPoint3    trn;
    
    trn  = m_spObject->GetTranslate();
    trn += fFactor*m_spCamera->GetWorldDirection();
    m_spObject->SetTranslate(trn);
}
//---------------------------------------------------------------------------
void VertexMorphing::ObjectTranslateY( float fFactor )
{
    NiPoint3    trn;
    
    trn  = m_spObject->GetTranslate();
    trn += fFactor*m_spCamera->GetWorldUpVector();
    m_spObject->SetTranslate(trn);
}
//---------------------------------------------------------------------------
void VertexMorphing::ObjectTranslateZ( float fFactor )
{
    NiPoint3    trn;
    
    trn  = m_spObject->GetTranslate();
    trn += fFactor*m_spCamera->GetWorldRightVector();
    m_spObject->SetTranslate(trn);
}
//---------------------------------------------------------------------------
void VertexMorphing::ObjectRotateX( float fAngle )
{
    NiMatrix3   rot;
    
    rot.MakeXRotation( fAngle );
    m_spObject->SetRotate(m_spObject->GetRotate()*rot);
}
//---------------------------------------------------------------------------
void VertexMorphing::ObjectRotateY( float fAngle )
{
    NiMatrix3   rot;
    
    rot.MakeYRotation( fAngle );
    m_spObject->SetRotate(m_spObject->GetRotate()*rot);
}
//---------------------------------------------------------------------------
void VertexMorphing::ObjectRotateZ( float fAngle )
{
    NiMatrix3   rot;
    
    rot.MakeZRotation( fAngle );
    m_spObject->SetRotate(m_spObject->GetRotate()*rot);
}
//---------------------------------------------------------------------------
void VertexMorphing::ObjectScaleDown( float fAmt )
{
    m_spObject->SetScale(m_spObject->GetScale()/fAmt);
}
//---------------------------------------------------------------------------
void VertexMorphing::ObjectScaleUp( float fAmt )
{
    m_spObject->SetScale(m_spObject->GetScale()*fAmt);
}
//---------------------------------------------------------------------------
void VertexMorphing::QuitVertexMorphing( void )
{
    QuitApplication();
}
//---------------------------------------------------------------------------
