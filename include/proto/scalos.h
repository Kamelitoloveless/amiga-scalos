#ifndef PROTO_SCALOS_H
#define PROTO_SCALOS_H

#include <exec/types.h>
#include <scalos/scalos.h>
#include <scalos/scalosgfx.h>
extern struct ScalosBase *ScalosBase ;

#include <clib/scalos_protos.h>

#if defined(__GNUC__)
		#include <inline/scalos.h>
#elif defined(VBCC)
	#include <inline/scalos_protos.h>
#else
	#include <pragmas/scalos_pragmas.h>
#endif

#endif
