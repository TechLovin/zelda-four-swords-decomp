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

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x198 - 0x18];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x234 - 0x19C];
    /* 0x234 */ s32 mState;
    /* 0x238 */ u8 unk_0x238[0x254 - 0x238];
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
extern void* lbl_8053AAF8;

f32 fn_80093340(const f32* table, f32 y, f32 x); /* atan2, in radians */
void fn_8013665C(void* self, s32 arg1, s32 arg2);
/* direction and distance to the nearest player, or to one player (number + 1) */
void fn_801EE558(UnkActor* self, Vec3f* direction, f32* distance, s32 player);
s32 fn_8022FD8C(s32 id);
void fn_8022FEB8(Rect* rect, s32 layer, s32 id, u8 arg3, u8 arg4);
void fn_8022FF8C(s32 player, Rect* rect, s32 layer, s32 id, u8 arg4, u8 arg5);
u8 fn_802300EC(s32 player);
s32 fn_8023DE58(s32 player); /* the player's layer */
u8 fn_80388CAC(s32 player, s32 id);
// pos is a by-value copy in the original
u8 fn_8038AD24(s32 player, s32 message, s32 id, s32 layer, Vec3f* pos, s32 flags);

#pragma pack(push, 4)
typedef struct PairedVec3f {
    /* 0x0 */ __vec2x32float__ xy;
    /* 0x8 */ f32 z;
} PairedVec3f; // size 0xC
#pragma pack(pop)

static inline Vec3f* Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    const PairedVec3f* from = (const PairedVec3f*)src;
    PairedVec3f* to = (PairedVec3f*)dst;
    __vec2x32float__ xy = from->xy;
    f32 z = from->z;

    to->z = z;
    to->xy = xy;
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

static inline BOOL isPlayerOnLayer(s32 player, s32 layer) {
    return layer == fn_8023DE58(player);
}

void fn_80315C84(UnkActor* self) {
    Rect rect;
    Vec3f direction;
    Vec3f pos;
    f32 distance;
    s32 player;

    if (self->mTimer <= 0) {
        self->mTimer = 20;
        if (self->mPlayerIndex < 0 || !isPlayerOnLayer(self->mPlayerIndex, self->mLayer)) {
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
        fn_8022FEB8(&rect, self->mLayer, self->mId, 0, 0);

        player = fn_8022FD8C(self->mId);
        if (player >= 0 && fn_802300EC(player) &&
            fn_8038AD24(player, 0x480, self->mId, self->mLayer, Vec3f_copy(&pos, &self->mPos), 0x110)) {
            self->mPlayerIndex = player;
            self->mMessage = 0x480;
            self->mState = 1;
        }
    } else {
        fn_8022FF8C(self->mPlayerIndex, &rect, self->mLayer, self->mId, 1, 0);
        if (fn_80388CAC(self->mPlayerIndex, self->mId)) {
            fn_8013665C(lbl_8053AAF8, 10, 2);
            self->mState = 2;
        }
    }
}
