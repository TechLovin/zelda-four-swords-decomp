// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkAnim_801DA7C0 {
    /* 0x00 */ s32 pattern;
    /* 0x04 */ s32 frame;
    /* 0x08 */ s32 timer;
    /* 0x0C */ s32 step;
    /* 0x10 */ s32 mode;
    /* 0x14 */ s32 flags;
} UnkAnim_801DA7C0; /* size = 0x18 */

typedef struct TBox2f {
    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
} TBox2f; /* size = 0x10 */

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x60];
    /* 0x060 */ TBox2f mHitBox;
    /* 0x070 */ u8 unk_0x070[0x114 - 0x070];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x230 - 0x118];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ u8 unk_0x24C[0x2A8 - 0x24C];
    /* 0x2A8 */ UnkAnim_801DA7C0 mAnim;
} UnkActor;

extern const f32 lbl_8053F388; /* 1.0f */
extern const f32 lbl_8053F38C; /* 0.0f */
extern const f32 lbl_8053F390; /* -1.0f */
extern const f32 lbl_8053F394; /* -55.0f */
extern const f32 lbl_8053F398; /* -32.0f */
extern const f32 lbl_8053F39C; /* 55.0f */
extern const f32 lbl_8053F3A0; /* 12.0f */

u8 fn_801DA904(UnkAnim_801DA7C0* self);
u8 fn_801F2B7C(UnkActor* self, s32 arg1, s32 arg2, s32 arg3); /* returns a mask of players */

u8 fn_801DD28C(UnkActor* self) {
    u8 result = 0;
    f32 x0 = lbl_8053F388;
    f32 y0 = x0;
    f32 x1 = lbl_8053F390;
    f32 y1 = x1;

    switch (self->mState) {
        case 9:
            x0 = lbl_8053F394;
            y0 = lbl_8053F398;
            x1 = lbl_8053F39C;
            y1 = lbl_8053F3A0;
            break;
    }

    if (x1 - x0 > lbl_8053F38C && (self->mFlags & 0x2000) && fn_801DA904(&self->mAnim)) {
        f32 oldX0 = x0;
        x0 = -x1;
        x1 = -oldX0;
    }

    if (x1 - x0 > lbl_8053F38C && y1 - y0 > lbl_8053F38C) {
        f32 savedX0 = self->mHitBox.x0;
        f32 savedY0 = self->mHitBox.y0;
        f32 savedX1 = self->mHitBox.x1;
        f32 savedY1 = self->mHitBox.y1;

        self->mHitBox.x0 = x0;
        self->mHitBox.y0 = y0;
        self->mHitBox.x1 = x1;
        self->mHitBox.y1 = y1;
        result = fn_801F2B7C(self, self->unk_0x114, -1, 1);
        self->mHitBox.x0 = savedX0;
        self->mHitBox.y0 = savedY0;
        self->mHitBox.x1 = savedX1;
        self->mHitBox.y1 = savedY1;
    }
    return result;
}
