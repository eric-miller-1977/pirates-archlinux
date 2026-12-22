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

global LODUtility
utility LODUtils "Gamebryo LOD Utilities"  -- define the utility name and description string 
( 

    include "Gamebryo/LODHelpers.ms"
	
	
	on  LODUtils open do 
	( 
		-- lodRollout = newRolloutFloater "Gamebryo LOD Util" 220 560
		addRollout NiLODRollout 
		LODUtility = NiLODRollout
		
		callbacks.addScript #filePreOpen "LODUtility.ViewMatchTimer.active = false" id:#LODUtilPreOpen
		callbacks.addScript #filePostOpen "LODUtility.RefreshLODGroups()" id:#LODUtilPostOpen
	) 

	on  LODUtils close do 
	( 
		callbacks.removeScripts #filePostOpen id:#LODUtilPostOpen
		callbacks.removeScripts #filePreOpen id:#LODUtilPreOpen
		LODUtility = undefined
		removeRollout NiLODRollout 
	) 
)
