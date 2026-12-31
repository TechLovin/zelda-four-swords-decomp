// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

// Growing circle that hits each player once (see fn_800F802C).
typedef struct UnkHitCircle {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ u8 unk_0x08[0x4];
    /* 0x0C */ u8 active;
    /* 0x0D */ u8 type;
    /* 0x10 */ f32 radius;
    /* 0x14 */ u16 timer;
    /* 0x16 */ u8 hitPlayers;
} UnkHitCircle; // size = 0x18

typedef struct UnkObject {
    /* 0x000 */ u8 unk_0x000[0x2BC];
    /* 0x2BC */ UnkHitCircle unk_0x2BC;
} UnkObject;

void fn_80221210(UnkObject* self);
void fn_800F802C(UnkHitCircle* self);

void fn_80221C18(UnkObject* self) {
    fn_80221210(self);
    fn_800F802C(&self->unk_0x2BC);
}
