// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

/* The original is C++: these are virtual calls, which C function pointers don't reproduce. */
#pragma cplusplus on

/* Class, slot and member names follow JSystem (inferred) */
class J2DPane {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void move(f32 x, f32 y);
    /* 0x14 */ virtual void add(f32 x, f32 y);
    /* 0x18 */ virtual void resize(f32 width, f32 height);
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void setAlpha(u8 alpha);

    u8 getAlpha() const { return mAlpha; }

    /* 0x04 */ u8 unk_0x04[0xB2 - 0x4];
    /* 0xB2 */ u8 mAlpha;
};

/* table of s16 settings (delays, durations, offsets) read by many menu files */
struct UnkStruct_8050DB0C {
    /* 0x000 */ u8 unk_0x000[0x286];
    /* 0x286 */ s16 unk_0x286; /* frames before the pane is stretched */
    /* 0x288 */ s16 unk_0x288; /* frames of each step */
    /* 0x28A */ s16 unk_0x28A;
    /* 0x28C */ s16 unk_0x28C;
    /* 0x28E */ s16 unk_0x28E;
};

struct UnkStruct_80395480 {
    u8 getAlpha() const { return mAlpha; }

    /* 0x000 */ u8 unk_0x000[0x108];
    /* 0x108 */ f32 mPosX;
    /* 0x10C */ f32 mPosY;
    /* 0x110 */ f32 mWidth;
    /* 0x114 */ f32 mHeight;
    /* 0x118 */ u8 unk_0x118[0x194 - 0x118];
    /* 0x194 */ s16 mTimer;
    /* 0x196 */ u8 unk_0x196[0x1A4 - 0x196];
    /* 0x1A4 */ u8 mAlpha;
};

extern "C" {
extern UnkStruct_8050DB0C lbl_8050DB0C;
extern const f32 lbl_80475DA0[5]; /* x scales: 1.0f, 1.3f, 0.8f, 1.2f, 1.0f */
extern const f32 lbl_80475DB4[5]; /* y scales */
extern const f32 lbl_805431E4;    /* 0.5f */
extern const f32 lbl_8054321C;    /* 1.0f */
extern const f32 lbl_80543230;    /* 10.0f */
}

static inline f32 getSquaredRatio(s32 frame, s32 duration) {
    f32 time = frame;
    f32 total = duration;

    return (time * time) / (total * total);
}

static inline f32 lerp(f32 start, f32 end, f32 ratio) {
    return ratio * (end - start) + start;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80395480(UnkStruct_80395480* self, J2DPane* pane) {
    s32 frame0 = lbl_8050DB0C.unk_0x286;
    s32 frame1 = frame0 + lbl_8050DB0C.unk_0x288;
    s32 frame2 = frame1 + lbl_8050DB0C.unk_0x28A;
    s32 frame3 = frame2 + lbl_8050DB0C.unk_0x28C;
    s32 frame4 = frame3 + lbl_8050DB0C.unk_0x28E;

    self->mTimer++;

    if (pane->mAlpha < self->mAlpha) {
        if (self->mTimer == 10) {
            self->mTimer = 0;
            pane->setAlpha(self->mAlpha);
        } else {
            u8 alpha = self->mAlpha;
            f32 ratio = self->mTimer / lbl_80543230;
            pane->setAlpha(alpha * ratio);
        }
    } else {
        f32 scaleX;
        f32 scaleY;

        if (self->mTimer <= frame0) {
            scaleY = scaleX = lbl_8054321C;
        } else if (self->mTimer <= frame1) {
            f32 ratio = getSquaredRatio(self->mTimer - frame0, frame1 - frame0);
            scaleX = ratio * (lbl_80475DA0[1] - lbl_80475DA0[0]) + lbl_80475DA0[0];
            scaleY = ratio * (lbl_80475DB4[1] - lbl_80475DB4[0]) + lbl_80475DB4[0];
        } else if (self->mTimer <= frame2) {
            f32 ratio = getSquaredRatio(self->mTimer - frame1, frame2 - frame1);
            scaleX = ratio * (lbl_80475DA0[2] - lbl_80475DA0[1]) + lbl_80475DA0[1];
            scaleY = ratio * (lbl_80475DB4[2] - lbl_80475DB4[1]) + lbl_80475DB4[1];
        } else if (self->mTimer <= frame3) {
            f32 ratio = getSquaredRatio(self->mTimer - frame2, frame3 - frame2);
            scaleX = ratio * (lbl_80475DA0[3] - lbl_80475DA0[2]) + lbl_80475DA0[2];
            scaleY = ratio * (lbl_80475DB4[3] - lbl_80475DB4[2]) + lbl_80475DB4[2];
        } else if (self->mTimer <= frame4) {
            f32 ratio = getSquaredRatio(self->mTimer - frame3, frame4 - frame3);
            scaleX = ratio * (lbl_80475DA0[4] - lbl_80475DA0[3]) + lbl_80475DA0[3];
            scaleY = ratio * (lbl_80475DB4[4] - lbl_80475DB4[3]) + lbl_80475DB4[3];
        } else {
            scaleY = scaleX = lbl_8054321C;
            self->mTimer = 0;
        }

        f32 width = scaleX * self->mWidth;
        f32 height = scaleY * self->mHeight;
        pane->resize(width, height);
        pane->move(self->mPosX + self->mWidth * lbl_805431E4 - width * lbl_805431E4,
                   self->mPosY + self->mHeight - height);
    }
}
#pragma cplusplus reset
