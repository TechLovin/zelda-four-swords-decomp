// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkCallBack_804578F4 {
    /* 0x00 */ u8 unk_0x00[0x5C]; /* built by fn_804578F4 */
} UnkCallBack_804578F4;

typedef struct UnkActor_801070B4 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x22C]; /* base class, built by fn_801F5AE0 */
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ UnkCallBack_804578F4* unk_0x244;
} UnkActor_801070B4;

extern u8 lbl_8049CC98[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */
void* fn_80084370(u32 size);   /* operator new */
void* fn_804578F4(void* self, const void* scale, s32 param_3, s32 param_4); /* constructor */
