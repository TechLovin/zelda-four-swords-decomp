// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

/* a file queued for transfer to a player's GBA */
typedef struct UnkTransfer {
    /* 0x000 */ char fileName[0x100];
    /* 0x100 */ s32 sizeInWords;
    /* 0x104 */ s32 unk_0x104;
    /* 0x108 */ u8 pad_0x108[0x4];
    /* 0x10C */ s32 unk_0x10C;
    /* 0x110 */ s32 id;
    /* 0x114 */ u32 gbaAddress;
    /* 0x118 */ u8 unk_0x118;
    /* 0x119 */ u8 unk_0x119;
    /* 0x11A */ u8 unk_0x11A;
} UnkTransfer; /* size 0x11C */

extern UnkTransfer lbl_804FBC18[4][32]; /* ring buffer per player */
extern s32 lbl_80504A28[4];             /* next entry per player */
extern void* lbl_8053AD30;

char* fn_8006D9C0(char* dst, const char* src); /* strcpy */
s32 fn_8022F340(s32 index);
void* fn_802D6A9C(void);
char* fn_802D8228(void* arg0, s32 id);
u8 fn_8030A308(void* arg0, s32 arg1);
s32 fn_8030AAF4(s32 arg0);
u32 fn_80403284(const char* name); /* resource size */
