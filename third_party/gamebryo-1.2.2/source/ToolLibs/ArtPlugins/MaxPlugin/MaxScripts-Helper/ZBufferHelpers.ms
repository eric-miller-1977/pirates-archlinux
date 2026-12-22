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

	rollout ZBufferPanel "Z-Buffer Utils" 
	( 
		checkbox ZBufferRead "Read from Z-Buffer" pos:[20,17] width:122 height:14
		checkbox ZBufferWrite "Write to Z-Buffer" pos:[20,41] width:122 height:14
		button ZBufferApply "Apply to Selection" pos:[20,72] width:122 height:20
		button ZBufferSelect "Select Matching Objects" pos:[20,104] width:122 height:20
		on ZBufferApply pressed  do
		(
			zbuffRead = "0"
			zbuffWrite = "0"
			if ZBufferWrite.checked then zbuffWrite = "1"
			if ZBufferRead.checked then zbuffRead = "1"
			zbuffvalue = "zMode" + zbuffRead + zBuffWrite

			for obj in selection do -- values for each selected object 
			(
				userpropbuffer = getUserPropBuffer obj
				AddZString = false
				
				iFoundIdx = findString userpropbuffer "zMode11"
				if iFoundIdx != undefined
				then (
					userpropbuffer = replace userpropbuffer iFoundIdx 7 zbuffvalue
					AddZString = true
				)
				
				iFoundIdx = findString userpropbuffer "zMode10"
				if iFoundIdx != undefined
				then(
					userpropbuffer = replace userpropbuffer iFoundIdx 7 zbuffvalue
					AddZString = true

				)
				
				iFoundIdx = findString userpropbuffer "zMode00"
				if iFoundIdx != undefined
				then (
					userpropbuffer = replace userpropbuffer iFoundIdx 7 zbuffvalue
					AddZString = true
				)
				
				iFoundIdx = findString userpropbuffer "zMode01"
				if iFoundIdx != undefined 
				then (
					userpropbuffer = replace userpropbuffer iFoundIdx 7 zbuffvalue
					AddZString = true
				)
				
				if AddZString == false
				then userpropbuffer = userpropbuffer + "\r\x00A" + zbuffvalue + "\r\x00A" 
				
				setUserPropBuffer obj userpropbuffer
			)
		)
		on ZBufferSelect pressed  do
		(
			zbuffRead = "0"
			zbuffWrite = "0"
			if ZBufferWrite.checked then zbuffWrite = "1"
			if ZBufferRead.checked then zbuffRead = "1"
			zbuffvalue = "zMode" + zbuffRead + zBuffWrite
			
			clearSelection()
			for obj in $* do
			(
				userpropbuffer = getUserPropBuffer obj
				
				iFoundIdx = findString userpropbuffer zbuffvalue
				if iFoundIdx != undefined then selectMore obj
			)
		)
	)