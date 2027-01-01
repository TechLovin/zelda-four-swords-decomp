// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

// JGeometry::TBox2<f32>
struct TBox2 {
    f32 getWidth() const { return x1 - x0; }
    f32 getHeight() const { return y1 - y0; }

    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
}; // size 0x10

class J2DPane {
public:
    /* 0x08 */ virtual ~J2DPane();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual J2DPane* search(u64 tag);

    f32 getWidth() const { return mBounds.getWidth(); }
    f32 getHeight() const { return mBounds.getHeight(); }

    /* 0x04 */ u8 unk_0x04[0x20 - 0x4];
    /* 0x20 */ TBox2 mBounds;
    /* 0x30 */ TBox2 mGlobalBounds;
};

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

class UnkObjectBase_803E9A20 {
public:
    /* 0x0 */ u8 unk_0x0[0x8];

    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14(const u32& soundId); // starts a sound
};

class UnkObject_803E9A20 : public UnkObjectBase_803E9A20 {
public:
    /* 0x0C */ u8 unk_0x0C[0x44 - 0xC];
    /* 0x44 */ u8 unk_0x44;
    /* 0x45 */ u8 unk_0x45;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x82];
    /* 0x82 */ u8 unk_0x82; // one bit per player, then four more bits, one per player
};

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x23C];
    /* 0x23C */ u8 unk_0x23C; // last selected player count - 1
};

struct UnkSelectWindow;

/* Same object as in text_803ED604.c, twin of the one in text_803F8AE4.c */
class UnkClass_803ED604 {
public:
    typedef void (UnkClass_803ED604::*StateFunc)();

    /* 0x000 */ u8 unk_0x000[0x8];
    /* 0x008 */ J2DPane* mScreen;
    /* 0x00C */ u8 unk_0x00C[0x7C - 0xC];
    /* 0x07C */ UnkObject_803E9A20* unk_0x07C[4]; // per player
    /* 0x08C */ Vec3f unk_0x08C;                  // position of the sounds
    /* 0x098 */ u8 unk_0x098[0x1B8 - 0x98];
    /* 0x1B8 */ s32 mCursor;
    /* 0x1BC */ s32 unk_0x1BC;    // selected player count - 1
    /* 0x1C0 */ s32 unk_0x1C0[4]; // per player
    /* 0x1D0 */ s32 mControllerCount;
    /* 0x1D4 */ s32 mState;
    /* 0x1D8 */ s32 unk_0x1D8; // previous state
    /* 0x1DC */ s32 unk_0x1DC;
    /* 0x1E0 */ s32 unk_0x1E0; // frame counter, wraps at 60
    /* 0x1E4 */ u8 unk_0x1E4[0x1F0 - 0x1E4];
    /* 0x1F0 */ s32 unk_0x1F0[4]; // per player
    /* 0x200 */ s32 unk_0x200[4]; // per player
    /* 0x210 */ s32 unk_0x210[4]; // per player
    /* 0x220 */ s32 unk_0x220[4]; // per player: frame counter, loops from 130 to 100
    /* 0x230 */ u8 unk_0x230[0x254 - 0x230];
    /* 0x254 */ s16 unk_0x254; // frames since the selection moved
    /* 0x256 */ u8 unk_0x256[0x25C - 0x256];
    /* 0x25C */ s16 unk_0x25C; // frame counter, wraps at 100
    /* 0x25E */ s16 unk_0x25E; // frame counter, wraps at 100
    /* 0x260 */ u8 unk_0x260[0x26C - 0x260];
    /* 0x26C */ u8 unk_0x26C; // state of the select window
};

extern "C" {
extern const u64 lbl_80478190[]; // pane tags, one per player
extern UnkClass_803ED604::StateFunc lbl_804B0754[];
extern UnkStruct_80529DEC lbl_80529DEC;
extern JUTVideo* lbl_8053A980; // JUTVideo::sManager
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AD30;
extern UnkSelectWindow* lbl_8053AEC0;
extern void* lbl_8053AF80;
extern const f32 lbl_80543658;
extern const f32 lbl_80543660;
extern const f32 lbl_80543664;
extern const f32 lbl_80543668;
extern const f32 lbl_805436D8;
extern const f32 lbl_805436DC;
extern const f32 lbl_80543700;
extern const f32 lbl_80543704;

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
u32 fn_80309C4C(void* self, u32 mask, s32 playerCount);
s32 fn_8040336C(s32 index);
s32 fn_804033D4(s32 index);
s32 fn_80403414(s32 index);
void fn_80431A9C(UnkSelectWindow* self, s32 arg1, u8 arg2, s32 arg3);
void fn_80458880(void* self, u32 arg1, s8 arg2);
}

static inline void Vec3f_set(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

static inline void getEffectPos(Vec3f* dst, const UnkClass_803ED604* self) {
    Vec3f_set(dst, lbl_80543704 + self->unk_0x08C.x, self->unk_0x08C.y - lbl_80543700, self->unk_0x08C.z);
}

static inline void playSound(UnkObject_803E9A20* object, u32 soundId) {
    object->unkVirtual_0x14(soundId);
}

extern "C" void fn_803E9EE8(UnkClass_803ED604* self) {
    s32 i;

    if (self->unk_0x26C == 0xFF) {
        if (self->unk_0x1BC == 0) {
            fn_80431A9C(lbl_8053AEC0, 0xA9, self->unk_0x1BC + 1, 0);
        } else {
            fn_80431A9C(lbl_8053AEC0, 0xC4, self->unk_0x1BC + 1, 0);
        }
        self->unk_0x26C = 0;
        self->unk_0x1D8 = self->mState;
        self->mState = 8;
    } else if (fn_80309C4C(lbl_8053AD30, 0x1100, lbl_80529DEC.unk_0x23C + 1)) {
        if (self->mControllerCount == self->unk_0x1BC + 1) {
            self->mCursor = 0;
            for (i = 0; i < 4; i++) {
                self->unk_0x1F0[i] = fn_80403414(i);
                self->unk_0x200[i] = fn_804033D4(i);
                self->unk_0x210[i] = fn_8040336C(i);
                self->unk_0x1C0[i] = 0;
            }
            self->unk_0x254 = 0;
            self->unk_0x1D8 = self->mState;
            self->mState = 6;
        } else {
            if (self->unk_0x1BC == 0) {
                fn_80431A9C(lbl_8053AEC0, 0xA9, self->unk_0x1BC + 1, 0);
            } else {
                fn_80431A9C(lbl_8053AEC0, 0xC4, self->unk_0x1BC + 1, 0);
            }
            self->unk_0x26C = 0;
            self->unk_0x1D8 = self->mState;
            self->mState = 8;
        }
        fn_80458880(lbl_8053AF80, 0xB, -1);
    } else if (fn_80309C4C(lbl_8053AD30, 0x200, lbl_80529DEC.unk_0x23C + 1)) {
        (self->*lbl_804B0754[2])();
        fn_80458880(lbl_8053AF80, 0xC, -1);
    }

    self->unk_0x1E0++;
    if (self->unk_0x1E0 >= 60) {
        self->unk_0x1E0 = 0;
    }
    self->unk_0x25E++;
    if (self->unk_0x25E >= 100) {
        self->unk_0x25E = 0;
    }
    self->unk_0x25C++;
    if (self->unk_0x25C >= 100) {
        self->unk_0x25C = 0;
    }

    for (i = 0; i < 4; i++) {
        if (lbl_8053AAF8->unk_0x82 & (u8)(1 << (i + 4))) {
            self->unk_0x220[i]++;
            if (self->unk_0x220[i] >= 130) {
                self->unk_0x220[i] = 100;
            }
            if (self->unk_0x220[i] == 11) {
                self->unk_0x07C[i]->unk_0x44 = 0;
                self->unk_0x07C[i]->unk_0x45 = 0;
                playSound(self->unk_0x07C[i], 0x10001);
            } else if (self->unk_0x220[i] == 36) {
                Vec3f pos1;
                Vec3f pos2;
                J2DPane* pane;

                f32 width = self->mScreen->search(lbl_80478190[i])->getWidth();
                pane = self->mScreen->search(lbl_80478190[i]);
                self->unk_0x08C.x = lbl_805436D8 * (width * lbl_80543658 + pane->mGlobalBounds.x0) / lbl_8053A980->getFbWidth();
                f32 height = self->mScreen->search(lbl_80478190[i])->getHeight();
                pane = self->mScreen->search(lbl_80478190[i]);
                self->unk_0x08C.y =
                    lbl_805436DC * (lbl_80543660 + (height * lbl_80543658 + pane->mGlobalBounds.y0)) / lbl_8053A980->getEfbHeight();
                self->unk_0x08C.z = lbl_80543664;
                self->unk_0x07C[i]->unk_0x44 = 0;
                self->unk_0x07C[i]->unk_0x45 = 0;
                playSound(self->unk_0x07C[i], 0x2000E);
                getEffectPos(&pos1, self);
                fn_8013CC50(0, &pos1, 0xCB, 1, 0, NULL, NULL, 1, lbl_80543668);
                getEffectPos(&pos2, self);
                fn_8013CC50(0, &pos2, 0xCC, 1, 0, NULL, NULL, 1, lbl_80543668);
            }
        } else {
            self->unk_0x220[i] = 0;
        }
    }
}

#pragma exceptions reset
#pragma cplusplus reset
