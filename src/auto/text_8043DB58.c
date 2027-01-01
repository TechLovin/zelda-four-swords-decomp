// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

#pragma cplusplus on
struct J2DPane {
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void move(f32 x, f32 y);
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void setAlpha(u8 alpha);
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual J2DPane* search(u64 tag);
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual void unkVirtual_0x50();
    /* 0x54 */ virtual void unkVirtual_0x54();
    /* 0x58 */ virtual void unkVirtual_0x58();
    /* 0x5C */ virtual void unkVirtual_0x5C();
    /* 0x60 */ virtual void unkVirtual_0x60();
    /* 0x64 */ virtual void unkVirtual_0x64();
    /* 0x68 */ virtual void unkVirtual_0x68();
    /* 0x6C */ virtual void unkVirtual_0x6C();
    /* 0x70 */ virtual void unkVirtual_0x70();
    /* 0x74 */ virtual void unkVirtual_0x74();
    /* 0x78 */ virtual void unkVirtual_0x78();
    /* 0x7C */ virtual void unkVirtual_0x7C();
    /* 0x80 */ virtual void unkVirtual_0x80();
    /* 0x84 */ virtual void unkVirtual_0x84();
    /* 0x88 */ virtual void unkVirtual_0x88();
    /* 0x8C */ virtual void unkVirtual_0x8C();
    /* 0x90 */ virtual void unkVirtual_0x90();
};

struct J2DPicture : public J2DPane {
    /* 0x94 */ virtual void unkVirtual_0x94();
    /* 0x98 */ virtual void unkVirtual_0x98();
    /* 0x9C */ virtual void unkVirtual_0x9C();
    /* 0xA0 */ virtual void unkVirtual_0xA0();
    /* 0xA4 */ virtual void unkVirtual_0xA4();
    /* 0xA8 */ virtual void unkVirtual_0xA8();
    /* 0xAC */ virtual void unkVirtual_0xAC();
    /* 0xB0 */ virtual void unkVirtual_0xB0();
    /* 0xB4 */ virtual void unkVirtual_0xB4();
    /* 0xB8 */ virtual void unkVirtual_0xB8();
    /* 0xBC */ virtual void unkVirtual_0xBC();
    /* 0xC0 */ virtual void unkVirtual_0xC0();
    /* 0xC4 */ virtual void unkVirtual_0xC4();
    /* 0xC8 */ virtual void unkVirtual_0xC8();
    /* 0xCC */ virtual void unkVirtual_0xCC();
    /* 0xD0 */ virtual void unkVirtual_0xD0();
    /* 0xD4 */ virtual void unkVirtual_0xD4();
    /* 0xD8 */ virtual void unkVirtual_0xD8();
    /* 0xDC */ virtual void unkVirtual_0xDC();
    /* 0xE0 */ virtual void unkVirtual_0xE0();
    /* 0xE4 */ virtual void draw(f32 x, f32 y, bool mirrorX, bool mirrorY, bool rotate90);
    /* 0xE8 */ virtual void unkVirtual_0xE8();
    /* 0xEC */ virtual void draw(f32 x, f32 y, f32 width, f32 height, bool mirrorX, bool mirrorY, bool rotate90);
};
#pragma cplusplus reset

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ void* unk_0x10; /* J2DGrafContext */
    /* 0x14 */ u8 unk_0x14[0x10];
    /* 0x24 */ void* unk_0x24;
} UnkStruct_8053AB10;

/* JGeometry::TBox2<f32> */
typedef struct TBox2 {
    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
} TBox2;

/* a pane and the position it started at */
typedef struct UnkMenuPane {
    /* 0x0 */ u8 unk_0x0[0x4];
    /* 0x4 */ struct J2DPane* mPane;
    /* 0x8 */ f32 mInitPosX;
    /* 0xC */ f32 mInitPosY;
} UnkMenuPane;

typedef struct UnkClass_8053AED0 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ struct J2DPane* mScreen;
    /* 0x010 */ struct J2DPicture* unk_0x10;
    /* 0x014 */ struct J2DPicture* unk_0x14;
    /* 0x018 */ struct J2DPicture* unk_0x18;
    /* 0x01C */ struct J2DPicture* unk_0x1C;
    /* 0x020 */ struct J2DPicture* unk_0x20;
    /* 0x024 */ struct J2DPicture* unk_0x24;
    /* 0x028 */ u8 unk_0x028[0x18];
    /* 0x040 */ UnkMenuPane* unk_0x40;
    /* 0x044 */ u8 unk_0x044[0x20];
    /* 0x064 */ UnkMenuPane* unk_0x64;
    /* 0x068 */ u8 unk_0x068[0x74];
    /* 0x0DC */ u8 unk_0xDC; /* covered corners, one bit each */
    /* 0x0DD */ u8 unk_0xDD;
    /* 0x0DE */ u8 unk_0x0DE[0x2];
    /* 0x0E0 */ s32 unk_0xE0;
    /* 0x0E4 */ s32 unk_0xE4;
    /* 0x0E8 */ u8 unk_0x0E8[0x23];
    /* 0x10B */ u8 unk_0x10B;
    /* 0x10C */ u8 unk_0x10C;
    /* 0x10D */ u8 unk_0x10D[0x3];
    /* 0x110 */ f32 unk_0x110;
    /* 0x114 */ f32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0xA8];
    /* 0x1C0 */ f32 unk_0x1C0; /* rectangle unk_0x10 is drawn in: x, y, width, height */
    /* 0x1C4 */ f32 unk_0x1C4;
    /* 0x1C8 */ f32 unk_0x1C8;
    /* 0x1CC */ f32 unk_0x1CC;
    /* 0x1D0 */ u8 unk_0x1D0[0x84];
    /* 0x254 */ u8 unk_0x254; /* draw unk_0x10 this frame */
    /* 0x255 */ u8 unk_0x255;
    /* 0x256 */ u8 unk_0x256; /* picture to draw, 0xFF for none */
    /* 0x257 */ u8 unk_0x257;
    /* 0x258 */ u8 unk_0x258[0x38];
    /* 0x290 */ void* unk_0x290;
    /* 0x294 */ void* unk_0x294;
    /* 0x298 */ void* unk_0x298;
    /* 0x29C */ void* unk_0x29C;
    /* 0x2A0 */ void* unk_0x2A0;
    /* 0x2A4 */ void* unk_0x2A4;
    /* 0x2A8 */ void* unk_0x2A8;
    /* 0x2AC */ void* unk_0x2AC;
    /* 0x2B0 */ void* unk_0x2B0;
    /* 0x2B4 */ void* unk_0x2B4;
    /* 0x2B8 */ void* unk_0x2B8;
    /* 0x2BC */ void* unk_0x2BC;
} UnkClass_8053AED0;

/* table of s16 settings (delays, durations, offsets) read by many menu files */
typedef struct UnkStruct_8050DB0C {
    /* 0x000 */ u8 unk_0x000[0x2A2];
    /* 0x2A2 */ s16 unk_0x2A2;
    /* 0x2A4 */ s16 unk_0x2A4;
    /* 0x2A6 */ u8 unk_0x2A6[0x6A];
} UnkStruct_8050DB0C; // size 0x310

extern UnkStruct_8050DB0C lbl_8050DB0C;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkClass_8053AED0* lbl_8053AED0; /* global instance */
extern void* lbl_8053AEF0;

void fn_8009D340(struct J2DPane* self, f32 x, f32 y, const void* grafContext); /* J2DScreen::draw */
void fn_8041F720(void* self);
void fn_80425F6C(void* self);
void fn_8043A638(UnkClass_8053AED0* self);
void fn_8043ACE4(UnkClass_8053AED0* self);
void fn_8043BB84(UnkClass_8053AED0* self);
void fn_804435E4(void* self);
void fn_80445CDC(void* self);
void fn_80446D68(void* self);
void fn_80447958(void* self);
void fn_804482EC(void* self);
void fn_80449070(void* self);
void fn_8044A024(void* self);
void fn_8044AF90(void* self);
void fn_8044C14C(void* self);
void fn_804556A4(void* self);
void fn_8030C5F0(void* self, const Vec3f* pos, u8 arg2, u8 arg3, Vec3f* out);
void fn_8041FC2C(void* self);
void fn_804263A8(void* self);
void fn_80443688(void* self);
void fn_80445D24(void* self);
void fn_80446DB0(void* self);
void fn_804479A0(void* self);
void fn_80448334(void* self);
void fn_804490B8(void* self);
void fn_8044A06C(void* self);
void fn_8044AFD8(void* self);
void fn_8043DF8C(UnkClass_8053AED0* self, f32 x, f32 y);
void fn_8043E7CC(UnkClass_8053AED0* self, const Vec3f* pos);
void fn_80440928(f32 x, f32 y);
TBox2* fn_80095FB4(struct J2DPane* self); /* J2DPane::getGlbBounds */

static inline f64 fabs(f64 x) {
    return __fabs(x);
}

static inline f32 fabsf(f32 x) {
    return (f32)fabs((f64)x);
}

static inline f32 maxf(f32 a, f32 b) {
    return a >= b ? a : b;
}

static inline f32 UnkMenuPane_getPosY(UnkMenuPane* self) {
    return fn_80095FB4(self->mPane)->y0;
}

static inline f32 UnkMenuPane_getInitPosY(UnkMenuPane* self) {
    return self->mInitPosY;
}

/* how far the upper boxes have slid, same as fn_8043D514 */
static inline f32 UnkClass_8053AED0_getTopOffset(UnkClass_8053AED0* self) {
    f32 offset = 0.0f;

    if (self->unk_0x10B && self->unk_0x10C == 1) {
        TBox2* bounds = fn_80095FB4(self->unk_0x64->mPane);
        offset = -66.0f * (-87.0f - (bounds->y0 - 13.0f)) / 100.0f;
    }
    return offset;
}

/* how far the lower boxes have slid, same as fn_8043D57C */
static inline f32 UnkClass_8053AED0_getBottomOffset(UnkClass_8053AED0* self) {
    f32 offset = 0.0f;

    if (self->unk_0x10B && self->unk_0x10C == 0) {
        f32 moved = UnkMenuPane_getPosY(self->unk_0x40) - UnkMenuPane_getInitPosY(self->unk_0x40);
        offset = -66.0f * (100.0f - moved) / 100.0f;
    }
    return offset;
}

void fn_8013B490(UnkStruct_8053AB10* self);
#pragma cplusplus on
extern "C" void fn_8043DB58(UnkClass_8053AED0* self) {
    fn_8013B490(lbl_8053AB10);
    if (self->unk_0x256 != 0xFF) {
        switch (self->unk_0x256) {
            case 0:
                self->unk_0x14->draw(179.5f, 173.0f, false, false, false);
                break;
            case 1:
                self->unk_0x18->draw(179.5f, 173.0f, false, false, false);
                break;
            case 2:
                self->unk_0x1C->draw(179.5f, 173.0f, false, false, false);
                break;
            case 3:
                self->unk_0x20->draw(179.5f, 173.0f, false, false, false);
                break;
            case 4:
                self->unk_0x24->draw(179.5f, 173.0f, false, false, false);
                break;
        }
    }
}

#pragma cplusplus on
extern "C" void fn_8043DC98(UnkClass_8053AED0* self) {
    if (lbl_8053AAF8->unk_0x7F != 0) {
        fn_8041F720(self->unk_0x290);
        if (self->unk_0x2B0 != NULL) {
            fn_8044A024(self->unk_0x2B0);
        }
        if (self->unk_0x29C != NULL) {
            fn_80445CDC(self->unk_0x29C);
        }
        if (self->unk_0x2A8 != NULL) {
            fn_804482EC(self->unk_0x2A8);
        }
        if (self->unk_0x2B4 != NULL) {
            fn_8044AF90(self->unk_0x2B4);
        }
        if (self->unk_0x2AC != NULL) {
            fn_80449070(self->unk_0x2AC);
        }
        if (self->unk_0x2A4 != NULL) {
            fn_80447958(self->unk_0x2A4);
        }
        if (self->unk_0x2A0 != NULL) {
            fn_80446D68(self->unk_0x2A0);
        }
        if (self->unk_0x2B8 != NULL) {
            fn_8044C14C(self->unk_0x2B8);
        }
    } else {
        fn_80425F6C(self->unk_0x294);
    }
    if (self->unk_0x2BC != NULL) {
        fn_804556A4(self->unk_0x2BC);
    }
    lbl_8053AED0->unk_0xDC &= ~1;
    lbl_8053AED0->unk_0xDC &= ~2;
    lbl_8053AED0->unk_0xDC &= ~4;
    lbl_8053AED0->unk_0xDC &= ~8;
    lbl_8053AED0->unk_0xDC &= ~1;
    lbl_8053AED0->unk_0xDC &= ~2;
    lbl_8053AED0->unk_0xDC &= ~4;
    lbl_8053AED0->unk_0xDC &= ~8;
    fn_8013B490(lbl_8053AB10);
    fn_8043BB84(self);
    fn_8043ACE4(self);
    fn_8043A638(self);
    if (self->unk_0x10 != NULL && self->unk_0x254 != 0) {
        self->unk_0x10->draw(self->unk_0x1C0, self->unk_0x1C4, self->unk_0x1C8, self->unk_0x1CC, false, false, false);
        self->unk_0x254 = 0;
    }
    if (self->unk_0x298 != NULL) {
        fn_804435E4(lbl_8053AEF0);
    }
    if (self->unk_0x257 != 0) {
        fn_8013B490(lbl_8053AB10);
        self->mScreen->search(0x4E646174613035ULL /* 'Ndata05' */)
            ->move(self->unk_0x110 + lbl_8050DB0C.unk_0x2A2, self->unk_0x114 + lbl_8050DB0C.unk_0x2A4);
        fn_8009D340(self->mScreen, 0.0f, 0.0f, lbl_8053AB10->unk_0x10);
    }
}
#pragma cplusplus reset

#pragma cplusplus reset

u8 fn_8043DF24(f32 centerX, f32 centerY, f32 x, f32 y, f32 margin) {
    f32 left = centerX - 94.0f - margin;
    f32 top = centerY - 61.5f - margin;
    f32 right = margin + (94.0f + centerX);
    f32 bottom = margin + (61.5f + centerY);

    if (x >= left && x <= right && y >= top && y <= bottom) {
        return 0;
    }
    return 1;
}

void fn_8043DF8C(UnkClass_8053AED0* self, f32 x, f32 y) {
    Vec3f originScreen;
    Vec3f edgeScreen;
    Vec3f origin;
    Vec3f edge;
    f32 margin;

    /* 16 units in the world, in pixels */
    origin.x = 0.0f;
    origin.y = 0.0f;
    origin.z = 0.0f;
    fn_8030C5F0(lbl_8053AB10->unk_0x24, &origin, 0, 0, &originScreen);
    edge.x = 16.0f;
    edge.y = 0.0f;
    edge.z = 0.0f;
    fn_8030C5F0(lbl_8053AB10->unk_0x24, &edge, 0, 0, &edgeScreen);
    margin = edgeScreen.x - originScreen.x;

    if (!fn_8043DF24(93.0f, 61.5f + UnkClass_8053AED0_getTopOffset(lbl_8053AED0), x, y, margin)) {
        lbl_8053AED0->unk_0xDC |= 1;
    }
    if (!fn_8043DF24(514.0f, 61.5f + UnkClass_8053AED0_getTopOffset(lbl_8053AED0), x, y, margin)) {
        lbl_8053AED0->unk_0xDC |= 2;
    }
    if (!fn_8043DF24(93.0f, 407.5f + UnkClass_8053AED0_getBottomOffset(lbl_8053AED0), x, y, margin)) {
        lbl_8053AED0->unk_0xDC |= 4;
    }
    if (!fn_8043DF24(514.0f, 407.5f + UnkClass_8053AED0_getBottomOffset(lbl_8053AED0), x, y, margin)) {
        lbl_8053AED0->unk_0xDC |= 8;
    }
}

void fn_8043E398(UnkClass_8053AED0* self, const Vec3f* pos1, const Vec3f* pos2) {
    Vec3f screenPos1;
    Vec3f screenPos2;
    f32 margin;
    f32 x;
    f32 y;

    fn_8030C5F0(lbl_8053AB10->unk_0x24, pos1, 0, 0, &screenPos1);
    fn_8030C5F0(lbl_8053AB10->unk_0x24, pos2, 0, 0, &screenPos2);
    margin = maxf(fabsf(screenPos2.x - screenPos1.x), fabsf(screenPos2.y - screenPos1.y));
    x = (screenPos1.x + screenPos2.x) / 2.0f;
    y = (screenPos1.y + screenPos2.y) / 2.0f;

    if (!fn_8043DF24(93.0f, 61.5f + UnkClass_8053AED0_getTopOffset(lbl_8053AED0), x, y, margin)) {
        lbl_8053AED0->unk_0xDC |= 1;
    }
    if (!fn_8043DF24(514.0f, 61.5f + UnkClass_8053AED0_getTopOffset(lbl_8053AED0), x, y, margin)) {
        lbl_8053AED0->unk_0xDC |= 2;
    }
    if (!fn_8043DF24(93.0f, 407.5f + UnkClass_8053AED0_getBottomOffset(lbl_8053AED0), x, y, margin)) {
        lbl_8053AED0->unk_0xDC |= 4;
    }
    if (!fn_8043DF24(514.0f, 407.5f + UnkClass_8053AED0_getBottomOffset(lbl_8053AED0), x, y, margin)) {
        lbl_8053AED0->unk_0xDC |= 8;
    }
}

void fn_8043E7CC(UnkClass_8053AED0* self, const Vec3f* pos) {
    Vec3f screenPos;

    fn_8030C5F0(lbl_8053AB10->unk_0x24, pos, 0, 0, &screenPos);
    fn_80440928(screenPos.x, screenPos.y);
}

void fn_8043EDE8(UnkClass_8053AED0* self, s32 arg1) {
    self->unk_0xE0 = arg1;
    self->unk_0xE4 = 30;
}

void fn_8043EDF8(UnkClass_8053AED0* self) {
    self->unk_0xDD = 0;
    self->unk_0xDC = 0;
    self->unk_0x255 = 0;
    if (lbl_8053AAF8->unk_0x7F != 0) {
        fn_8041FC2C(self->unk_0x290);
        if (self->unk_0x2B0 != NULL) {
            fn_8044A06C(self->unk_0x2B0);
        }
        if (self->unk_0x29C != NULL) {
            fn_80445D24(self->unk_0x29C);
        }
        if (self->unk_0x2A8 != NULL) {
            fn_80448334(self->unk_0x2A8);
        }
        if (self->unk_0x2B4 != NULL) {
            fn_8044AFD8(self->unk_0x2B4);
        }
        if (self->unk_0x2AC != NULL) {
            fn_804490B8(self->unk_0x2AC);
        }
        if (self->unk_0x2A4 != NULL) {
            fn_804479A0(self->unk_0x2A4);
        }
        if (self->unk_0x2A0 != NULL) {
            fn_80446DB0(self->unk_0x2A0);
        }
    } else {
        fn_804263A8(self->unk_0x294);
    }
    if (self->unk_0x298 != NULL) {
        fn_80443688(lbl_8053AEF0);
    }
}

void fn_804408F0(const Vec3f* pos) {
    Vec3f copy;

    Vec3f_copy(&copy, pos);
    fn_8043E7CC(lbl_8053AED0, &copy);
}

void fn_80440928(f32 x, f32 y) {
    fn_8043DF8C(lbl_8053AED0, x, y);
}
