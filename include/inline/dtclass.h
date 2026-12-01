#ifndef _INLINE_DTCLASS_H
#define _INLINE_DTCLASS_H

#include <inline/macros.h>
#include <intuition/classes.h>

#ifndef DTCLASS_BASE_NAME
#define DTCLASS_BASE_NAME DTClassBase
#endif

#define ObtainEngine() \
	LP0(0x1e, Class *, ObtainEngine, , DTCLASS_BASE_NAME)

#endif
