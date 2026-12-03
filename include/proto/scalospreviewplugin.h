#ifndef PROTO_SCALOSPREVIEWPLUGIN_H
#define PROTO_SCALOSPREVIEWPLUGIN_H

#include <exec/types.h>
extern struct Library *ScalosPreviewPluginBase ;

#include <clib/scalospreviewplugin_protos.h>

#if defined(__GNUC__)
		#include <inline/scalospreviewplugin.h>
#elif defined(VBCC)
	#include <inline/scalospreviewplugin_protos.h>
#else
	#include <pragmas/scalospreviewplugin_pragmas.h>
#endif

#endif  /* PROTO_SCALOSPREVIEWPLUGIN_H */
