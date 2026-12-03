#ifndef PROTO_SCALOSGFX_H
#define PROTO_SCALOSGFX_H

#include <exec/types.h>
#include <scalos/scalos.h>
extern struct ScalosGfxBase *ScalosGfxBase ;

#include <clib/scalosgfx_protos.h>

#if defined(__GNUC__)
		#include <inline/scalosgfx.h>
#elif defined(VBCC)
	#include <inline/scalosgfx_protos.h>
#else
	#include <pragmas/scalosgfx_pragmas.h>
#endif

#endif  /* PROTO_SCALOSGFX_H */

