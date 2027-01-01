// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkBox {
    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
} UnkBox;

typedef struct UnkEffect UnkEffect;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ UnkBox unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0xB0 - 0x94];
    /* 0x0B0 */ s32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x114 - 0xB4];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x238 - 0x118];
    /* 0x238 */ s32 mFrameTimer;
    /* 0x23C */ u8 unk_0x23C[0x250 - 0x23C];
    /* 0x250 */ s32 mFrame;
} UnkActor;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

extern s32 lbl_804AB440[9]; /* how long each frame is shown */
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80541BC8; /* 0.0f */
extern const f32 lbl_80541BF4;
extern const f32 lbl_80541BFC;
extern const f32 lbl_80541C00;
extern const f32 lbl_80541C04;

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_80134DE4(void* self, s32 arg1, s32 arg2);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
u8 fn_801F2B20(UnkActor* self, s32 arg1);
u8 fn_801F2B7C(UnkActor* self, s32 arg1, s32 arg2, s32 arg3); /* returns a mask of players */
u16 fn_8022461C(const Vec3f* pos, s32 layer);                 /* the tile type at a position */
void fn_80236074(s32 index, s32 arg1, u8 arg2);
void* fn_802D6A9C(void);
void fn_802D79E8(void* self, s32 arg1, s32 arg2, f32 arg3, f32 arg4);

static inline s32 getType(const UnkActor* self) { return self->mParams & 0xF; }

void fn_80326208(UnkActor* self) {
    s32 mask;
    s32 i;
    s32 tile;

    self->mVelocity.x = lbl_80541BC8;
    self->mVelocity.y = lbl_80541BC8;
    self->mVelocity.z = lbl_80541BC8;
    self->mPos.z = lbl_80541BC8;
    self->unk_0x0B0 = 0;
    self->unk_0x060.x0 = lbl_80541BFC;
    self->unk_0x060.y0 = lbl_80541BFC;
    self->unk_0x060.x1 = lbl_80541C00;
    self->unk_0x060.y1 = lbl_80541C00;
    fn_802D79E8(fn_802D6A9C(), self->mLayer, 0, lbl_80541C04, lbl_80541BC8);
    fn_80134DE4(lbl_8053AAF8, 1, 0);

    if (lbl_8053AAF8->unk_0x7F == 0 || getType(self) == 4 || getType(self) == 3) {
        mask = fn_801F2B7C(self, self->unk_0x114, -1, 1);
    } else {
        mask = fn_801F2B7C(self, 0, -1, 1);
    }

    self->mFrame = 0;
    self->mFrameTimer = lbl_804AB440[self->mFrame];
    fn_801F2B20(self, 5);

    if (mask > 0) {
        for (i = 0; i < 4; i++) {
            if ((mask >> i) & 1) {
                fn_80236074(i, 100, 0);
            }
        }
    }

    fn_8013CC50(self->mLayer, &self->mPos, 0x59, 1, 1, NULL, NULL, 1, lbl_80541BF4);
    fn_8013CC50(self->mLayer, &self->mPos, 0x5A, 1, 1, NULL, NULL, 1, lbl_80541BF4);
    fn_8013CC50(self->mLayer, &self->mPos, 0x5B, 1, 1, NULL, NULL, 1, lbl_80541BF4);
    fn_801F0E34(self, 0x30001, 0);

    tile = fn_8022461C(&self->mPos, self->mLayer);
    if (tile == 0x39 || tile == 0xD || tile == 0x3B) {
        fn_8013CC50(self->mLayer, &self->mPos, 0x4F3, -1, 1, NULL, NULL, 1, lbl_80541BF4);
        fn_8013CC50(self->mLayer, &self->mPos, 0x4F4, 0, 0, NULL, NULL, 1, lbl_80541BF4);
        fn_8013CC50(self->mLayer, &self->mPos, 0x4F5, 0, 0, NULL, NULL, 1, lbl_80541BF4);
        fn_8013CC50(self->mLayer, &self->mPos, 0x4F6, 0, 0, NULL, NULL, 1, lbl_80541BF4);
        fn_801F0E34(self, 0x30022, 0);
    }
}
