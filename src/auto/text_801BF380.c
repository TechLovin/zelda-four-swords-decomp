// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkEffect UnkEffect;

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ f32 unk_0x03C; // x, y
    /* 0x040 */ f32 unk_0x040;
    /* 0x044 */ u8 unk_0x044[0x94 - 0x44];
    /* 0x094 */ u16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0x24C - 0x96];
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 unk_0x250[0x2A8 - 0x250];
    /* 0x2A8 */ UnkEffect* mEmitter;
} UnkActor;

extern f32 lbl_80534C00[]; // atan table

extern const f32 lbl_8053ED00; /* 1.0f */
extern const f32 lbl_8053ED04; /* 32768.0f / 3.1415927f */
extern const f32 lbl_8053ED08; /* 3.1415927f / 180.0f */
extern const f32 lbl_8053ED0C; /* 180.0f / 32768.0f */

f32 fn_80093340(const f32* table, f32 y, f32 x); // atan2, in radians
UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
u8 fn_8013CB44(UnkEffect* self, const Vec3f* pos, s32 arg2, s32 arg3, u8 arg4);
u8 fn_8013CAA4(UnkEffect* self, f32 angle);

static inline s16 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_8053ED04;
}

static inline f32 angleToDegrees(s16 angle) {
    return lbl_8053ED0C * angle;
}

// Creates the actor's effect and turns it to where the actor is moving.
void fn_801BF380(UnkActor* self) {
    self->mEmitter = fn_8013CC50(self->mLayer, &self->mPos, 0x1B, 0, self->unk_0x094, NULL, NULL, 1, lbl_8053ED00);
    if (self->mEmitter != NULL) {
        s32 arg3 = 1;
        if (self->unk_0x24C < 2) {
            arg3 = self->unk_0x094;
        }
        fn_8013CB44(self->mEmitter, &self->mPos, 0, arg3, 1);
        fn_8013CAA4(self->mEmitter, lbl_8053ED08 * angleToDegrees(atan2Angle(self->unk_0x03C, self->unk_0x040)));
    }
}
