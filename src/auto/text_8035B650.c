// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkEffect_8035B650 {
    /* 0x00 */ u8 unk_0x0[0xF4];
    /* 0xF4 */ u32 mFlags;
} UnkEffect_8035B650;

typedef struct UnkStruct_8035B650 {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x11C - 0x18];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x234 - 0x11D];
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u8 unk_0x238[0x260 - 0x238];
    /* 0x260 */ s32 unk_0x260; // timer
    /* 0x264 */ u8 unk_0x264[0x298 - 0x264];
    /* 0x298 */ UnkEffect_8035B650* unk_0x298;
    /* 0x29C */ UnkEffect_8035B650* unk_0x29C;
    /* 0x2A0 */ UnkEffect_8035B650* unk_0x2A0;
} UnkStruct_8035B650;

extern const f32 lbl_805428D0; // -100.0f
extern const f32 lbl_805428D4;

void fn_80119998(void* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void* fn_80119DD0(void);
void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
void fn_80230498(s32 index, Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);

void fn_8035B650(UnkStruct_8035B650* self) {
    if (self->unk_0x234 == 0) {
        fn_80119998(fn_80119DD0(), 150, 0, 1, 0, 0, 250, 0);
        self->unk_0x234++;
        self->unk_0x260 = 284;
    } else if (self->unk_0x260 == 0) {
        if (self->unk_0x298 != NULL) {
            self->unk_0x298->mFlags |= 0x100;
            self->unk_0x298 = NULL;
        }
        if (self->unk_0x29C != NULL) {
            self->unk_0x29C->mFlags |= 0x100;
            self->unk_0x29C = NULL;
        }
        if (self->unk_0x2A0 != NULL) {
            self->unk_0x2A0->mFlags |= 0x100;
            self->unk_0x2A0 = NULL;
        }
        self->unk_0x11C = 0;
    } else if (self->unk_0x260 == 1) {
        Vec3f pos;
        s32 i;

        fn_801F9484(fn_801F856C(), 'ENDM', self->mLayer, &self->mPos, 0, -1, -1);
        pos.x = lbl_805428D0;
        pos.y = lbl_805428D0;
        pos.z = lbl_805428D4;
        for (i = 0; i < 4; i++) {
            fn_80230498(i, &pos, 0, 0xFF, -0x80, -0x80, 1);
        }
    }
}
