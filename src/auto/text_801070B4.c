// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

void* fn_80084370(u32 size);                                                /* operator new */
void* fn_804578F4(void* self, const void* scale, s32 param_3, s32 param_4); /* constructor */

#pragma cplusplus on
typedef struct UnkCallBack_804578F4 {
    UnkCallBack_804578F4(const void* scale, s32 param_2, s32 param_3) {
        fn_804578F4(this, scale, param_2, param_3);
    }

    void* operator new(u32 size) { return fn_80084370(size); }

    /* 0x00 */ u8 unk_0x00[0x5C];
} UnkCallBack_804578F4; /* size = 0x5C */
#pragma cplusplus reset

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

UnkActor_801070B4* fn_801070B4(UnkActor_801070B4* self) {
    UnkCallBack_804578F4* callBack;

    fn_801F5AE0(self);
    self->vtable = lbl_8049CC98;
    self->unk_0x230 = 0;
    self->unk_0x234 = 3;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = NULL;
    callBack = fn_80084370(sizeof(UnkCallBack_804578F4));
    if (callBack != NULL) {
        fn_804578F4(callBack, NULL, 0, 8);
    }
    self->unk_0x244 = callBack;
    return self;
}
