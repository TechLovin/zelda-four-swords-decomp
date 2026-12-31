// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

/* Same class as UnkActor_80201898 (its constructor is fn_80201898) */
typedef struct UnkActor_802E3A48 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x234];
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0x1C];
    /* 0x258 */ Vec3 unk_0x258[4];
    /* 0x288 */ u8 unk_0x288[0x40];
    /* 0x2C8 */ void* unk_0x2C8[4];
    /* 0x2D8 */ void* unk_0x2D8[4];
    /* 0x2E8 */ void* unk_0x2E8;
    /* 0x2EC */ void* unk_0x2EC;
} UnkActor_802E3A48;

extern u8 lbl_804A9C20[]; /* vtable */
extern void* lbl_8053AF80;

void dtor_80084580(void* ptr);
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);
void fn_80457E54(void* self, s32 arg1);

UnkActor_802E3A48* fn_802E3A48(UnkActor_802E3A48* self, s16 shouldDelete) {
    s32 i;

    if (self != NULL) {
        self->vtable = lbl_804A9C20;
        for (i = 0; i < 4; i++) {
            if (self->unk_0x2C8[i] != NULL) {
                fn_801EE434(self->unk_0x2C8[i]);
            }
            if (self->unk_0x2D8[i] != NULL) {
                fn_801EE434(self->unk_0x2D8[i]);
            }
        }
        if (self->unk_0x2E8 != NULL) {
            fn_801EE434(self->unk_0x2E8);
        }
        if (self->unk_0x2EC != NULL) {
            fn_801EE434(self->unk_0x2EC);
        }
        if (self->unk_0x238 != 5) {
            fn_80457E54(lbl_8053AF80, 0);
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
