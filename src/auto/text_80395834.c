// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
/* Class, slot and member names follow JSystem (inferred) */
class J2DPane {
public:
    /* 0x08 */ virtual ~J2DPane();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void move(f32 x, f32 y);
    /* 0x14 */ virtual void add(f32 x, f32 y);
    /* 0x18 */ virtual void resize(f32 width, f32 height);
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void setAlpha(u8 alpha);

    u8 getAlpha() const { return mAlpha; }

    /* 0x04 */ u8 unk_0x04[0xB2 - 0x04];
    /* 0xB2 */ u8 mAlpha;
};

/* table of s16 settings (delays, durations, offsets) read by many menu files */
struct UnkStruct_8050DB0C {
    /* 0x000 */ u8 unk_0x000[0x286];
    /* 0x286 */ s16 unk_0x286; /* delay, then the durations of the four scale steps */
    /* 0x288 */ s16 unk_0x288;
    /* 0x28A */ s16 unk_0x28A;
    /* 0x28C */ s16 unk_0x28C;
    /* 0x28E */ s16 unk_0x28E;
    /* 0x290 */ u8 unk_0x290[0x310 - 0x290];
}; // size 0x310

struct UnkStruct_80395834 {
    u8 getAlpha() const { return mAlpha; }

    /* 0x000 */ u8 unk_0x000[0xF8];
    /* 0x0F8 */ f32 mPosX;
    /* 0x0FC */ f32 mPosY;
    /* 0x100 */ f32 mWidth;
    /* 0x104 */ f32 mHeight;
    /* 0x108 */ u8 unk_0x108[0x194 - 0x108];
    /* 0x194 */ s16 mTimer;
    /* 0x196 */ u8 unk_0x196[0x1A3 - 0x196];
    /* 0x1A3 */ u8 mAlpha;
};

extern "C" {
extern UnkStruct_8050DB0C lbl_8050DB0C;
extern const f32 lbl_80475D78[5]; /* horizontal scales: 1.0f, 1.3f, 0.8f, 1.2f, 1.0f */
extern const f32 lbl_80475D8C[5]; /* vertical scales: 1.0f, 0.3f, 1.1f, 0.8f, 1.0f */
extern const f32 lbl_805431E4;    /* 0.5f */
extern const f32 lbl_8054321C;    /* 1.0f */
extern const f32 lbl_80543230;    /* 10.0f */
}

static inline f32 calcRatio(int frame, int frameNum) {
    f32 time = frame;
    f32 duration = frameNum;

    return (time * time) / (duration * duration);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80395834(UnkStruct_80395834* self, J2DPane* pane) {
    s16 delay = lbl_8050DB0C.unk_0x286;
    int end0 = delay + lbl_8050DB0C.unk_0x288;
    int end1 = end0 + lbl_8050DB0C.unk_0x28A;
    int end2 = end1 + lbl_8050DB0C.unk_0x28C;
    int end3 = end2 + lbl_8050DB0C.unk_0x28E;
    f32 scaleX;
    f32 scaleY;
    u8 targetAlpha;

    self->mTimer++;
    if (pane->getAlpha() < (targetAlpha = self->mAlpha)) {
        if (self->mTimer == 10) {
            self->mTimer = 0;
            pane->setAlpha(self->mAlpha);
        } else {
            pane->setAlpha(targetAlpha * (self->mTimer / lbl_80543230));
        }
        return;
    }

    if (self->mTimer <= delay) {
        scaleY = scaleX = lbl_8054321C;
    } else if (self->mTimer <= end0) {
        f32 ratio = calcRatio(self->mTimer - delay, end0 - delay);
        scaleX = ratio * (lbl_80475D78[1] - lbl_80475D78[0]) + lbl_80475D78[0];
        scaleY = ratio * (lbl_80475D8C[1] - lbl_80475D8C[0]) + lbl_80475D8C[0];
    } else if (self->mTimer <= end1) {
        f32 ratio = calcRatio(self->mTimer - end0, end1 - end0);
        scaleX = ratio * (lbl_80475D78[2] - lbl_80475D78[1]) + lbl_80475D78[1];
        scaleY = ratio * (lbl_80475D8C[2] - lbl_80475D8C[1]) + lbl_80475D8C[1];
    } else if (self->mTimer <= end2) {
        f32 ratio = calcRatio(self->mTimer - end1, end2 - end1);
        scaleX = ratio * (lbl_80475D78[3] - lbl_80475D78[2]) + lbl_80475D78[2];
        scaleY = ratio * (lbl_80475D8C[3] - lbl_80475D8C[2]) + lbl_80475D8C[2];
    } else if (self->mTimer <= end3) {
        f32 ratio = calcRatio(self->mTimer - end2, end3 - end2);
        scaleX = ratio * (lbl_80475D78[4] - lbl_80475D78[3]) + lbl_80475D78[3];
        scaleY = ratio * (lbl_80475D8C[4] - lbl_80475D8C[3]) + lbl_80475D8C[3];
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
#pragma cplusplus reset
