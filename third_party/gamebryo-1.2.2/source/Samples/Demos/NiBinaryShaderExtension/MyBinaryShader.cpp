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
//---------------------------------------------------------------------------
#include "MyBinaryShader.h"
#include <NSBUserDefinedDataSet.h>

//---------------------------------------------------------------------------
NiImplementRTTI(MyBinaryShader, NiBinaryShader);
//---------------------------------------------------------------------------
unsigned int g_MyBS_uiIndent = 0;
//---------------------------------------------------------------------------
void MyBS_IncreaseIndent()
{
    g_MyBS_uiIndent += 4;
}
//---------------------------------------------------------------------------
void MyBS_DecreaseIndent()
{
    g_MyBS_uiIndent -= 4;
}
//---------------------------------------------------------------------------
void MyBSLog(bool bIndent, char* pacFmt, ...)
{
    char acTemp[1024];
    char acMessage[1024];

    if (bIndent && (g_MyBS_uiIndent != 0))
    {
        acMessage[0] = ' ';
        acMessage[1] = 0;
        for (unsigned int ui = 1; ui < g_MyBS_uiIndent; ui++)
            strcat(acMessage, " ");
    }
    else
    {
        acMessage[0] = 0;
    }

    va_list args;
    va_start(args, pacFmt);
    vsprintf(acTemp, pacFmt, args);
    va_end(args);

    strcat(acMessage, acTemp);
    NiOutputDebugString(acMessage);
}
//---------------------------------------------------------------------------
void MyBS_DumpSet(NSBUserDefinedDataSet* pkUDDSet)
{
    NSBUserDefinedDataBlock* pkUDDBlock;

    // This function is intended to give a straight-forward example of how
    // to access the UserDefinedData. It is NOT recommended as the way to
    // access the data in real-time. The suggested usage is to have your
    // derived shader contain member variables that are setup by fetching
    // the data from the UserDefinedDataSets at initialization time.

    MyBS_IncreaseIndent();
    MyBSLog(true, "Block Count..........%d\n",
        pkUDDSet->GetBlockCount());
    MyBS_IncreaseIndent();
    pkUDDBlock = pkUDDSet->GetFirstBlock();
    while (pkUDDBlock)
    {
        MyBSLog(true, "Name.................%s\n", pkUDDBlock->GetName());
        MyBSLog(true, "Entry Count..........%d\n", 
            pkUDDBlock->GetGlobalEntryCount());

        MyBS_IncreaseIndent();

        // Entries may also be accessed directly by name!
        // Here, we are just going to iterate over all present.
        NSBConstantMap::NSBCM_Entry* pkEntry = pkUDDBlock->GetFirstEntry();
        while (pkEntry)
        {
            MyBSLog(true, "%32s = ", pkEntry->GetKey());

            void* pvData = pkEntry->GetDataSource();

            switch (pkEntry->GetAttributeType())
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
                {
                    // BOOL - the data pointer is a bool*
                    MyBSLog(false, "%s", 
                        *((bool*)(pvData)) ? "TRUE" : "FALSE");
                }
                break;
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
                {
                    // STRING - the data pointer is a char*
                    // Note that the terminating 0 is NOT in the data
                    // stream. You must place this there yourself.
                    char* pacTemp = new char[pkEntry->GetDataSize() + 1];
                    assert(pacTemp);

                    memcpy(pacTemp, pvData, pkEntry->GetDataSize());
                    // Put in the trailing zero.
                    pacTemp[pkEntry->GetDataSize()] = 0;
                    MyBSLog(false, "%s", pacTemp);
                    delete [] pacTemp;
                }
                break;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
                {
                    // UNSIGNEDINT - the data pointer is a unsigned int*
                    // If you KNOW this is an integer, you may cast it as
                    // such here as well.
                    MyBSLog(false, "%d", *((unsigned int*)pvData));
                }
                break;
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT8:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
                {
                    // FLOAT* - the data pointer is a float*
                    // MATRIX* - the data pointer is a float*
                    // We split FLOAT9 and MATRIX3 out here strictly to
                    // allow for a cleaner display of the data.
                    unsigned int uiFloatCount;
                    uiFloatCount = 
                        pkEntry->GetDataSize() / pkEntry->GetDataStride();

                    float* pfData = (float*)pvData;

                    for (unsigned int ui = 0; ui < uiFloatCount; ui++)
                    {
                        MyBSLog(false, "%8.5f ", *pfData);
                        if ((((ui + 1) % 4) == 0) &&
                            ((ui + 1) != uiFloatCount))
                        {
                            MyBSLog(false, "\n");
                            MyBSLog(true, 
                                "                                   ");
                        }
                        pfData++;
                    }
                }
                break;
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT12:
                {
                    // FLOAT* - the data pointer is a float*
                    // MATRIX* - the data pointer is a float*
                    // We split FLOAT9 and MATRIX3 out here strictly to
                    // allow for a cleaner display of the data.
                    unsigned int uiFloatCount;
                    uiFloatCount = 
                        pkEntry->GetDataSize() / pkEntry->GetDataStride();

                    float* pfData = (float*)pvData;

                    for (unsigned int ui = 0; ui < uiFloatCount; ui++)
                    {
                        MyBSLog(false, "%8.5f ", *pfData);
                        if ((((ui + 1) % 3) == 0) &&
                            ((ui + 1) != uiFloatCount))
                        {
                            MyBSLog(false, "\n");
                            MyBSLog(true, 
                                "                                   ");
                        }
                        pfData++;
                    }
                }
                break;
            default:
                MyBSLog(false, "*** UNKNOWN DATA TYPE ***");
                break;
            }
            MyBSLog(false, "\n");
            pkEntry = pkUDDBlock->GetNextEntry();
        }

        MyBS_DecreaseIndent();

        pkUDDBlock = pkUDDSet->GetNextBlock();
    }
    MyBS_DecreaseIndent();
    MyBS_DecreaseIndent();
}
//---------------------------------------------------------------------------
bool MyBinaryShader::Initialize(NiD3DRenderer* pkRenderer)
{
    if (m_bInitialized)
        return true;

    if (!NiBinaryShader::Initialize(pkRenderer))
    {
        MyBSLog(false, "MyBinaryShader> "
            "Failed NiBinaryShader::Initialize\n");
        return false;
    }

    MyBSLog(false, "MyBinaryShader> Passed "
        "NiBinaryShader::Initialize\n");

    // As a test, let's walk all the user-defined data sets...
    MyBS_IncreaseIndent();
    MyBSLog(true, "Checking the user-defined data...\n");

    NSBUserDefinedDataSet* pkUDDSet;

    pkUDDSet = GetShaderUserDefinedDataSet();
    if (pkUDDSet)
    {
        MyBSLog(true, "Shader-level UserDefinedData:\n");
        MyBS_DumpSet(pkUDDSet);
    }
    else
    {
        MyBSLog(true, "No Shader-level UserDefinedData!\n");
    }

    pkUDDSet = GetImplementationUserDefinedDataSet();
    if (pkUDDSet)
    {
        MyBSLog(true, "Implementation-level UserDefinedData:\n");
        MyBS_DumpSet(pkUDDSet);
    }
    else
    {
        MyBSLog(true, "No Implementation-level UserDefinedData!\n");
    }

    unsigned int uiPass;
    for (uiPass = 0; uiPass < m_uiPassCount; uiPass++)
    {
        pkUDDSet = GetPassUserDefinedDataSet(uiPass);
        if (pkUDDSet)
        {
            MyBSLog(true, "Pass %2d UserDefinedData:\n", uiPass);
            MyBS_DumpSet(pkUDDSet);
        }
        else
        {
            MyBSLog(true, "No Pass %2d UserDefinedData!\n", uiPass);
        }
    }

    MyBS_DecreaseIndent();

    return true;
}
//---------------------------------------------------------------------------
