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
macroscript GamebryoBoneLODHelper category:"Gamebryo Tools" 
	buttonText:"Bone LOD Helper" toolTip:"Bone LOD Helper" Icon:#("Gamebryo", 7)
( 
    local BoneLODUtility = undefined
    local r_dialogue = undefined
    include "Gamebryo/BoneLODHelper.ms"

	function CleanUp =
    (
        try(closerolloutfloater	r_dialogue);catch()
        try(callbacks.removeScripts #filePostOpen id:#BoneSkinLODUtilPostOpen);catch()
        try(callbacks.removeScripts #systemPreReset id:#BoneLODUtilPreReset);catch()
        
        BoneLODUtility = undefined
    )
    
    on execute do
    (
        -----------------------------------------------------------------------------
	    -- On Bone LOD Utils open, do this
	    -----------------------------------------------------------------------------
		    BoneLODUtility = undefined
        -- close the oldrollout floater if it exists
	    CleanUp()

        -- put up new rollout floater and add rollout to it
        r_dialogue = newrolloutfloater "Bone LOD Utility" 220 600
        addRollout NiBoneLODRollout r_dialogue
        BoneLODUtility = NiBoneLODRollout
	    callbacks.addScript #filePostOpen "BoneLODUtility.RefreshAll()\nBoneLODUtility.RefreshAllSkins()\nBoneLODUtility.UpdateUI()\nBoneLODUtility.UpdateSkinUI()\n" id:#BoneSkinLODUtilPostOpen
		callbacks.addScript #systemPreReset "CleanUp()" id:#BoneLODUtilPreReset
		
	    -- end of Macro Script; rollout takes over
    )
)
