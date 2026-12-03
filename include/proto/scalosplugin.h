#ifndef PROTO_SCALOSPLUGIN_H
#define PROTO_SCALOSPLUGIN_H

#include <exec/types.h>
extern struct Library *ScalosPluginBase ;

#include <clib/scalosplugin_protos.h>

#if defined(__GNUC__)
		#include <inline/scalosplugin.h>
#elif defined(VBCC)
	#include <inline/scalosplugin_protos.h>
#else
	#include <pragmas/scalosplugin_pragmas.h>
#endif

#endif
