#ifndef PROTO_GUIGFX_H
#define PROTO_GUIGFX_H
#include <exec/types.h>
extern struct Library *GuiGFXBase;


#include <clib/guigfx_protos.h>

#if defined(__GNUC__)
		#include <inline/guigfx.h>
#elif defined(VBCC)
	#include <inline/guigfx_protos.h>
#else
	#include <pragmas/guigfx_pragmas.h>
#endif

#endif
