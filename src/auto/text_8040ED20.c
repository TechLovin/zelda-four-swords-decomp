// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry; // size 0x8

/* table of s16 settings (delays, durations, offsets) read by many menu files */
typedef struct UnkStruct_8050DB0C {
    /* 0x000 */ u8 unk_0x000[0x2BC];
    /* 0x2BC */ s16 unk_0x2BC; // 1: the timer is held back
    /* 0x2BE */ s16 unk_0x2BE; // x offset
    /* 0x2C0 */ s16 unk_0x2C0; // y offset
    /* 0x2C2 */ s16 unk_0x2C2; // frame the vertical movement starts
    /* 0x2C4 */ s16 unk_0x2C4; // its duration
    /* 0x2C6 */ s16 unk_0x2C6; // frame the movement of 0x39C starts
    /* 0x2C8 */ s16 unk_0x2C8; // its duration
    /* 0x2CA */ s16 unk_0x2CA; // frames to wait after the movement
    /* 0x2CC */ s16 unk_0x2CC; // 1: start again at the end
    /* 0x2CE */ s16 unk_0x2CE; // frame the fade out starts
    /* 0x2D0 */ s16 unk_0x2D0; // its duration
} UnkStruct_8050DB0C;

#pragma cplusplus on
class JAISoundID {
public:
    JAISoundID(u32 id) { mId = id; }
    JAISoundID(const JAISoundID& other) { mId = other.mId; }

    /* 0x0 */ u32 mId;
}; // size 0x4

/* Same class as UnkSoundObject_8040E720 (text_8040E720.c) */
class UnkSoundObject_8040E720 {
public:
    /* 0x0 */ u8 pad_0x0[0x8];

    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void startSound(JAISoundID id);
};

/* Class, slot and member names follow JSystem (inferred) */
class J2DPane {
public:
    /* 0x08 */ virtual ~J2DPane();
    /* 0x0C */ virtual void unk_0x0C();
    /* 0x10 */ virtual void move(f32 x, f32 y);
    /* 0x14 */ virtual void unk_0x14();
    /* 0x18 */ virtual void unk_0x18();
    /* 0x1C */ virtual void unk_0x1C();
    /* 0x20 */ virtual void unk_0x20();
    /* 0x24 */ virtual void setAlpha(u8 alpha);
    /* 0x28 */ virtual void unk_0x28();
    /* 0x2C */ virtual void unk_0x2C();
    /* 0x30 */ virtual void unk_0x30();
    /* 0x34 */ virtual void unk_0x34();
    /* 0x38 */ virtual void unk_0x38();
    /* 0x3C */ virtual J2DPane* search(u64 tag);
};

/* A layout pane and its movement (see fn_80402E08). */
struct UnkPaneAnm {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ u8 unk_0x08[0x26 - 0x8];
    /* 0x26 */ s16 unk_0x26;
};

/* same object as in text_804049DC.c and text_8040F16C.c */
struct UnkStruct_8040B388 {
    /* 0x000 */ u8 unk_0x000[0x10];
    /* 0x010 */ J2DPane* mScreen;
    /* 0x014 */ u8 unk_0x014[0x128 - 0x14];
    /* 0x128 */ UnkPaneAnm* unk_0x128[32]; /* 4 per index */
    /* 0x1A8 */ UnkPaneAnm* unk_0x1A8[24]; /* 3 per index */
    /* 0x208 */ UnkPaneAnm* unk_0x208[8];  /* by index */
    /* 0x228 */ u8 unk_0x228[0x2C8 - 0x228];
    /* 0x2C8 */ UnkSoundObject_8040E720* mSoundObject;
    /* 0x2CC */ u8 unk_0x2CC[0x340 - 0x2CC];
    /* 0x340 */ s32 mIndex;
    /* 0x344 */ u8 unk_0x344[0x350 - 0x344];
    /* 0x350 */ s32 unk_0x350; /* state */
    /* 0x354 */ s32 unk_0x354;
    /* 0x358 */ s32 unk_0x358; /* frame counter */
    /* 0x35C */ u8 unk_0x35C[0x39C - 0x35C];
    /* 0x39C */ f32 unk_0x39C;
    /* 0x3A0 */ f32 unk_0x3A0;
    /* 0x3A4 */ f32 unk_0x3A4;
    /* 0x3A8 */ u8 unk_0x3A8[0x432 - 0x3A8];
    /* 0x432 */ s16 unk_0x432; /* animation timer */
    /* 0x434 */ s16 unk_0x434; /* sway angle of 0x3A0 */
    /* 0x436 */ s16 unk_0x436; /* sway angle of 0x3A4 */
    /* 0x438 */ u8 unk_0x438[0x641 - 0x438];
    /* 0x641 */ u8 unk_0x641; /* alpha */
    /* 0x642 */ u8 unk_0x642[0x657 - 0x642];
    /* 0x657 */ u8 unk_0x657;
    /* 0x658 */ u8 unk_0x658[0x665 - 0x658];
    /* 0x665 */ u8 unk_0x665; /* alpha */
};

extern "C" {
extern SinCosEntry lbl_8052EBC0[]; // JMath sin/cos table, 2048 entries
extern UnkStruct_8050DB0C lbl_8050DB0C;
extern const u64 lbl_8048C2F8[32][2]; /* pane tags, 4 pairs per index */
extern const f32 lbl_80543898;        /* 0.0f */
extern const f32 lbl_805438BC;        /* 1.0f */
extern const f32 lbl_805438DC;        /* 255.0f */
extern const f32 lbl_805438E8;        /* 5.0f */
extern const f32 lbl_805438FC;        /* 15.0f */
extern const f32 lbl_80543944;        /* -250.0f */

void fn_804023D0(UnkPaneAnm* self, J2DPane* pane, u8 alpha);
}

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 getRatio(s32 frame, s32 duration) {
    return (f32)frame / (f32)duration;
}

static inline f32 getSquaredRatio(s32 frame, s32 duration) {
    f32 ratio = getRatio(frame, duration);
    return ratio * ratio;
}

/* Quadratic ease-in */
static inline f32 easeIn(f32 distance, s32 frame, s32 duration) {
    f32 ratio = getRatio(frame, duration);
    return distance * ratio * ratio;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8040ED20(UnkStruct_8040B388* self) {
    self->unk_0x434 += 0x200;
    self->unk_0x436 += 0x400;
    self->unk_0x3A0 = lbl_805438FC * sinShort(self->unk_0x434) + lbl_8050DB0C.unk_0x2BE;
    self->unk_0x3A4 = lbl_805438E8 * sinShort(self->unk_0x436) + lbl_8050DB0C.unk_0x2C0;
    self->unk_0x665 = 255;

    if (lbl_8050DB0C.unk_0x2BC == 1 && self->unk_0x432 >= 6) {
        self->unk_0x432 -= 6;
    }

    if (self->unk_0x432 > lbl_8050DB0C.unk_0x2C2) {
        if (self->unk_0x432 == lbl_8050DB0C.unk_0x2C2 + 1) {
            self->mSoundObject->startSound(0x400E2);
        }
        /* Quadratic ease-in */
        f32 distance = lbl_80543944 *
                       ((f32)(self->unk_0x432 - lbl_8050DB0C.unk_0x2C2) / (f32)lbl_8050DB0C.unk_0x2C4) *
                       ((f32)(self->unk_0x432 - lbl_8050DB0C.unk_0x2C2) / (f32)lbl_8050DB0C.unk_0x2C4);
        self->unk_0x3A4 += distance;
        if (self->unk_0x3A4 <= lbl_80543944) {
            self->unk_0x3A4 += lbl_80543944;
        }
    } else {
        self->mSoundObject->startSound(0x400E3);
    }

    if (self->unk_0x432 > lbl_8050DB0C.unk_0x2CE) {
        if (self->unk_0x432 - lbl_8050DB0C.unk_0x2CE < lbl_8050DB0C.unk_0x2D0) {
            f32 square = ((f32)(self->unk_0x432 - lbl_8050DB0C.unk_0x2CE) / (f32)lbl_8050DB0C.unk_0x2D0) *
                         ((f32)(self->unk_0x432 - lbl_8050DB0C.unk_0x2CE) / (f32)lbl_8050DB0C.unk_0x2D0);
            self->unk_0x665 = lbl_805438DC * (lbl_805438BC - square);
        } else {
            self->unk_0x665 = 0;
        }
    }

    if (self->unk_0x432 > lbl_8050DB0C.unk_0x2C6) {
        self->unk_0x39C = lbl_80543944 *
                          ((f32)(self->unk_0x432 - lbl_8050DB0C.unk_0x2C6) / (f32)lbl_8050DB0C.unk_0x2C8) *
                          ((f32)(self->unk_0x432 - lbl_8050DB0C.unk_0x2C6) / (f32)lbl_8050DB0C.unk_0x2C8);
        if (self->unk_0x39C <= lbl_80543944) {
            if (lbl_8050DB0C.unk_0x2CC == 1) {
                self->unk_0x39C = lbl_80543898;
                self->unk_0x3A0 = lbl_80543898;
                self->unk_0x3A4 = lbl_80543898;
                self->unk_0x358 = 0;
                self->unk_0x432 = 0;
            } else {
                self->unk_0x39C = lbl_80543944;
                self->unk_0x657 = 1;
                for (int i = self->mIndex * 4; i < self->mIndex * 4 + 4; i++) {
                    self->unk_0x128[i]->unk_0x26 = 0;
                    self->unk_0x128[i]->mPane->setAlpha(0);
                    fn_804023D0(self->unk_0x128[i], self->mScreen->search(lbl_8048C2F8[i][1]), self->unk_0x641);
                }
                for (int i = self->mIndex * 3; i < self->mIndex * 3 + 3; i++) {
                    self->unk_0x1A8[i]->unk_0x26 = 0;
                    self->unk_0x1A8[i]->mPane->setAlpha(0);
                }
                self->unk_0x208[self->mIndex]->unk_0x26 = 0;
                self->unk_0x208[self->mIndex]->mPane->setAlpha(0);
                self->unk_0x350 = 0x13;
            }
        }
    }
}
#pragma cplusplus reset
