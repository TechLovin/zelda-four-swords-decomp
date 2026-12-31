// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size: 0xC

typedef struct UnkActor_80204DAC {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 unk_0x004; // compared with the player's fn_8023DE58
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f unk_0x03C;
    /* 0x048 */ u8 unk_0x048[0x98 - 0x48];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0xC4 - 0x9C];
    /* 0x0C4 */ u8 unk_0x0C4;
    /* 0x0C8 */ s32 mPlayer;
    /* 0x0CC */ u8 unk_0x0CC[0x230 - 0xCC];
    /* 0x230 */ u32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C[0x2A8 - 0x24C];
    /* 0x2A8 */ s32 unk_0x2A8;
    /* 0x2AC */ u8 unk_0x2AC[0x32C - 0x2AC];
    /* 0x32C */ Vec3f unk_0x32C; // position of the player, or of their leader
    /* 0x338 */ u8 unk_0x338[0x33C - 0x338];
    /* 0x33C */ s16 unk_0x33C; // angle
} UnkActor_80204DAC;

extern const f32 lbl_8053F860; /* 0.0f */

void fn_801CE32C(UnkActor_80204DAC* self);
u16 fn_801F6874(s32 direction); /* direction to angle */
s32 fn_8022F3DC(s32 player);    /* leader of a player, -1 if none */
u8 fn_8022F514(s32 player);
s32 fn_80230CFC(s32 player);
s32 fn_8023DE58(s32 player);
Vec3f* fn_8023E724(s32 player); /* the player's position */
Vec3f* fn_8023E7B0(s32 player);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

void fn_80204DAC(UnkActor_80204DAC* self) {
    s32 player;

    if (self->unk_0x248 == 3) {
        if (self->unk_0x0C4) {
            self->mDirection = fn_80230CFC(self->mPlayer);
            self->unk_0x33C = fn_801F6874(self->mDirection);
            Vec3f_copy(&self->mPos, fn_8023E7B0(self->mPlayer));
            Vec3f_set(&self->unk_0x03C, lbl_8053F860, lbl_8053F860, lbl_8053F860);
            if (self->unk_0x004 != fn_8023DE58(self->mPlayer)) {
                self->unk_0x004 = fn_8023DE58(self->mPlayer);
                self->unk_0x2A8 = 0;
                player = self->mPlayer;
                if (fn_8022F514(player)) {
                    player = fn_8022F3DC(player);
                }
                Vec3f_copy(&self->unk_0x32C, fn_8023E724(player));
            }
        }
    } else if (!(self->unk_0x230 & 7)) {
        fn_801CE32C(self);
    }
}
