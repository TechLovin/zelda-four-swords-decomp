// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

typedef struct UnkEffect {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 unk_0xF4;
} UnkEffect;

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 unk_0x090;
    /* 0x094 */ u8 unk_0x094[0x2B8 - 0x94];
    /* 0x2B8 */ UnkEffect* mEffect;
} UnkActor;

extern SinCosEntry lbl_8052EBC0[]; // JMath sin/cos table, 2048 entries
extern f32 lbl_80534C00[];         // atan table

extern const f32 lbl_80542268; // 0.0f
extern const f32 lbl_8054228C; // 32768.0f / 3.1415927f
extern const f32 lbl_805422B0; // 96.0f * 96.0f
extern const f32 lbl_805422B4;

f32 fn_80093340(const f32* table, f32 y, f32 x); // atan2, in radians
UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
u8 fn_80233E40(s32 player);
void fn_8023DFF4(s32 player, const Vec3f* pos);
Vec3f* fn_8023E724(s32 player); // the player's position

static inline u16 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_8054228C;
}

static inline f32 sinTable(u16 angle) {
    return lbl_8052EBC0[angle >> 5].sin;
}

static inline f32 cosTable(u16 angle) {
    return lbl_8052EBC0[angle >> 5].cos;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

u8 fn_80340734(UnkActor* self) {
    u8 found = FALSE;

    if (self->unk_0x090 & 1) {
        s32 i;

        for (i = 0; i < 4; i++) {
            if (fn_80233E40(i)) {
                f32 dx = self->mPos.x - fn_8023E724(i)->x;
                f32 dy = self->mPos.y - fn_8023E724(i)->y;

                if (dx * dx + dy * dy < lbl_805422B0) {
                    Vec3f offset;
                    s32 angle = atan2Angle(dx, dy) + 0x3000;
                    f32 cos = cosTable(angle);
                    f32 sin = sinTable(angle);

                    Vec3f_set(&offset, sin, cos, lbl_80542268);
                    fn_8023DFF4(i, &offset);
                    found = TRUE;
                }
            }
        }

        if (found) {
            if (self->mEffect == NULL) {
                self->mEffect = fn_8013CC50(self->mLayer, &self->mPos, 0x553, -1, -2, NULL, NULL, 1, lbl_805422B4);
            }
        } else {
            UnkEffect* effect = self->mEffect;
            if (effect != NULL) {
                effect->unk_0xF4 |= 1;
                effect->unk_0x24 = 1;
                self->mEffect = NULL;
            }
        }
    }
    return found;
}
