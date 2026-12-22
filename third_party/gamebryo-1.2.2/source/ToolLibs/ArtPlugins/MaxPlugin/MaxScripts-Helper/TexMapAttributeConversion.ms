
-- NUMERICAL DESIGN LIMITED PROPRIETARY INFORMATION
--
-- This software is supplied under the terms of a license agreement or
-- nondisclosure agreement with Numerical Design Limited and may not
-- be copied or disclosed except in accordance with the terms of that
-- agreement.
--
--      Copyright (c) 1996-2005 Numerical Design Limited.
--      All Rights Reserved.
--
-- Numerical Design Limited, Chapel Hill, North Carolina 27514
-- http://www.ndl.com
-----------------------------------------------------------------------------

bSave = getSaveRequired() 

include "Gamebryo/ConvertCAHelpers.ms"

-----------------------------------------------------------------------------
fn GetOldTextureExportData obj OldDef TempAttribute =
(
    bSuccess = true
	try
	(
        TempUseMasterIndexForAll = obj.UseMasterIndexForAll 
        TempMasterIndex	 = obj.MasterIndex
        TempFinalImageSize = #(obj.FinalImageSize[1], obj.FinalImageSize[2], obj.FinalImageSize[3], obj.FinalImageSize[4])  
        TempFinalImageQuality = #(obj.FinalImageQuality[1], obj.FinalImageQuality[2], obj.FinalImageQuality[3], obj.FinalImageQuality[4])
        TempFilterMode  = #(obj.FilterMode[1], obj.FilterMode[2], obj.FilterMode[3], obj.FilterMode[4]) 	
        TempMipMapMode  = #(obj.MipMapMode[1], obj.MipMapMode[2], obj.MipMapMode[3], obj.MipMapMode[4]) 			
        TempFileSettings = #(obj.FileSettings[1], obj.FileSettings[2], obj.FileSettings[3], obj.FileSettings[4])
	)
	catch 
	(
	    bSuccess = false
	    strMessage = "WARNING! Failed to convert Texture Export custom attributes on object: " + (obj.name as string)
        print strMessage
	)
	
	if bSuccess == true do
	(
	    DataHolder = #(obj, TempUseMasterIndexForAll, TempMasterIndex, TempFinalImageSize, TempFinalImageQuality, TempFilterMode,TempMipMapMode,TempFileSettings)
	    custAttributes.delete obj OldDef
	)
	
	if bSuccess == false do
	(
	    DataHolder = #(obj)
	)
	
	return DataHolder
)
-----------------------------------------------------------------------------
fn SetOldTextureExportData obj OldDataHolder NewCADef=
(
    if OldDataHolder == undefined or OldDataHolder.count == 1 then return false
    
	TempUseMasterIndexForAll = OldDataHolder[2] 
	TempMasterIndex	 = OldDataHolder[3]
	TempFinalImageSize = OldDataHolder[4]
	TempFinalImageQuality = OldDataHolder[5]
	TempFilterMode  = OldDataHolder[6]
	TempMipMapMode  = OldDataHolder[7]
	TempFileSettings = OldDataHolder[8]
	
	custAttributes.add obj NewCADef
	obj.FinalImageSize[1]  = TempFinalImageSize[1]
	obj.FinalImageSize[2]  = TempFinalImageSize[2]
	obj.FinalImageSize[3]  = TempFinalImageSize[3]
	obj.FinalImageSize[4]  = TempFinalImageSize[4]
	obj.FinalImageQuality[1]   = TempFinalImageQuality[1] 
	obj.FinalImageQuality[2]   = TempFinalImageQuality[2] 
	obj.FinalImageQuality[3]   = TempFinalImageQuality[3] 
	obj.FinalImageQuality[4]   = TempFinalImageQuality[4] 
	obj.FilterMode[1]   = TempFilterMode[1] 
	obj.FilterMode[2]   = TempFilterMode[2] 
	obj.FilterMode[3]   = TempFilterMode[3] 
	obj.FilterMode[4]   = TempFilterMode[4] 
	obj.MipMapMode[1]   = TempMipMapMode[1]  
	obj.MipMapMode[2]   = TempMipMapMode[2]  
	obj.MipMapMode[3]   = TempMipMapMode[3]  
	obj.MipMapMode[4]   = TempMipMapMode[4]  
	obj.FileSettings[1] = TempFileSettings[1]
	obj.FileSettings[2] = TempFileSettings[2]
	obj.FileSettings[3] = TempFileSettings[3]
	obj.FileSettings[4] = TempFileSettings[4]
	obj.UseMasterIndexForAll = TempUseMasterIndexForAll 
	obj.MasterIndex = TempMasterIndex
	
	return true
)
-----------------------------------------------------------------------------
fn HandleTexMapConversion =
(
    NewAttribID = #(0x88da7c45, 0x46542296)
    NewAttribName = "TextureExport"
    DefinedCA = undefined
    OldDefs = GetOldAttributeDefs NewAttribName NewAttribID

    if OldDefs != undefined do
    (
	    if OldDefs.count != 0 do
	    (
	        tempFunction = #(GetOldTextureExportData)
        	   
	        OldDataArray = GetOldDefsInAllMaterials NewAttribName NewAttribID tempFunction
        	   
	        if DefinedCA == undefined do
	        (
	   		        include "Gamebryo/TextureExportCustAttribs.ms"
			        DefinedCA = TextureExportCA 
	        )
        	   
	        for OldData in OldDataArray do
	        (
		        bSuccess = SetOldTextureExportData OldData[1] OldData DefinedCA
		        if bSuccess == true then bSave = true
	        )
        	   
        	CleanOldDefsByName NewAttribName
        	
	        theSlot = medit.GetActiveMtlSlot()
	        medit.SetActiveMtlSlot theSlot true
	    )
    )
)
-----------------------------------------------------------------------------
fn GetOldMipMapData obj OldDef TempAttribute =
(
    bSuccess = true
	try
	(
	    TempAutoGenMipMaps = obj.AutoGenMipMaps
        TempMipMaps = #(obj.MipMaps[1], obj.MipMaps[2], obj.MipMaps[3], obj.MipMaps[4], obj.MipMaps[5], obj.MipMaps[6], obj.MipMaps[7], obj.MipMaps[8], obj.MipMaps[9], obj.MipMaps[10], obj.MipMaps[11])
	)
	catch
	(
	    bSuccess = false
	    strMessage = "WARNING! Failed to convert Texture Mip-Map custom attributes on object: " + (obj.name as string)
        print strMessage
	)
	
	if bSuccess == true do
	(
	    DataHolder = #(obj, TempAutoGenMipMaps, TempMipMaps)
	    custAttributes.delete obj OldDef
	)
	
	if bSuccess == false do
	(
	    DataHolder = #(obj)
	)
	
	return DataHolder
)
-----------------------------------------------------------------------------
fn SetOldMipMapData obj OldDataHolder NewCADef=
(
    if OldDataHolder == undefined or OldDataHolder.count == 1 then return false
    
	TempAutoGenMipMaps = OldDataHolder[2] 
	TempMipMaps = OldDataHolder[3]
	
	custAttributes.add obj NewCADef
	obj.AutoGenMipMaps  = TempAutoGenMipMaps
	if TempMipMaps[1] != undefined then obj.MipMaps[1] = TempMipMaps[1]
	if TempMipMaps[2] != undefined then obj.MipMaps[2] = TempMipMaps[2]
	if TempMipMaps[3] != undefined then obj.MipMaps[3] = TempMipMaps[3]
	if TempMipMaps[4] != undefined then obj.MipMaps[4] = TempMipMaps[4]
	if TempMipMaps[5] != undefined then obj.MipMaps[5] = TempMipMaps[5]
	if TempMipMaps[6] != undefined then obj.MipMaps[6] = TempMipMaps[6]
	if TempMipMaps[7] != undefined then obj.MipMaps[7] = TempMipMaps[7]
	if TempMipMaps[8] != undefined then obj.MipMaps[8] = TempMipMaps[8]
	if TempMipMaps[9] != undefined then obj.MipMaps[9] = TempMipMaps[9]
	if TempMipMaps[10] != undefined then obj.MipMaps[10] = TempMipMaps[10]
	if TempMipMaps[11] != undefined then obj.MipMaps[11] = TempMipMaps[11]
	
	return true
)
-----------------------------------------------------------------------------
fn HandleMipMapConversion =
(
    NewAttribID = #(0x372fc0f6, 0x526facaf) 
    NewAttribName = "MipMapPyramid"
    DefinedCA = undefined
    OldDefs = GetOldAttributeDefs NewAttribName NewAttribID

    if OldDefs != undefined do
    (
	    if OldDefs.count != 0 do
	    (
	        tempFunction = #(GetOldMipMapData)
        	   
	        OldDataArray = GetOldDefsInAllMaterials NewAttribName NewAttribID tempFunction
        	   
	        if DefinedCA == undefined do
	        (
	   		        include "Gamebryo/MipMapCustAttribs.ms"
			        DefinedCA = MipMapPyramidCA 
	        )
        	   
	        for OldData in OldDataArray do
	        (
		        bSuccess = SetOldMipMapData OldData[1] OldData DefinedCA
		        if bSuccess == true then bSave = true
	        )
    	    
	        CleanOldDefsByName NewAttribName
        	   
	        theSlot = medit.GetActiveMtlSlot()
	        medit.SetActiveMtlSlot theSlot true
	    )
    )
)
-----------------------------------------------------------------------------
-- The following code will be executed automatically
-----------------------------------------------------------------------------

HandleTexMapConversion()
HandleMipMapConversion()
setSaveRequired bSave
if bSave == false then clearUndoBuffer()
