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

// Precompiled Headers
#include "MayaPluginPCH.h"


MyiUserData gUserData;


//---------------------------------------------------------------------------
sUserData::sUserData(void)
{
    Reset();
}
//---------------------------------------------------------------------------
sUserData::~sUserData(void)
{
    Reset();
}
//---------------------------------------------------------------------------
void sUserData::Reset(void)
{
    m_pNode         = NULL;
    m_pParent       = NULL;
    m_bHasParent    = false;
}
//---------------------------------------------------------------------------
void MyiUserData::InitSize(int iSize)
{
    assert(m_iMaxShape == 0);
    assert(m_pUserData == NULL);

    if (iSize==0)
        m_pUserData = NULL;
    else
    {
        m_pUserData = new sUserData[iSize];
        m_iMaxShape = iSize;
        assert(m_pUserData);
    }
}
//---------------------------------------------------------------------------
MyiUserData::MyiUserData(int iSize)
{
    m_iMaxShape = 0;
    m_pUserData = NULL;

    InitSize( iSize );
}
//---------------------------------------------------------------------------
void MyiUserData::Reset(void)
{
    if (m_pUserData)
        delete [] m_pUserData;
    m_pUserData = NULL;
    m_iMaxShape = 0;
}
//---------------------------------------------------------------------------
MyiUserData::~MyiUserData(void)
{
    Reset();
}
//---------------------------------------------------------------------------
void MyiUserData::SetNode(int iShapeNum, NiNode *pNode)
{
    sUserData User;
    
    ElementGetUserData( iShapeNum, &User );     // Make a Copy into User
    ElementDestroyUserData( iShapeNum );        // Clear    
    assert(User.m_pNode == NULL);   
    User.m_pNode = pNode;
    ElementSetUserData( iShapeNum, &User );     // Copy User Fields.
}
//---------------------------------------------------------------------------
void MyiUserData::SetParent(int iShapeNum,NiNode *pParent)
{
    sUserData User;
    
    ElementGetUserData( iShapeNum, &User);    
    ElementDestroyUserData( iShapeNum );
    assert(User.m_pParent == NULL);
    assert(User.m_bHasParent == false);    
    User.m_pParent = pParent;
    User.m_bHasParent = true;
    ElementSetUserData( iShapeNum, &User);
}
//---------------------------------------------------------------------------
NiNode *MyiUserData::GetNode(int iShapeNum)
{
    sUserData User;
    ElementGetUserData( iShapeNum, &User);
    return User.m_pNode;
}
//---------------------------------------------------------------------------
NiNode *MyiUserData::GetParent(int iShapeNum)
{
    sUserData User;
    ElementGetUserData( iShapeNum, &User );
    assert(User.m_bHasParent);
    return User.m_pParent;
}
//---------------------------------------------------------------------------
bool MyiUserData::HasParent( int iShapeNum)
{
    sUserData User;
    ElementGetUserData( iShapeNum, &User );
    return User.m_bHasParent;
}
//---------------------------------------------------------------------------
bool MyiUserData::ElementGetUserData( int iShapeNum, sUserData *pUser)
{
    assert(m_pUserData != NULL);
    assert(iShapeNum > -1);
    assert(iShapeNum < m_iMaxShape);

    pUser->m_bHasParent = m_pUserData[iShapeNum].m_bHasParent;
    pUser->m_pNode      = m_pUserData[iShapeNum].m_pNode;
    pUser->m_pParent    = m_pUserData[iShapeNum].m_pParent;

    return true;
}
//---------------------------------------------------------------------------
bool MyiUserData::ElementDestroyUserData( int iShapeNum )
{
    m_pUserData[iShapeNum].Reset();
    return true;
}
//---------------------------------------------------------------------------
bool MyiUserData::ElementSetUserData( int iShapeNum, sUserData *pUser )
{
    assert(m_pUserData != NULL);
    assert(iShapeNum > -1);
    assert(iShapeNum < m_iMaxShape);

    m_pUserData[iShapeNum].m_bHasParent = pUser->m_bHasParent;
    m_pUserData[iShapeNum].m_pNode      = pUser->m_pNode;
    m_pUserData[iShapeNum].m_pParent    = pUser->m_pParent;
    
    return true;
}
//---------------------------------------------------------------------------
int MyiUserData::GetShapeNum(NiNode* pNode)
{
    // Convert back from a NiNode* to a ShapeNum
    for(int iLoop = 0; iLoop < m_iMaxShape; iLoop++)
    {
        if( m_pUserData[iLoop].m_pNode == pNode)
            return iLoop;
    }
    return -1;
}
//---------------------------------------------------------------------------
NiNode* MyiUserData::GetNode(MObject kObject)
{
    int iObj = gMDtObjectFindComponentIDByNode(kObject);

    return GetNode(iObj);
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

bool IsColorAlphaAttribute(MPlug kPlug, MFnNumericAttribute AttrNumData,
        MFnDagNode dgNode)
{
    // Check to see if this is a color
    if(kPlug.isChild())
    {
        MObject MParent = kPlug.parent().attribute();
        MFnAttribute kAttribute( MParent );
        
        if (kAttribute.isUsedAsColor() &&
            (MParent.apiType() == MFn::kAttribute3Float))
            return true;

        if (!kAttribute.isUsedAsColor() &&
            (MParent.apiType() == MFn::kAttribute3Double))
            return true;

    }
    
    if(strstr(AttrNumData.name().asChar(), "_Alpha") != NULL)
    {
        char cAttributeName[256];
        strcpy(cAttributeName, AttrNumData.name().asChar());
        
        // Ends in Alpha so strip off the alpha
        char* pAlpha = cAttributeName + strlen(cAttributeName) - strlen("_Alpha");
        
        if(strcmp(pAlpha, "_Alpha") == 0)
        {
            *pAlpha = '\0';
        }
        
        // Check for an Attribute with this name
        MObject MColor = dgNode.attribute(MString(cAttributeName));
        if(MColor != MObject::kNullObj)
        {
            MFnAttribute ColorAttribute(MColor);
            
            if (ColorAttribute.isUsedAsColor() &&
                (MColor.apiType() == MFn::kAttribute3Float))
            {
                return true;
            }
        }
        
    }
    return false;
}
//---------------------------------------------------------------------------

void HandleNumericAttribute(NiObjectNET *pObject, 
                            MObject AttributeName, 
                            const char* pszAttributeName,
                            int iAttributeNum,
                            MFnDagNode dgNode,
                            bool bFromTyped)
{
    
    MStatus s;
    MFnNumericAttribute AttrNumData;
    AttrNumData.setObject( AttributeName );

    bool bUsedAsColor = AttrNumData.isUsedAsColor();
    
    // Create the plug for this attribute
    MPlug kPlug(dgNode.object(), AttributeName);

    bool bIsChild = kPlug.isChild();

    // Create the MFnNumericData
    MObject valueObj;
    kPlug.getValue(valueObj);
    MFnNumericData kPlugData(valueObj);


    MFnNumericData::Type mfntypeNumData;

        // Get the type data differently dependent on how we got here
    if (bFromTyped)
    {
        mfntypeNumData = kPlugData.numericType();
    }
    else
    {
        mfntypeNumData = AttrNumData.unitType();
    }


    double dVal = 0.0;
    double dVal2 = 0.0;
    double dVal3 = 0.0;

    float fVal = 0.0f;
    float fVal2 = 0.0f;
    float fVal3 = 0.0f;

    int    iVal = 0;
    int    iVal2 = 0;
    int    iVal3 = 0;

    short sVal = 0;
    short sVal2 = 0;
    short sVal3 = 0;

    bool   bVal = false;
    bool   bVal2 = false;
    bool   bVal3 = false;

    char szNumType[512];

    NiExtraData* pkExtraData = NULL;
    NiExtraDataController* pkController = NULL;
    int* piInts = NULL;
    float* pfFloats = NULL;
    const char* pcTrimmedAttributeName = pszAttributeName + strlen("NiData_");
    
    switch( mfntypeNumData )
    {
    case MFnNumericData::kBoolean:
        s = kPlug.getValue(bVal);
        assert(s==MS::kSuccess);
        pkExtraData = (NiExtraData*)new NiBooleanExtraData(bVal);
        break; 

    case MFnNumericData::kLong: 
        s = kPlug.getValue(iVal);
        assert(s==MS::kSuccess);
        pkExtraData = (NiExtraData*)new NiIntegerExtraData(iVal);
        break; 

    case MFnNumericData::kDouble:

        // Check to see if this is a color Alpha value If it is then
        // We will handle the export with it's parent attribute
        // Check to see if this is a color or Alpha value for a color
        if (IsColorAlphaAttribute(kPlug, AttrNumData,dgNode))
        {
            break;
        }

        s = kPlug.getValue(dVal);
        assert(s==MS::kSuccess);
        pkExtraData = (NiExtraData*)new NiFloatExtraData((float)dVal);

        // Check for Animation
        if(kPlug.isConnected())
        {
            unsigned int uiNumKeys;
            NiFloatKey* pkKeys;
            NiAnimationKey::KeyType eType;
            if(ConvertFloatAnim(kPlug, uiNumKeys, pkKeys, eType, false) == MS::kSuccess)
            {
                // Create the Data
                NiFloatData* pkData = new NiFloatData;
                pkData->ReplaceAnim(pkKeys, uiNumKeys, eType);

                // Create the Interpolator
                NiFloatInterpolator* pkInterp = new NiFloatInterpolator(pkData);
                pkInterp->Collapse();

                // Create the controller and reset the extrema
                pkController = (NiExtraDataController* )new NiFloatExtraDataController(
                        pcTrimmedAttributeName);

                pkController->SetInterpolator(pkInterp);
                pkController->ResetTimeExtrema();
            }
        }
        break; 

    case MFnNumericData::kByte: 
        s = kPlug.getValue(iVal);
        assert(s==MS::kSuccess);
        pkExtraData = (NiExtraData*)new NiIntegerExtraData(iVal);
        break; 

    case MFnNumericData::kChar: 
        s = kPlug.getValue(iVal);
        assert(s==MS::kSuccess);
        pkExtraData = (NiExtraData*)new NiIntegerExtraData(iVal);
        break; 

    case MFnNumericData::kShort: 
        s = kPlug.getValue(sVal);
        assert(s==MS::kSuccess);
        pkExtraData = (NiExtraData*)new NiIntegerExtraData(iVal);
        break; 

    case MFnNumericData::k2Short: 
        s = kPlugData.getData(sVal, sVal2);
        assert(s==MS::kSuccess);
        piInts = new int[2];
        piInts[0] = sVal;
        piInts[1] = sVal2;
        pkExtraData = (NiIntegersExtraData*)new NiIntegersExtraData(2, piInts);
        break; 

    case MFnNumericData::k3Short: 
        s = kPlugData.getData(sVal, sVal2, sVal3);
        assert(s==MS::kSuccess);
        piInts = new int[3];
        piInts[0] = sVal;
        piInts[1] = sVal2;
        piInts[2] = sVal3;
        pkExtraData = (NiIntegersExtraData*)new NiIntegersExtraData(3, piInts);
        break; 

    case MFnNumericData::k2Long: 
        s = kPlugData.getData(iVal, iVal2);
        assert(s==MS::kSuccess);
        piInts = new int[2];
        piInts[0] = iVal;
        piInts[1] = iVal2;
        pkExtraData = (NiIntegersExtraData*)new NiIntegersExtraData(2, piInts);
        break; 

    case MFnNumericData::k3Long: 
        s = kPlugData.getData(iVal, iVal2, iVal3);
        assert(s==MS::kSuccess);
        piInts = new int[3];
        piInts[0] = iVal;
        piInts[1] = iVal2;
        piInts[2] = iVal3;
        pkExtraData = (NiIntegersExtraData*)new NiIntegersExtraData(3, piInts);
        break; 

    case MFnNumericData::kFloat: 
        // Check to see if this is a color Alpha value If it is then
        // We will handle the export with it's parent attribute
        // Check to see if this is a color or Alpha value for a color
        if (IsColorAlphaAttribute(kPlug, AttrNumData,dgNode))
        {
            break;
        }


        s = kPlug.getValue(fVal);
        assert(s==MS::kSuccess);
        pkExtraData = (NiExtraData*)new NiFloatExtraData(fVal);

        // Check for Animation
        if(kPlug.isConnected())
        {
            unsigned int uiNumKeys;
            NiFloatKey* pkKeys;
            NiAnimationKey::KeyType eType;
            if(ConvertFloatAnim(kPlug, uiNumKeys, pkKeys, eType, false) == MS::kSuccess)
            {
                // Create the Data
                NiFloatData* pkData = new NiFloatData;
                pkData->ReplaceAnim(pkKeys, uiNumKeys, eType);

                // Create the Interpolator
                NiFloatInterpolator* pkInterp = new NiFloatInterpolator(pkData);
                pkInterp->Collapse();

                pkController = (NiExtraDataController* )new NiFloatExtraDataController(
                        pcTrimmedAttributeName);

                pkController->SetInterpolator(pkInterp);
                pkController->ResetTimeExtrema();
            }
        }
        break;

    case MFnNumericData::k2Float: 
        s = kPlugData.getData(fVal, fVal2);
        assert(s==MS::kSuccess);
        pfFloats = new float[2];
        pfFloats[0] = fVal;
        pfFloats[1] = fVal2;
        pkExtraData = (NiFloatsExtraData*)new NiFloatsExtraData(2, pfFloats);
        break; 

    case MFnNumericData::k3Float: 
        s = kPlugData.getData(fVal, fVal2, fVal3);
        assert(s==MS::kSuccess);
        pfFloats = new float[3];
        pfFloats[0] = fVal;
        pfFloats[1] = fVal2;
        pfFloats[2] = fVal3;
        pkExtraData = (NiFloatsExtraData*)new NiFloatsExtraData(3, pfFloats);
        break; 

    case MFnNumericData::k2Double: 
        s = kPlugData.getData(dVal, dVal2);
        assert(s==MS::kSuccess);
        pfFloats = new float[2];
        pfFloats[0] = (float)dVal;
        pfFloats[1] = (float)dVal2;
        pkExtraData = (NiFloatsExtraData*)new NiFloatsExtraData(2, pfFloats);
        break; 

    case MFnNumericData::k3Double: 
        s = kPlugData.getData(dVal, dVal2, dVal3);
        assert(s==MS::kSuccess);
        pfFloats = new float[3];
        pfFloats[0] = (float)dVal;
        pfFloats[1] = (float)dVal2;
        pfFloats[2] = (float)dVal3;
        pkExtraData = (NiFloatsExtraData*)new NiFloatsExtraData(3, pfFloats);
        break; 

    case MFnNumericData::kLast : strcpy(szNumType,"kLast ");break; 
    case MFnNumericData::kInvalid: strcpy(szNumType,"kInvalid");
    default:
        printf("WARNING: NiData Attribute #:%d  Name:%s  API:%s  NOT SUPPORTED\n", 
            iAttributeNum, pcTrimmedAttributeName, szNumType);
        return;
        break;
    }  

    // Add in the extra data if it was created
    if (pkExtraData != NULL)
    {

        pObject->AddExtraData( pcTrimmedAttributeName, pkExtraData );

        // Add the controller for any animated attribute if it exists
        if (pkController != NULL)
        {
            pkController->SetTarget(pObject);
        }
    }
}
                

//---------------------------------------------------------------------------

void HandleTypedAttribute(  NiObjectNET *pObject, 
                            MObject AttributeName, 
                            const char* pszAttributeName,
                            int iAttributeNum,
                            const char* szdgNodeName,
                            MFnDagNode& dgNode)
{
    MStatus s;

    NiExtraData* pData = NULL;

    MFnTypedAttribute TypedAttr;
    TypedAttr.setObject( AttributeName );
    
    bool bUsedAsColor = TypedAttr.isUsedAsColor();

    MFnData::Type AttributeType = TypedAttr.attrType(&s);
    
    MString StringVal;
    char* szDynamicString = NULL;
    const char* pcTrimmedAttributeName = pszAttributeName + strlen("NiData_");

    
    // Create the plug for this attribute
    MPlug kPlug(dgNode.object(), AttributeName);

    // Create the Value for this plug
    MObject valueObj;
    kPlug.getValue(valueObj);

    switch(AttributeType)
    {
        
    case MFnData::kString:
        {
            s = kPlug.getValue(StringVal);
            if(s != MS::kSuccess)
                StringVal = MString("Uninitialize String");
            
            pData = (NiExtraData*)new NiStringExtraData( StringVal.asChar() );
            
            pObject->AddExtraData(pcTrimmedAttributeName, pData);
        }
        break; 
        
    case MFnData::kNumeric:
        {
            HandleNumericAttribute(pObject, AttributeName, pszAttributeName,
                            iAttributeNum, dgNode, true);
        }

        break;
    case MFnData::kDoubleArray:
        {
            MFnDoubleArrayData kData(valueObj, &s);
            if(s != MS::kSuccess)
            {
                float* pkFloats = NULL;
                if(kData.length() > 0)
                {
                    pkFloats = new float[kData.length()];
                    
                    for(int iCount = 0; iCount < (int)kData.length(); iCount++)
                    {
                        pkFloats[iCount] = (float)kData[iCount];
                    }

                    pData = (NiExtraData*)new NiFloatsExtraData(kData.length(), pkFloats );
                    pObject->AddExtraData(pcTrimmedAttributeName, pData);
                }
                
            }
        }
        break;
        
    case MFnData::kIntArray:
        {
            MFnIntArrayData kData(valueObj, &s);
            if(s == MS::kSuccess)
            {
                int* pkInts = NULL;
                if(kData.length() > 0)
                {
                    pkInts = new int[kData.length()];
                    
                    for(int iCount = 0; iCount < (int)kData.length(); iCount++)
                    {
                        pkInts[iCount] = kData[iCount];
                    }

                    pData = (NiExtraData*)new NiIntegersExtraData(kData.length(), pkInts);
                    pObject->AddExtraData(pcTrimmedAttributeName, pData);
                }
                
            }
        }
        break;
    case MFnData::kStringArray:
        {
            MFnStringArrayData kData(valueObj, &s);

            if(s != MS::kSuccess)
            {
                char** ppcStrings = NULL;
                if(kData.length() > 0)
                {
                    ppcStrings = new char*[kData.length()];
                    
                    for(int iCount = 0; iCount < (int)kData.length(); iCount++)
                    {
                        ppcStrings[iCount] = new char[ kData[iCount].length() + 1];
                        strcpy(ppcStrings[iCount], kData[iCount].asChar());
                    }

                    pData = (NiStringsExtraData*)new NiStringsExtraData(kData.length(), (const char**)ppcStrings);
                    pObject->AddExtraData(pcTrimmedAttributeName, pData);
                }
            }
        }
        break;
    case MFnData::kPlugin:
    case MFnData::kPluginGeometry:
    case MFnData::kMatrix:
    case MFnData::kPointArray:
    case MFnData::kVectorArray:
    case MFnData::kComponentList:
    case MFnData::kMesh:
    case MFnData::kLattice:
    case MFnData::kNurbsCurve:
    case MFnData::kNurbsSurface:
    case MFnData::kSphere:
    case MFnData::kDynArrayAttrs:
    case MFnData::kSubdSurface:
    case MFnData::kLast:
    default:
        printf("WARNING: NiData Attribute #:%d  Name:%s  NOT SUPPORTED\n", 
            iAttributeNum, pszAttributeName );
        break;
    }
                    
}

//---------------------------------------------------------------------------

void AttachUserDefinedAttributes( MFnDagNode& dgNode, NiObjectNET *pObject )
{
    MStatus s;

    const char* szdgNodeName = dgNode.name(&s).asChar();
    assert(s == MS::kSuccess);

    int iNumAttributes = dgNode.attributeCount(&s);

    // Loop through each attribute attached to this node
    // looking for attributes which start with "NiData_"
    for(int iLoop = 0; iLoop < iNumAttributes; iLoop++)
    {
        MObject AttributeName = dgNode.attribute(iLoop, &s);    
        MFnAttribute Attribute;
        Attribute.setObject(AttributeName);

        bool bIsArray = Attribute.isArray(&s);
        assert(s == MS::kSuccess);

        MPlug kMPlug(dgNode.object(), AttributeName);

        const char* pszAttributeName = Attribute.name().asChar();
        char* pszResult = strstr( pszAttributeName, "NiData_" );


        if (pszResult)
        {
            MFn::Type mfntype = AttributeName.apiType();


            NiExtraData* pData = NULL;
            const char* pcTrimmedAttributeName = pszAttributeName + strlen("NiData_");


            switch(mfntype)
            {
            case MFn::kNumericAttribute:
                HandleNumericAttribute(pObject, AttributeName, pszAttributeName, iLoop, dgNode, false);
                break;

            case MFn::kTypedAttribute:
                HandleTypedAttribute(pObject, AttributeName, pszAttributeName, iLoop, szdgNodeName, dgNode);
                break;
            case MFn::kTimeAttribute:
            case MFn::kDoubleAngleAttribute:
            case MFn::kDoubleLinearAttribute:
                {
                    double dVal;
                    s = kMPlug.getValue(dVal);
                    assert(s==MS::kSuccess);

                    pData = (NiExtraData*)new NiFloatExtraData((float)dVal);
                    pObject->AddExtraData(pcTrimmedAttributeName, pData );
                }
                break; 
            case MFn::kFloatMatrixAttribute:
                {

                    // Create the Value for this plug
                    MObject valueObj;
                    kMPlug.getValue(valueObj);

                    MFnMatrixData kMatrixData(valueObj, &s);
                    assert(s == MS::kSuccess);

                    const MMatrix & kMatrix = kMatrixData.matrix(&s);
                    assert(s == MS::kSuccess);
            
                    float* pkFloats = new float[16];
                    int iCurrent = 0;

                    for(unsigned int uiRow = 0; uiRow < 4; uiRow++)
                    {
                        for(unsigned int uiCol = 0; uiCol < 4; uiCol++)
                        {
                            pkFloats[iCurrent++] = (float)kMatrix.matrix[uiRow][uiCol];
                        }
                    }

                    pData = (NiExtraData*)new NiFloatsExtraData(16, pkFloats);
                    pObject->AddExtraData(pcTrimmedAttributeName, pData);
                }
                break;
            case MFn::kEnumAttribute:
                {
                    // Create the Enum Attribute
                    MFnEnumAttribute kEnumAttribute(AttributeName);

                    // Get the Enum Value
                    int iValue;
                    s = kMPlug.getValue(iValue);
                    assert(s==MS::kSuccess);

                    pData = (NiExtraData*)new NiIntegerExtraData( iValue );
                    pObject->AddExtraData(pcTrimmedAttributeName, pData);
                }
                break;
            case MFn::kAttribute3Double:
            case MFn::kAttribute3Float:
                {
                    assert(kMPlug.numChildren(&s) == 3);
                    assert(s == MS::kSuccess);

                    if ( Attribute.isUsedAsColor())
                    {
                        MPlug Red = kMPlug.child(0, &s);
                        MPlug Green = kMPlug.child(1, &s);
                        MPlug Blue = kMPlug.child(2, &s);
                        
                        float fRed = 1.0f;
                        float fGreen = 1.0f; 
                        float fBlue = 1.0f; 
                        float fAlpha = 1.0f;
                        
                        s = Red.getValue(fRed);
                        s = Green.getValue(fGreen);
                        s = Blue.getValue(fBlue);
                        
                        // Look For the Alpha Attribute
                        MObject MAlpha = dgNode.attribute(Attribute.name() + MString("_Alpha"));
                        if(MAlpha != MObject::kNullObj)
                        {
                            MPlug Alpha(dgNode.object(), MAlpha);
                            assert(s == MS::kSuccess);
                            
                            s = Alpha.getValue(fAlpha);
                            assert(s == MS::kSuccess);
                        }
                        
                        
                        NiColorA kColor(fRed, fGreen, fBlue, fAlpha);
                        
                        pData = (NiExtraData*)new NiColorExtraData(kColor);
                        pObject->AddExtraData(pcTrimmedAttributeName, pData);

                        if(MAlpha == MObject::kNullObj)
                        {
                            // Animated Color No Alpha

                            if (Red.isConnected() || Green.isConnected() || Blue.isConnected())
                            {
                                unsigned int uiNumKeys;
                                NiColorKey* pkKeys;
                                NiAnimationKey::KeyType eType;
                                
                                if (ConvertColorAnim(Red, Green, Blue, uiNumKeys, pkKeys, eType) == MS::kSuccess)
                                {
                                    // Create the Color Data
                                    NiColorData* pkColorData = new NiColorData();
                                    pkColorData->ReplaceAnim(pkKeys, uiNumKeys, eType);
                                    
                                    // Create the Interpolator
                                    NiColorInterpolator* pkInterp = new NiColorInterpolator(pkColorData);
                                    pkInterp->Collapse();

                                    // Create the controller
                                    NiColorExtraDataController* pkController = new NiColorExtraDataController(
                                        pData->GetName());

                                    pkController->SetInterpolator(pkInterp);
                                    pkController->ResetTimeExtrema();
                                    
                                    // Attach to the object
                                    pkController->SetTarget(pObject);
                                }
                            }
                        }
                        else
                        {
                            // Animated Color No Alpha

                            MPlug Alpha(dgNode.object(), MAlpha);
                            
                            if (Red.isConnected() || Green.isConnected() || Blue.isConnected() || 
                                Alpha.isConnected())
                            {
                                unsigned int uiNumKeys;
                                NiColorKey* pkKeys;
                                NiAnimationKey::KeyType eType;
                                
                                if (ConvertColorAlphaAnim(Red, Green, Blue, Alpha, uiNumKeys, pkKeys, eType) == MS::kSuccess)
                                {
                                    // Create the Color Data
                                    NiColorData* pkColorData = new NiColorData();
                                    pkColorData->ReplaceAnim(pkKeys, uiNumKeys, eType);
                                    
                                    // Create the Interpolator
                                    NiColorInterpolator* pkInterp = new NiColorInterpolator(pkColorData);
                                    pkInterp->Collapse();

                                    // Create the controller
                                    NiColorExtraDataController* pkController = new NiColorExtraDataController(
                                        pData->GetName());

                                    pkController->SetInterpolator(pkInterp);
                                    pkController->ResetTimeExtrema();
                                                                        
                                    // Attach to the object
                                    pkController->SetTarget(pObject);
                                }
                            }
                        }
                    }
                    else
                    {
                        MPlug MPlugX = kMPlug.child(0, &s);
                        MPlug MPlugY = kMPlug.child(1, &s);
                        MPlug MPlugZ = kMPlug.child(2, &s);

                        float* pfFloats = new float[3];
                    
                        s = MPlugX.getValue(pfFloats[0]);
                        s = MPlugY.getValue(pfFloats[1]);
                        s = MPlugZ.getValue(pfFloats[2]);

                        pData = (NiExtraData*)new NiFloatsExtraData(3, pfFloats);
                        pObject->AddExtraData(pcTrimmedAttributeName, pData);

                        if (MPlugX.isConnected())
                        {   
                            unsigned int uiNumKeys;
                            NiFloatKey* pkKeys;
                            NiAnimationKey::KeyType eType;

                            if ( ConvertFloatAnim(MPlugX, uiNumKeys, pkKeys, eType, false) == MS::kSuccess)
                            {
                                // Create the Data
                                NiFloatData* pkFloatData = new NiFloatData();
                                pkFloatData->ReplaceAnim (pkKeys, uiNumKeys, eType);
                                
                                // Create the Interpolator
                                NiFloatInterpolator* pkInterp = new NiFloatInterpolator(pkFloatData);
                                pkInterp->Collapse();

                                // Create the Controller
                                NiFloatsExtraDataController* pkController = new NiFloatsExtraDataController(
                                    pData->GetName(), 0);

                                pkController->SetInterpolator(pkInterp);
                                pkController->ResetTimeExtrema();

                                pkController->SetTarget(pObject);
                            }
                        }

                        if (MPlugY.isConnected())
                        {   
                            unsigned int uiNumKeys;
                            NiFloatKey* pkKeys;
                            NiAnimationKey::KeyType eType;

                            if ( ConvertFloatAnim(MPlugY, uiNumKeys, pkKeys, eType, false) == MS::kSuccess)
                            {
                                // Create the Data
                                NiFloatData* pkFloatData = new NiFloatData();
                                pkFloatData->ReplaceAnim (pkKeys, uiNumKeys, eType);

                                // Create the Interpolator
                                NiFloatInterpolator* pkInterp = new NiFloatInterpolator(pkFloatData);
                                pkInterp->Collapse();

                                // Create the Controller
                                NiFloatsExtraDataController* pkController = new NiFloatsExtraDataController(
                                    pData->GetName(), 1);
                                
                                pkController->SetInterpolator(pkInterp);
                                pkController->ResetTimeExtrema();

                                pkController->SetTarget(pObject);
                            }
                        }

                        if (MPlugZ.isConnected())
                        {   
                            unsigned int uiNumKeys;
                            NiFloatKey* pkKeys;
                            NiAnimationKey::KeyType eType;

                            if ( ConvertFloatAnim(MPlugZ, uiNumKeys, pkKeys, eType, false) == MS::kSuccess)
                            {
                                // Create the Data
                                NiFloatData* pkFloatData = new NiFloatData();
                                pkFloatData->ReplaceAnim (pkKeys, uiNumKeys, eType);
                                
                                // Create the Interpolator
                                NiFloatInterpolator* pkInterp = new NiFloatInterpolator(pkFloatData);
                                pkInterp->Collapse();

                                // Create the Conroller
                                NiFloatsExtraDataController* pkController = new NiFloatsExtraDataController(
                                    pData->GetName(), 2);

                                pkController->SetInterpolator(pkInterp);
                                pkController->ResetTimeExtrema();

                                pkController->SetTarget(pObject);
                            }
                        }

                    }
                }
                break;
            case MFn::kMessageAttribute:
            default:
                {
                    printf("WARNING: NIData Attribute %s NOT SUPPORTED\n",AttributeName.apiTypeStr());
                }
            }
        }
    }
}

//---------------------------------------------------------------------------

bool CheckForExtraAttribute(MFnDagNode& dgNode, char *szAttributeName, bool bIgnoreCase)
{
    MStatus s;

    const char* szCurrentAttributeName = NULL;

    int iNumAttributes = dgNode.attributeCount(&s);

        // Loop through each of the attributes looking for ours
        // the one passed in.
    for(int iLoop = 0; iLoop < iNumAttributes; iLoop++)
    {
        MObject AttributeName = dgNode.attribute(iLoop, &s);    
        MFnAttribute Attribute;
        Attribute.setObject(AttributeName);

        szCurrentAttributeName = Attribute.name().asChar();

        if(bIgnoreCase)
        {
            if( stricmp(szCurrentAttributeName, szAttributeName) == 0)
                return true;
        }
        else
        {
            if( strcmp(szCurrentAttributeName, szAttributeName) == 0)
                return true;
        }

    }
    
    // Attribute not found
    return false;
}
//---------------------------------------------------------------------------
bool CheckForExtraAttribute(MFnDependencyNode &kDepNode, char *szAttributeName, 
    bool bIgnoreCase)
{
    MStatus s;

    const char* szCurrentAttributeName = NULL;

    int iNumAttributes = kDepNode.attributeCount(&s);

        // Loop through each of the attributes looking for ours
        // the one passed in.
    for(int iLoop = 0; iLoop < iNumAttributes; iLoop++)
    {
        MObject AttributeName = kDepNode.attribute(iLoop, &s);    
        MFnAttribute Attribute;
        Attribute.setObject(AttributeName);

        szCurrentAttributeName = Attribute.name().asChar();

        if(bIgnoreCase)
        {
            if( stricmp(szCurrentAttributeName, szAttributeName) == 0)
                return true;
        }
        else
        {
            if( strcmp(szCurrentAttributeName, szAttributeName) == 0)
                return true;
        }

    }
    
    // Attribute not found
    return false;
}
//---------------------------------------------------------------------------
bool GetExtraDataAttribute(MFnDagNode& dgNode, char *szAttributeName, 
    bool bIgnoreCase, MFnAttribute& FoundAttribute)
{
    MStatus s;

    const char* szCurrentAttributeName = NULL;

    int iNumAttributes = dgNode.attributeCount(&s);

        // Loop through each of the attributes looking for ours
        // the one passed in.
    for(int iLoop = 0; iLoop < iNumAttributes; iLoop++)
    {
        MObject AttributeName = dgNode.attribute(iLoop, &s);    
        MFnAttribute Attribute;
        Attribute.setObject(AttributeName);

        szCurrentAttributeName = Attribute.name().asChar();

        if(bIgnoreCase)
        {
            if( stricmp(szCurrentAttributeName, szAttributeName) == 0)
            {
                FoundAttribute.setObject(AttributeName);
                return true;
            }
        }
        else
        {
            if( strcmp(szCurrentAttributeName, szAttributeName) == 0)
            {
                FoundAttribute.setObject(AttributeName);
                return true;
            }
        }

    }
    
    // Attribute not found
    return false;
}
//---------------------------------------------------------------------------
bool GetExtraDataAttribute(MFnDependencyNode& kDepNode, char *szAttributeName, 
    bool bIgnoreCase, MFnAttribute& FoundAttribute)
{
    MStatus s;

    const char* szCurrentAttributeName = NULL;

    int iNumAttributes = kDepNode.attributeCount(&s);

        // Loop through each of the attributes looking for ours
        // the one passed in.
    for(int iLoop = 0; iLoop < iNumAttributes; iLoop++)
    {
        MObject AttributeName = kDepNode.attribute(iLoop, &s);    
        MFnAttribute Attribute;
        Attribute.setObject(AttributeName);

        szCurrentAttributeName = Attribute.name().asChar();

        if(bIgnoreCase)
        {
            if( stricmp(szCurrentAttributeName, szAttributeName) == 0)
            {
                FoundAttribute.setObject(AttributeName);
                return true;
            }
        }
        else
        {
            if( strcmp(szCurrentAttributeName, szAttributeName) == 0)
            {
                FoundAttribute.setObject(AttributeName);
                return true;
            }
        }

    }
    
    // Attribute not found
    return false;
}
//---------------------------------------------------------------------------
bool GetExtraAttribute(MFnDagNode& dgNode, char *szAttributeName, 
    bool bIgnoreCase, bool &bValue)
{

    // Check for the existance of the attribute
    if(!CheckForExtraAttribute(dgNode, szAttributeName, bIgnoreCase))
        return false;



    MStatus s;

    // Create the command to get our Attribute
    MString command = MString("getAttr ") + dgNode.fullPathName(&s) + MString(".") +
        MString(szAttributeName) + MString(";");
    
    if(s != MS::kSuccess)
        return false;

    // Get this attribute
    int iVal = 0;
    s = MGlobal::executeCommand(command, iVal);

    if(s != MS::kSuccess)
        return false;


        // Out of Range
    if((iVal <0) || (iVal>1))
        return false;

    bValue = (iVal != 0);
    return true;
}
//---------------------------------------------------------------------------
bool GetExtraAttribute(MFnDagNode& dgNode, char *szAttributeName, 
    bool bIgnoreCase, int &iValue)
{

    // Check for the existance of the attribute
    if(!CheckForExtraAttribute(dgNode, szAttributeName, bIgnoreCase))
        return false;

    MStatus s;

    // Create the command to get our Attribute
    MString command = MString("getAttr ") + dgNode.fullPathName(&s) + 
        MString(".") + MString(szAttributeName) + MString(";");
    
    if(s != MS::kSuccess)
        return false;

    // Get this attribute
    int iVal = false;
    s = MGlobal::executeCommand(command, iVal);

    if(s != MS::kSuccess)
        return false;


    iValue = iVal;
    return true;
}
//---------------------------------------------------------------------------
bool GetExtraAttribute(MFnDagNode& dgNode, char *szAttributeName, 
    bool bIgnoreCase, double &dValue)
{

    // Check for the existance of the attribute
    if(!CheckForExtraAttribute(dgNode, szAttributeName, bIgnoreCase))
        return false;


    MStatus s;
    MFnAttribute FoundAttribute;

    // Create the command to get our Attribute
    MString command = MString("getAttr ") + dgNode.fullPathName(&s) + 
        MString(".") + MString(szAttributeName) + MString(";");
    
    if(s != MS::kSuccess)
        return false;

    // Get this attribute
    double dVal = false;
    s = MGlobal::executeCommand(command, dVal);

    if(s != MS::kSuccess)
        return false;


    dValue = dVal;
    return true;
}
//---------------------------------------------------------------------------
bool GetExtraAttribute(MFnDagNode& dgNode, char *szAttributeName, 
    bool bIgnoreCase, float &fValue)
{

    // Check for the existance of the attribute
    if(!CheckForExtraAttribute(dgNode, szAttributeName, bIgnoreCase))
        return false;

    double dVal;
    
    if( GetExtraAttribute(dgNode, szAttributeName, bIgnoreCase, dVal) )
    {
        fValue = (float)dVal;
        return true;
    }

    return false;
}
//---------------------------------------------------------------------------
bool GetExtraAttribute(MFnDagNode& dgNode, char *szAttributeName, 
    bool bIgnoreCase, MString sValue)
{
    // Check for the existance of the attribute
    if(!CheckForExtraAttribute(dgNode, szAttributeName, bIgnoreCase))
        return false;


    MStatus s;
    MFnAttribute FoundAttribute;

    // Create the command to get our Attribute
    MString command = MString("getAttr ") + dgNode.fullPathName(&s) + MString(".") +
        MString(szAttributeName) + MString(";");
    
    if(s != MS::kSuccess)
        return false;

    // Get this attribute
    MString sVal = false;
    s = MGlobal::executeCommand(command, sVal);

    if(s != MS::kSuccess)
        return false;


    sValue = sVal;
    return true;
}
//---------------------------------------------------------------------------
bool GetExtraAttribute(MFnDependencyNode& kDepNode, char *szAttributeName, 
    bool bIgnoreCase, bool &bValue)
{
    MFnAttribute kAttribute;
    MStatus kStatus;
    
    // Find the attribute
    if (!GetExtraDataAttribute(kDepNode, szAttributeName, bIgnoreCase, 
        kAttribute))
    {
        return false;
    }
    
    // Verify the type
    if (kAttribute.object().apiType() != MFn::kNumericAttribute)
    {
        return false;
    }
    
    MFnNumericAttribute AttrNumData(kAttribute.object(), &kStatus);
    
    // Make sure we are an integer type
    if (AttrNumData.unitType() != MFnNumericData::kBoolean)
    {
        return false;
    }
    
    // Create the plug for this attribute
    MPlug kPlug(kDepNode.object(), kAttribute.object());
    
    kStatus = kPlug.getValue(bValue);
    
    assert(kStatus == MS::kSuccess);
    return true;
    
}
//---------------------------------------------------------------------------
bool GetExtraAttribute(MFnDependencyNode& kDepNode, char *szAttributeName, 
    bool bIgnoreCase, int &iValue)
{
    MFnAttribute kAttribute;
    MStatus kStatus;

    // Find the attribute
    if (!GetExtraDataAttribute(kDepNode, szAttributeName, bIgnoreCase, 
            kAttribute))
    {
        return false;
    }

    // Verify the type
    if ((kAttribute.object().apiType() != MFn::kNumericAttribute) &&
        (kAttribute.object().apiType() != MFn::kEnumAttribute))
    {
        return false;
    }

    if (kAttribute.object().apiType() == MFn::kNumericAttribute)
       
    {
        MFnNumericAttribute AttrNumData(kAttribute.object(), &kStatus);

        // Make sure we are an integer type
        if ((AttrNumData.unitType() != MFnNumericData::kLong) &&
            (AttrNumData.unitType() != MFnNumericData::kByte) &&
            (AttrNumData.unitType() != MFnNumericData::kChar) &&
            (AttrNumData.unitType() != MFnNumericData::kShort))
        {
            return false;
        }

        // Create the plug for this attribute
        MPlug kPlug(kDepNode.object(), kAttribute.object());

        kStatus = kPlug.getValue(iValue);

        assert(kStatus == MS::kSuccess);
        return true;
    }

    if (kAttribute.object().apiType() == MFn::kTypedAttribute)
    {
        // Create the MFnNumericData
        MPlug kPlug(kDepNode.object(), kAttribute.object());

        MObject valueObj;
        kPlug.getValue(valueObj);

        MFnNumericData kPlugData(valueObj);

        // Make sure we are an integer type
        if ((kPlugData.numericType() != MFnNumericData::kLong) &&
            (kPlugData.numericType() != MFnNumericData::kByte) &&
            (kPlugData.numericType() != MFnNumericData::kChar) &&
            (kPlugData.numericType() != MFnNumericData::kShort))
        {
            return false;
        }

        kStatus = kPlug.getValue(iValue);

        assert(kStatus == MS::kSuccess);
        return true;
    }

    if (kAttribute.object().apiType() == MFn::kEnumAttribute)
    {
        // Create the Enum Attribute
        MFnEnumAttribute kEnumAttribute(kAttribute.object(), &kStatus);
        assert(kStatus==MS::kSuccess);

         // Create the plug for this attribute
        MPlug kPlug(kDepNode.object(), kAttribute.object());
       
        // Get the Enum Value
        kStatus = kPlug.getValue(iValue);
        assert(kStatus==MS::kSuccess);

        return true;
    }

    return false;
}
//---------------------------------------------------------------------------
bool GetExtraAttribute(MFnDependencyNode& kDepNode, char *szAttributeName, 
    bool bIgnoreCase, float &fValue)
{
    MFnAttribute kAttribute;
    MStatus kStatus;
    
    // Find the attribute
    if (!GetExtraDataAttribute(kDepNode, szAttributeName, bIgnoreCase, 
        kAttribute))
    {
        return false;
    }
    
    // Verify the type
    if (kAttribute.object().apiType() != MFn::kNumericAttribute)
    {
        return false;
    }
    
    MFnNumericAttribute AttrNumData(kAttribute.object(), &kStatus);
    
    // Make sure we are an integer type
    if ((AttrNumData.unitType() != MFnNumericData::kFloat) &&
        (AttrNumData.unitType() != MFnNumericData::kDouble))
    {
        return false;
    }
    
    // Create the plug for this attribute
    MPlug kPlug(kDepNode.object(), kAttribute.object());
    
    kStatus = kPlug.getValue(fValue);
    
    assert(kStatus == MS::kSuccess);
    return true;
}
//---------------------------------------------------------------------------
bool GetExtraAttribute(MFnDependencyNode& kDepNode, char *szAttributeName, 
    bool bIgnoreCase, double &dValue)
{
    MFnAttribute kAttribute;
    MStatus kStatus;
    
    // Find the attribute
    if (!GetExtraDataAttribute(kDepNode, szAttributeName, bIgnoreCase, 
        kAttribute))
    {
        return false;
    }
    
    // Verify the type
    if (kAttribute.object().apiType() != MFn::kNumericAttribute)
    {
        return false;
    }
    
    MFnNumericAttribute AttrNumData(kAttribute.object(), &kStatus);
    
    // Make sure we are an integer type
    if ((AttrNumData.unitType() != MFnNumericData::kFloat) &&
        (AttrNumData.unitType() != MFnNumericData::kDouble))
    {
        return false;
    }
    
    // Create the plug for this attribute
    MPlug kPlug(kDepNode.object(), kAttribute.object());
    
    kStatus = kPlug.getValue(dValue);
    
    assert(kStatus == MS::kSuccess);
    return true;
}
//---------------------------------------------------------------------------
bool GetExtraAttribute(MFnDependencyNode& kDepNode, char *szAttributeName, 
    bool bIgnoreCase, MString &sValue)
{
    MFnAttribute kAttribute;
    MStatus kStatus;
    
    // Find the attribute
    if (!GetExtraDataAttribute(kDepNode, szAttributeName, bIgnoreCase, 
        kAttribute))
    {
        return false;
    }
    
    // Verify the type
    if (kAttribute.object().apiType() != MFn::kTypedAttribute)
    {
        return false;
    }
    
    MFnTypedAttribute TypedAttr(kAttribute.object(), &kStatus);

    
    // Make sure we are an integer type
    if (TypedAttr.attrType() != MFnData::kString)
    {
        return false;
    }
    
    // Create the plug for this attribute
    MPlug kPlug(kDepNode.object(), kAttribute.object());
    
    kStatus = kPlug.getValue(sValue);
    if(kStatus != MS::kSuccess)
        sValue = MString("Uninitialize String");

    return true;
}
//---------------------------------------------------------------------------
