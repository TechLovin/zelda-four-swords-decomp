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
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ Rect unk_0x060; // relative to mPos
    /* 0x070 */ u8 unk_0x070[0x198 - 0x70];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x1A0 - 0x19C];
    /* 0x1A0 */ u32 mType;
    /* 0x1A4 */ u8 unk_0x1A4[0x230 - 0x1A4];
    /* 0x230 */ s32 mTalkState; // 1 while a player is talking to it
    /* 0x234 */ s32 mPlayerIndex;
    /* 0x238 */ u32 unk_0x238; // kind of 'SNPC'
    /* 0x23C */ u8 unk_0x23C[0x244 - 0x23C];
    /* 0x244 */ s32 mMessage;
    /* 0x248 */ Rect mTalkRect; // relative to mPos
    /* 0x258 */ s32 mPartnerId; // 'SNPC' actor
    /* 0x25C */ s32 mAnimFrame;
    /* 0x260 */ s32 mAnimTimer;
    /* 0x264 */ s32 unk_0x264;
} UnkActor;

// next animation frame for each frame
extern const s32 lbl_804AAF58[6]; // 1, 0, 0, 5, 5, 0
extern const s32 lbl_804AAF70[6]; // 2, 2, 3, 4, 3, 3

void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); /* actor manager */
s32 fn_8022FD8C(s32 id);
void fn_8022FEB8(Rect* rect, s32 layer, s32 id, u8 arg3, u8 arg4);
void fn_8022FF8C(s32 player, Rect* rect, s32 layer, s32 id, u8 arg4, u8 arg5);
u8 fn_802300EC(s32 player);
void fn_80239914(Rect* rect, s32 layer, s32 id);
void* fn_802D6A9C(void);
u8 fn_802D800C(void* self, s32 bit);
u8 fn_80388CAC(s32 player, s32 id);
// pos is a by-value copy in the original
u8 fn_8038AD24(s32 player, s32 message, s32 id, s32 layer, Vec3f* pos, s32 flags);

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

static inline u8 UnkActor_startTalk(UnkActor* self, s32 player) {
    Vec3f pos;

    if (fn_8038AD24(player, self->mMessage, self->mId, self->mLayer, Vec3f_copy(&pos, &self->mPos), 0x10)) {
        self->mPlayerIndex = player;
        self->mTalkState = 1;
        return TRUE;
    }
    return FALSE;
}

static inline UnkActor* getActor(s32 id) {
    return (UnkActor*)fn_801F666C(fn_801F856C(), id);
}

static inline void setPartnerState(s32 id, s32 state) {
    if (id >= 0) {
        UnkActor* partner = getActor(id);
        if (partner != NULL && partner->mType == 'SNPC') {
            if (partner->unk_0x238 == 6 || partner->unk_0x238 == 7 || partner->unk_0x238 == 0 ||
                partner->unk_0x238 == 8) {
                partner->unk_0x264 = state;
            }
        }
    }
}
