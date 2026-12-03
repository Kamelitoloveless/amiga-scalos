#ifndef PROTO_SQLITE3_H
#define PROTO_SQLITE3_H

#include <exec/types.h>
#include <sqlite3.h>
extern struct Library *SQLite3Base;

#include <clib/sqlite3_protos.h>

#if defined(__GNUC__)
		#include <inline/sqlite3.h>
#elif defined(VBCC)
	#include <inline/sqlite3_protos.h>
#else
	#include <pragmas/sqlite3_pragmas.h>
#endif

#endif
