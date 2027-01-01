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

typedef struct Rect {
    /* 0x0 */ Vec2f min;
    /* 0x8 */ Vec2f max;
} Rect; // size 0x10

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkClass_8053AED0 UnkClass_8053AED0;

/* same actor as in text_80315080.c */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x198 - 0x18];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 mState;
    /* 0x238 */ s32 mStep; // of the conversation
    /* 0x23C */ u8 unk_0x23C[0x254 - 0x23C];
    /* 0x254 */ s32 mPlayerIndex;
    /* 0x258 */ Rect mTalkRect; // relative to mPos
    /* 0x268 */ s32 mMessage;
    /* 0x26C */ u8 unk_0x26C[0x270 - 0x26C];
    /* 0x270 */ s32 mDirection;
    /* 0x274 */ s32 mTimer; // frames until the next look at the player
} UnkActor;

extern const f32 lbl_80534C00[]; /* atan table */
extern const f32 lbl_80541880;   /* 80.0f */
extern const f32 lbl_80541884;   /* 32768 / pi */
extern const f32 lbl_80541888;   /* 1.0f */
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkClass_8053AED0* lbl_8053AED0; /* global instance */

f32 fn_80093340(const f32* table, f32 y, f32 x); /* atan2, in radians */
s32 fn_80138A30(UnkStruct_8053AAF8* self);       /* number of players */
/* direction and distance to the nearest player, or to one player (number + 1) */
void fn_801EE558(UnkActor* self, Vec3f* direction, f32* distance, s32 player);
s32 fn_8022FD8C(s32 id);
void fn_8022FEB8(Rect* rect, s32 layer, s32 id, u8 arg3, u8 arg4);
void fn_8022FF8C(s32 player, Rect* rect, s32 layer, s32 id, u8 arg4, u8 arg5);
u8 fn_802300EC(s32 player);
s32 fn_8023DE58(s32 player); /* the player's layer */
u8 fn_8038470C(s32 player, s32 message);
u8 fn_803865B8(s32 player);
void fn_803894BC(s32 index, s32 value);
// pos is a by-value copy in the original
u8 fn_8038AD24(s32 player, s32 message, s32 id, s32 layer, Vec3f* pos, s32 flags);
void fn_8043D874(UnkClass_8053AED0* self, s32 player, s32 amount, u8 arg3);

static inline Vec3f* Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)src;
    f32 z = src->z;

    dst->z = z;
    *(__vec2x32float__*)dst = xy;
    return dst;
}

static inline void Rect_move(Rect* rect, const Vec3f* offset) {
    rect->min.x += offset->x;
    rect->min.y += offset->y;
    rect->max.x += offset->x;
    rect->max.y += offset->y;
}

static inline u16 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);

    return (s32)(radians * lbl_80541884);
}

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_80541888;
}

/* random number in [0, max) */
static inline s32 UnkStruct_8053AAF8_getRandomMax(UnkStruct_8053AAF8* self, s32 max) {
    f32 random = UnkStruct_8053AAF8_getRandomF(self);

    return random * max;
}

static inline s32 UnkActor_getLayer(const UnkActor* self) {
    return self->mLayer;
}

/* goes on talking to the same player */
static inline u8 UnkActor_nextMessage(UnkActor* self, s32 message) {
    if (fn_8038470C(self->mPlayerIndex, message)) {
        self->mMessage = message;
        self->mState = 1;
        return TRUE;
    }
    return FALSE;
}

void fn_803142E4(UnkActor* self) {
    Rect rect;
    Vec3f direction;
    Vec3f pos;
    f32 distance;

    if (self->mTimer <= 0) {
        self->mTimer = 20;
        if (self->mPlayerIndex < 0 || fn_8023DE58(self->mPlayerIndex) != UnkActor_getLayer(self)) {
            fn_801EE558(self, &direction, &distance, 0);
        } else {
            fn_801EE558(self, &direction, &distance, self->mPlayerIndex + 1);
        }

        if (distance < lbl_80541880) {
            u16 angle = atan2Angle(-direction.x, -direction.y);

            if (angle < 0x2000 || angle >= 0xE000) {
                self->mDirection = 3;
            } else if (angle >= 0x2000 && angle < 0x6000) {
                self->mDirection = 1;
            } else if (angle >= 0x6000 && angle <= 0xA000) {
                self->mDirection = 2;
            } else {
                self->mDirection = 0;
            }
        } else {
            self->mDirection = 2;
        }
    } else {
        self->mTimer--;
    }

    rect.min.x = self->mTalkRect.min.x;
    rect.min.y = self->mTalkRect.min.y;
    rect.max.x = self->mTalkRect.max.x;
    rect.max.y = self->mTalkRect.max.y;
    Rect_move(&rect, &self->mPos);

    if (self->mState == 0) {
        switch (self->mStep) {
            case 0: {
                s32 player;

                fn_8022FEB8(&rect, self->mLayer, self->mId, 0, 0);
                player = fn_8022FD8C(self->mId);
                if (player >= 0 && fn_802300EC(player) &&
                    fn_8038AD24(player, 0x4CE, self->mId, self->mLayer, Vec3f_copy(&pos, &self->mPos), 0x110)) {
                    self->mPlayerIndex = player;
                    self->mMessage = 0x4CE;
                    self->mState = 1;
                }
                break;
            }
            case 1:
                fn_8022FF8C(self->mPlayerIndex, &rect, self->mLayer, self->mId, 1, 0);
                UnkActor_nextMessage(self, 0x4CF);
                break;
            case 2: {
                s32 count;
                s32 winner;

                fn_8022FF8C(self->mPlayerIndex, &rect, self->mLayer, self->mId, 1, 0);
                count = fn_80138A30(lbl_8053AAF8);
                winner = (s32)(count * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) & 3;
                fn_803894BC(self->mPlayerIndex, winner + 1);
                if (UnkActor_nextMessage(self, 0x4DA)) {
                    fn_8043D874(lbl_8053AED0, winner, 300, 0);
                }
                break;
            }
            default:
                self->unk_0x230 = 4;
                self->mStep = 5;
                self->mPlayerIndex = 0;
                self->mState = 0;
                break;
        }
    } else if (self->mState == 1) {
        fn_8022FF8C(self->mPlayerIndex, &rect, self->mLayer, self->mId, 1, 0);
        if (fn_803865B8(self->mPlayerIndex)) {
            if (self->mStep < 2) {
                self->mStep++;
                self->mState = 0;
            } else {
                self->unk_0x230 = 4;
                self->mStep = 0;
                self->mState = 0;
            }
        }
    }
}
