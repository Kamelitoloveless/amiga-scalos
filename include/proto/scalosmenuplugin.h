#ifndef PROTO_SCALOSMENUPLUGIN_H
#define PROTO_SCALOSMENUPLUGIN_H

#include <exec/types.h>
extern struct Library *ScalosMenuPluginBase ;

#include <clib/scalosmenuplugin_protos.h>

#if defined(__GNUC__)
		#include <inline/scalosmenuplugin.h>
#elif defined(VBCC)
	#include <inline/scalosmenuplugin_protos.h>
#else
	#include <pragmas/scalosmenuplugin_pragmas.h>
#endif

#endif
