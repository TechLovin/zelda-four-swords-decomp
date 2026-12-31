// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkVec2 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkVec2;

typedef struct UnkActor_8021DA20 {
    /* 0x000 */ u8 unk_0x0[0x3C];
    /* 0x03C */ f32 velocityX;
    /* 0x040 */ f32 velocityY;
    /* 0x044 */ f32 velocityZ;
    /* 0x048 */ u8 unk_0x48[0x248 - 0x48];
    /* 0x248 */ s32 state;
    /* 0x24C */ u8 unk_0x24C[0x2C0 - 0x24C];
    /* 0x2C0 */ UnkVec2 targetPos;
} UnkActor_8021DA20;

extern f32 lbl_80539D40[]; /* __float_max */
extern const f32 lbl_8053FD58; /* 0.0f */
extern const f32 lbl_8053FD68;
extern const f32 lbl_8053FD6C;
extern const f32 lbl_8053FD70;
extern const f32 lbl_8053FD74;
extern const f32 lbl_8053FD78;
extern const f32 lbl_8053FD7C;

void fn_801D01A0(UnkActor_8021DA20* actor, UnkVec2* target, UnkVec2* out, f32 maxSpeed);

void fn_8021DA20(UnkActor_8021DA20* self) {
    UnkVec2 velocity;

    self->velocityX = lbl_8053FD58;
    self->velocityY = lbl_8053FD58;
    self->velocityZ = lbl_8053FD58;
    switch (self->state) {
        case 4:
            self->velocityZ = lbl_8053FD68;
            break;
        case 7:
            self->velocityZ = lbl_8053FD6C;
            break;
        case 9:
            self->velocityZ = lbl_8053FD70;
            break;
    }
    switch (self->state) {
        case 4:
        case 7:
            fn_801D01A0(self, &self->targetPos, &velocity, lbl_80539D40[0]);
            self->velocityX = velocity.x;
            self->velocityY = velocity.y;
            break;
        case 10:
            self->velocityX = lbl_8053FD74;
            self->velocityY = lbl_8053FD78;
            break;
        case 9:
            self->velocityY = lbl_8053FD7C;
            break;
        case 8:
            break;
    }
}
