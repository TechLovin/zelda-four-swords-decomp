// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#define FP_NAN 1
#define FP_INFINITE 2
#define FP_ZERO 3
#define FP_NORMAL 4
#define FP_SUBNORMAL 5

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
    /* 0x98 */ virtual void unkVirtual_0x98();
    /* 0x9C */ virtual void unkVirtual_0x9C();
    /* 0xA0 */ virtual void unkVirtual_0xA0();
    /* target offset and player, by the player's fn_8022CAF8 state */
    /* 0xA4 */ virtual void unkVirtual_0xA4(f32* offsetX, f32* offsetY, s32* player); /* 0 */
    /* 0xA8 */ virtual void unkVirtual_0xA8(f32* offsetX, f32* offsetY, s32* player); /* 1 */
    /* 0xAC */ virtual void unkVirtual_0xAC(f32* offsetX, f32* offsetY, s32* player); /* 2 */
    /* 0xB0 */ virtual void unkVirtual_0xB0(f32* offsetX, f32* offsetY, s32* player); /* 3 */
    /* 0xB4 */ virtual void unkVirtual_0xB4(f32* offsetX, f32* offsetY, s32* player); /* 5 */
    /* 0xB8 */ virtual void unkVirtual_0xB8(f32* offsetX, f32* offsetY, s32* player); /* others */

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x198 - 0x18];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x334 - 0x19C];
    /* 0x334 */ u8 unk_0x334; /* search with fn_801EEC98 once */
};

extern "C" {
extern f32 lbl_80534C00[]; // atan table
extern f32 lbl_80539D38[]; // __float_nan
extern const f32 lbl_8053C9B4; /* 0.0f */
extern const f32 lbl_8053C9F0; /* 32768.0f / 3.1415927f */
extern const f64 lbl_8053CA08; /* 0.5 */
extern const f64 lbl_8053CA10; /* 3.0 */
extern const f64 lbl_8053CA18; /* 0.0 */

f32 fn_80093340(const f32* table, f32 y, f32 x); // atan2, in radians
void fn_801EEC98(UnkActor* self, s32 id, u16* angle, s32* direction, f32* distance, s32* player, s32 arg6, s32 arg7);
s32 fn_801F681C(u16 angle); // direction (0-3) of an angle
s32 fn_8022CAF8(s32 player);
Vec3f* fn_8023E724(s32 player); /* the player's position */
}

static inline int fpclassifyf(f32 x) {
    switch (*(s32*)&x & 0x7F800000) {
    case 0x7F800000:
        if (*(s32*)&x & 0x007FFFFF) {
            return FP_NAN;
        } else {
            return FP_INFINITE;
        }
        break;
    case 0:
        if (*(s32*)&x & 0x007FFFFF) {
            return FP_SUBNORMAL;
        } else {
            return FP_ZERO;
        }
        break;
    }
    return FP_NORMAL;
}

static inline f32 sqrtf(f32 x) {
    if (x > lbl_8053C9B4) {
        f64 guess = __frsqrte(x);
        guess = lbl_8053CA08 * guess * (lbl_8053CA10 - guess * guess * x);
        guess = lbl_8053CA08 * guess * (lbl_8053CA10 - guess * guess * x);
        guess = lbl_8053CA08 * guess * (lbl_8053CA10 - guess * guess * x);
        return x * guess;
    } else if (x < lbl_8053CA18) {
        return lbl_80539D38[0];
    } else if (fpclassifyf(x) == FP_NAN) {
        return lbl_80539D38[0];
    }
    return x;
}

static inline s32 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_8053C9F0;
}

static inline f32 getLength(f32 x, f32 y) {
    f32 length = x * x + y * y;
    return sqrtf(length);
}

/* angle, direction and distance to the given player */
static inline void searchPlayer(UnkActor* self, u16* angle, s32* direction, f32* distance, s32* outPlayer, s32 player) {
    s32 target = player;
    f32 offsetX = lbl_8053C9B4;
    f32 offsetY = lbl_8053C9B4;
    f32 dx;
    f32 dy;

    switch (fn_8022CAF8(player)) {
    case 0:
        self->unkVirtual_0xA4(&offsetX, &offsetY, &target);
        break;
    case 1:
        self->unkVirtual_0xA8(&offsetX, &offsetY, &target);
        break;
    case 2:
        self->unkVirtual_0xAC(&offsetX, &offsetY, &target);
        break;
    case 3:
        self->unkVirtual_0xB0(&offsetX, &offsetY, &target);
        break;
    case 5:
        self->unkVirtual_0xB4(&offsetX, &offsetY, &target);
        break;
    default:
        self->unkVirtual_0xB8(&offsetX, &offsetY, &target);
        break;
    }

    dx = self->mPos.x - (offsetX + fn_8023E724(target)->x);
    dy = self->mPos.y - (offsetY + fn_8023E724(target)->y);
    *distance = getLength(dx, dy);
    *angle = atan2Angle(-dx, -dy);
    *direction = fn_801F681C(*angle);
    *outPlayer = player;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8012309C(UnkActor* self, u16* angle, s32* direction, f32* distance, s32* outPlayer, s32 player) {
    if (self->unk_0x334) {
        fn_801EEC98(self, self->unk_0x198, angle, direction, distance, outPlayer, player, 2);
        self->unk_0x334 = 0;
    } else {
        s32 found = player;
        s32 target = found;
        f32 offsetX = lbl_8053C9B4;
        f32 offsetY = lbl_8053C9B4;
        f32 dx;
        f32 dy;
        f32 length;

        switch (fn_8022CAF8(found)) {
        case 0:
            self->unkVirtual_0xA4(&offsetX, &offsetY, &target);
            break;
        case 1:
            self->unkVirtual_0xA8(&offsetX, &offsetY, &target);
            break;
        case 2:
            self->unkVirtual_0xAC(&offsetX, &offsetY, &target);
            break;
        case 3:
            self->unkVirtual_0xB0(&offsetX, &offsetY, &target);
            break;
        case 5:
            self->unkVirtual_0xB4(&offsetX, &offsetY, &target);
            break;
        default:
            self->unkVirtual_0xB8(&offsetX, &offsetY, &target);
            break;
        }

        dx = self->mPos.x - (offsetX + fn_8023E724(target)->x);
        dy = self->mPos.y - (offsetY + fn_8023E724(target)->y);
        length = dx * dx + dy * dy;
        length = sqrtf(length);
        *distance = length;
        *angle = atan2Angle(-dx, -dy);
        *direction = fn_801F681C(*angle);
        *outPlayer = found;
    }
}
#pragma cplusplus reset
