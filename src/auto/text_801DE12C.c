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
