// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

typedef struct UnkFrameList_803319B8 {
    /* 0x0 */ s32 frames[4];
} UnkFrameList_803319B8; // size 0x10

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x98 - 0x18];
    /* 0x098 */ s32 unk_0x098;
    /* 0x09C */ u8 unk_0x09C[0x230 - 0x9C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x254 - 0x234];
    /* 0x254 */ s32 unk_0x254; // animation step, 0-3
    /* 0x258 */ u8 unk_0x258[0x264 - 0x258];
    /* 0x264 */ s32 mFrame;
    /* 0x268 */ u8 unk_0x268[0x2A1 - 0x268];
    /* 0x2A1 */ u8 unk_0x2A1;
    /* 0x2A2 */ u8 unk_0x2A2;
    /* 0x2A3 */ u8 unk_0x2A3;
    /* 0x2A4 */ u8 unk_0x2A4[0x2A8 - 0x2A4];
    /* 0x2A8 */ u8 unk_0x2A8;
} UnkActor;

extern UnkFrameList_803319B8 lbl_80471A68; /* { 0, 1, 0, 1 } */
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80541EBC;
extern const f32 lbl_80541EFC; /* 8.0f */

JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);

void fn_803319B8(UnkActor* self) {
    s32 offset = (self->unk_0x098 & 1) * 2;
    UnkFrameList_803319B8 list = lbl_80471A68;

    self->mFrame = offset + list.frames[self->unk_0x254];
    if (self->mState == 9) {
        if (lbl_8053AAF8->unk_0x7F == 1) {
            self->mFrame += 4;
        } else {
            self->mFrame += 8;
        }
    } else if (self->unk_0x2A3 == 1 && self->unk_0x2A8 == 0 && (self->mPos.z > lbl_80541EFC || self->mState == 1)) {
        if (self->unk_0x254 == 0) {
            if (self->unk_0x098 & 1) {
                self->mFrame = 13;
            } else {
                self->mFrame = 12;
            }
            fn_801F0E34(self, 0x40001, 0);
        }
        if (!(self->unk_0x254 & 1)) {
            if (self->unk_0x2A1 == 0) {
                fn_8013CC50(self->mLayer, &self->mPos, 0x348, 0, 0, NULL, NULL, 1, lbl_80541EBC);
            } else {
                fn_8013CC50(self->mLayer, &self->mPos, 0xD2, 0, 0, NULL, NULL, 1, lbl_80541EBC);
            }
        }
    }
}
