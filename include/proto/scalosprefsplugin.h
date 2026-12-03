#ifndef  PROTO_SCALOSPREFSPLUGIN_H
#define  PROTO_SCALOSPREFSPLUGIN_H

#include <exec/types.h>
extern struct Library *ScalosPrefsPluginBase ;

#include <clib/scalosprefsplugin_protos.h>

#if defined(__GNUC__)
		#include <inline/scalosprefsplugin.h>
#elif defined(VBCC)
	#include <inline/scalosprefsplugin_protos.h>
#else
	#include <pragmas/scalosprefsplugin_pragmas.h>
#endif

#endif   /* PROTO_SCALOSPREFSPLUGIN_H */
