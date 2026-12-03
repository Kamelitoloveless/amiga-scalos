//
// PopupMenu
// ©1996-2000 Henrik Isaksson
//
// Library init & cleanup
//
// $Date$
// $Revision$
//

#define INIT 1

#include "pmpriv.h"


//
// Libraries we need
//

#define UTILITYBASE_T struct Library

UTILITYBASE_T 		*UtilityBase=NULL;
struct IntuitionBase	*IntuitionBase=NULL;
struct GfxBase		*GfxBase=NULL;
struct DosLibrary	*DOSBase=NULL;
struct Library		*CxBase=NULL;
struct Library		*LayersBase=NULL;
struct Library		*CyberGfxBase=NULL;
struct Library 		*PreferencesBase = NULL;

struct ExecBase	 *SysBase;


APTR			MemPool = NULL;
struct SignalSemaphore	MemPoolSemaphore;

BOOL V40Gfx=FALSE;
BOOL CyberGfx=FALSE;

void CloseLibs(void)
{
	if (MemPool)		 
		DeletePool(MemPool);


	if (PreferencesBase)
		CloseLibrary(PreferencesBase);
	if (UtilityBase)	 
		CloseLibrary((struct Library *)UtilityBase);
	if (GfxBase)		 
		CloseLibrary((struct Library *)GfxBase);
	if (IntuitionBase)	 
		CloseLibrary((struct Library *)IntuitionBase);
	if (DOSBase)		 
		CloseLibrary((struct Library *)DOSBase);
	if (CxBase)		 
		CloseLibrary((struct Library *)CxBase);
	if (LayersBase)		 
		CloseLibrary((struct Library *)LayersBase);
	if (CyberGfxBase)	 
		CloseLibrary((struct Library *)CyberGfxBase);

	MemPool = NULL;

	PreferencesBase = NULL;
	UtilityBase=NULL;
	GfxBase=NULL;
	IntuitionBase=NULL;
	DOSBase=NULL;
	CxBase=NULL;
	LayersBase=NULL;
	CyberGfxBase=NULL;
}

BOOL OpenLibs(struct PopupMenuBase *l)
{
	BOOL Success = FALSE;

	if (UtilityBase)
		return TRUE;

	l->pmb_ExecBase = (struct Library *) SysBase;

	do	{

		l->pmb_UtilityBase = OpenLibrary("utility.library",37L);
		d1(KPrintF(__FILE__ "/" __FUNC__ "/%ld  pmb_UtilityBase=%08lx\n", __LINE__, l->pmb_UtilityBase));
		if (NULL == l->pmb_UtilityBase)
			break;;

		UtilityBase = (UTILITYBASE_T *)l->pmb_UtilityBase;
		l->pmb_GfxBase = OpenLibrary("graphics.library",40L);
		if (!l->pmb_GfxBase)
			l->pmb_GfxBase = OpenLibrary("graphics.library",37L);
		else
			V40Gfx = TRUE;

		d1(KPrintF(__FILE__ "/" __FUNC__ "/%ld  pmb_GfxBase=%08lx\n", __LINE__, l->pmb_GfxBase));
		if (NULL == l->pmb_GfxBase)
			break;

		GfxBase = (struct GfxBase *)l->pmb_GfxBase;
		l->pmb_IntuitionBase = OpenLibrary("intuition.library",37L);
		d1(KPrintF(__FILE__ "/" __FUNC__ "/%ld  pmb_IntuitionBase=%08lx\n", __LINE__, l->pmb_IntuitionBase));
		if (NULL == l->pmb_IntuitionBase)
			break;

		IntuitionBase = (struct IntuitionBase *)l->pmb_IntuitionBase;
		l->pmb_DOSBase = OpenLibrary("dos.library",0L);
		d1(KPrintF(__FILE__ "/" __FUNC__ "/%ld  pmb_DOSBase=%08lx\n", __LINE__, l->pmb_DOSBase));
		if (NULL == l->pmb_DOSBase)
			break;

		DOSBase = (struct DosLibrary *)l->pmb_DOSBase;
		l->pmb_CxBase = OpenLibrary("commodities.library",37L);
		d1(KPrintF(__FILE__ "/" __FUNC__ "/%ld  pmb_CxBase=%08lx\n", __LINE__, l->pmb_CxBase));
		if (NULL == l->pmb_CxBase)
			break;

		CxBase=l->pmb_CxBase;
		LayersBase = OpenLibrary("layers.library",0);
		if (NULL == LayersBase)
			break;
		l->pmb_LayersBase = LayersBase;
		d1(KPrintF(__FILE__ "/" __FUNC__ "/%ld  pmb_LayersBase=%08lx\n", __LINE__, l->pmb_LayersBase));
		PreferencesBase	= OpenLibrary("preferences.library", 39);
		if (NULL == PreferencesBase)
			break;
		l->pmb_PreferencesBase = PreferencesBase;
		d1(KPrintF(__FILE__ "/" __FUNC__ "/%ld  pmb_PreferencesBase=%08lx\n", __LINE__, l->pmb_PreferencesBase));
		
		CyberGfxBase = OpenLibrary("cybergraphics.library",39L);
		if (CyberGfxBase)
			{
			CyberGfx=TRUE;
			}
		l->pmb_CyberGfxBase = CyberGfxBase;
		d1(KPrintF(__FILE__ "/" __FUNC__ "/%ld  pmb_CyberGfxBase=%08lx\n", __LINE__, l->pmb_CyberGfxBase));

		InitSemaphore(&MemPoolSemaphore);

		MemPool = CreatePool(MEMF_PUBLIC | MEMF_CLEAR, 10240L, 10240L);
		if (NULL == MemPool)
			break;

		d1(KPrintF(__FILE__ "/" __FUNC__ "/%ld  CreatePool OK\n", __LINE__));
		
		PM_Prefs_Load(PMP_PATH_OLD, PMP_PATH_NEW);

		Success = TRUE;
		} while (0);

	return Success;
}

//
// Library initializtion
//

int PMLibInit(struct PopupMenuBase *PopupMenuBase)
{
	d1(KPrintF(__FUNC__ "/%ld: START PopupMenuBase=%08lx\n", __LINE__, PopupMenuBase));

	if (OpenLibs(PopupMenuBase))
		{
		d1(KPrintF(__FILE__ "/" __FUNC__ "/%ld  success\n", __LINE__));
		return -1;
		}

	d1(KPrintF(__FILE__ "/" __FUNC__ "/%ld  fail\n", __LINE__));

	return 0;
}

void PMLibCleanup(struct PopupMenuBase *l)
{

	//kprintf("UserLibCleanUp, pmbase = %08lx\n", l);

	//PM_FreeAllImages();

	PM_Prefs_Free();

	//CloseLibs();

	if (MemPool)		 
		DeletePool(MemPool);

	if (PreferencesBase)
		{
		CloseLibrary(PreferencesBase);
		}
	if (UtilityBase)
		{
		CloseLibrary((struct Library *)UtilityBase);
		}
	if (GfxBase)
		{
		CloseLibrary((struct Library *)GfxBase);
		}
	if (IntuitionBase)
		{
		CloseLibrary((struct Library *)UtilityBase);
		}
	if (l->pmb_DOSBase)
		{
		CloseLibrary((struct Library *)l->pmb_DOSBase);
		}
	if (CxBase)
		{
		CloseLibrary((struct Library *)CxBase);
		}
	if (LayersBase)
		{
		CloseLibrary((struct Library *)LayersBase);
		}
	if (CyberGfxBase)
		{
		CloseLibrary((struct Library *)CyberGfxBase);
		}

	//kprintf("UserLibCleanUp done.\n");
}
