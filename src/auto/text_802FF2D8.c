// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f_802FF2D8 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f_802FF2D8; // size = 0xC

/* a queued sprite: drawn from an SOB, a texture or a third resource, whichever is set */
typedef struct UnkSprite_802FF2D8 {
    /* 0x00 */ Vec3f_802FF2D8 pos;
    /* 0x0C */ void* sob;
    /* 0x10 */ s32 index;
    /* 0x14 */ void* timg;
    /* 0x18 */ void* unk_0x18;
    /* 0x1C */ u8 params[0x6C];
} UnkSprite_802FF2D8; // size = 0x88

typedef struct UnkSpriteDrawer_802FF2D8 {
    /* 0x0000 */ u8 pad_0x0000[0xD324];
    /* 0xD324 */ UnkSprite_802FF2D8 sprites[32];
    /* 0xE424 */ s32 spriteCount;
} UnkSpriteDrawer_802FF2D8;

extern const f32 lbl_80541518; /* 1.0f */

void fn_802F6CF4(void* arg0, Vec3f_802FF2D8* pos, void* arg2, void* params);
void fn_802F745C(void* arg0, Vec3f_802FF2D8* pos, void* timg, void* params); /* draws a texture at pos */
void fn_802F86CC(void* arg0, Vec3f_802FF2D8* pos, void* sob, s32 index, f32 scaleX, f32 scaleY, void* params);
void fn_802FEE68(UnkSpriteDrawer_802FF2D8* self);

static inline void drawSprites(UnkSpriteDrawer_802FF2D8* self) {
    s32 i;

    for (i = 0; i < self->spriteCount; i++) {
        UnkSprite_802FF2D8* sprite = &self->sprites[i];

        if (sprite->sob != NULL) {
            fn_802F86CC(self, &sprite->pos, sprite->sob, sprite->index, lbl_80541518, lbl_80541518, sprite->params);
        } else if (sprite->timg != NULL) {
            fn_802F745C(self, &sprite->pos, sprite->timg, sprite->params);
        } else if (sprite->unk_0x18 != NULL) {
            fn_802F6CF4(self, &sprite->pos, sprite->unk_0x18, sprite->params);
        }
    }

    self->spriteCount = 0;
}

void fn_802FF2D8(UnkSpriteDrawer_802FF2D8* self) {
    int i;

    for (i = 0; i < self->spriteCount; i++) {
        UnkSprite_802FF2D8* sprite = &self->sprites[i];

        if (sprite->sob != NULL) {
            fn_802F86CC(self, &sprite->pos, sprite->sob, sprite->index, lbl_80541518, lbl_80541518, sprite->params);
        } else if (sprite->timg != NULL) {
            fn_802F745C(self, &sprite->pos, sprite->timg, sprite->params);
        } else if (sprite->unk_0x18 != NULL) {
            fn_802F6CF4(self, &sprite->pos, sprite->unk_0x18, sprite->params);
        }
    }

    self->spriteCount = 0;
    fn_802FEE68(self);
}
