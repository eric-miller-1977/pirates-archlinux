; NUMERICAL DESIGN LIMITED PROPRIETARY INFORMATION
;
; This software is supplied under the terms of a license agreement or
; nondisclosure agreement with Numerical Design Limited and may not 
; be copied or disclosed except in accordance with the terms of that 
; agreement.
;
;      Copyright (c) 1996-2005 Numerical Design Limited.
;      All Rights Reserved.
;
; Numerical Design Limited, Chapel Hill, North Carolina 27514
; http://www.ndl.com

vs.1.1

; v0 = position
; v7 = texture coords
;
; c0-3 = WorldViewProj
; c4-7 = InvWorld
; c8   = WorldSpaceLightPos
; c9   = 0.5, 0.5, 0.5, 0.5

; Move the world space light position into a register
mov     r1, c8

; Transform the light position from world space into object space.
m4x4    r0, r1, c4

; Calculate the direction of the light from the input vertex.
; In this model, object space is the same as tangent space.
add     r0.xyz, r0.xyz, -v0.xyz

; Normalize the light direction.
dp3     r1, r0, r0
rsq     r1, r1
mul     r0, r0, r1

; Scale and bias the light direction so its values will range 
; between 0 to 1.  This allows the vector to be stored in a 
; color register, so a pixel shader will not be necessary.
mad     oD0.xyz, r0.xyz, c9.xyz, c9.xyz

; Transform the position into screen space.
m4x4    oPos, v0, c0

; Copy the texture coordinates.
mov		oT0.xy, v7.xy
