// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkPlayer {
    u8 unk_0x0[0xCAC];
    u8 unk_0xCAC;
} UnkPlayer;

typedef struct UnkPlayerManager {
    s32 unk_0x0;
    UnkPlayer* unk_0x4[4];
} UnkPlayerManager;

extern UnkPlayerManager* lbl_8053AC90;

static inline u8 isPlayerActive(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (index < 0) {
        return 0;
    }
    if (index >= 4) {
        return 0;
    }
    if (lbl_8053AC90->unk_0x4[index] == NULL) {
        return 0;
    }
    return lbl_8053AC90->unk_0x4[index]->unk_0xCAC;
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

s32 fn_80242624(UnkPlayer* player, const Vec3f* pos);

#pragma cplusplus on
class TVec3f {
public:
    f32 x;
    f32 y;
    f32 z;

    inline TVec3f(const TVec3f& other) {
        __vec2x32float__ xy = reinterpret_cast<const __vec2x32float__&>(other);
        f32 vz = other.z;

        reinterpret_cast<__vec2x32float__&>(*this) = xy;
        z = vz;
    }
};
#pragma cplusplus reset

s32 fn_802314D8(s32 index, const Vec3f* pos) {
    Vec3f copy;

    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!isPlayerActive(index)) {
        return 0;
    }
    Vec3f_copy(&copy, pos);
    return fn_80242624(lbl_8053AC90->unk_0x4[index], &copy);
}
