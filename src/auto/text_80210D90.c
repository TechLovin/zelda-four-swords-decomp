// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_80210D90 {
    /* 0x000 */ u8 pad_0x000[0x230];
    /* 0x230 */ u32 unk_0x230;
    /* 0x234 */ u8 pad_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 pad_0x250[0x2B8 - 0x250];
    /* 0x2B8 */ s32 unk_0x2B8;
    /* 0x2BC */ u8 pad_0x2BC[0x388 - 0x2BC];
    /* 0x388 */ s32 unk_0x388;
} UnkActor_80210D90;

void fn_801F3604(UnkActor_80210D90* self);
void* fn_801F856C(void);
UnkActor_80210D90* fn_801F666C(void* self, s32 id);
void fn_80212ECC(UnkActor_80210D90* self);
void* fn_802D6A9C(void);
void fn_802D8050(void* self, s32 arg1, u8 arg2, u8 arg3);

void fn_80210D90(UnkActor_80210D90* self) {
    UnkActor_80210D90* target;
    s32 id;
    s32 flag;

    self->unk_0x230 |= 0x20000;
    fn_801F3604(self);
    switch (self->unk_0x248) {
        case 1:
            id = self->unk_0x388;
            if (id >= 0) {
                target = fn_801F666C(fn_801F856C(), id);
                if (target != NULL) {
                    fn_80212ECC(target);
                }
            }
            flag = self->unk_0x2B8;
            if (flag != 0) {
                fn_802D8050(fn_802D6A9C(), flag, 1, 0xFF);
            }
            break;
        case 6:
            flag = self->unk_0x2B8;
            if (flag != 0) {
                fn_802D8050(fn_802D6A9C(), flag, 0, 0xFF);
            }
            break;
    }
    id = self->unk_0x388;
    if (id >= 0) {
        target = fn_801F666C(fn_801F856C(), id);
        if (target != NULL) {
            target->unk_0x230 |= 0x4000;
        }
    }
    self->unk_0x24C = 0;
    self->unk_0x248 = 6;
}
