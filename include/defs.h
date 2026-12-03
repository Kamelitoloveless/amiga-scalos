/*
 * defs.h
 *
 * $Date: 2007-04-26 12:02:25 +0200 (Do, 26 Apr 2007) $
 * $Revision: 2429 $
 *
 * Some global compiler- and platform-dependent definitions
 *
 */

#ifndef  DEFS_H
#define  DEFS_H

#ifndef  EXEC_TYPES_H
#include <exec/types.h>
#endif


#ifdef __VBCC__
	#define SEGLISTPTR APTR
#else /* !VBCC */
	#include <dos/dos.h>
	#define SEGLISTPTR BPTR
#endif /* VBCC */


#define STR(x)  STR2(x)
#define STR2(x) #x

// initialized exec List and MinList
#define	DEFINE_LIST(l) struct List (l) = { (struct Node *) &(l).lh_Tail, NULL, (struct Node *) &(l).lh_TailPred, 0, 0 };
#define	DEFINE_MINLIST(l) struct MinList (l) = { (struct MinNode *) &(l).mlh_Tail, NULL, (struct MinNode *) &(l).mlh_TailPred };


/* compiler specific stuff */
#ifdef __VBCC__

	#define REG(x, arg) __reg(#x) arg
	#define ASM
	#define SAVEDS(x)   __saveds x
	#define	ALIGNED		__aligned

	#define	LIB_REG(x, arg)	REG(x, arg)
	#define	LIB_ASM		ASM
	#define	LIB_INTERRUPT	INTERRUPT
	#define	LIB_SAVEDS(x)	SAVEDS(x)

	#define	COMPILER_STRING	" (VBCC)";
	#define	T_UTILITYBASE	struct Library *
	#define	T_INPUTBASE	struct Device *
	#define	WBENCHMSG	WBenchMsg
	#define	T_LOCALEBASE	struct LocaleBase *
	#define T_REXXSYSBASE   struct RxsLib *
	#define T_TIMERBASE	struct Device *
	#define T_CONSOLEDEVICE	struct Device *
	#define T_INPUTDEVICE	struct Device *

#elif defined(__STORM__)

	#define REG(x, arg) register __##x arg
	#define ASM
	#define SAVEDS(x)   x __saveds
	#define	INTERRUPT
	#define	INLINE
	#define	ALIGNED		__aligned

	#define	LIB_REG(x, arg)	REG(x, arg)
	#define	LIB_ASM		ASM
	#define	LIB_INTERRUPT	INTERRUPT
	#define	LIB_SAVEDS(x)	SAVEDS(x)

	#define	T_UTILITYBASE	struct Library *
	#define	T_INPUTBASE	struct Device *
	#define	WBENCHMSG	WBenchMsg
	#define	T_LOCALEBASE	struct LocaleBase *
	#define T_REXXSYSBASE   struct RxsLib *
	#define T_TIMERBASE	struct Device *
	#define T_CONSOLEDEVICE	struct Device *
	#define T_INPUTDEVICE	struct Device *

	#define	COMPILER_STRING	" (VBCC)";

#elif defined(__GNUC__)

	#define ASM
//	#define SAVEDS(x)   x __saveds
	#define REG(x, arg) arg __asm(#x)
	#define	INLINE		__inline
	#define SAVEDS(x)   	x
	#define	INTERRUPT

#if (__GNUC__ >= 4) || (__GNUC__ == 3 && __GNUC_MINOR__ > 3)
	#define __FUNC__ 	__func__
#else
	#define __FUNC__    __FUNCTION__
#endif

	#define	WBENCHMSG	_WBenchMsg
	#define	T_ITEXT		UBYTE *

	#define	LIB_REG(x, arg)	REG(x, arg)
	#define	LIB_ASM		ASM
	#define	LIB_INTERRUPT	INTERRUPT
	#define	LIB_SAVEDS(x)	SAVEDS(x)

	#define	ALIGNED		__aligned

	#define	T_LOCALEBASE	struct LocaleBase *
	#define	T_UTILITYBASE	struct Library *
	#define	T_INPUTBASE	struct Device *
	#define T_REXXSYSBASE   struct RxsLib *
	#define T_TIMERBASE	struct Device *
	#define T_CONSOLEDEVICE	struct Device *
	#define T_INPUTDEVICE	struct Device *

	#define	GCC_PLATFORM	"68K"

	#if defined(__GNUC_PATCHLEVEL__)
		#define	COMPILER_STRING	" (GCC " STR(__GNUC__) "." STR(__GNUC_MINOR__) "." STR(__GNUC_PATCHLEVEL__) " " GCC_PLATFORM ")"
	#else
		#define	COMPILER_STRING	" (GCC " STR(__GNUC__) "." STR(__GNUC_MINOR__) ".x " GCC_PLATFORM ")"
	#endif

	#if defined(_INLINE_GRAPHICS_H)
	// Remove definition made by "inline/graphics.h" becauses it causes errors (too many parameters...)
		#undef	BltBitMap
	#endif /* _INLINE_GRAPHICS_H */

#elif defined(__SASC)

	#define REG(x, arg) register __##x arg
	#define ASM		__asm
	#define SAVEDS(x)   	x __saveds
	#define	INTERRUPT	__interrupt
	#define	INLINE		__inline
	#define	ALIGNED		__aligned

	#define	LIB_REG(x, arg)	REG(x, arg)
	#define	LIB_ASM		ASM
	#define	LIB_INTERRUPT	INTERRUPT
	#define	LIB_SAVEDS(x)	SAVEDS(x)

	#define	T_UTILITYBASE	struct Library *
	#define	T_INPUTBASE	struct Device *
	#define	WBENCHMSG	WBenchMsg
	#define	T_LOCALEBASE	struct LocaleBase *
	#define T_REXXSYSBASE   struct RxsLib *
	#define T_TIMERBASE	struct Device *
	#define T_CONSOLEDEVICE	struct Device *
	#define T_INPUTDEVICE	struct Device *
	#define	T_ITEXT		UBYTE *

	#define	COMPILER_STRING	" (SAS/C " STR(__VERSION__) "." STR(__REVISION__) ")"

#else

	/* other compilers would get stacked up in here */
	#error "You need VBCC, GCC SAS/C or StormC to compile this"

	#define	COMPILER_STRING	" (unknown)"
#endif

/* Cut down on the load by not including old intuition defines */
#define INTUI_V36_NAMES_ONLY

	#define	WA_SCA_Opaqueness       TAG_IGNORE
	#define	SCALOS_OPAQUENESS(v)    (0)


	#define	DISPATCHER_PROTO(Name) \
		static SAVEDS(ULONG) ASM Name##Dispatcher(REG(a0, struct IClass *cl), REG(a2, Object *obj), REG(a1, Msg msg))

	#define DISPATCHER(Name) static SAVEDS(ULONG) ASM Name##Dispatcher(REG(a0, struct IClass *cl), REG(a2, Object *obj), REG(a1, Msg msg))
	#define DISPATCHER_REF(Name) Name##Dispatcher
	#define DISPATCHER_END


	#define SETHOOKFUNC(hook, func) \
		(hook).h_Entry = (HOOKFUNC)HookEntry; \
		(hook).h_SubEntry = (HOOKFUNC)func
	#define HOOKFUNC_DEF(func) \
		(HOOKFUNC)HookEntry, (HOOKFUNC)func

#if defined(M68K) && defined(__GNUC__)
#undef NewObject
#undef OpenWindowTags
#endif //defined(M68K) && defined(__GNUC__)

// ==============================================================
//  Library function stuff
// ==============================================================


	//======================================================

	#define	REGPARM_A0	REG(a0
	#define	REGPARM_A1	REG(a1
	#define	REGPARM_A2	REG(a2
	#define	REGPARM_A3	REG(a3
	#define	REGPARM_A4	REG(a4
	#define	REGPARM_A5	REG(a5
	#define	REGPARM_A6	REG(a6

	#define	REGPARM_D0	REG(d0
	#define	REGPARM_D1	REG(d1
	#define	REGPARM_D2	REG(d2
	#define	REGPARM_D3	REG(d3
	#define	REGPARM_D4	REG(d4
	#define	REGPARM_D5	REG(d5
	#define	REGPARM_D6	REG(d6
	#define	REGPARM_D7	REG(d7

	//======================================================

	#define	PATCHFUNC(x)
	#define	STATIC_PATCHFUNC(x)
	#define	PATCH_NEWFUNC(x)	(APTR) (x)

	//======================================================

	#define	M68KFUNC_PROTO(name, libbase, returntype) 	\
		SAVEDS(returntype) ASM INTERRUPT name(REG(a6, struct Library *libbase))

	#define	M68KFUNC_P1_PROTO(returntype, funcname, 	\
			register1, type1, name1) 		\
		SAVEDS(returntype) ASM INTERRUPT funcname( 	\
			REGPARM_##register1, type1 name1))

	#define	M68KFUNC_P2_PROTO(returntype, funcname, 	\
			register1, type1, name1, 		\
			register2, type2, name2) 		\
		SAVEDS(returntype) ASM INTERRUPT funcname( 	\
			REGPARM_##register1, type1 name1), 	\
			REGPARM_##register2, type2 name2))

	#define	M68KFUNC_P3_PROTO(returntype, funcname, 	\
			register1, type1, name1, 		\
			register2, type2, name2, 		\
			register3, type3, name3) 		\
		SAVEDS(returntype) ASM INTERRUPT funcname( 	\
			REGPARM_##register1, type1 name1), 	\
			REGPARM_##register2, type2 name2), 	\
			REGPARM_##register3, type3 name3))

	#define	M68KFUNC_P4_PROTO(returntype, funcname,		\
			register1, type1, name1,		\
			register2, type2, name2,		\
			register3, type3, name3,		\
			register4, type4, name4)		\
		SAVEDS(returntype) ASM INTERRUPT funcname( 	\
			REGPARM_##register1, type1 name1),	\
			REGPARM_##register2, type2 name2),	\
			REGPARM_##register3, type3 name3),	\
			REGPARM_##register4, type4 name4))

	#define	M68KFUNC_P5_PROTO(returntype, funcname,		\
			register1, type1, name1,		\
			register2, type2, name2,		\
			register3, type3, name3,		\
			register4, type4, name4,		\
			register5, type5, name5)		\
		SAVEDS(returntype) ASM INTERRUPT funcname( 	\
			REGPARM_##register1, type1 name1),	\
			REGPARM_##register2, type2 name2),	\
			REGPARM_##register3, type3 name3),	\
			REGPARM_##register4, type4 name4),	\
			REGPARM_##register5, type5 name5))
		
	#define	M68KFUNC_P6_PROTO(returntype, funcname,		\
			register1, type1, name1,		\
			register2, type2, name2,		\
			register3, type3, name3,		\
			register4, type4, name4,		\
			register5, type5, name5,		\
			register6, type6, name6)		\
		SAVEDS(returntype) ASM INTERRUPT funcname( 	\
			REGPARM_##register1, type1 name1),	\
			REGPARM_##register2, type2 name2),	\
			REGPARM_##register3, type3 name3),	\
			REGPARM_##register4, type4 name4),	\
			REGPARM_##register5, type5 name5),	\
			REGPARM_##register6, type6 name6))	\

	#define	M68KFUNC_P7_PROTO(returntype, funcname,		\
			register1, type1, name1,		\
			register2, type2, name2,		\
			register3, type3, name3,		\
			register4, type4, name4,		\
			register5, type5, name5,		\
			register6, type6, name6,		\
			register7, type7, name7)		\
		SAVEDS(returntype) ASM INTERRUPT funcname( 	\
			REGPARM_##register1, type1 name1),	\
			REGPARM_##register2, type2 name2),	\
			REGPARM_##register3, type3 name3),	\
			REGPARM_##register4, type4 name4),	\
			REGPARM_##register5, type5 name5),	\
			REGPARM_##register6, type6 name6),	\
			REGPARM_##register7, type7 name7))

	#define	M68KFUNC_P8_PROTO(returntype, funcname,		\
			register1, type1, name1,		\
			register2, type2, name2,		\
			register3, type3, name3,		\
			register4, type4, name4,		\
			register5, type5, name5,		\
			register6, type6, name6,		\
			register7, type7, name7,		\
			register8, type8, name8)		\
		SAVEDS(returntype) ASM INTERRUPT funcname( 	\
			REGPARM_##register1, type1 name1),	\
			REGPARM_##register2, type2 name2),	\
			REGPARM_##register3, type3 name3),	\
			REGPARM_##register4, type4 name4),	\
			REGPARM_##register5, type5 name5),	\
			REGPARM_##register6, type6 name6),	\
			REGPARM_##register7, type7 name7),	\
			REGPARM_##register8, type8 name8))

	#define	M68KFUNC_P9_PROTO(returntype, funcname,		\
			register1, type1, name1,		\
			register2, type2, name2,		\
			register3, type3, name3,		\
			register4, type4, name4,		\
			register5, type5, name5,		\
			register6, type6, name6,		\
			register7, type7, name7,		\
			register8, type8, name8,		\
			register9, type9, name9)		\
		SAVEDS(returntype) ASM INTERRUPT funcname( 	\
			REGPARM_##register1, type1 name1),	\
			REGPARM_##register2, type2 name2),	\
			REGPARM_##register3, type3 name3),	\
			REGPARM_##register4, type4 name4),	\
			REGPARM_##register5, type5 name5),	\
			REGPARM_##register6, type6 name6),	\
			REGPARM_##register7, type7 name7),	\
			REGPARM_##register8, type8 name8),	\
			REGPARM_##register9, type9 name9))

	//===== prototypes for data items (no SAVEDS, no INTERRUPT) ====

	#define	M68KFUNC_P1_DPROTO(returntype, funcname, 	\
			register1, type1, name1) 		\
		returntype ASM funcname( 			\
			REGPARM_##register1, type1 name1))

	#define	M68KFUNC_P2_DPROTO(returntype, funcname, 	\
			register1, type1, name1, 		\
			register2, type2, name2) 		\
		returntype ASM funcname( 			\
			REGPARM_##register1, type1 name1), 	\
			REGPARM_##register2, type2 name2))

	#define	M68KFUNC_P3_DPROTO(returntype, funcname, 	\
			register1, type1, name1, 		\
			register2, type2, name2, 		\
			register3, type3, name3) 		\
		returntype ASM funcname( 			\
			REGPARM_##register1, type1 name1), 	\
			REGPARM_##register2, type2 name2), 	\
			REGPARM_##register3, type3 name3))

	#define	M68KFUNC_P4_DPROTO(returntype, funcname,	\
			register1, type1, name1,		\
			register2, type2, name2,		\
			register3, type3, name3,		\
			register4, type4, name4)		\
		returntype ASM funcname( 			\
			REGPARM_##register1, type1 name1),	\
			REGPARM_##register2, type2 name2),	\
			REGPARM_##register3, type3 name3),	\
			REGPARM_##register4, type4 name4))

	#define	M68KFUNC_P5_DPROTO(returntype, funcname,	\
			register1, type1, name1,		\
			register2, type2, name2,		\
			register3, type3, name3,		\
			register4, type4, name4,		\
			register5, type5, name5)		\
		returntype ASM funcname( 			\
			REGPARM_##register1, type1 name1),	\
			REGPARM_##register2, type2 name2),	\
			REGPARM_##register3, type3 name3),	\
			REGPARM_##register4, type4 name4),	\
			REGPARM_##register5, type5 name5))
		
	#define	M68KFUNC_P6_DPROTO(returntype, funcname,	\
			register1, type1, name1,		\
			register2, type2, name2,		\
			register3, type3, name3,		\
			register4, type4, name4,		\
			register5, type5, name5,		\
			register6, type6, name6)		\
		returntype ASM funcname( 			\
			REGPARM_##register1, type1 name1),	\
			REGPARM_##register2, type2 name2),	\
			REGPARM_##register3, type3 name3),	\
			REGPARM_##register4, type4 name4),	\
			REGPARM_##register5, type5 name5),	\
			REGPARM_##register6, type6 name6))	\

	#define	M68KFUNC_P7_DPROTO(returntype, funcname,	\
			register1, type1, name1,		\
			register2, type2, name2,		\
			register3, type3, name3,		\
			register4, type4, name4,		\
			register5, type5, name5,		\
			register6, type6, name6,		\
			register7, type7, name7)		\
		returntype ASM funcname( 			\
			REGPARM_##register1, type1 name1),	\
			REGPARM_##register2, type2 name2),	\
			REGPARM_##register3, type3 name3),	\
			REGPARM_##register4, type4 name4),	\
			REGPARM_##register5, type5 name5),	\
			REGPARM_##register6, type6 name6),	\
			REGPARM_##register7, type7 name7))

	#define	M68KFUNC_P8_DPROTO(returntype, funcname,	\
			register1, type1, name1,		\
			register2, type2, name2,		\
			register3, type3, name3,		\
			register4, type4, name4,		\
			register5, type5, name5,		\
			register6, type6, name6,		\
			register7, type7, name7,		\
			register8, type8, name8)		\
		returntype ASM funcname( 			\
			REGPARM_##register1, type1 name1),	\
			REGPARM_##register2, type2 name2),	\
			REGPARM_##register3, type3 name3),	\
			REGPARM_##register4, type4 name4),	\
			REGPARM_##register5, type5 name5),	\
			REGPARM_##register6, type6 name6),	\
			REGPARM_##register7, type7 name7),	\
			REGPARM_##register8, type8 name8))

	#define	M68KFUNC_P9_DPROTO(returntype, funcname,	\
			register1, type1, name1,		\
			register2, type2, name2,		\
			register3, type3, name3,		\
			register4, type4, name4,		\
			register5, type5, name5,		\
			register6, type6, name6,		\
			register7, type7, name7,		\
			register8, type8, name8,		\
			register9, type9, name9)		\
		returntype ASM funcname( 			\
			REGPARM_##register1, type1 name1),	\
			REGPARM_##register2, type2 name2),	\
			REGPARM_##register3, type3 name3),	\
			REGPARM_##register4, type4 name4),	\
			REGPARM_##register5, type5 name5),	\
			REGPARM_##register6, type6 name6),	\
			REGPARM_##register7, type7 name7),	\
			REGPARM_##register8, type8 name8),	\
			REGPARM_##register9, type9 name9))

	//=======================================================

	#define	M68KFUNC(name, libbase, returntype) 	 	\
		M68KFUNC_PROTO(name, libbase, returntype) 	\
			{

	#define	M68KFUNC_P1(returntype, funcname, 		\
			register1, type1, name1) 		\
		M68KFUNC_P1_PROTO(returntype, funcname, 	\
			register1, type1, name1) 		\
			{

	#define	M68KFUNC_P2(returntype, funcname, 		\
			register1, type1, name1, 		\
			register2, type2, name2) 		\
		M68KFUNC_P2_PROTO(returntype, funcname, 	\
			register1, type1, name1, 		\
			register2, type2, name2) 		\
			{

	#define	M68KFUNC_P3(returntype, funcname, 		\
			register1, type1, name1, 		\
			register2, type2, name2, 		\
			register3, type3, name3) 		\
		M68KFUNC_P3_PROTO(returntype, funcname, 	\
			register1, type1, name1, 		\
			register2, type2, name2, 		\
			register3, type3, name3) 		\
			{

	#define	M68KFUNC_P4(returntype, funcname,		\
			register1, type1, name1,		\
			register2, type2, name2,		\
			register3, type3, name3,		\
			register4, type4, name4)		\
		M68KFUNC_P4_PROTO(returntype, funcname,		\
			register1, type1, name1,		\
			register2, type2, name2,		\
			register3, type3, name3,		\
			register4, type4, name4)		\
			{

	#define	M68KFUNC_P5(returntype, funcname,		\
			register1, type1, name1,		\
			register2, type2, name2,		\
			register3, type3, name3,		\
			register4, type4, name4,		\
			register5, type5, name5)		\
		M68KFUNC_P5_PROTO(returntype, funcname,		\
			register1, type1, name1,		\
			register2, type2, name2,		\
			register3, type3, name3,		\
			register4, type4, name4,		\
			register5, type5, name5)		\
			{

	#define	M68KFUNC_P6(returntype, funcname,		\
			register1, type1, name1,		\
			register2, type2, name2,		\
			register3, type3, name3,		\
			register4, type4, name4,		\
			register5, type5, name5,		\
			register6, type6, name6)		\
		M68KFUNC_P6_PROTO(returntype, funcname,		\
			register1, type1, name1,		\
			register2, type2, name2,		\
			register3, type3, name3,		\
			register4, type4, name4,		\
			register5, type5, name5,		\
			register6, type6, name6)		\
			{


	#define	M68KFUNC_P7(returntype, funcname,		\
			register1, type1, name1,		\
			register2, type2, name2,		\
			register3, type3, name3,		\
			register4, type4, name4,		\
			register5, type5, name5,		\
			register6, type6, name6,		\
			register7, type7, name7)		\
		M68KFUNC_P7_PROTO(returntype, funcname,		\
			register1, type1, name1,		\
			register2, type2, name2,		\
			register3, type3, name3,		\
			register4, type4, name4,		\
			register5, type5, name5,		\
			register6, type6, name6,		\
			register7, type7, name7)		\
			{

	#define	M68KFUNC_P8(returntype, funcname,		\
			register1, type1, name1,		\
			register2, type2, name2,		\
			register3, type3, name3,		\
			register4, type4, name4,		\
			register5, type5, name5,		\
			register6, type6, name6,		\
			register7, type7, name7,		\
			register8, type8, name8)		\
		M68KFUNC_P8_PROTO(returntype, funcname,		\
			register1, type1, name1,		\
			register2, type2, name2,		\
			register3, type3, name3,		\
			register4, type4, name4,		\
			register5, type5, name5,		\
			register6, type6, name6,		\
			register7, type7, name7,		\
			register8, type8, name8)		\
			{

	#define	M68KFUNC_P9(returntype, funcname,		\
			register1, type1, name1,		\
			register2, type2, name2,		\
			register3, type3, name3,		\
			register4, type4, name4,		\
			register5, type5, name5,		\
			register6, type6, name6,		\
			register7, type7, name7,		\
			register8, type8, name8,		\
			register9, type9, name9)		\
		M68KFUNC_P9_PROTO(returntype, funcname,		\
			register1, type1, name1,		\
			register2, type2, name2,		\
			register3, type3, name3,		\
			register4, type4, name4,		\
			register5, type5, name5,		\
			register6, type6, name6,		\
			register7, type7, name7,		\
			register8, type8, name8,		\
			register9, type9, name9)		\
			{

	//=======================================================

	#define	M68KFUNC_END 					\
			}

	//=======================================================

	#define	CALLM68KFUNC(name, libbase) 			\
		name(libbase)

	#define	CALLM68KFUNC_P1(funcname, register1, arg1)	\
		funcname(arg1);

	#define	CALLM68KFUNC_P2(funcname,			\
			register1, arg1,			\
			register2, arg2)			\
		funcname(arg1, arg2)

	#define	CALLM68KFUNC_P3(funcname,			\
			register1, arg1,			\
			register2, arg2,			\
			register3, arg3)			\
		funcname(arg1, arg2, arg3)

	#define	CALLM68KFUNC_P4(funcname,			\
			register1, arg1,			\
			register2, arg2,			\
			register3, arg3,			\
			register4, arg4)			\
		funcname(arg1, arg2, arg3, arg4)

	#define	CALLM68KFUNC_P5(funcname,			\
			register1, arg1,			\
			register2, arg2,			\
			register3, arg3,			\
			register4, arg4,			\
			register5, arg5)			\
		funcname(arg1, arg2, arg3, arg4, arg5)

	#define	CALLM68KFUNC_P6(funcname,			\
			register1, arg1,			\
			register2, arg2,			\
			register3, arg3,			\
			register4, arg4,			\
			register5, arg5,			\
			register6, arg6)			\
		funcname(arg1, arg2, arg3, arg4, arg5, arg6)

	#define	CALLM68KFUNC_P7(funcname,			\
			register1, arg1,			\
			register2, arg2,			\
			register3, arg3,			\
			register4, arg4,			\
			register5, arg5,			\
			register6, arg6,			\
			register7, arg7)			\
		funcname(arg1, arg2, arg3, arg4, arg5, arg6, arg7)

	#define	CALLM68KFUNC_P8(funcname,			\
			register1, arg1,			\
			register2, arg2,			\
			register3, arg3,			\
			register4, arg4,			\
			register5, arg5,			\
			register6, arg6,			\
			register7, arg7,			\
			register8, arg8)			\
		funcname(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8)

	#define	CALLM68KFUNC_P9(funcname,			\
			register1, arg1,			\
			register2, arg2,			\
			register3, arg3,			\
			register4, arg4,			\
			register5, arg5,			\
			register6, arg6,			\
			register7, arg7,			\
			register8, arg8,			\
			register9, arg9)			\
		funcname(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8)

	//======================================================

	#define LIBFUNC_PROTO M68KFUNC_PROTO
	#define LIBFUNC_P1_PROTO M68KFUNC_P1_PROTO
	#define LIBFUNC_P2_PROTO M68KFUNC_P2_PROTO
	#define LIBFUNC_P3_PROTO M68KFUNC_P3_PROTO
	#define LIBFUNC_P4_PROTO M68KFUNC_P4_PROTO
	#define LIBFUNC_P5_PROTO M68KFUNC_P5_PROTO
	#define LIBFUNC_P6_PROTO M68KFUNC_P6_PROTO
	#define LIBFUNC_P7_PROTO M68KFUNC_P7_PROTO
	#define LIBFUNC_P8_PROTO M68KFUNC_P8_PROTO
	#define LIBFUNC_P9_PROTO M68KFUNC_P9_PROTO

	#define LIBFUNC_P1_DPROTO M68KFUNC_P1_DPROTO
	#define LIBFUNC_P2_DPROTO M68KFUNC_P2_DPROTO
	#define LIBFUNC_P3_DPROTO M68KFUNC_P3_DPROTO
	#define LIBFUNC_P4_DPROTO M68KFUNC_P4_DPROTO
	#define LIBFUNC_P5_DPROTO M68KFUNC_P5_DPROTO
	#define LIBFUNC_P6_DPROTO M68KFUNC_P6_DPROTO
	#define LIBFUNC_P7_DPROTO M68KFUNC_P7_DPROTO
	#define LIBFUNC_P8_DPROTO M68KFUNC_P8_DPROTO
	#define LIBFUNC_P9_DPROTO M68KFUNC_P9_DPROTO

	#define LIBFUNC M68KFUNC
	#define LIBFUNC_P1 M68KFUNC_P1
	#define LIBFUNC_P2 M68KFUNC_P2
	#define LIBFUNC_P3 M68KFUNC_P3
	#define LIBFUNC_P4 M68KFUNC_P4
	#define LIBFUNC_P5 M68KFUNC_P5
	#define LIBFUNC_P6 M68KFUNC_P6
	#define LIBFUNC_P7 M68KFUNC_P7
	#define LIBFUNC_P8 M68KFUNC_P8
	#define LIBFUNC_P9 M68KFUNC_P9

	#define LIBFUNC_END M68KFUNC_END

	#define CALLLIBFUNC CALLM68KFUNC
	#define CALLLIBFUNC_P1 CALLM68KFUNC_P1
	#define CALLLIBFUNC_P2 CALLM68KFUNC_P2
	#define CALLLIBFUNC_P3 CALLM68KFUNC_P3
	#define CALLLIBFUNC_P4 CALLM68KFUNC_P4
	#define CALLLIBFUNC_P5 CALLM68KFUNC_P5
	#define CALLLIBFUNC_P6 CALLM68KFUNC_P6
	#define CALLLIBFUNC_P7 CALLM68KFUNC_P7
	#define CALLLIBFUNC_P8 CALLM68KFUNC_P8
	#define CALLLIBFUNC_P9 CALLM68KFUNC_P9

	//======================================================


// ==============================================================

// IPTR is an integer type which is large enough to store a pointer
#undef IPTR
#undef SIPTR

#if defined(__SASC)
typedef LONG IPTR;
#else //defined(__SASC)
typedef ULONG IPTR;
#endif //defined(__SASC)

typedef LONG  SIPTR;

// ==============================================================

	#define SCA_WORD2BE(x) (x)
	#define SCA_LONG2BE(x) (x)
	#define SCA_BE2WORD(x) (x)
	#define SCA_BE2LONG(x) (x)

#endif /* DEFS_H */
