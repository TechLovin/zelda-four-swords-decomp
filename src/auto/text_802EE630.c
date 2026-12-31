// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* same class as in text_802004EC.c (constructor fn_802004EC) */
typedef struct UnkActor_802004EC {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x22C]; /* base class, destroyed by dtor_801F593C */
    /* 0x230 */ void* unk_0x230;
    /* 0x234 */ void* unk_0x234;
    /* 0x238 */ void* unk_0x238;
    /* 0x23C */ void* unk_0x23C;
    /* 0x240 */ void* unk_0x240;
    /* 0x244 */ void* unk_0x244;
    /* 0x248 */ void* unk_0x248;
} UnkActor_802004EC;

extern u8 lbl_804AA350[]; /* vtable */

void dtor_80084580(void* ptr);
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);
UnkActor_802004EC* fn_802EE630(UnkActor_802004EC* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804AA350;
        if (self->unk_0x230 != NULL) {
            fn_801EE434(self->unk_0x230);
        }
        if (self->unk_0x234 != NULL) {
            fn_801EE434(self->unk_0x234);
        }
        if (self->unk_0x238 != NULL) {
            fn_801EE434(self->unk_0x238);
        }
        if (self->unk_0x23C != NULL) {
            fn_801EE434(self->unk_0x23C);
        }
        if (self->unk_0x240 != NULL) {
            fn_801EE434(self->unk_0x240);
        }
        if (self->unk_0x244 != NULL) {
            fn_801EE434(self->unk_0x244);
        }
        if (self->unk_0x248 != NULL) {
            fn_801EE434(self->unk_0x248);
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
