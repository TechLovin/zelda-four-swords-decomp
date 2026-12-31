// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_80201B00 {
    /* 0x0 */ void* vtable;
    /* the rest of the base class, destroyed by dtor_801F593C, follows */
} UnkObject_80201B00;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ s32 unk_0x4C;
    /* 0x50 */ u8 unk_0x50[0x2F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

extern u8 lbl_804AC4D0[]; /* vtable */
extern UnkStruct_8053AAF8* lbl_8053AAF8;

void fn_80138B7C(UnkStruct_8053AAF8* arg0);
void* dtor_801F593C(void* self, s16 shouldDelete); /* base destructor */
void dtor_80084580(void* ptr);                     /* operator delete */

UnkObject_80201B00* fn_80341A00(UnkObject_80201B00* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804AC4D0;
        if (lbl_8053AAF8->unk_0x7F == 1 && lbl_8053AAF8->unk_0x4C != 9 && lbl_8053AAF8->unk_0x4C != 11) {
            fn_80138B7C(lbl_8053AAF8);
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
