// FsAbstraction.c.c
// $Date$
// $Revision$


#include <exec/types.h>
#include <intuition/classes.h>
#include <intuition/classusr.h>
#include <utility/hooks.h>
#include <dos/dos.h>
#include <dos/dostags.h>
#include <dos/exall.h>

#define	__USE_SYSBASE

#include <proto/dos.h>
#include <proto/exec.h>
#include <proto/intuition.h>
#include <proto/utility.h>
#include <proto/asl.h>
#include "debug.h"
#include <proto/scalos.h>

#include <clib/alib_protos.h>

#include <defs.h>
#include <scalos/scalos.h>

#include <string.h>
#include <stdio.h>
#include <stdarg.h>

#include "int64.h"
#include "FsAbstraction.h"

//----------------------------------------------------------------------------

// local data definitions

//----------------------------------------------------------------------------

// local functions

//----------------------------------------------------------------------------

// local data

//----------------------------------------------------------------------------

BOOL ScalosExamineBegin(T_ExamineData **exd)
{
	*exd = AllocDosObject(DOS_FIB, NULL);
	return (BOOL) (NULL != *exd);
}

//----------------------------------------------------------------------------

void ScalosExamineEnd(T_ExamineData **exd)
{
	if (exd && *exd)
		{
		FreeDosObject(DOS_FIB, *exd);
		*exd = NULL;
		}
}

//----------------------------------------------------------------------------

BOOL ScalosExamineLock(BPTR lock, T_ExamineData **exd)
{
	return (BOOL) Examine(lock, *exd);
}

//----------------------------------------------------------------------------

BOOL ScalosExamineFH(BPTR fh, T_ExamineData **exd)
{
	return ExamineFH(fh, *exd);
}
//----------------------------------------------------------------------------

struct DateStamp *ScalosExamineGetDate(T_ExamineData *exd)
{
	return &exd->fib_Date;
}

//----------------------------------------------------------------------------

ULONG ScalosExamineGetProtection(const T_ExamineData *exd)
{
	return (ULONG) exd->fib_Protection;
}

//----------------------------------------------------------------------------

ULONG64 ScalosExamineGetSize(const T_ExamineData *exd)
{
	return MakeU64(exd->fib_Size);
}

//----------------------------------------------------------------------------

ULONG ScalosExamineGetBlockCount(const T_ExamineData *exd)
{
	return (ULONG) exd->fib_NumBlocks;
}

//----------------------------------------------------------------------------

CONST_STRPTR ScalosExamineGetName(const T_ExamineData *exd)
{
	return exd->fib_FileName;
}

//----------------------------------------------------------------------------

CONST_STRPTR ScalosExamineGetComment(const T_ExamineData *exd)
{
	return exd->fib_Comment;
}

//----------------------------------------------------------------------------

LONG ScalosExamineGetDirEntryType(const T_ExamineData *exd)
{
	if (NULL == exd)
		return ST_FILE;
	return exd->fib_DirEntryType;
}

//----------------------------------------------------------------------------

LONG ScalosExamineGetDirEntryTypeRoot(const T_ExamineData *exd, BPTR fLock)
{
	if (NULL == exd)
		return ST_FILE;
	return exd->fib_DirEntryType;
}

//----------------------------------------------------------------------------

LONG ScalosExamineIsDrawer(const T_ExamineData *exd)
{
	return exd->fib_DirEntryType > 0;
}

//----------------------------------------------------------------------------

ULONG ScalosExamineGetDirUID(const T_ExamineData *exd)
{
	return exd->fib_OwnerUID;
}
//----------------------------------------------------------------------------

ULONG ScalosExamineGetDirGID(const T_ExamineData *exd)
{
	return exd->fib_OwnerGID;
}
//----------------------------------------------------------------------------

SLONG64 ScalosSeek(BPTR fh, SLONG64 pos, LONG mode)
{

#ifdef __GNUC__
	return (SLONG64) Seek(fh, ULONG64_LOW(pos), mode);
#else //__GNUC__

	SLONG64 res64;

	SLONG64_HIGH(res64) = 0;
	SLONG64_LOW(res64) = Seek(fh, ULONG64_LOW(pos), mode);

	return res64;
#endif //__GNUC__

}

//----------------------------------------------------------------------------

BOOL ScalosExamineDirBegin(BPTR lock, T_ExamineDirHandle *edh)
{
	*edh = AllocDosObject(DOS_FIB, NULL);
	if (NULL == *edh)
		return FALSE;
	if (!Examine(lock, *edh))
		{
		FreeDosObject(DOS_FIB, *edh);
		*edh = NULL;
		}
	return (BOOL) (NULL != *edh);
}

//----------------------------------------------------------------------------

void ScalosExamineDirEnd(T_ExamineDirHandle *edh)
{
	if (edh && *edh)
		{
		FreeDosObject(DOS_FIB, *edh);
		*edh = NULL;
		}
}

//----------------------------------------------------------------------------

BOOL ScalosExamineDir(BPTR lock, T_ExamineDirHandle *edh, T_ExamineData **exd)
{
	if (ExNext(lock, *edh))
		{
		*exd = *edh;
		}
	else
		{
		return FALSE;
		}
	return TRUE;
}

//----------------------------------------------------------------------------

BOOL ScalosReadLink(BPTR srcDirLock, CONST_STRPTR srcName, STRPTR Buffer, size_t BuffLen)
{
	BOOL Success = FALSE;
	struct DevProc *devproc = NULL;

	do	{
		if (!NameFromLock(srcDirLock, Buffer, BuffLen))
			{
			break;
			}

		devproc = GetDeviceProc(Buffer, NULL);
		if (NULL == devproc)
			{
			break;
			}

		if (!ReadLink(devproc->dvp_Port, srcDirLock, (STRPTR) srcName,
				Buffer, BuffLen))
			{
			break;
			}
		Success = TRUE;
		} while (0);

	if (devproc)
		FreeDeviceProc(devproc);

	return Success;
}

//----------------------------------------------------------------------------

void ScalosDosPacketExamineDir(struct DosPacket *pkt, BPTR dirLock, T_ExamineDirHandle *edh)
{
	pkt->dp_Type = ACTION_EXAMINE_NEXT;
	pkt->dp_Arg1 = (IPTR) dirLock;
	pkt->dp_Arg2 = (IPTR) MKBADDR(*edh);
}

//----------------------------------------------------------------------------

BOOL ScalosDosPacketExamineDirResult(struct StandardPacket *pkt, T_ExamineData **exd,
	T_ExamineDirHandle *edh)
{
	*exd = (T_ExamineData *) *edh;

	return (BOOL) (0 != pkt->sp_Pkt.dp_Res1);
}

//----------------------------------------------------------------------------

BOOL ScalosSupportsExamineDir(struct MsgPort *fileSysPort, BPTR dirLock, T_ExamineDirHandle *edh)
{
	return FALSE;
}

//----------------------------------------------------------------------------


