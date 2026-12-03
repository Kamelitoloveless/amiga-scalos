#ifndef PROTO_ICONOBJECT_H
#define PROTO_ICONOBJECT_H
#include <exec/types.h>
#include <exec/libraries.h>

extern struct Library *IconobjectBase;

#include <clib/iconobject_protos.h>

#if defined(__GNUC__)
		#include <inline/iconobject.h>
#elif defined(VBCC)
	#include <inline/iconobject_protos.h>
#else
	#include <pragmas/iconobject_pragmas.h>
#endif
#endif
