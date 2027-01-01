// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
struct J2DScreen;
struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

// JGeometry::TBox2<f32>
struct TBox2 {
    TBox2(f32 left, f32 top, f32 right, f32 bottom) {
        x0 = left;
        y0 = top;
        x1 = right;
        y1 = bottom;
    }

    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
}; // size 0x10

struct GXRenderModeObj {
    /* 0x00 */ u32 viTVmode;
    /* 0x04 */ u16 fbWidth;
    /* 0x06 */ u16 efbHeight;
};

struct JUTVideo {
    int getFbWidth() const { return mRenderMode->fbWidth; }
    int getEfbHeight() const { return mRenderMode->efbHeight; }

    /* 0x00 */ void* vtable;
    /* 0x04 */ GXRenderModeObj* mRenderMode;
};

struct J2DOrthoGraph;

extern "C" void fn_800938EC(J2DOrthoGraph* self, const TBox2* bounds, f32 far, f32 near); /* J2DOrthoGraph::setOrtho */

struct J2DOrthoGraph {
    /* 0x08 */ virtual ~J2DOrthoGraph();
    /* 0x0C */ virtual void place(const TBox2& bounds);
    /* 0x10 */ virtual void place(f32 x, f32 y, f32 width, f32 height);
    /* 0x14 */ virtual void setPort();

    void setOrtho(f32 x, f32 y, f32 width, f32 height, f32 far, f32 near) {
        TBox2 bounds(x, y, x + width, y + height);
        fn_800938EC(this, &bounds, far, near);
    }
};

struct UnkCamera {
    /* 0x000 */ u8 unk_0x000[0x858];
    /* 0x858 */ f32 mZoom;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ J2DOrthoGraph* unk_0x10;
    /* 0x14 */ u8 unk_0x14[0x24 - 0x14];
    /* 0x24 */ UnkCamera* unk_0x24;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ s32 unk_0x4C;
    /* 0x50 */ u8 unk_0x50[0x82 - 0x50];
    /* 0x82 */ u8 unk_0x82; // one bit per player
    /* 0x83 */ u8 unk_0x83[0x88 - 0x83];
    /* 0x88 */ u8 unk_0x88;
};

/* where the 0xC8-byte entries start is a guess */
struct UnkEntry_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x75];
    /* 0x75 */ u8 unk_0x75;
    /* 0x76 */ u8 unk_0x76[0xC8 - 0x76];
}; // size 0xC8

struct UnkStruct_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 mIndex;
    /* 0x14 */ UnkEntry_8050EC80 mEntries[43];
};

struct UnkStruct_8050DB0C {
    /* 0x00 */ u8 unk_0x00[0x40];
    /* 0x40 */ f32 unk_0x40; // scale of the screens
    /* 0x44 */ u8 unk_0x44[0x4E - 0x44];
    /* 0x4E */ s16 unk_0x4E; // y offset of the screens
    /* 0x50 */ u8 unk_0x50[0x40C - 0x50];
};

// Same object as in text_804253E0.c and text_80426AD4.c
struct UnkStruct_80425F6C {
    /* 0x000 */ void* vtable;
    /* 0x004 */ J2DScreen* unk_0x004;
    /* 0x008 */ J2DScreen* unk_0x008[4]; // per player: health
    /* 0x018 */ u8 unk_0x018[0x2C - 0x18];
    /* 0x02C */ J2DScreen* unk_0x02C[4]; // per player
    /* 0x03C */ u8 unk_0x03C[0x4C - 0x3C];
    /* 0x04C */ J2DOrthoGraph* mGraph;
    /* 0x050 */ u8 unk_0x050[0xF0 - 0x50];
    /* 0x0F0 */ void* unk_0x0F0;
    /* 0x0F4 */ u8 unk_0x0F4[0x1E8 - 0xF4];
    /* 0x1E8 */ s16 unk_0x1E8[4]; // per player
    /* 0x1F0 */ u8 unk_0x1F0[0x208 - 0x1F0];
    /* 0x208 */ s16 unk_0x208[4]; // per player
};

extern "C" {
extern JUTVideo* lbl_8053A980; /* JUTVideo::sManager */
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkStruct_8050DB0C lbl_8050DB0C;
extern UnkStruct_8050EC80 lbl_8050EC80; /* the save data */

void fn_8009D340(J2DScreen* self, f32 x, f32 y, const J2DOrthoGraph* grafContext); /* J2DScreen::draw */
void fn_8013B490(UnkStruct_8053AB10* self);
s32 fn_8022EA0C(s32 player); /* the player whose turn it is in this player's group */
s32 fn_802366CC(s32 player);
s32 fn_8023DE58(s32 player);    /* the player's layer */
Vec3f* fn_8023E724(s32 player); /* the player's position */
void fn_8030C5F0(UnkCamera* self, const Vec3f* pos, u8 useScissor, u8 normalized, Vec3f* out);
void fn_8044148C(void* self);
}

static inline bool isActive(const UnkStruct_8053AAF8* self) {
    return self->unk_0x4C == 0xB ? true : self->unk_0x88 == 2;
}

/* a screen position, scaled to size and relative to the center of the screen */
static inline f32 getCenteredPos(f32 pos, f32 size, int screenSize) {
    return -(screenSize / 2.0f - size * (pos / screenSize));
}

static inline f32 getScreenX(const Vec3f& pos, f32 width) {
    return getCenteredPos(pos.x, width, lbl_8053A980->getFbWidth());
}

static inline f32 getScreenY(const Vec3f& pos, f32 height) {
    return lbl_8050DB0C.unk_0x4E + getCenteredPos(pos.y, height, lbl_8053A980->getEfbHeight());
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80425F6C(UnkStruct_80425F6C* self) {
    Vec3f screenPos;
    f32 zoom = lbl_8053AB10->unk_0x24->mZoom;
    f32 scale = lbl_8050DB0C.unk_0x40;
    f32 width = scale * (lbl_8053A980->getFbWidth() / zoom);
    f32 height = scale * (lbl_8053A980->getEfbHeight() / zoom);

    for (s32 i = 0; i < 4; i++) {
        if ((lbl_8053AAF8->unk_0x82 & (u8)(1 << i)) && fn_8023DE58(fn_8022EA0C(i)) < 8) {
            if (self->unk_0x1E8[i] > 0 && lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].unk_0x75) {
                fn_8030C5F0(lbl_8053AB10->unk_0x24, fn_8023E724(fn_8022EA0C(i)), 0, 0, &screenPos);
                f32 x = -(lbl_8053A980->getFbWidth() / 2.0f - width * (screenPos.x / lbl_8053A980->getFbWidth()));
                f32 y = lbl_8050DB0C.unk_0x4E + getCenteredPos(screenPos.y, height, lbl_8053A980->getEfbHeight());
                self->mGraph->setOrtho(0.0f, 0.0f, width, height, -10000.0f, 10000.0f);
                self->mGraph->setPort();
                fn_8009D340(self->unk_0x008[i], x, y, self->mGraph);
                self->unk_0x208[i] = 0;
            } else if (!isActive(lbl_8053AAF8) && fn_802366CC(fn_8022EA0C(i)) > 0 && fn_802366CC(fn_8022EA0C(i)) < 300) {
                fn_8030C5F0(lbl_8053AB10->unk_0x24, fn_8023E724(fn_8022EA0C(i)), 0, 0, &screenPos);
                f32 x = -(lbl_8053A980->getFbWidth() / 2.0f - width * (screenPos.x / lbl_8053A980->getFbWidth()));
                f32 y = lbl_8050DB0C.unk_0x4E + getCenteredPos(screenPos.y, height, lbl_8053A980->getEfbHeight());
                self->mGraph->setOrtho(0.0f, 0.0f, width, height, -10000.0f, 10000.0f);
                self->mGraph->setPort();
                fn_8009D340(self->unk_0x02C[i], x, y, self->mGraph);
            }
        }
    }

    fn_8013B490(lbl_8053AB10);
    fn_8009D340(self->unk_0x004, 0.0f, 0.0f, lbl_8053AB10->unk_0x10);
    fn_8044148C(self->unk_0x0F0);
}
#pragma cplusplus reset
