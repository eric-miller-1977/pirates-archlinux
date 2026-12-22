/************************************************************************
Copyright (C) 1999, 2000 NVIDIA Corporation
*************************************************************************/

// #include "../../../sdk/Win32/Include/HaloConstants.h"
// #define CV_WORLDVIEWPROJ_0   0
// #define CV_WORLDVIEWPROJ_1   1
// #define CV_WORLDVIEWPROJ_2   2
// #define CV_WORLDVIEWPROJ_3   3

// #define CV_LIGHT_DIRECTION   4

// #define CV_WORLD_IT_0        5
// #define CV_WORLD_IT_1        6
// #define CV_WORLD_IT_2        7
// #define CV_WORLD_IT_3        8

// #define CV_CONSTANTS         9

// #define CV_EYE               10

// #define CV_WORLD_0           11
// #define CV_WORLD_1           12
// #define CV_WORLD_2           13
// #define CV_WORLD_3           14

// #define CV_SCALING           15
// #define CV_COLOR             16

// v0  -- position
// v1  -- normal

vs.1.1

// transform position
dp4 oPos.x, v0, c[0]
dp4 oPos.y, v0, c[1]
dp4 oPos.z, v0, c[2]
dp4 oPos.w, v0, c[3]

// transform normal
dp3 r0.x, v1, c[5]
dp3 r0.y, v1, c[6]
dp3 r0.z, v1, c[7]

// normalize normal
dp3 r0.w, r0, r0
rsq r0.w, r0.w
mul r0, r0, r0.w

// l dot n
dp3 oD0, r0, c[4]
