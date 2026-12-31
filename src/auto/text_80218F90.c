// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkVec2 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkVec2;

typedef struct UnkActor_80218F90 {
    /* 0x000 */ u8 unk_0x0[0x24];
    /* 0x024 */ UnkVec2 unk_0x24;
    /* 0x02C */ u8 unk_0x2C[0x3C - 0x2C];
    /* 0x03C */ f32 velocityX;
    /* 0x040 */ f32 velocityY;
    /* 0x044 */ f32 velocityZ;
    /* 0x048 */ u8 unk_0x48[0x248 - 0x48];
    /* 0x248 */ s32 state;
    /* 0x24C */ u8 unk_0x24C[0x254 - 0x24C];
    /* 0x254 */ f32 maxSpeed;
    /* 0x258 */ u8 unk_0x258[0x280 - 0x258];
    /* 0x280 */ s32 unk_0x280;
    /* 0x284 */ u8 unk_0x284[0x2BC - 0x284];
    /* 0x2BC */ UnkVec2 unk_0x2BC;
} UnkActor_80218F90;

extern const f32 lbl_8053FC5C;
extern const f32 lbl_8053FC68;
extern const f32 lbl_8053FC6C;

void fn_801D01A0(UnkActor_80218F90* actor, UnkVec2* target, UnkVec2* out, f32 maxSpeed);

void fn_80218F90(UnkActor_80218F90* self) {
    UnkVec2 velocity;

    self->velocityX = lbl_8053FC5C;
    self->velocityY = lbl_8053FC5C;
    self->velocityZ = lbl_8053FC5C;
    switch (self->state) {
        case 4:
            fn_801D01A0(self, &self->unk_0x24, &velocity, self->maxSpeed);
            self->velocityX = velocity.x;
            self->velocityY = velocity.y;
            break;
        case 5:
            self->velocityZ = lbl_8053FC68;
            break;
        case 11:
            if (self->unk_0x280 >= 15 || self->unk_0x280 < 11) {
                self->velocityZ = lbl_8053FC6C;
            }
            break;
        case 12:
            fn_801D01A0(self, &self->unk_0x2BC, &velocity, self->maxSpeed);
            self->velocityX = velocity.x;
            self->velocityY = velocity.y;
            break;
    }
}
