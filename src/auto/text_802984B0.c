// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Rect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} Rect; // size 0x10

/* the actor initialised by fn_8029B2EC */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ u8 unk_0x014[0x60 - 0x14];
    /* 0x060 */ Rect mRect; // relative to the position
    /* 0x070 */ u8 unk_0x070[0x198 - 0x70];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x244 - 0x19C];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ u8 unk_0x248[0x2A8 - 0x248];
    /* 0x2A8 */ s32 mRiderCount;
    /* 0x2AC */ u8 unk_0x2AC[0x2B0 - 0x2AC];
    /* 0x2B0 */ s32 unk_0x2B0;
    /* 0x2B4 */ u8 unk_0x2B4[0x2B6 - 0x2B4];
    /* 0x2B6 */ u8 unk_0x2B6;
    /* 0x2B7 */ u8 unk_0x2B7;
} UnkActor;

void fn_80239914(Rect* rect, s32 layer, s32 id);

static inline void Rect_set(Rect* rect, f32 left, f32 top, f32 right, f32 bottom) {
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}

static inline void Rect_moveToActor(Rect* rect, const UnkActor* actor) {
    rect->left += actor->mPosX;
    rect->top += actor->mPosY;
    rect->right += actor->mPosX;
    rect->bottom += actor->mPosY;
}

void fn_802984B0(UnkActor* self) {
    Rect topLeft;
    Rect topRight;
    Rect bottomLeft;
    Rect bottomRight;
    Rect bottomDoor;
    Rect topDoor;

    switch (self->unk_0x2B0) {
    case 0:
        topLeft.left = self->mRect.left;
        topLeft.top = self->mRect.top;
        topLeft.right = self->mRect.right;
        topLeft.bottom = self->mRect.bottom;
        Rect_moveToActor(&topLeft, self);
        topLeft.bottom -= 40.0f;
        fn_80239914(&topLeft, self->mLayer, self->mId);
        break;
    case 1:
        Rect_set(&topLeft, self->mRect.left, self->mRect.top, self->mRect.left + 42.0f, self->mRect.top + 42.0f);
        Rect_moveToActor(&topLeft, self);
        fn_80239914(&topLeft, self->mLayer, self->mId);
        Rect_set(&topRight, self->mRect.right - 42.0f, self->mRect.top, self->mRect.right, self->mRect.top + 42.0f);
        Rect_moveToActor(&topRight, self);
        fn_80239914(&topRight, self->mLayer, self->mId);
        break;
    case 2:
        Rect_set(&topLeft, self->mRect.left, self->mRect.top, self->mRect.left + 42.0f, self->mRect.bottom - 40.0f);
        Rect_moveToActor(&topLeft, self);
        fn_80239914(&topLeft, self->mLayer, self->mId);
        Rect_set(&topRight, self->mRect.right - 42.0f, self->mRect.top, self->mRect.right, self->mRect.bottom - 40.0f);
        Rect_moveToActor(&topRight, self);
        fn_80239914(&topRight, self->mLayer, self->mId);
        break;
    }

    switch (self->unk_0x244) {
    case 0:
    case 1:
        Rect_set(&bottomLeft, self->mRect.left, self->mRect.bottom - 42.0f, self->mRect.left + 42.0f,
                 self->mRect.bottom);
        Rect_moveToActor(&bottomLeft, self);
        fn_80239914(&bottomLeft, self->mLayer, self->mId);
        Rect_set(&bottomRight, self->mRect.right - 42.0f, self->mRect.bottom - 42.0f, self->mRect.right,
                 self->mRect.bottom);
        Rect_moveToActor(&bottomRight, self);
        fn_80239914(&bottomRight, self->mLayer, self->mId);
        break;
    case 2:
        Rect_set(&bottomLeft, self->mRect.left, self->mRect.bottom - 42.0f, self->mRect.left + 58.0f,
                 self->mRect.bottom);
        Rect_moveToActor(&bottomLeft, self);
        fn_80239914(&bottomLeft, self->mLayer, self->mId);
        Rect_set(&bottomRight, self->mRect.right - 26.0f, self->mRect.bottom - 42.0f, self->mRect.right,
                 self->mRect.bottom);
        Rect_moveToActor(&bottomRight, self);
        fn_80239914(&bottomRight, self->mLayer, self->mId);
        break;
    }

    if (self->mRiderCount > 0) {
        if (!self->unk_0x2B6) {
            Rect_set(&bottomDoor, self->mRect.left + 40.0f, self->mRect.bottom - 16.0f, self->mRect.right - 40.0f,
                     self->mRect.bottom);
            Rect_moveToActor(&bottomDoor, self);
            fn_80239914(&bottomDoor, self->mLayer, self->mId);
        }
        if (!self->unk_0x2B7) {
            Rect_set(&topDoor, self->mRect.left + 40.0f, self->mRect.top, self->mRect.right - 40.0f,
                     self->mRect.top + 16.0f);
            Rect_moveToActor(&topDoor, self);
            fn_80239914(&topDoor, self->mLayer, self->mId);
        }
    }
}
