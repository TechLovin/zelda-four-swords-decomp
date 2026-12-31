// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size: 0x10

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x60];
    /* 0x060 */ UnkRect unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ UnkRect unk_0x080;
    /* 0x090 */ u32 mParams;
} UnkActor;

extern const f32 lbl_805406F8; /* -15.0f */
extern const f32 lbl_805406FC; /* 0.0f */
extern const f32 lbl_80540700; /* 16.0f */
extern const f32 lbl_80540704; /* 31.0f */

static inline void UnkRect_set(UnkRect* rect, f32 left, f32 top, f32 right, f32 bottom) {
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}

/* length in tiles, at least 1 */
static inline s32 UnkActor_getLength(UnkActor* self) {
    s32 length = (self->mParams >> 12) & 0x1F;

    return length != 0 ? length : 1;
}

