// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct UnkActor_80200D10 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x258 - 0x4]; /* the rest of the base class is destroyed by dtor_801F593C */
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x280 - 0x25C];
    /* 0x280 */ Vec3 unk_0x280[4];
    /* 0x2B0 */ u8 unk_0x2B0[0x2B8 - 0x2B0];
    /* 0x2B8 */ void* unk_0x2B8;
} UnkActor_80200D10;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ s32 unk_0x4C;
} UnkStruct_8053AAF8;

extern u8 lbl_804A2FB0[]; /* vtable */
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern s32 lbl_8053ABD0;

void fn_80138B7C(UnkStruct_8053AAF8* arg0);
void fn_801EE434(void* arg0);
void* dtor_801F593C(void* self, s16 shouldDelete); /* base destructor */
void dtor_80084580(void* ptr);                     /* operator delete */

UnkActor_80200D10* fn_801AA464(UnkActor_80200D10* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804A2FB0;
        fn_801EE434(self->unk_0x2B8);
        if (self->unk_0x258 == 0 && lbl_8053AAF8->unk_0x4C != 9) {
            fn_80138B7C(lbl_8053AAF8);
        }
        if (self->unk_0x258 == 5) {
            lbl_8053ABD0--;
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
