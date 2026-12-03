#ifndef PROTO_SCALOSFILETYPEPLUGIN_H
#define PROTO_SCALOSFILETYPEPLUGIN_H

#include <exec/types.h>
extern struct Library *ScalosFileTypePluginBase ;

#include <clib/scalosfiletypeplugin_protos.h>

#if defined(__GNUC__)
		#include <inline/scalosfiletypeplugin.h>
#elif defined(VBCC)
	#include <inline/scalosfiletypeplugin_protos.h>
#else
	#include <pragmas/scalosfiletypeplugin_pragmas.h>
#endif

#endif
