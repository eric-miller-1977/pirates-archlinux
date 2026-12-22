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

#ifndef SCRIPTPARAMETERDEFINITIONS_H
#define SCRIPTPARAMETERDEFINITIONS_H

// Main plug-in parameters.
#define PARAM_PLUGINNAME "NiControllerExtractorPlugin"

// Script parameter definitions.
#define PARAM_BOOL_SINGLEKF "SingleKF"
#define PARAM_BOOL_EXPORTEDFILENAME "ExportedFileName"
#define PARAM_BOOL_CHARACTERNAME "CharacterName"
#define PARAM_BOOL_UPPERCASE "UpperCase"
#define PARAM_STRING_SEPARATOR "Separator"
#define PARAM_BOOL_CREATEKFM "CreateKFM"
#define PARAM_BOOL_CHARACTERNAMEINKFMFILE "CharacterNameInKFMFile"
#define PARAM_BOOL_STORECONTROLLERS "StoreControllers"
#define PARAM_INT_SYNCTRANSTYPE "SyncTransType"
#define PARAM_INT_NONSYNCTRANSTYPE "NonSyncTransType"
#define PARAM_FLOAT_SYNCTRANSDURATION "SyncTransDuration"
#define PARAM_FLOAT_NONSYNCTRANSDURATION "NonSyncTransDuration"
#define PARAM_BOOL_ALWAYSCOMPRESS "CompressionAlways"

// Deprecated parameters.
#define PARAM_FLOAT_TRANSDURATION "TransDuration"

#endif// #ifndef SCRIPTPARAMETERDEFINITIONS_H
