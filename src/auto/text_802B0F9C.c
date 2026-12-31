// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkEffect {
    /* 0x00 */ u8 unk_0x0[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 unk_0xF4; /* flags */
} UnkEffect;

/* Same object as in text_802B11D0.c */
typedef struct UnkStruct_802B11D0 {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x90 - 0x18];
    /* 0x090 */ u32 mParams; /* bits 0-6: type, bits 27-31: flag that enables it */
    /* 0x094 */ u16 unk_0x94;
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
} UnkStruct_802B11D0;

void* fn_802D6A9C(void);
u8 fn_802D800C(void* self, s32 bit);
UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkStruct_802B11D0* actor, u32 soundId, s32 arg2);

extern const f32 lbl_805409BC; /* 1.0f */

#pragma exceptions on
void fn_802B0F9C(UnkStruct_802B11D0* self) {
    switch (self->unk_0x238) {
        case 0:
            if (fn_802D800C(fn_802D6A9C(), self->mFlag) || self->unk_0x94 != 0) {
                self->unk_0x248 = 1;
                if (self->mType == 0 || self->mType == 2 || self->mType == 4) {
                    self->unk_0x230 = fn_8013CC50(self->mLayer, &self->mPos, 0xBD, 0, 0, NULL, NULL, 1, lbl_805409BC);
                    if (self->mType != 4) {
                        self->unk_0x234 = fn_8013CC50(self->mLayer, &self->mPos, 0x54A, 0, 0, NULL, NULL, 1, lbl_805409BC);
                    }
                }
                fn_801F0E34(self, 0x30005, 0);
                self->unk_0xB0 = 0xC;
                self->unk_0x238 = 1;
                self->unk_0x24C = 1;
                self->unk_0x94 = 0;
            }
            break;
        case 1: {
            s32 flag = self->mFlag;
            if (flag != 0 && !fn_802D800C(fn_802D6A9C(), flag)) {
                UnkEffect* effect = self->unk_0x230;
                UnkEffect* effect2;
                if (effect != NULL) {
                    effect->unk_0xF4 |= 1;
                    effect->unk_0x24 = 1;
                    self->unk_0x230 = NULL;
                }
                effect2 = self->unk_0x234;
                if (effect2 != NULL) {
                    effect2->unk_0xF4 |= 1;
                    effect2->unk_0x24 = 1;
                    self->unk_0x234 = NULL;
                }
                self->unk_0xB0 = 0xD;
                self->unk_0x248 = 0;
                self->unk_0x238 = 0;
                self->unk_0x24C = 0;
            }
            break;
        }
    }
}
#pragma exceptions reset
