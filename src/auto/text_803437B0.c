// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_80201AC4 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x261 - 0x4]; /* the rest of the base class is destroyed by dtor_801F593C */
    /* 0x261 */ u8 unk_0x261;
    /* 0x262 */ u8 unk_0x262[0x264 - 0x262];
    /* 0x264 */ void* unk_0x264;
    /* 0x268 */ void* unk_0x268;
} UnkObject_80201AC4;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ s32 unk_0x4C;
} UnkStruct_8053AAF8;

extern u8 lbl_804AC588[]; /* vtable */
extern UnkStruct_8053AAF8* lbl_8053AAF8;

void fn_80138B7C(UnkStruct_8053AAF8* arg0);
void fn_801EE434(void* arg0);
void* dtor_801F593C(void* self, s16 shouldDelete); /* base destructor */
void dtor_80084580(void* ptr);                     /* operator delete */

UnkObject_80201AC4* fn_803437B0(UnkObject_80201AC4* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804AC588;
        fn_801EE434(self->unk_0x264);
        fn_801EE434(self->unk_0x268);
        if (self->unk_0x261 == 1 && lbl_8053AAF8->unk_0x4C != 9 && lbl_8053AAF8->unk_0x4C != 11) {
            fn_80138B7C(lbl_8053AAF8);
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
