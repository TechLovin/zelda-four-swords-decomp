// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on

extern "C" {
extern f32 lbl_80539D44[];     /* __float_epsilon */
extern const f32 lbl_805406A8; /* 32.0f */
}

struct Vec2f {
    f32 x;
    f32 y;
};

struct Vec3f {
    Vec3f() {}
    Vec3f(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(const __vec2x32float__*)&other.x;
        z = other.z;
    }

    f32 squared() const { return x * x + y * y + z * z; }
    bool isZero() const { return squared() <= lbl_805406A8 * lbl_80539D44[0]; }

    f32 x;
    f32 y;
    f32 z;
};

struct Rect {
    Rect(f32 l, f32 t, f32 r, f32 b) {
        left = l;
        top = t;
        right = r;
        bottom = b;
    }

    void move(const Vec2f& offset) {
        left += offset.x;
        top += offset.y;
        right += offset.x;
        bottom += offset.y;
    }

    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
};

/* 'WARP' actor, as in text_8014D868.c */
struct UnkWarp {
    /* layer the warp leads to, from its spawn parameters */
    s32 getDestLayer() const {
        s32 layer = (mParams >> 24) & 7;

        return layer == 0 ? layer : layer + 7;
    }

    /* 0x000 */ u8 unk_0x000[0x90];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x238 - 0x94];
    /* 0x238 */ Vec3f mDestPos;
};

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
    /* 0x4C */ virtual u8 unkVirtual_0x4C(s32 layer, const Vec3f* pos);

    s32 getLayer() const {
        s32 layer = (mParams >> 7) & 0x1F;

        return layer == 0 ? 0 : layer + 7;
    }

    /* 0x004 */ u8 unk_0x004[0x90 - 0x4];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x198 - 0x94];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x250 - 0x19C];
    /* 0x250 */ Vec3f unk_0x250;
    /* 0x25C */ s32 mWarpIds[16];
    /* 0x29C */ s32 mWarpCount;
    /* 0x2A0 */ u8 unk_0x2A0[0x2DC - 0x2A0];
    /* 0x2DC */ Vec2f mWarpPos[16]; /* length not known */
};

extern "C" {
extern f32 lbl_80539D44[];     /* __float_epsilon */
extern const f32 lbl_80540678; /* 8.0f */
extern const f32 lbl_8054067C; /* 16.0f */
extern const f32 lbl_805406A8; /* 32.0f */
extern const f32 lbl_805406B4; /* 4.0f */
extern const f32 lbl_805406C0; /* -10.0f */
extern const f32 lbl_805406C4; /* 10.0f */
extern const f32 lbl_805406E4; /* -16.0f */

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
void fn_80239914(Rect* rect, s32 layer, s32 id);
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80298978(UnkActor* self) {
    for (s32 i = 0; i < self->mWarpCount; i++) {
        UnkWarp* warp = (UnkWarp*)fn_801F666C(fn_801F856C(), self->mWarpIds[i]);
        BOOL blocked = FALSE;

        if (warp != NULL) {
            if (self->unk_0x250.squared() <= lbl_805406A8 * lbl_80539D44[0]) {
                blocked = TRUE;
            } else {
                for (s32 corner = 0; corner < 4; corner++) {
                    Vec3f pos(warp->mDestPos);

                    pos.x += lbl_80540678 * ((corner & 1) > 0) - lbl_805406B4;
                    pos.y += lbl_80540678 * ((corner & 2) > 0) - lbl_805406B4;

                    s32 type = warp->mParams & 0x7F;
                    if (type == 0 || type == 3) {
                        pos.y += lbl_805406E4;
                    } else if (type == 1 || type == 2) {
                        pos.y += lbl_8054067C;
                    } else if (type == 0x17) {
                        pos.x += lbl_8054067C;
                    } else if (type == 0x18) {
                        pos.x += lbl_805406E4;
                    }

                    if (self->unkVirtual_0x4C(warp->getDestLayer(), &pos) == TRUE) {
                        blocked = TRUE;
                        break;
                    }
                }
            }
            if (blocked == TRUE) {
                Rect rect(lbl_805406C0, lbl_805406C0, lbl_805406C4, lbl_805406C4);
                rect.move(self->mWarpPos[i]);
                fn_80239914(&rect, self->getLayer(), self->mId);
            }
        }
    }
}
#pragma cplusplus reset
