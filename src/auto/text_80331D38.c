// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; /* size = 0x10 */

typedef struct UnkActor_80331D38 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f unk_0x03C;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ UnkRect mRect;
    /* 0x070 */ u8 unk_0x070[0xB8 - 0x70];
    /* 0x0B8 */ s32 unk_0x0B8;
    /* 0x0BC */ u8 unk_0x0BC[0xC8 - 0xBC];
    /* 0x0C8 */ s32 unk_0x0C8;
    /* 0x0CC */ u8 unk_0x0CC[0x198 - 0xCC];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x4];
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0x4];
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 unk_0x244[0x258 - 0x244];
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ u8 unk_0x260[0x268 - 0x260];
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ u8 unk_0x26C[0x2B8 - 0x26C];
    /* 0x2B8 */ Vec3f unk_0x2B8;
} UnkActor_80331D38;

extern const f32 lbl_80541E9C; /* 0.0f */
extern const f32 lbl_80541EFC; /* 8.0f */

u8 fn_8022F9E4(s32 player, s32 arg1, u8 arg2, u8 arg3);
u8 fn_80239C00(s32 player, const UnkRect* rect, s32 layer);
u8 fn_8023F264(s32 player);

void fn_80331D38(UnkActor_80331D38* self) {
    UnkRect rect;
    s32 i;

    if (self->mPos.z < lbl_80541EFC && self->unk_0x268 > 0) {
        rect.left = self->mRect.left;
        rect.top = self->mRect.top;
        rect.right = self->mRect.right;
        rect.bottom = self->mRect.bottom;
        rect.left += self->mPos.x;
        rect.top += self->mPos.y;
        rect.right += self->mPos.x;
        rect.bottom += self->mPos.y;
        for (i = 0; i < 4; i++) {
            if (fn_8023F264(i) && fn_80239C00(i, &rect, self->unk_0x004) && fn_8022F9E4(i, self->unk_0x198, 1, 0)) {
                self->mPos.z = lbl_80541E9C;
                self->unk_0x258 = 0;
                self->unk_0x238 = 0;
                self->unk_0x240 = 0;
                self->unk_0x2B8.x = lbl_80541E9C;
                self->unk_0x2B8.y = lbl_80541E9C;
                self->unk_0x2B8.z = lbl_80541E9C;
                self->unk_0x03C.x = lbl_80541E9C;
                self->unk_0x03C.y = lbl_80541E9C;
                self->unk_0x03C.z = lbl_80541E9C;
                self->unk_0x25C = self->unk_0x0C8;
                self->unk_0x0B8 = 2;
                self->mState = 3;
                break;
            }
        }
    }
}
