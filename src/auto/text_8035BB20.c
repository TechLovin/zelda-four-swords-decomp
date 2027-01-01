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

typedef struct UnkPart_8035BB20 {
    /* 0x000 */ u8 unk_0x0[0x238];
    /* 0x238 */ s32 unk_0x238; // requested state
} UnkPart_8035BB20;

typedef struct UnkStruct_8035BB20 {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0x230 - 0x8];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x240 - 0x234];
    /* 0x240 */ f32 unk_0x240;
    /* 0x244 */ u8 unk_0x244[0x248 - 0x244];
    /* 0x248 */ Vec3f unk_0x248; // effect position
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258; // speed of unk_0x240
    /* 0x25C */ f32 unk_0x25C; // speed of unk_0x254
    /* 0x260 */ s32 unk_0x260; // timer
    /* 0x264 */ u8 unk_0x264[0x270 - 0x264];
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ u8 unk_0x274[0x278 - 0x274];
    /* 0x278 */ s32 mPartIds[7];
    /* 0x294 */ u8 unk_0x294[0x298 - 0x294];
    /* 0x298 */ JPABaseEmitter* unk_0x298;
    /* 0x29C */ JPABaseEmitter* unk_0x29C;
    /* 0x2A0 */ JPABaseEmitter* unk_0x2A0;
} UnkStruct_8035BB20;

extern const f32 lbl_805428E0; // 1730.0f
extern const f32 lbl_805428E4; // 165.0f
extern const f32 lbl_805428E8;
extern const f32 lbl_805428EC;
extern const f32 lbl_805428F0;

JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); /* actor manager */

static inline void setPartState(UnkStruct_8035BB20* self, s32 index, s32 state) {
    if (index == 0) {
        UnkPart_8035BB20* part = fn_801F666C(fn_801F856C(), self->mPartIds[index]);
        if (part != NULL) {
            part->unk_0x238 = state;
        }
    } else {
        UnkPart_8035BB20* part = fn_801F666C(fn_801F856C(), self->mPartIds[index]);
        if (part != NULL) {
            part->unk_0x238 = state;
        }
    }
}

void fn_8035BB20(UnkStruct_8035BB20* self) {
    if (self->unk_0x254 < lbl_805428E8) {
        self->unk_0x254 += lbl_805428EC;
    } else {
        s32 i;

        fn_8013CC50(self->mLayer, &self->unk_0x248, 0x405, 0, -1, NULL, NULL, 1, lbl_805428EC);
        fn_8013CC50(self->mLayer, &self->unk_0x248, 0x406, 0, -1, NULL, NULL, 1, lbl_805428EC);
        fn_8013CC50(self->mLayer, &self->unk_0x248, 0x407, 0, -1, NULL, NULL, 1, lbl_805428EC);
        fn_8013CC50(self->mLayer, &self->unk_0x248, 0x408, 0, -1, NULL, NULL, 1, lbl_805428EC);
        fn_8013CC50(self->mLayer, &self->unk_0x248, 0x409, 0, 0, NULL, NULL, 1, lbl_805428EC);
        fn_8013CC50(self->mLayer, &self->unk_0x248, 0x40A, 0, 0, NULL, NULL, 1, lbl_805428EC);
        fn_8013CC50(self->mLayer, &self->unk_0x248, 0x40B, 0, 0, NULL, NULL, 1, lbl_805428EC);
        fn_8013CC50(self->mLayer, &self->unk_0x248, 0x40C, 0, 0, NULL, NULL, 1, lbl_805428EC);
        self->unk_0x298 = fn_8013CC50(self->mLayer, &self->unk_0x248, 0x4A2, 0, 0, NULL, NULL, 1, lbl_805428EC);
        self->unk_0x29C = fn_8013CC50(self->mLayer, &self->unk_0x248, 0x4A3, 0, 0, NULL, NULL, 1, lbl_805428EC);
        self->unk_0x2A0 = fn_8013CC50(self->mLayer, &self->unk_0x248, 0x46D, 0, 0, NULL, NULL, 1, lbl_805428EC);
        self->unk_0x270 = 600;

        setPartState(self, 0, 1);
        for (i = 1; i <= 6; i++) {
            setPartState(self, i, 1);
        }

        self->unk_0x260 = 840;
        self->unk_0x258 = (self->unk_0x240 - lbl_805428E0) / lbl_805428F0;
        self->unk_0x25C = (lbl_805428E4 - self->unk_0x254) / lbl_805428F0;
        self->mState++;
    }
}
