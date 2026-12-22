vs.1.1

dcl_position v0
dcl_color v2
dcl_texcoord0 v3

;Emit to oPos.
m4x4 oPos, v0, c0

;Pass through the packed texture coordinates.
mov oT0, v3

;Pass through the vertex color.  The application code should have values in
;alpha to make the swoosh fade out.
mov oD0, v2
