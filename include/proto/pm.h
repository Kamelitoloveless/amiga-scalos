#ifndef POPUPMENU_PROTO_H
#define POPUPMENU_PROTO_H
#include <exec/types.h>
#include <clib/pm_protos.h>
extern struct PopupMenuBase	*PopupMenuBase;

#if defined(__GNUC__)
		#include <inline/pm.h>
#elif defined(VBCC)
	#include <inline/pm_protos.h>
#else
	#include <pragmas/pm_pragmas.h>
#endif

#endif
