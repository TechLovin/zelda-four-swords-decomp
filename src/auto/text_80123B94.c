// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

#pragma cplusplus on
class UnkActor {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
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
    /* 0x3C */ virtual void unkVirtual_0x3C();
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
    /* 0x78 */ virtual bool unkVirtual_0x78(); /* can be hit */
    /* 0x7C */ virtual void unkVirtual_0x7C();
    /* 0x80 */ virtual void unkVirtual_0x80();
    /* 0x84 */ virtual void unkVirtual_0x84();
    /* 0x88 */ virtual void unkVirtual_0x88();
    /* 0x8C */ virtual void unkVirtual_0x8C();
    /* 0x90 */ virtual void unkVirtual_0x90();
    /* 0x94 */ virtual void unkVirtual_0x94(); /* was hit, still alive */

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 unk_0x90_0 : 22;
    /* 0x090 */ u32 unk_0x90_22 : 4;
    /* 0x090 */ u32 unk_0x90_26 : 6;
    /* 0x094 */ u8 unk_0x094[0x4];
    /* 0x098 */ s32 mDirection; /* 0-3, from fn_801F681C */
    /* 0x09C */ u8 unk_0x09C[0x108 - 0x9C];
    /* 0x108 */ s32 mHealth;
    /* 0x10C */ u8 unk_0x10C[0x1A0 - 0x10C];
    /* 0x1A0 */ s32 mType; /* four characters */
    /* 0x1A4 */ u8 unk_0x1A4[0x230 - 0x1A4];
    /* 0x230 */ s32 unk_0x230;
};

extern "C" {
extern u32 lbl_80464CD8[43]; /* types of the actors that hit this one */
extern f32 lbl_80534C00[]; // atan table
extern const f32 lbl_8053C9F0; /* 32768.0f / 3.1415927f */

f32 fn_80093340(const f32* table, f32 y, f32 x); // atan2, in radians
s32 fn_801F26CC(UnkActor* self, u32* types); // ID of a touching actor of these types, or < 0
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F681C(u16 angle); // direction (0-3) of an angle
void* fn_801F856C(void);
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

static inline s32 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_8053C9F0;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" s32 fn_80123B94(UnkActor* self) {
    s32 id;
    UnkActor* other;

    if (!self->unkVirtual_0x78()) {
        return 0;
    }
    id = fn_801F26CC(self, lbl_80464CD8);
    if (id < 0) {
        return 0;
    }
    other = (UnkActor*)fn_801F666C(fn_801F856C(), id);
    if (other != NULL) {
        switch (other->mType) {
        case 'FIRE':
            if (other->unk_0x230 == 0) {
                return 0;
            }
        case 'OKTM':
            switch (other->unk_0x230) {
            case 2:
                return 0;
            }
            break;
        }
    }
    self->mHealth -= 2;
    if (self->mHealth > 0) {
        if (id >= 0) {
            UnkActor* target = (UnkActor*)fn_801F666C(fn_801F856C(), id);
            if (target != NULL) {
                Vec3f pos;

                Vec3f_copy(&pos, &target->mPos);
                self->mDirection = fn_801F681C(atan2Angle(pos.x - self->mPos.x, (pos.y - pos.z) - (self->mPos.y - self->mPos.z)));
            }
        }
        self->unkVirtual_0x94();
    }
    return 1;
}
#pragma cplusplus reset
