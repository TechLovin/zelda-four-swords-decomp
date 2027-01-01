// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#define FP_NAN 1
#define FP_INFINITE 2
#define FP_ZERO 3
#define FP_NORMAL 4
#define FP_SUBNORMAL 5

extern f32 lbl_80539D38[]; // __float_nan

static inline f64 fabs(f64 x) {
    return __fabs(x);
}

static inline f32 fabsf(f32 x) {
    return (f32)fabs((f64)x);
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

typedef struct {
    f32 x;
    f32 y;
} Vec2f;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    Vec2f start;
    Vec2f end;
} Rect2f;

typedef struct {
    f32 sin;
    f32 cos;
} SinCosEntry;

typedef struct {
    u8 unk_0x0[0xD8];
    s32 unk_0xD8;
    s32 unk_0xDC;
} UnkStruct_801544D0;

typedef struct {
    u8 unk_0x0[0xB8];
    s32 unk_0xB8;
} UnkStruct_80154614;

typedef struct {
    u8 unk_0x0[0x114];
    s32 unk_0x114;
} UnkStruct_80154510;

typedef struct {
    u8 unk_0x0[0x9C];
    s32 unk_0x9C;
} UnkStruct_801545E0;

typedef struct {
    u8 unk_0x0[0x198];
    s32 unk_0x198;
} UnkStruct_801545E8;

typedef struct {
    u8 unk_0x0[0x290];
    s32 unk_0x290;
    u8 unk_0x294[0x11];
    u8 unk_0x2A5;
} UnkStruct_80154490;

typedef struct {
    __vec2x32float__ xy;
    f32 z;
} PSVec3f;

typedef struct {
    u8 unk_0x0[0x131DF];
    u8 unk_0x131DF[1];
} UnkStruct_802D6A9C;

typedef struct {
    u8 unk_0x0[0x24];
    void* unk_0x24;
} UnkStruct_8053AB10;

typedef struct UnkStruct_8053AAF8 {
    u8 unk_0x00[0xB4];
    u32 mRandomSeed;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053D25C; /* 1.0f */

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053D25C;
}

extern SinCosEntry lbl_8052EBC0[];
extern f32 lbl_80534C00[]; // atan table
extern UnkStruct_8053AB10* lbl_8053AB10;

f32 fn_80093340(const f32* table, f32 y, f32 x); // atan2, in radians


UnkStruct_802D6A9C* fn_802D6A9C(void);
void fn_802DCD0C(UnkStruct_802D6A9C* self);
void fn_8030C210(void* self, s32 arg1);

#pragma cplusplus on
struct TVec2f {
    TVec2f() {}
    TVec2f& operator=(const TVec2f& other) {
        x = other.x;
        y = other.y;
        return *this;
    }

    f32 x;
    f32 y;
};

struct TVec3f {
    TVec3f() {}

    f32 x;
    f32 y;
    f32 z;
};

#pragma cplusplus reset

void* fn_801F856C(void);
void* fn_801F666C(void* manager, s32 id);
void* fn_801F8544(void* manager, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void* fn_801F9484(void* manager, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);

typedef struct {
    /* 0x000 */ void* vtbl;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x7C];
    /* 0x094 */ u16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0x22];
    /* 0x0B8 */ s32 unk_0x0B8;
    /* 0x0BC */ s32 unk_0x0BC;
    /* 0x0C0 */ u8 unk_0x0C0[0x48];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x8C];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0xE8];
    /* 0x284 */ s32 unk_0x284;
    /* 0x288 */ s32 unk_0x288;
    /* 0x28C */ u8 unk_0x28C[0x18];
    /* 0x2A4 */ s32 unk_0x2A4; /* actor ID */
} UnkStruct_8015394C;

extern s32 lbl_804BF850[4];
extern s32 lbl_80539F68;
extern s32 lbl_8053AB44;
extern s32 lbl_8053AB48;

static inline s32 UnkStruct_8015394C_getId(const UnkStruct_8015394C* self) {
    return self->unk_0x198;
}

static inline void resetActorCounter(s32 id) {
    if (id >= 0) {
        UnkStruct_80154490* actor = fn_801F666C(fn_801F856C(), id);

        if (actor != NULL) {
            actor->unk_0x290 = -1;
        }
    }
}

typedef struct {
    /* 0x000 */ void* vtbl;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f unk_0x3C;
    /* 0x048 */ u8 unk_0x048[0x98 - 0x48];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0xD8 - 0x9C];
    /* 0x0D8 */ s32 unk_0xD8;
    /* 0x0DC */ s32 unk_0xDC;
    /* 0x0E0 */ u8 unk_0x0E0[0x108 - 0xE0];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x250 - 0x234];
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ u8 unk_0x254[0x280 - 0x254];
    /* 0x280 */ s32 unk_0x280;
    /* 0x284 */ u8 unk_0x284[0x2AC - 0x284];
    /* 0x2AC */ Vec3f unk_0x2AC;
    /* 0x2B8 */ Vec3f unk_0x2B8; /* the position checked for a tile */
} UnkActor_801535B4;

extern const f32 lbl_8053D258; /* 0.0f */
extern const f32 lbl_8053D288;
extern const f32 lbl_8053D314;

u16 fn_801F6874(s32 direction);         /* direction to angle */
u16 fn_8022461C(Vec3f* pos, s32 layer); /* the tile type at a position */
u8 fn_802DE9A0(void);

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline void zeroVec3f(Vec3f* vec) {
    vec->x = vec->y = vec->z = lbl_8053D258;
}

static inline u8 getLayerFlag(s32 layer) {
    UnkStruct_802D6A9C* scene = fn_802D6A9C();

    return scene->unk_0x131DF[layer];
}

extern u8 lbl_8049FCA0[]; /* vtable */
extern const f32 lbl_8053D268;
void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void* dtor_801F593C(void* self, s16 shouldDelete); /* base class destructor */
void dtor_80084580(void* ptr);                     /* operator delete */
BOOL fn_801535B4(UnkActor_801535B4* self) {
    s32 type;

    if (getLayerFlag(self->mLayer)) {
        return FALSE;
    }
    if (self->mState == 14) {
        return TRUE;
    }
    if (self->mPos.z > lbl_8053D288) {
        return FALSE;
    }

    self->unk_0x2B8.x = self->mPos.x;
    self->unk_0x2B8.y = self->mPos.y;
    self->unk_0x2B8.z = self->mPos.z;
    self->unk_0x2B8.x = (s32)self->unk_0x2B8.x & 0xFFF8;
    self->unk_0x2B8.y = (s32)self->unk_0x2B8.y & 0xFFF8;
    self->unk_0x2B8.x += lbl_8053D314 * sinShort(fn_801F6874(self->mDirection));
    self->unk_0x2B8.y += lbl_8053D314 * cosShort(fn_801F6874(self->mDirection));

    type = fn_8022461C(&self->unk_0x2B8, self->mLayer);
    if (type == 2 || type == 3 || type == 14) {
        self->unk_0x250 = 10000;
        self->unk_0x108 = 200;
        self->unk_0x280 = 0;
        if (type == 14 && fn_802DE9A0() == TRUE) {
            self->unk_0x280 = 1;
        }
        zeroVec3f(&self->unk_0x3C);
        zeroVec3f(&self->unk_0x2AC);
        self->unk_0xD8 = 0;
        self->unk_0xDC = 0;
        self->mState = 13;
        return TRUE;
    }
    return FALSE;
}

void* fn_801537A0(UnkStruct_8015394C* self, s16 shouldDelete) {
    s32 i;

    if (self != NULL) {
        self->vtbl = lbl_8049FCA0;
        if (self->unk_0x108 <= 0 && (self->unk_0x288 == 1 || self->unk_0x288 == 3)) {
            if (self->unk_0x288 == 1) {
                fn_801F8544(fn_801F856C(), 'RUPY', self->mLayer, (s32)&self->mPos, 0x30004);
                fn_8013CC50(self->mLayer, &self->mPos, 0x3D9, 0, 1, NULL, NULL, 1, lbl_8053D25C);
            } else {
                fn_801F8544(fn_801F856C(), 'RUPY', self->mLayer, (s32)&self->mPos, 0x30008);
                fn_8013CC50(self->mLayer, &self->mPos, 0x3D9, 0, 1, NULL, NULL, 1, lbl_8053D268);
            }
        }
        resetActorCounter(self->unk_0x2A4);
        for (i = 0; i < 4; i++) {
            if (lbl_804BF850[i] == UnkStruct_8015394C_getId(self)) {
                lbl_804BF850[i] = -1;
            }
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_8015394C(UnkStruct_8015394C* self) {
    s32 i;

    lbl_8053AB44 = 1;
    self->unk_0x0B8 = 1;
    if (self->unk_0x108 <= 0) {
        resetActorCounter(self->unk_0x2A4);
    }
    if (self->unk_0x094 >= 6 && self->unk_0x094 <= 9) {
        resetActorCounter(self->unk_0x2A4);
    }
    for (i = 0; i < 4; i++) {
        if (lbl_804BF850[i] == UnkStruct_8015394C_getId(self)) {
            lbl_804BF850[i] = -1;
            self->unk_0x0BC = 2;
        }
    }
    if (self->unk_0x284 != 0) {
        if (lbl_8053AB48 == 0) {
            lbl_80539F68 = 0;
        }
        lbl_8053AB48 += 2;
        if (lbl_8053AB48 > 200) {
            lbl_8053AB48 = 200;
        }
    }
}

void* fn_80154248(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    return fn_801F8544(fn_801F856C(), arg0, arg1, arg2, arg3);
}

void* fn_801F7818(void* manager, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void* fn_801542AC(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    return fn_801F7818(fn_801F856C(), arg0, arg1, arg2, arg3);
}

#pragma push
#pragma use_lmw_stmw on
void* fn_80154310(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    return fn_801F9484(fn_801F856C(), arg0, arg1, arg2, arg3, arg4, arg5);
}
#pragma pop
f32 fn_8015436C(f32 x) {
    return fabsf(x);
}

f32 fn_80154378(f32 x) {
    if (x > 0.0f) {
        f64 guess = __frsqrte(x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        return x * guess;
    } else if (x < 0.0) {
        return lbl_80539D38[0];
    } else if (fpclassifyf(x) == FP_NAN) {
        return lbl_80539D38[0];
    }
    return x;
}

void* fn_8015445C(s32 id) {
    return fn_801F666C(fn_801F856C(), id);
}

void fn_80154490(UnkStruct_80154490* self) {
    self->unk_0x2A5 = 1;
}

void fn_8015449C(UnkStruct_80154490* self) {
    self->unk_0x290++;
}

s32 fn_801544AC(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x28C);
}

void fn_801544B4(UnkStruct_80154490* self) {
    self->unk_0x290 = -1;
}

s32 fn_801544C0(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x288);
}

s32 fn_801544C8(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x90);
}

void fn_801544D0(UnkStruct_801544D0* self, s32 arg1) {
    self->unk_0xD8 = arg1;
    self->unk_0xDC = arg1;
}

s32 fn_801544DC(s32 arg0) {
    return arg0 + 0xC;
}

f32 fn_801544E4(u16 angle) {
    return lbl_8052EBC0[angle >> 5].cos;
}

f32 fn_801544FC(u16 angle) {
    return lbl_8052EBC0[angle >> 5].sin;
}

s32 fn_80154510(UnkStruct_80154510* self) {
    return self->unk_0x114;
}

void fn_80154518(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

void fn_80154528(Rect2f* rect, Vec2f* center) {
    f32 x1 = rect->end.x;
    f32 y1 = rect->end.y;
    f32 y0 = rect->start.y;
    f32 x0 = rect->start.x;

    center->x = 0.5f * (x0 - x1) + x1;
    center->y = 0.5f * (y0 - y1) + y1;
}

void fn_80154558(Vec2f* __restrict dst, const Vec2f* __restrict src) {
    dst->x += src->x;
    dst->y += src->y;
}

void fn_8015457C(Vec2f* __restrict dst, const Vec2f* __restrict src) {
    dst->x = src->x;
    dst->y = src->y;
}

void fn_80154590(Rect2f* rect, f32 startX, f32 startY, f32 endX, f32 endY) {
    rect->start.x = startX;
    rect->start.y = startY;
    rect->end.x = endX;
    rect->end.y = endY;
}

void fn_801545A4(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void fn_801F2618(void);
void fn_801545C0(void) {
    fn_801F2618();
}

s32 fn_801545E0(UnkStruct_801545E0* self) {
    return self->unk_0x9C;
}

s32 fn_801545E8(UnkStruct_801545E8* self) {
    return self->unk_0x198;
}

void fn_801545F0(PSVec3f* __restrict dst, const PSVec3f* __restrict src) {
    dst->xy = dst->xy + src->xy;
    dst->z += src->z;
}

void fn_80154614(UnkStruct_80154614* self, s32 arg1) {
    self->unk_0xB8 = arg1;
}

s32 fn_8015461C(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 4);
}

u8 fn_80154624(s32 index) {
    UnkStruct_802D6A9C* self = fn_802D6A9C();

    return self->unk_0x131DF[index];
}

#pragma cplusplus on
extern "C" s32 fn_8015465C(f32 y, f32 x) {
    return fn_80093340(lbl_80534C00, y, x) * (32768.0f / 3.1415927f);
}
#pragma cplusplus reset
void fn_80154698(void) {
    fn_802DCD0C(fn_802D6A9C());
}

void fn_801546BC(Vec3f* vec) {
    vec->x = vec->y = vec->z = 0.0f;
}

void fn_801546D0(PSVec3f* __restrict dst, const PSVec3f* __restrict src) {
    dst->xy = src->xy;
    dst->z = src->z;
}

void fn_801546E4(void) {

}

void fn_801546E8(Vec2f* vec, f32 x, f32 y) {
    vec->x = x;
    vec->y = y;
}

void fn_801546F4(Rect2f* __restrict dst, const Rect2f* __restrict src) {
    dst->start.x = src->start.x;
    dst->start.y = src->start.y;
    dst->end.x = src->end.x;
    dst->end.y = src->end.y;
}

void fn_80154718(s32 arg0) {
    fn_8030C210(lbl_8053AB10->unk_0x24, arg0);
}

f32 fn_80154744(void) {
    return UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
}

