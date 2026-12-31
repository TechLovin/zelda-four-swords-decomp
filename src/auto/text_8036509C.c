// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 mStatus;
} JPABaseEmitter;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x248 - 0x18];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C[0x258 - 0x24C];
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ u8 unk_0x260[0x264 - 0x260];
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ u8 unk_0x268[0x300 - 0x268];
    /* 0x300 */ JPABaseEmitter* mEmitter;
} UnkActor;

extern const f32 lbl_80542B10;

JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
s32 fn_801CD664(s32 max); /* random integer in [0, max) */

void fn_8036509C(UnkActor* self) {
    s32 timer = self->unk_0x248;

    if (timer != 0) {
        if (timer <= 14) {
            if (timer == 14) {
                JPABaseEmitter* emitter = self->mEmitter;

                if (emitter != NULL) {
                    emitter->mStatus |= 1;
                    emitter->unk_0x24 = 1;
                    self->mEmitter = NULL;
                }
                self->unk_0x258 = 0;
                self->unk_0x264 = 11;
                fn_8013CC50(self->mLayer, &self->mPos, 0x15B, 0, 1, NULL, NULL, 1, lbl_80542B10);
                fn_8013CC50(self->mLayer, &self->mPos, 0x15C, -1, 0, NULL, NULL, 1, lbl_80542B10);
            } else if (timer == 10) {
                self->unk_0x264 = 10;
            } else if (timer == 8) {
                self->unk_0x264 = 9;
            } else if (timer == 6) {
                self->unk_0x264 = 8;
            } else if (timer == 4) {
                self->unk_0x264 = 2;
            } else if (timer == 2) {
                self->unk_0x264 = 1;
            }
        }
        if (self->unk_0x248 == 1) {
            self->unk_0x25C = fn_801CD664(9);
            self->unk_0x264 = 0;
        }
    } else if (self->unk_0x25C == 0) {
        self->unk_0x25C = 8;
        self->unk_0x264++;
        if (self->unk_0x264 >= 4) {
            self->unk_0x264 = 0;
        }
    }
}
