// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x22C]; /* includes the base class, destroyed by dtor_801F593C */
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x2C];
    /* 0x260 */ s32 unk_0x260;
} UnkActor;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ s32 unk_0x4C;
} UnkStruct_8053AAF8;

extern void* lbl_804A2E30[]; /* vtable */
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AF80;

void fn_8022B1C8(void);
void fn_80138B7C(UnkStruct_8053AAF8* arg0);
void fn_80458508(void* arg0, s32 arg1);
void* dtor_801F593C(void* self, s16 flag); /* base destructor */
void dtor_80084580(void* ptr);             /* operator delete */

UnkActor* fn_801A7B98(UnkActor* self, s16 flag) {
    if (self != NULL) {
        self->vtable = lbl_804A2E30;
        if ((self->unk_0x260 == 0 || self->unk_0x260 == 1) && (self->unk_0x230 == 4 || self->unk_0x230 == 5)) {
            fn_8022B1C8();
            if (lbl_8053AAF8->unk_0x4C != 9) {
                fn_80138B7C(lbl_8053AAF8);
                fn_80458508(lbl_8053AF80, 0);
            }
        }
        dtor_801F593C(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
