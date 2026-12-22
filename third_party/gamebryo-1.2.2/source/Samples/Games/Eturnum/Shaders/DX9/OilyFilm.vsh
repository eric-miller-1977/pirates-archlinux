;Thin Film shader.  We're going to calculate the specular intensity and 
;pass that into the pixel shader to use as a scalar of a lookup into the 
;thin film ramp.  Diffuse lighting is done as well.  These values will 
;go through oD0 and oD1.  N dot V is passed through as a texture coordinate
;to be used in the pixel shader.

;Constant map from the NSF.  The last four constants for the lights are
;globals that should be updated by the application.  Exponent and WarpAlpha
;are attributes that hang off the object.
;
;WorldViewProjTranspose  0       0
;InvWorldViewTranspose   4       0
;Exponent                8   1   0
;Zoze                    10  1   0.0, 1.0, 0.0, 1.0
;InvWorldTranspose       11      0
;WarpAlpha               15  1   0
;Light1Direction         16  1   
;Light2Direction         17  1   
;Light1Color             18  1   
;Light2Color             19  1   

vs.1.1


dcl_position    v0
dcl_normal      v1
dcl_texcoord0   v2

m4x4 oPos, v0, c0            ;Tranform and emit to oPos for optimization

mov  r6, c10.xxxy            ;Get eye pos in view space assumed (0,0,0,1)
m4x4 r2, r6, c4              ;Transform back into obj space

add  r2, -v0, r2             ;Find view vector

;Normalize view vector
dp3  r10.x, r2, r2      
rsq  r10.y, r10.x
mul  r2, r2, r10.y

;Light 1
;We have N and V.  We need L to use the lit instruction.
mov  r6, c16                 ;Get light direction in world space

m3x3 r1, r6, c11             ;Find light vector in object space.

;Normalize light vector
dp3  r10.x, r1, r1      
rsq  r10.y, r10.x
mul  r1.xyz, r1, r10.y

;Get the half vector.  
add  r3.xyz, r1, r2          ;H = L + V
dp3  r10.x, r3, r3           ;Normalize half vector
rsq  r10.y, r10.x
mul  r3.xyz, r3, r10.y

;r1 is L; r2 is V; r3 is half vector

dp3  r4.x, r1, v1            ;Place N dot L into r4.x
dp3  r4.y, r3, v1            ;Place N dot H into r4.y
mov  r4.zw, c8.xx            ;Move in specular exponent
lit  r4, r4                  ;Calc diffuse and specular

mul  r5, r4.yyyy, c18        ;Multiply out diffuse color.
mul  r7, r4.zzzw, c18.yyyw   ;Copy out specular.  We scale by green since we
                             ;only care about intensity.  Green contributes
                             ;most to intensity in YUV conversion.

;Light 2
;We have N and V.  We need L to use the lit instruction.
mov  r6, c17                 ;Get light direction in world space

m3x3 r1, r6, c11             ;Find light vector in object space

dp3  r10.x, r1, r1           ;Normalize light vector
rsq  r10.y, r10.x
mul  r1.xyz, r1, r10.y

;Get the half vector
add  r3.xyz, r1, r2          ;H = L + V
dp3  r10.x, r3, r3           ;Normalize half vector
rsq  r10.y, r10.x
mul  r3.xyz, r3, r10.y

;r1 is L; r2 is V; r3 is half vector

dp3  r4.x, r1, v1            ;Place N dot L into r4.x
dp3  r4.y, r3, v1            ;Place N dot H into r4.y
mov  r4.zw, c8.xx            ;Move in specular exponent
lit  r4, r4                  ;Calc diffuse and specular

mad  oD0, r4.yyyy, c19, r5   ;Add in 2nd light times color
mad  oD1, c19.yyyw, r4.zzzw, r7
    ;mad in second specular.  Use green again for intensity scaling.

mov  oT0, v2                 ;Output packed texture coordinates
dp3  oT1.xyz, v1, r2         ;Output N dot V
dp3  oT2.x, v1, r2           ;Put N dot V in the x coord of oT2
mov  oT2.yz, c15.x           ;Put warpAlpha into oT2 for the warp effect lookup
