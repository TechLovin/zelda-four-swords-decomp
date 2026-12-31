// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* constructor: fn_80201384 */
typedef struct UnkClass_80201384 {
    /* 0x000 */ void** vtable;
    /* 0x004 */ u8 unk_0x004[0x22C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ f32 unk_0x234;
    /* 0x238 */ f32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
} UnkClass_80201384;

extern void* lbl_8049E500[]; /* vtable */

void* dtor_8010E004(void* self, s16 flag); /* base class destructor */
void dtor_80084580(void* ptr);

UnkClass_80201384* fn_801286C0(UnkClass_80201384* self, s16 flag) {
    if (self != NULL) {
        self->vtable = lbl_8049E500;
        self->unk_0x23C = 0;
        dtor_8010E004(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
