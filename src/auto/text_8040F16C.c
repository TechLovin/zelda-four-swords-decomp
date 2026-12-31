// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry; // size 0x8

typedef struct UnkStruct_8050DB0C {
    /* 0x000 */ u8 unk_0x000[0x2CA];
    /* 0x2CA */ s16 unk_0x2CA; // frames to wait after the movement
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

/* Same object as UnkStruct_8040F288 (text_8040F288.c) */
struct UnkStruct_8040F16C {
    /* 0x000 */ u8 unk_0x0[0x2C8];
    /* 0x2C8 */ UnkSoundObject_8040E720* mSoundObject;
    /* 0x2CC */ u8 unk_0x2CC[0x350 - 0x2CC];
    /* 0x350 */ s32 unk_0x350; // state
    /* 0x354 */ s32 unk_0x354;
    /* 0x358 */ s32 unk_0x358; // frame counter
    /* 0x35C */ u8 unk_0x35C[0x3A0 - 0x35C];
    /* 0x3A0 */ f32 unk_0x3A0;
    /* 0x3A4 */ f32 unk_0x3A4;
    /* 0x3A8 */ u8 unk_0x3A8[0x434 - 0x3A8];
    /* 0x434 */ s16 unk_0x434; // sway angle of 0x3A0
    /* 0x436 */ s16 unk_0x436; // sway angle of 0x3A4
};

extern "C" {
extern SinCosEntry lbl_8052EBC0[]; // JMath sin/cos table, 2048 entries
extern UnkStruct_8050DB0C lbl_8050DB0C;
extern const f32 lbl_805438E8; /* 5.0f */
extern const f32 lbl_805438FC; /* 15.0f */
extern const f32 lbl_80543914; /* 90.0f */
extern const f32 lbl_80543944; /* -250.0f */
extern const f32 lbl_80543984; /* 250.0f */
}

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

/* Quadratic ease-in from start to start + change. */
static inline f32 easeIn(f32 time, f32 start, f32 change, f32 duration) {
    time /= duration;
    change = change * time * time;
    return start + change;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8040F16C(UnkStruct_8040F16C* self) {
    self->unk_0x434 += 0x200;
    self->unk_0x436 += 0x400;
    self->unk_0x3A0 = lbl_805438FC * sinShort(self->unk_0x434);
    self->unk_0x3A4 = lbl_805438E8 * sinShort(self->unk_0x436);

    if (self->unk_0x358 < 90) {
        /* Quadratic ease-in */
        f32 distance = lbl_80543984 * (self->unk_0x358 / lbl_80543914) * (self->unk_0x358 / lbl_80543914);
        self->unk_0x3A4 += lbl_80543944 + distance;
    } else {
        self->mSoundObject->startSound(0x400E3);
        if (self->unk_0x358 >= lbl_8050DB0C.unk_0x2CA + 90) {
            self->unk_0x358 = 0;
            self->unk_0x350 = 21;
        }
    }
}
#pragma cplusplus reset
