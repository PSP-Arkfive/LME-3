#ifndef ___MAIN_H___
#define ___MAIN_H___

#include <systemctrl.h>
#include <systemctrl_se.h>
#include <systemctrl_me.h>

#include "malloc.h"
#include "nid_resolver.h"
#include "systemctrl_patch_list.h"

#include "inline.h"

#define JAL_OPCODE	0x0C000000
#define J_OPCODE	0x08000000
#define SC_OPCODE	0x0000000C
#define JR_RA		0x03e00008

#define NOP	0x00000000

#define MAKE_SYSCALL(a, n) _sw(SC_OPCODE | (n << 6), a);
#define JUMP_TARGET(x) (0x80000000 | ((x & 0x03FFFFFF) << 2))

#define MIPS_ADDU(RD,RS,RT) (0x00000021|(RD<<11)|(RT<<16)|(RS<<21))

#define SCE_ERROR_ERRNO_ENOENT			0x80010002
#define SCE_ERROR_ERRNO_EIO				0x80010005
#define SCE_ERROR_ERRNO_EBADF			0x80010009
#define SCE_ERROR_ERRNO_ENODEV			0x80010013
#define SCE_ERROR_ERRNO_ENOTDIR			0x80010014
#define SCE_ERROR_ERRNO_EISDIR			0x80010015
#define SCE_ERROR_ERRNO_EINVAL			0x80010016
#define SCE_ERROR_ERRNO_EMFILE			0x80010018
#define SCE_ERROR_ERRNO_EFBIG			0x8001001B
#define SCE_ERROR_ERRNO_ENAMETOOLONG	0x80010024
#define SCE_ERROR_ERRNO_EFLAG			0x8001B004

void *search_module_export(SceModule *pMod, const char *szLib, u32 nid);
void ClearCaches();
void ClearCachesRange(void *start, unsigned int size);

typedef struct
{
	u32 *meminfo;
	int offset;
	int size;
} MemPart;

#include <pspheaders.h>
#include <pspelf.h>

#endif

