; Shader version 1.1
vs.1.1

def c4,	1.0,0.0,0.0,1.0

; Transform position to clip space and output it
;dp4 oPos.x, v0, c0
;dp4 oPos.y, v0, c1
;dp4 oPos.z, v0, c2
;dp4 oPos.w, v0, c3
m4x4 oPos, v0, c0

; Just copy the color (decal)
; Use the passed in constant for the color (red)
mov oD0, c4

; Just copy the texture coords
mov oT0, v7
