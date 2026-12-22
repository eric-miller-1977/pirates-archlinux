;------------------------------------------------------------------------------
; Vertex shader to perform per-pixel lighting
;------------------------------------------------------------------------------
vs_1_1
;------------------------------------------------------------------------------
; Constants specified by the app
;    c0-c3   = invMatWorld
;    c4-c7   = matWorld * matView * matProj
;    c11     = vWorldSpacePtLightPosition
;
; Vertex components (as specified in the vertex DECL)
;    v0  = pVertex[i].p
;    v3  = pVertex[i].n
;    v7  = pVertex[i].t0
;    v8  = pVertex[i].basis.vTangent;
;    v9  = pVertex[i].basis.vBinormal;
;    v10 = pVertex[i].basis.vNormal;
;------------------------------------------------------------------------------

dcl_position    v0
dcl_texcoord0   v7
dcl_tangent     v8
dcl_binormal    v9
dcl_normal1     v10

;------------------------------------------------------------------------------
; Vertex transformation
;------------------------------------------------------------------------------

; Transform position for world, view, and projection matrices
m4x4 oPos, v0, c4

;----------------------------------------------------------------
; Output base texture coords
;----------------------------------------------------------------

; Pass thru the base tex coords
mov oT0, v7

;------------------------------------------------------------------------------
; Light transformation
;------------------------------------------------------------------------------

; Transform light positions into model space
mov r3, c11
m4x3 r2, r3, c0

;----------------------------------------------------------------
; Output lighting vectors
;----------------------------------------------------------------

; vPtLight = vPtLightWorldPos - pVertex->p;
add r0.xyz, r2.xyz, -v0.xyz

; Point light vector output in the texture coord set 1
; oT1 = vPtLight dot [ T B N ]
dp3 oT1.x, r0, v8
dp3 oT1.z, r0, v9
dp3 oT1.y, r0, v10
