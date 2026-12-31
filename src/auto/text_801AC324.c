// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801AC324 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x250]; /* includes the base class, destroyed by dtor_801F593C */
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ u8 unk_0x258[0x24];
    /* 0x27C */ void* unk_0x27C[2];
} UnkActor_801AC324;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x0[0x4C];
    /* 0x4C */ s32 unk_0x4C;
} UnkStruct_8053AAF8;

extern u8 lbl_804A307C[]; /* vtable */
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern s32 lbl_8053ABD8; /* number of these actors in state 2 or 3 */

void fn_801EE434(void* arg0);
void fn_80138B7C(UnkStruct_8053AAF8* arg0);
void* dtor_801F593C(void* self, s16 flag);
void dtor_80084580(void* self);

UnkActor_801AC324* fn_801AC324(UnkActor_801AC324* self, s16 flag) {
    s32 i;

    if (self != NULL) {
        self->vtable = lbl_804A307C;
        for (i = 0; i < 2; i++) {
            fn_801EE434(self->unk_0x27C[i]);
        }
        if (self->unk_0x254 == 2 || self->unk_0x254 == 3) {
            lbl_8053ABD8--;
            if (lbl_8053ABD8 == 0 && lbl_8053AAF8->unk_0x4C != 9) {
                fn_80138B7C(lbl_8053AAF8);
            }
        }
        dtor_801F593C(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
