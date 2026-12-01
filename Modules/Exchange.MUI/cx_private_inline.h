#ifndef _INLINE_COMMODITIES_PRIVATE_H
#define _INLINE_COMMODITIES_PRIVATE_H

#include <inline/macros.h>
#include "cx_private_protos.h"

#ifndef COMMODITIES_BASE_NAME
#define COMMODITIES_BASE_NAME CxBase
#endif

#define CxCopyBrokerList(list) \
	LP1(0xba, LONG, CxCopyBrokerList, struct List *, list, a0, \
	, COMMODITIES_BASE_NAME)

#define CxFreeBrokerList(list) \
	LP1(0xc0, LONG, CxFreeBrokerList, struct List *, list, a0, \
	, COMMODITIES_BASE_NAME)

#define CxBrokerCommand(name, cmd) \
	LP2(0xc6, LONG, CxBrokerCommand, CONST_STRPTR, name, a0, LONG, cmd, d0, \
	, COMMODITIES_BASE_NAME)

#endif
