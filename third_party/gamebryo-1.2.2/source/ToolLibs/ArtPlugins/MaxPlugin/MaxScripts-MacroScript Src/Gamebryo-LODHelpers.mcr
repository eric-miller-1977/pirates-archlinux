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
	
-----------------------------------------------------------------------------
-- This utility was designed to assist with Bone Level-of-detail setup.
-----------------------------------------------------------------------------
macroscript LODUtil category:"Gamebryo Tools" 
	buttonText:"Level-Of-Detail" toolTip:"Level-Of-Detail" Icon:#("Gamebryo", 6)
( 
    local r_dialogue = undefined
    local LODUtility = undefined
    include "Gamebryo/LODHelpers.ms"

    function CleanUp =
    (
        try(callbacks.removeScripts #filePostOpen id:#LODUtilPostOpen); catch()
	    try(callbacks.removeScripts #filePreOpen id:#LODUtilPreOpen); catch()
        try(callbacks.removeScripts #systemPreReset id:#LODUtilPreReset); catch()
	    try(LODUtility = undefined); catch()
	    try(closerolloutfloater r_dialogue); catch()    
    )

    on execute do
    (
	    -----------------------------------------------------------------------------
	    -- On LOD Utils open, do this
	    -----------------------------------------------------------------------------
	    -- close the oldrollout floater if it exists
	    CleanUp()
        
        -- put up new rollout floater and add rollout to it
        r_dialogue = newrolloutfloater "Level-Of-Detail Utility" 220 650

	    addRollout NiLODRollout r_dialogue
	    LODUtility = NiLODRollout
	    
	    callbacks.addScript #filePreOpen "try(LODUtility.ViewMatchTimer.active = false);catch()" id:#LODUtilPreOpen
	    callbacks.addScript #filePostOpen "try(LODUtility.RefreshLODGroups());catch()" id:#LODUtilPostOpen
        callbacks.addScript #systemPreReset "CleanUp()" id:#LODUtilPreReset
		    
	    -- end of Macro Script; rollout takes over
    )
)
