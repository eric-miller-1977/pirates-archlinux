#pragma once

// The native Linux Miles shim exposes the Miles 9.x interface. The production
// legacy branch still names the opaque Miles 6.x 3D handles and callback type.
// This header is force-included only by the compile-only legacy VisitTown
// check; it supplies declarations, not an implementation or runtime path.
#include <mss.h>

#ifndef PIRATES_MODERN
typedef struct _H3DSAMPLE* H3DSAMPLE;
typedef struct _H3DPOBJECT* H3DPOBJECT;
typedef void (AILCALLBACK* AIL3DSAMPLECB)(H3DSAMPLE sample);
#endif
