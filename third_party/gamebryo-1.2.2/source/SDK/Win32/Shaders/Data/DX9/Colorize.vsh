; Shader version 1.1
vs.1.1

dcl_position        v0
dcl_normal          v3
dcl_texcoord        v7

; Transform position to clip space and output it
m4x4 oPos, v0, c0

; Just copy the color (decal)
; Use the passed in constant for the color (red)
mov oD0, c4

; Just copy the texture coords
mov oT0, v7
