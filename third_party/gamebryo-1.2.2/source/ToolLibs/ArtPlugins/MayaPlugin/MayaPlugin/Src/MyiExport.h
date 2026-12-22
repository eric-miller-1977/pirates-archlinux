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

#ifndef MYIEXPORT_H
#define MYIEXPORT_H

#include <NiPluginToolkitDefinitions.h>

enum { VRHRC_WORLD=0,VRHRC_FLAT,VRHRC_FULL };
enum { VRSEL_ALL=0,VRSEL_PICKED,VRSEL_ACTIVE };
enum { FILTER_NEAREST=0, FILTER_BILERP, FILTER_TRILERP, FILTER_NEAREST_MIPNEAREST,
       FILTER_NEAREST_MIPLERP, FILTER_BILERP_MIPNEAREST, FILTER_MAX_MODES };
enum { SHADING_FLAT=0, SHADING_GOURAUD };
enum { COLOR_WHITE=0, COLOR_VERTEX, COLOR_MAT_AMB, COLOR_MAT_AMB_X_VERTEX,
       COLOR_LIT, COLOR_LIT_X_VERTEX, COLOR_LIT_PLUS_VERTEX, COLOR_MAX_MODES };


enum
{
    TEXTURE_PLATFORM_ANY = 1,
    TEXTURE_PLATFORM_GAME_CUBE,
    TEXTURE_PLATFORM_OPEN_GL,
    TEXTURE_PLATFORM_PS2,
    TEXTURE_PLATFORM_XBOX
};

enum
{
    TEXTURE_QUALITY_DEFAULT = 0,
    TEXTURE_QUALITY_TRUE_COLOR,
    TEXTURE_QUALITY_HIGH,
    TEXTURE_QUALITY_PALLETIZED,
    TEXTURE_QUALITY_PALETTIZED_4,
    TEXTURE_QUALITY_COMPRESSED1,
    TEXTURE_QUALITY_COMPRESSED3,
    TEXTURE_QUALITY_COMPRESSED5,
};

enum
{
    TEXTURE_SIZE_REDUCTION_TEXTURE_DEFAULT = 0,
    TEXTURE_SIZE_REDUCTION_1_2,
    TEXTURE_SIZE_REDUCTION_1_4,
    TEXTURE_SIZE_REDUCTION_1_8,
    TEXTURE_SIZE_REDUCTION_1_16,
    TEXTURE_SIZE_REDUCTION_1_32,
    TEXTURE_SIZE_REDUCTION_1_64
};

enum
{
    TEXTURE_SAVE_INTERNAL = 0,
    TEXTURE_SAVE_EXTERNAL_AS_NIF,
    TEXTURE_SAVE_EXTERNAL_AS_ORIGINAL
};

enum
{
    VIEWER_DX8 = 0,
    VIEWER_DX9,
    VIEWER_KFMVIEWER,
    VIEWER_SCENEIMMERSE,
    VIEWER_PS2,
    VIEWER_GAME_CUBE,
    VIEWER_XB0X
};

class MyiExportGlobals
{
    public:
        MyiExportGlobals(void);
        ~MyiExportGlobals(void);

        float m_fLinearUnitMultiplier;
        float m_fFramesPerSecond;
        int m_FilterType;
        int m_ShadingType;
        bool m_bSaveExport;
        bool m_bViewExport;
        float m_fRed;
        float m_fGreen;
        float m_fBlue;
        int m_iTextureSaveLocation;


        bool m_bLightingOptimizeSceneRootLights;
        bool m_bUseCurrentWorkingUnits;

        bool m_bExportDefaultMayaCameras;
        int m_iWindowWidth;
        int m_iWindowHeight;
        bool m_bFullScreen;
        bool m_bAutoCenterLODs;
        bool m_bFlipTexturesInsteadOfUVs;
        bool m_bAddDefaultAmbientForMayaLights;
        bool m_bGuaranteeObjectNamesAreUnique;
        bool m_bUseOldParticleSystems;
        bool m_bUseOldParticleSystemFields;

        int m_iViewer;
        char* m_pcScriptTemplatePath;
        char* m_pcScriptPath;
        NiPluginToolkitRenderer m_eExportForPlatform;
        bool m_bStripifyForViewer;

        bool m_bDefaultAmbientInTextureMaterial;
        bool m_bSaveTextureNameAsExtraData;

        int m_iPCTextureFormat;
        int m_iPCTextureReduction;
        char *m_szPCTextureSaveDirectory;

        int m_iPS2TextureFormat;
        int m_iPS2TextureReduction;
        char *m_szPS2TextureSaveDirectory;

        int m_iXBoxTextureFormat;
        int m_iXBoxTextureReduction;
        char *m_szXBoxTextureSaveDirectory;

        int m_iGameCubeTextureFormat;
        int m_iGameCubeTextureReduction;
        char *m_szGameCubeTextureSaveDirectory;

        int m_iHurricaneTextureFormat;
        int m_iHurricaneTextureReduction;
        char *m_szHurricaneTextureSaveDirectory;

/*
        int m_TextureForPlatform;
        char *m_szTextureSaveDirectory;
        int m_TextureQuality;
*/

        bool m_bAnimationExportAnimationRange;
        bool m_bAnimationLoopOverRange;
        int m_iAnimationMaximumFrameRate;
        float m_fMinimumBoneInfluence;

    // Obsolete
        int m_iRenderer;

        bool m_bExportKeyFrames;
        bool m_bKeyFrameMultipleSequencesPerKeyFrame;
        bool m_bKeyFrameFileName;
        bool m_bKeyFrameCharacterName;

        bool m_bAnimationAutoReduceKeyFrames;
        float m_fAnimationMaxReductionError;


        bool m_bUseDbgSt;
        char* m_pcPS2ViewerDbgStIPAddress;
        int m_iPS2FieldMode;
        bool m_bPS2TwoCircuitAntialiasing;
        int m_iPS2VideoFormat;
        int m_iPS2ZBufferDepth;

        int m_iStripifyType;
        bool m_bStripifyForPreview;

        bool m_bUseLastOrDefaultScript;
};

extern MyiExportGlobals gExport;


// DtExt Functions
char *MDt_GetPathName (char *LFullStr, char *LRet, int LMaxLen);
void InitDtScene( const MFileObject& fileObject );
void BuildDtDataBase( const MString & options, MPxFileTranslator::FileAccessMode mode );
void SetDtTextureSearchPaths( void );
bool DtImageLibFileSave(int iTextureID, char *szPath);

#endif