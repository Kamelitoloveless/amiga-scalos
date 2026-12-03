// WBRexxMain.c
// $Date$
// $Revision$


#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <exec/types.h>
#include <exec/nodes.h>
#include <intuition/classes.h>
#include <intuition/intuitionbase.h>
#include <datatypes/iconobject.h>
#include <dos/dos.h>
#include <dos/dosextens.h>
#include <dos/dostags.h>
#include <scalos/scalos.h>
#include <scalos/preferences.h>
#include <workbench/workbench.h>
#include <workbench/startup.h>
#include <workbench/icon.h>
#include <libraries/iffparse.h>
#include <libraries/commodities.h>

#include <clib/alib_protos.h>

#include <proto/iconobject.h>
#include <proto/utility.h>
#include <proto/dos.h>
#include <proto/exec.h>
#include <proto/scalos.h>
#include <proto/intuition.h>
#include <proto/layers.h>
#include <proto/icon.h>
#include <proto/iffparse.h>
#include <proto/preferences.h>

#include <defs.h>

//#include "wb39.h"
//#include "wb39proto.h"
#include "wbrexx.h"
#include "Scalos_Helper.h"

VOID closePlugin(void);
static BOOL OpenLibraries(void);
static void CloseLibraries(void);


struct DosLibrary *DOSBase;
struct Library *IconobjectBase;
struct Library *WorkbenchBase;
T_UTILITYBASE UtilityBase;
struct ScalosBase *ScalosBase;
struct IntuitionBase *IntuitionBase;
struct Library *LayersBase;
struct Library *GfxBase;
struct Library *IconBase;
struct Library *IFFParseBase;
struct Library *CxBase;
struct Library *AmigaGuideBase;
T_LOCALEBASE *LocaleBase;

#if defined(__GNUC__)
extern T_UTILITYBASE __UtilityBase;
#endif

static BOOL fInit;

struct List AppWindowList;	// list of all AppWindows
struct SignalSemaphore AppWindowSema;

ULONG DefaultStackSize = 4095;
ULONG fVolumeGauge = TRUE;
ULONG fTitleBar = TRUE;
ULONG TypeRestartTime = 3;		// Keyboard restart delay in s
BOOL NewIconsSupport = TRUE;
BOOL ColorIconsSupport = TRUE;


WORD ScalosPrefs_IconOffsets[4] = { 1, 1, 1, 1 };

struct ScaRootList *rList = NULL;


M68KFUNC_P3(ULONG, myHookFunc,
	A0, Class *, cl,
	A2, Object *, obj,
	A1, Msg, msg)
{
	ULONG Result;

	d1(kprintf(__FUNC__ "/%ld: MethodID=%08lx\n", __LINE__, msg->MethodID));

	rList = (struct ScaRootList *) obj;

	d1(kprintf(__FUNC__ "/%ld: rList=%08lx\n", __LINE__, rList);)

	switch (msg->MethodID)
		{
	case SCCM_IconWin_RawKey:
		{
		struct msg_RawKey *mrk = (struct msg_RawKey *) msg;

		DoKeyboardCommand(mrk->mrk_iMsg);

		Result = DoSuperMethodA(cl, obj, msg);
		}
		break;

	default:
		Result = DoSuperMethodA(cl, obj, msg);
		break;
		}

	return Result;
}
M68KFUNC_END


BOOL initPlugin(void)
{
	d(kprintf(__FUNC__ "/%ld: \n", __LINE__));

	if (!fInit)
		{
		if (!OpenLibraries())
			return FALSE;

		d(kprintf(__FUNC__ "/%ld: IconobjectBase=%08lx WorkbenchBase=%08lx UtilityBase=%08lx\n", \
			__LINE__, IconobjectBase, WorkbenchBase, UtilityBase));

		rList = GetScalosRootList();
		d1(kprintf(__FUNC__ "/%ld: ScaRootList=%08lx\n", __LINE__, rList));

		fInit = StartWBRexxProcess();

		if (fInit)
			{
			// try to use current WB settings
			ParseWBPrefs("ENV:sys/Workbench.prefs");

			// Read some Scalos preferences settings
			ReadScalosPrefs();
			}
		else
			closePlugin();

		return fInit;
		}

	return TRUE;
}


VOID closePlugin(void)
{
	ShutdownWBRexxProcess();

	CloseLibraries();

	fInit = FALSE;
}


static BOOL OpenLibraries(void)
{
	DOSBase = (struct DosLibrary *) OpenLibrary(DOSNAME, 39);
	if (NULL == DOSBase)
		return FALSE;

	IconobjectBase = OpenLibrary("iconobject.library", 39);
	if (NULL == IconobjectBase)
		return FALSE;

	WorkbenchBase = OpenLibrary(WORKBENCH_NAME, 39);
	if (NULL == WorkbenchBase)
		return FALSE;

	UtilityBase = (T_UTILITYBASE) OpenLibrary("utility.library", 39);
	if (NULL == UtilityBase)
		return FALSE;
#if defined(__GNUC__)
	__UtilityBase = UtilityBase;
#endif

	ScalosBase = (struct ScalosBase *) OpenLibrary(SCALOSNAME, 41);
	if (NULL == ScalosBase)
		return FALSE;

	// keep library open count at 0 otherwise Scalos will refuse to quit
	CloseLibrary((struct Library *) ScalosBase);

	IntuitionBase = (struct IntuitionBase *) OpenLibrary("intuition.library", 39);
	if (NULL == IntuitionBase)
		return FALSE;

	LayersBase = OpenLibrary("layers.library", 39);
	if (NULL == LayersBase)
		return FALSE;

	GfxBase = OpenLibrary("graphics.library", 39);
	if (NULL == GfxBase)
		return FALSE;

	IconBase = OpenLibrary("icon.library", 39);
	if (NULL == IconBase)
		return FALSE;

	IFFParseBase = OpenLibrary("iffparse.library", 39);
	if (NULL == IFFParseBase)
		return FALSE;

	LocaleBase = (T_LOCALEBASE *) OpenLibrary("locale.library", 39);
	if (NULL == LocaleBase)
		return FALSE;
	AmigaGuideBase = OpenLibrary("amigaguide.library", 39);
	if (NULL == AmigaGuideBase)
		return FALSE;

	CxBase = OpenLibrary("commodities.library", 39);
	if (NULL == CxBase)
		return FALSE;


	return TRUE;
}


static void CloseLibraries(void)
{
	if (CxBase)
		{
		CloseLibrary(CxBase);
		CxBase = NULL;
		}

	if (LocaleBase)
		{
		CloseLibrary((struct Library *) LocaleBase);
		LocaleBase = NULL;
		}

	if (AmigaGuideBase)
		{
		CloseLibrary(AmigaGuideBase);
		AmigaGuideBase = NULL;
		}

	if (IFFParseBase)
		{
		CloseLibrary(IFFParseBase);
		IFFParseBase = NULL;
		}
	if (IconBase)
		{
		CloseLibrary(IconBase);
		IconBase = NULL;
		}
	if (GfxBase)
		{
		CloseLibrary(GfxBase);
		GfxBase = NULL;
		}
	if (DOSBase)
		{
		CloseLibrary((struct Library *) DOSBase);
		DOSBase = NULL;
		}
	if (IconobjectBase)
		{
		CloseLibrary(IconobjectBase);
		IconobjectBase = NULL;
		}
	if (WorkbenchBase)
		{
		CloseLibrary(WorkbenchBase);
		WorkbenchBase = NULL;
		}
	if (UtilityBase)
		{
		CloseLibrary((struct Library *) UtilityBase);
		UtilityBase = NULL;
		}
#if 0
	if (ScalosBase)
		{
		CloseLibrary((struct Library *) ScalosBase);
		ScalosBase = NULL;
		}
#endif //0
	if (IntuitionBase)
		{
		CloseLibrary((struct Library *) IntuitionBase);
		IntuitionBase = NULL;
		}
	if (LayersBase)
		{
		CloseLibrary(LayersBase);
		LayersBase = NULL;
		}
}

#ifdef __SASC

void _XCEXIT(long x)
{
	(void) x;
}

#else /* __SASC */


void exit(int x)
{
	(void) x;
	while (1)
		;
}

APTR _WBenchMsg;


#endif /* __SASC */

