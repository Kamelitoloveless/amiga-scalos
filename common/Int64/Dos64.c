// Dos64.c
// $Date$

/***********************************************************************
*
* Function:
*        64-bit File operations
*
***********************************************************************/

#include <exec/types.h>
#include <dos/exall.h>
#include <dos/dosextens.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define	__USE_SYSBASE

#include <proto/dos.h>

#include "int64.h"

/***********************************************************************
*        Public Routines
***********************************************************************/

ULONG64 ScalosExAllSize64(const struct ExAllData *ead, ULONG edType)
{

	return MakeU64(ead->ed_Size);
}


