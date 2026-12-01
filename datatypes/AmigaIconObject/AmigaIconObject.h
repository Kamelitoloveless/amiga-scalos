// AmigaIconObject.h
// $Date$
// $Revision$


#ifndef	AMIGAICONOBJECT_H_INCLUDED
#define	AMIGAICONOBJECT_H_INCLUDED

#include <exec/types.h>
#include <graphics/gfx.h>
#include <graphics/text.h>
#include <intuition/intuition.h>
#include <intuition/classes.h>

#include <defs.h>

//-----------------------------------------------------------------------------

#define	MEMPOOL_MEMFLAGS	MEMF_PUBLIC
#define	MEMPOOL_PUDDLESIZE	16384
#define	MEMPOOL_THRESHSIZE	16384

//-----------------------------------------------------------------------------

#define	LIB_VERSION	40
#define	LIB_REVISION	10

extern char ALIGNED libName[];
extern char ALIGNED libIdString[];

//-----------------------------------------------------------------------------

struct AmigaIconObjectDtLibBase
	{
	struct ClassLibrary nib_ClassLibrary;

	struct SegList *nib_SegList;

	UBYTE nib_Initialized;
	};

//----------------------------------------------------------------------------

ULONG InitDatatype(struct AmigaIconObjectDtLibBase *dtLib);
ULONG OpenDatatype(struct AmigaIconObjectDtLibBase *dtLib);
void CloseDatatype(struct AmigaIconObjectDtLibBase *dtLib);

LIBFUNC_PROTO(ObtainInfoEngine, libbase, ULONG);

//-----------------------------------------------------------------------------

struct InstanceData
	{
   	struct DiskObject	*aio_DiskObject;
   	struct DrawerData	*aio_myDrawerData;
   	struct Screen		*aio_Screen;

	UWORD			aio_ImageLeft;
	UWORD			aio_ImageTop;

	UBYTE			aio_DoNotFreeDiskObject;	//Flag: free icon on quit ?
	};

//---------------------------------------------------------------

// private and temporary Data during dtWrite

struct WriteData
	{
	STRPTR		aiowd_DefaultTool;
	STRPTR		*aiowd_ToolTypes;
	ULONG		aiowd_StackSize;
	struct IBox 	*aiowd_WindowRect;
	ULONG		aiowd_CurrentX;
	ULONG		aiowd_CurrentY;
	ULONG		aiowd_Flags;
	ULONG		aiowd_ViewModes;
	ULONG		aiowd_Type;
	};

/* ------------------------------------------------- */

/* ------------------------------------------------- */

#define	Sizeof(x)	(sizeof(x) / sizeof(x[0]))

/* ------------------------------------------------- */

// from debug.lib
#ifdef __AROS__
#include <clib/arossupport_protos.h>
#define KPrintF kprintf
#else
extern int kprintf(const char *fmt, ...);
extern int KPrintF(const char *fmt, ...);
#endif


#define	d1(x)		;
#define	d2(x)		{ Forbid(); x; Permit(); }

/* ------------------------------------------------- */

#endif // AMIGAICONOBJECT_H_INCLUDED
