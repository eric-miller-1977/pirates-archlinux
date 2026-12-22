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

global BoneLODUtility
global SkinLODUtility

-----------------------------------------------------------------------------
-- This utility was designed to assist with Bone Level-of-detail setup.
-----------------------------------------------------------------------------
utility BoneLODUtils "Gamebryo BoneLOD Utilities"  
( 
    include "Gamebryo/BoneLODHelper.ms"

	-----------------------------------------------------------------------------
	-- On Bone LOD Utils open, do this
	-----------------------------------------------------------------------------
	on  BoneLODUtils open do 
	( 
		addRollout NiBoneLODRollout
		BoneLODUtility = NiBoneLODRollout
		callbacks.addScript #filePostOpen "BoneLODUtility.RefreshAll()\nBoneLODUtility.RefreshAllSkins()\nBoneLODUtility.UpdateUI()\nBoneLODUtility.UpdateSkinUI()\n" id:#BoneSkinLODUtilPostOpen
	) 

	-----------------------------------------------------------------------------
	-- On Bone LOD Utility closing, do this
	-----------------------------------------------------------------------------
	on  BoneLODUtils close do 
	( 
		callbacks.removeScripts #filePostOpen id:#BoneSkinLODUtilPostOpen
		BoneLODUtility = undefined
		removeRollout NiBoneLODRollout 
	) 
)
