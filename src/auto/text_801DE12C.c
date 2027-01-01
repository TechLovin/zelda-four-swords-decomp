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
    /* 0x070 */ TBox2f unk_0x070; /* copy of mHitBox */
    /* 0x080 */ u8 unk_0x080[0x230 - 0x080];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ u8 unk_0x24C[0x2A8 - 0x24C];
    /* 0x2A8 */ UnkAnim_801DA7C0 mAnim;
} UnkActor;

extern const f32 lbl_8053F388; /* 1.0f */
extern const f32 lbl_8053F38C; /* 0.0f */
extern const f32 lbl_8053F390; /* -1.0f */
extern const f32 lbl_8053F398; /* -32.0f */
extern const f32 lbl_8053F3A4; /* -40.0f */
extern const f32 lbl_8053F3A8; /* -16.0f */
extern const f32 lbl_8053F3B4; /* -20.0f */
extern const f32 lbl_8053F3C0; /* -25.0f */
extern const f32 lbl_8053F3C8; /* 8.0f */
extern const f32 lbl_8053F3D8; /* -24.0f */
extern const f32 lbl_8053F3DC; /* 24.0f */
extern const f32 lbl_8053F3E0; /* 16.0f */
extern const f32 lbl_8053F3E4; /* -22.0f */
extern const f32 lbl_8053F3E8; /* 10.0f */
extern const f32 lbl_8053F3EC; /* 7.0f */
extern const f32 lbl_8053F3F0; /* -28.0f */
extern const f32 lbl_8053F3F4; /* 4.0f */
extern const f32 lbl_8053F3F8; /* -31.0f */
extern const f32 lbl_8053F3FC; /* -48.0f */
extern const f32 lbl_8053F400; /* -52.0f */
extern const f32 lbl_8053F404; /* -41.0f */
extern const f32 lbl_8053F408; /* 6.0f */
extern const f32 lbl_8053F40C; /* 9.0f */
extern const f32 lbl_8053F410; /* -47.0f */
extern const f32 lbl_8053F414; /* 3.0f */
extern const f32 lbl_8053F418; /* -38.0f */
extern const f32 lbl_8053F41C; /* -61.0f */
extern const f32 lbl_8053F420; /* -8.0f */
extern const f32 lbl_8053F424; /* -66.0f */
extern const f32 lbl_8053F428; /* -12.0f */
extern const f32 lbl_8053F42C; /* -35.0f */
extern const f32 lbl_8053F430; /* -68.0f */
extern const f32 lbl_8053F434; /* 14.0f */
extern const f32 lbl_8053F438; /* -72.0f */
extern const f32 lbl_8053F43C; /* -36.0f */
extern const f32 lbl_8053F440; /* -76.0f */
extern const f32 lbl_8053F444; /* 28.0f */
extern const f32 lbl_8053F448; /* -60.0f */

u8 fn_801DA904(UnkAnim_801DA7C0* self);
s32 fn_801DA96C(UnkAnim_801DA7C0* self);

static inline void TBox2f_set(TBox2f* self, f32 x0, f32 y0, f32 x1, f32 y1) {
    self->x0 = x0;
    self->y0 = y0;
    self->x1 = x1;
    self->y1 = y1;
}

static inline void TBox2f_copy(TBox2f* self, const TBox2f* other) {
    self->x0 = other->x0;
    self->y0 = other->y0;
    self->x1 = other->x1;
    self->y1 = other->y1;
}

void fn_801DE12C(UnkActor* self) {
    switch (self->mState) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 19:
        case 20:
            TBox2f_set(&self->mHitBox, lbl_8053F388, lbl_8053F388, lbl_8053F390, lbl_8053F390);
            TBox2f_copy(&self->unk_0x070, &self->mHitBox);
            return;
    }

    switch (fn_801DA96C(&self->mAnim)) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 11:
        case 12:
            TBox2f_set(&self->mHitBox, lbl_8053F3D8, lbl_8053F3A8, lbl_8053F3DC, lbl_8053F3E0);
            break;
        case 6:
        case 7:
            TBox2f_set(&self->mHitBox, lbl_8053F3D8, lbl_8053F3E4, lbl_8053F3DC, lbl_8053F3E8);
            break;
        case 8:
            TBox2f_set(&self->mHitBox, lbl_8053F3D8, lbl_8053F3C0, lbl_8053F3DC, lbl_8053F3EC);
            break;
        case 9:
            TBox2f_set(&self->mHitBox, lbl_8053F3D8, lbl_8053F3F0, lbl_8053F3DC, lbl_8053F3F4);
            break;
        case 10:
            TBox2f_set(&self->mHitBox, lbl_8053F3D8, lbl_8053F3F8, lbl_8053F3DC, lbl_8053F388);
            break;
        case 13:
        case 14:
        case 15:
        case 16:
        case 24:
            TBox2f_set(&self->mHitBox, lbl_8053F3D8, lbl_8053F3FC, lbl_8053F3DC, lbl_8053F3E0);
            break;
        case 17:
        case 23:
            TBox2f_set(&self->mHitBox, lbl_8053F3D8, lbl_8053F3A4, lbl_8053F3DC, lbl_8053F3E0);
            break;
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
            TBox2f_set(&self->mHitBox, lbl_8053F3D8, lbl_8053F398, lbl_8053F3DC, lbl_8053F3E0);
            break;
        case 25:
        case 26:
        case 27:
            TBox2f_set(&self->mHitBox, lbl_8053F3D8, lbl_8053F400, lbl_8053F3DC, lbl_8053F3E0);
            break;
        case 28:
        case 29:
        case 42:
        case 43:
        case 45:
        case 46:
        case 47:
            TBox2f_set(&self->mHitBox, lbl_8053F404, lbl_8053F404, lbl_8053F408, lbl_8053F40C);
            break;
        case 30:
        case 31:
        case 44:
            TBox2f_set(&self->mHitBox, lbl_8053F404, lbl_8053F410, lbl_8053F408, lbl_8053F414);
            break;
        case 32:
            TBox2f_set(&self->mHitBox, lbl_8053F418, lbl_8053F41C, lbl_8053F3C8, lbl_8053F420);
            break;
        case 33:
            TBox2f_set(&self->mHitBox, lbl_8053F418, lbl_8053F424, lbl_8053F3E8, lbl_8053F428);
            break;
        case 34:
            TBox2f_set(&self->mHitBox, lbl_8053F42C, lbl_8053F430, lbl_8053F434, lbl_8053F3A8);
            break;
        case 35:
            TBox2f_set(&self->mHitBox, lbl_8053F3D8, lbl_8053F438, lbl_8053F3DC, lbl_8053F43C);
            break;
        case 36:
            TBox2f_set(&self->mHitBox, lbl_8053F3D8, lbl_8053F440, lbl_8053F444, lbl_8053F43C);
            break;
        case 37:
            TBox2f_set(&self->mHitBox, lbl_8053F3D8, lbl_8053F430, lbl_8053F444, lbl_8053F3F0);
            break;
        case 38:
            TBox2f_set(&self->mHitBox, lbl_8053F3D8, lbl_8053F448, lbl_8053F444, lbl_8053F3B4);
            break;
        case 39:
        case 40:
        case 41:
            TBox2f_set(&self->mHitBox, lbl_8053F3D8, lbl_8053F43C, lbl_8053F444, lbl_8053F3E0);
            break;
    }

    if (self->mHitBox.x1 - self->mHitBox.x0 > lbl_8053F38C && (self->mFlags & 0x2000) && fn_801DA904(&self->mAnim)) {
        f32 oldX0 = self->mHitBox.x0;
        self->mHitBox.x0 = -self->mHitBox.x1;
        self->mHitBox.x1 = -oldX0;
    }
    TBox2f_copy(&self->unk_0x070, &self->mHitBox);
}
