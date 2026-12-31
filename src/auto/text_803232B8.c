// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkBox {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
} UnkBox;

typedef struct UnkEffect UnkEffect;

typedef struct UnkActor {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ s32 mLayer;
    /* 0x08 */ u8 unk_0x08[0x4];
    /* 0x0C */ Vec3f mPos;
    /* 0x18 */ u8 unk_0x18[0x48];
    /* 0x60 */ UnkBox unk_0x60;
    /* 0x70 */ u8 unk_0x70[0x40];
    /* 0xB0 */ s32 unk_0xB0;
} UnkActor;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80541AE0;
extern const f32 lbl_80541AEC;
extern const f32 lbl_80541B20;
extern const f32 lbl_80541B50;
extern const f32 lbl_80541B54;

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
u8 fn_801F2B7C(UnkActor* self, s32 arg1, s32 arg2, s32 arg3); /* returns a mask of players */
void fn_80236074(s32 index, s32 arg1, u8 arg2);
void* fn_802D6A9C(void);
void fn_802D79E8(void* self, s32 arg1, s32 arg2, f32 arg3, f32 arg4);

void fn_803232B8(UnkActor* self) {
    s32 mask;
    s32 i;

    self->mPos.z = lbl_80541AE0;
    self->unk_0xB0 = 0;
    self->unk_0x60.x0 = lbl_80541B50;
    self->unk_0x60.y0 = lbl_80541B50;
    self->unk_0x60.x1 = lbl_80541B20;
    self->unk_0x60.y1 = lbl_80541B20;
    fn_802D79E8(fn_802D6A9C(), self->mLayer, 0, lbl_80541B54, lbl_80541AE0);

    if (lbl_8053AAF8->unk_0x7F == 0) {
        mask = fn_801F2B7C(self, 2, -1, 1);
    } else {
        mask = fn_801F2B7C(self, 0, -1, 1);
    }

    if (mask > 0) {
        for (i = 0; i < 4; i++) {
            if ((mask >> i) & 1) {
                fn_80236074(i, 100, 1);
            }
        }
    }

    fn_8013CC50(self->mLayer, &self->mPos, 0x59, 1, 1, NULL, NULL, 1, lbl_80541AEC);
    fn_8013CC50(self->mLayer, &self->mPos, 0x5A, 1, 1, NULL, NULL, 1, lbl_80541AEC);
    fn_8013CC50(self->mLayer, &self->mPos, 0x5B, 1, 1, NULL, NULL, 1, lbl_80541AEC);
    fn_801F0E34(self, 0x30001, 0);
}
