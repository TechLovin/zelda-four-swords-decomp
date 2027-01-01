// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkRect {
    /* 0x0 */ f32 x1;
    /* 0x4 */ f32 y1;
    /* 0x8 */ f32 x2;
    /* 0xC */ f32 y2;
} UnkRect; // size 0x10

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0x14];
    /* 0x14 */ s32 unk_0x14; // room column
    /* 0x18 */ s32 unk_0x18; // room row
} UnkScene;

// 'KEY0' actor
typedef struct UnkKeyActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkRect unk_0x060; // relative to mPos
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ UnkRect unk_0x080; // relative to mPos
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0xB0 - 0x94];
    /* 0x0B0 */ s32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x11C - 0xB4];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x16C - 0x11D];
    /* 0x16C */ s32 unk_0x16C;
    /* 0x170 */ u8 unk_0x170[0x198 - 0x170];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ Vec2f unk_0x230; // start position
    /* 0x238 */ u32 unk_0x238;   // start: type, room, layer
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 unk_0x244[0x260 - 0x244];
    /* 0x260 */ Vec3f unk_0x260;
    /* 0x26C */ s32 unk_0x26C; // layer of unk_0x260
    /* 0x270 */ s32 unk_0x270; // switch
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ s32 unk_0x278; // player
    /* 0x27C */ s32 unk_0x27C; // how it appears
    /* 0x280 */ s32 unk_0x280; // type
    /* 0x284 */ s32 unk_0x284;
    /* 0x288 */ s32 unk_0x288;
    /* 0x28C */ s32 unk_0x28C;
    /* 0x290 */ s32 unk_0x290;
    /* 0x294 */ s32 unk_0x294;
    /* 0x298 */ s32 unk_0x298;
    /* 0x29C */ s32 unk_0x29C;
    /* 0x2A0 */ s32 unk_0x2A0;
    /* 0x2A4 */ s32 unk_0x2A4;
    /* 0x2A8 */ u16 unk_0x2A8;
    /* 0x2AA */ u16 unk_0x2AA; // room: column << 8 | row
    /* 0x2AC */ u8 unk_0x2AC;
    /* 0x2AD */ u8 unk_0x2AD;
    /* 0x2AE */ u8 unk_0x2AE;
    /* 0x2AF */ u8 unk_0x2AF;
    /* 0x2B0 */ u8 unk_0x2B0;
    /* 0x2B1 */ u8 unk_0x2B1;
    /* 0x2B2 */ u8 unk_0x2B2;
    /* 0x2B3 */ u8 unk_0x2B3;
    /* 0x2B4 */ u8 unk_0x2B4;
    /* 0x2B5 */ u8 unk_0x2B5;
} UnkKeyActor;

extern const f32 lbl_80540C80; /* 4.0f */
extern const f32 lbl_80540C84; /* 6.0f */
extern const f32 lbl_80540C88; /* 8.0f */
extern const f32 lbl_80540CA0; /* -4.0f */
extern const f32 lbl_80540CA4; /* -6.0f */
extern const f32 lbl_80540CA8; /* -8.0f */

u8 fn_8022F9E4(s32 player, s32 arg1, u8 arg2, u8 arg3);
UnkScene* fn_802D6A9C(void);
u8 fn_802D6D70(UnkScene* scene, const Vec2f* pos, const Vec2f* key, u32 params, u32 id);
u8 fn_802D7544(UnkScene* scene, s32 index);
void fn_802D7584(UnkScene* scene, s32 index, u8 value);
u8 fn_802D800C(UnkScene* scene, s32 bit);
u8 fn_802DCD0C(UnkScene* scene);

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void UnkRect_set(UnkRect* rect, f32 x1, f32 y1, f32 x2, f32 y2) {
    rect->x1 = x1;
    rect->y1 = y1;
    rect->x2 = x2;
    rect->y2 = y2;
}

static inline u32 makeParams(s32 arg0, u8 arg1, s32 type, u16 room, u8 layer) {
    return (arg0 << 30) | (arg1 << 29) | ((type & 0x1F) << 24) | (room << 8) | layer;
}

static inline u32 makeEntryParams(u32 arg0, u32 arg1, u32 type, u32 layer) {
    return (arg0 << 30) | (arg1 << 29) | ((type & 0x1F) << 24) | (layer & 0xFF);
}

static inline u32 getBaseParams(const UnkKeyActor* self) {
    u32 params = (self->unk_0x23C << 30) | (self->unk_0x2B5 << 29);

    return params | ((self->unk_0x280 & 0x1F) << 24) | (self->mLayer & 0xFF);
}

static inline u16 getRoom(void) {
    s32 row = fn_802D6A9C()->unk_0x18;
    s32 column = fn_802D6A9C()->unk_0x14;

    return ((column << 8) & 0xFF00) | (row & 0xFF);
}

static inline void addEntryCopy(const Vec2f* pos, const Vec2f* key, u32 params, u32 id) {
    Vec2f entryPos;
    Vec2f entryKey;

    entryKey = *key;
    entryPos = *pos;
    fn_802D6D70(fn_802D6A9C(), &entryPos, &entryKey, params, id);
}

void fn_802C52DC(UnkKeyActor* self) {
    u32 flag;
    s32 row;
    s32 column;

    self->unk_0x280 = self->mParams & 0x1F;
    self->unk_0x27C = (self->mParams >> 7) & 0xF;
    self->unk_0x278 = (self->mParams >> 12) & 0x1F;
    self->unk_0x270 = (self->mParams >> 22) & 0x1F;
    self->unk_0x274 = (self->mParams >> 17) & 0x1F;
    flag = (self->mParams >> 5) & 1;
    self->unk_0x26C = self->mLayer;
    self->unk_0x290 = -1;
    self->unk_0x28C = -1;
    if (self->unk_0x27C != 1) {
        self->unk_0x0B0 = 0x20000;
    }
    self->unk_0x284 = 2;
    self->unk_0x2B1 = 0;
    self->unk_0x2B5 = 0;

    if (!(self->mParams & 0x800)) {
        Vec2f_set(&self->unk_0x230, self->mPos.x, self->mPos.y);
        row = fn_802D6A9C()->unk_0x18;
        column = fn_802D6A9C()->unk_0x14;
        self->unk_0x238 =
            ((self->unk_0x280 & 0x1F) << 24) | ((column & 0xFF) << 16) | ((row & 0xFF) << 8) | (self->mLayer & 0xFF);
        self->unk_0x23C = 0;
    } else if (flag) {
        self->unk_0x2B5 = 1;
    }

    switch (self->unk_0x27C) {
        case 0:
            if (fn_802D7544(fn_802D6A9C(), self->unk_0x16C)) {
                self->unk_0x11C = 0;
            } else {
                fn_802D7584(fn_802D6A9C(), self->unk_0x16C, 1);
                self->unk_0x240 = 2;
            }
            break;
        case 2:
            if (fn_8022F9E4(self->unk_0x278, self->mId, 0, 0)) {
                self->unk_0x240 = 4;
            } else {
                self->unk_0x240 = 8;
                self->unk_0x23C = self->unk_0x278;
            }
            break;
        case 1:
            if (!fn_802D800C(fn_802D6A9C(), self->unk_0x270)) {
                self->unk_0x240 = 0;
            } else {
                self->unk_0x11C = 0;
            }
            break;
        case 4:
            self->unk_0x240 = 6;
            break;
        case 5:
            if (!fn_802D800C(fn_802D6A9C(), self->unk_0x270)) {
                self->unk_0x240 = 1;
            } else {
                self->unk_0x11C = 0;
            }
            break;
        case 6: {
            Vec2f key;
            Vec2f pos;
            u32 id;
            u32 params;
            u32 baseParams;

            self->unk_0x240 = 4;
            self->unk_0x2B1 = 1;
            baseParams = (self->unk_0x23C << 30) | (self->unk_0x2B5 << 29) | ((self->unk_0x280 & 0x1F) << 24) |
                         (self->mLayer & 0xFF);
            if (!fn_802DCD0C(fn_802D6A9C())) {
                row = fn_802D6A9C()->unk_0x18;
                column = fn_802D6A9C()->unk_0x14;
                params = baseParams | (((column & 0xFF) << 16) | ((row & 0xFF) << 8));
            } else {
                params = self->unk_0x2AA << 8;
            }
            id = self->unk_0x238;
            key.x = self->unk_0x230.x;
            key.y = self->unk_0x230.y;
            pos.x = self->mPos.x;
            pos.y = self->mPos.y;
            addEntryCopy(&pos, &key, params, id);
            break;
        }
        case 7:
        case 8:
            if (fn_802D7544(fn_802D6A9C(), self->unk_0x16C)) {
                self->unk_0x11C = 0;
            } else {
                self->unk_0x240 = 2;
                self->unk_0x0B0 = 0;
                self->unk_0x240 = 9;
            }
            break;
        case 3:
        default:
            self->unk_0x240 = 2;
            break;
    }

    self->unk_0x2AD = 0xFF;
    self->unk_0x2B4 = 1;
    Vec3f_copy(&self->unk_0x260, &self->mPos);
    self->unk_0x26C = self->mLayer;

    if (self->unk_0x280 == 0) {
        UnkRect_set(&self->unk_0x060, lbl_80540CA0, lbl_80540CA4, lbl_80540C80, lbl_80540C84);
    } else if (self->unk_0x280 == 1 || self->unk_0x280 >= 6) {
        UnkRect_set(&self->unk_0x060, lbl_80540CA4, lbl_80540CA4, lbl_80540C84, lbl_80540C84);
    } else {
        UnkRect_set(&self->unk_0x060, lbl_80540CA8, lbl_80540CA8, lbl_80540C88, lbl_80540C88);
    }
    UnkRect_set(&self->unk_0x080, lbl_80540CA4, lbl_80540CA4, lbl_80540C84, lbl_80540C84);

    self->unk_0x288 = 0;
    self->unk_0x2B2 = 0;
    self->unk_0x2B3 = 0;
    self->unk_0x2AF = 0;
    self->unk_0x294 = 0;
    self->unk_0x2AE = 0;
    self->unk_0x2B0 = 0;
    self->unk_0x2A8 = 0xFFFF;
    self->unk_0x298 = -1;
    self->unk_0x29C = -1;
    row = fn_802D6A9C()->unk_0x18;
    column = fn_802D6A9C()->unk_0x14;
    self->unk_0x2AA = ((column << 8) & 0xFF00) | (row & 0xFF);
    self->unk_0x2A0 = -1;
    if (!flag) {
        self->unk_0x2A4 = -1;
    }
}
