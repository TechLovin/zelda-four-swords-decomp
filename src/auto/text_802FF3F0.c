// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f_802FF3F0 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f_802FF3F0; // size = 0xC

#pragma cplusplus on

/* JGeometry::TVec2<u32> */
struct TVec2 {
    void set(u32 x_, u32 y_) {
        x = x_;
        y = y_;
    }

    /* 0x0 */ u32 x;
    /* 0x4 */ u32 y;
}; // size = 0x8

/* JGeometry::TBox2<u32> */
struct TBox2 {
    TBox2() {}
    TBox2(u32 x0, u32 y0, u32 x1, u32 y1) {
        i.set(x0, y0);
        f.set(x1, y1);
    }

    /* 0x0 */ TVec2 i;
    /* 0x8 */ TVec2 f;
}; // size = 0x10

typedef TBox2 UnkScissorBase_802FF3F0;
typedef TBox2 UnkScissor_802FF3F0;

/* a queued sprite: drawn from an SOB, a texture or a third resource, whichever is set */
typedef struct UnkSprite_802FF3F0 {
    /* 0x00 */ Vec3f_802FF3F0 pos;
    /* 0x0C */ void* sob;
    /* 0x10 */ s32 index;
    /* 0x14 */ void* timg;
    /* 0x18 */ void* unk_0x18;
    /* 0x1C */ u8 params[0x6C];
} UnkSprite_802FF3F0; // size = 0x88

typedef struct UnkSpriteDrawer_802FF3F0 {
    /* 0x0000 */ u8 pad_0x0000[0x248];
    /* 0x0248 */ u8 useScissor;
    /* 0x024C */ UnkScissorBase_802FF3F0 scissor;
    /* 0x025C */ u8 pad_0x025C[0xC220 - 0x25C];
    /* 0xC220 */ UnkSprite_802FF3F0 sprites[32];
    /* 0xD320 */ s32 spriteCount;
} UnkSpriteDrawer_802FF3F0;

typedef struct UnkView_802FF3F0 {
    void setScissor(const TBox2& box) { scissor = box; }

    /* 0x000 */ u8 pad_0x000[0x144];
    /* 0x144 */ UnkScissorBase_802FF3F0 scissor;
} UnkView_802FF3F0;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 pad_0x00[0x24];
    /* 0x24 */ UnkView_802FF3F0* unk_0x24;
} UnkStruct_8053AB10;

typedef struct GXRenderModeObj {
    /* 0x0 */ s32 viTVmode;
    /* 0x4 */ u16 fbWidth;
    /* 0x6 */ u16 efbHeight;
} GXRenderModeObj; // only the first fields

typedef struct JUTVideo {
    /* 0x0 */ void* vtable;
    /* 0x4 */ GXRenderModeObj* mRenderMode;
} JUTVideo;

#pragma cplusplus on

extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;
extern JUTVideo* lbl_8053A980; /* JUTVideo::sManager */
extern const f32 lbl_80541518; /* 1.0f */

void fn_802F6CF4(void* arg0, Vec3f_802FF3F0* pos, void* arg2, void* params);
void fn_802F745C(void* arg0, Vec3f_802FF3F0* pos, void* timg, void* params); /* draws a texture at pos */
void fn_802F86CC(void* arg0, Vec3f_802FF3F0* pos, void* sob, s32 index, f32 scaleX, f32 scaleY, void* params);
void fn_802FC80C(UnkSpriteDrawer_802FF3F0* self);
void fn_802FF3F0(UnkSpriteDrawer_802FF3F0* self);
}

static inline int getFbWidth(JUTVideo* video) {
    return video->mRenderMode->fbWidth;
}

static inline int getEfbHeight(JUTVideo* video) {
    return video->mRenderMode->efbHeight;
}

static inline void setScissor(UnkView_802FF3F0* view, const UnkScissorBase_802FF3F0* scissor) {
    view->scissor = *scissor;
}

static inline void drawSprites(UnkSpriteDrawer_802FF3F0* self) {
    s32 i;

    for (i = 0; i < self->spriteCount; i++) {
        UnkSprite_802FF3F0* sprite = &self->sprites[i];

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

void fn_802FF3F0(UnkSpriteDrawer_802FF3F0* self) {
    if (self->useScissor && self->scissor.f.x != 0) {
        setScissor(lbl_8053AB10->unk_0x24, &self->scissor);
    } else {
        u32 height = getEfbHeight(lbl_8053A980);
        u32 width = getFbWidth(lbl_8053A980);
        TBox2 scissor(0, 0, width, height);

        setScissor(lbl_8053AB10->unk_0x24, &scissor);
    }

    fn_802FC80C(self);
    drawSprites(self);
}
