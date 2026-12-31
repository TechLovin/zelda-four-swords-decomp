// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkEffect UnkEffect;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkStruct_802B11D0 {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x90 - 0x18];
    /* 0x090 */ u32 mParams; /* bits 0-6: type, bits 27-31: flag that enables it */
    /* 0x094 */ s16 unk_0x94;
    /* 0x096 */ u8 unk_0x96[0xB0 - 0x96];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0xB4[0x230 - 0xB4];
    /* 0x230 */ UnkEffect* unk_0x230;
    /* 0x234 */ UnkEffect* unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 mType;
    /* 0x240 */ u8 unk_0x240[0x244 - 0x240];
    /* 0x244 */ s32 mFlag;
    /* 0x248 */ u8 unk_0x248;
    /* 0x249 */ u8 unk_0x249[0x24C - 0x249];
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ f32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
} UnkStruct_802B11D0;

void* fn_802D6A9C(void);
u8 fn_802D800C(void* self, s32 bit);
UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

extern const f32 lbl_805409B0; /* 0.0f */
extern const f32 lbl_805409BC; /* 1.0f */
extern const f32 lbl_805409C0; /* 70.0f */
extern const f32 lbl_805409C4; /* 20.0f */

static inline BOOL isFlagSet(s32 flag) {
    return flag == 0 || fn_802D800C(fn_802D6A9C(), flag);
}

#pragma exceptions on
void fn_802B11D0(UnkStruct_802B11D0* self) {
    s32 flag;

    self->mType = self->mParams & 0x7F;
    self->mFlag = self->mParams >> 27;
    self->unk_0x24C = 0;
    self->unk_0x250 = lbl_805409B0;
    if (self->mType == 0 || self->mType == 2) {
        self->unk_0x254 = lbl_805409C0;
    } else {
        self->unk_0x254 = lbl_805409C4;
    }
    self->unk_0x94 = 0;
    self->unk_0x230 = NULL;
    self->unk_0x234 = NULL;

    flag = self->mFlag;
    if (flag == 0 || fn_802D800C(fn_802D6A9C(), flag)) {
        self->unk_0x248 = 1;
        if (self->mType == 0 || self->mType == 2 || self->mType == 4) {
            self->unk_0x230 = fn_8013CC50(self->mLayer, &self->mPos, 0xBD, 0, 0, NULL, NULL, 1, lbl_805409BC);
            if (self->mType != 4) {
                self->unk_0x234 = fn_8013CC50(self->mLayer, &self->mPos, 0x54A, 0, 0, NULL, NULL, 1, lbl_805409BC);
            }
        }
        self->unk_0xB0 = 0xC;
        self->unk_0x238 = 1;
        self->unk_0x24C = 1;
    } else {
        self->unk_0xB0 = 0xD;
        self->unk_0x238 = 0;
        self->unk_0x248 = 0;
    }
}
#pragma exceptions reset
