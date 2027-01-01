// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct J2DPane J2DPane;
typedef struct UnkCamera UnkCamera;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct GXRenderModeObj {
    /* 0x00 */ u32 viTVmode;
    /* 0x04 */ u16 fbWidth;
    /* 0x06 */ u16 efbHeight;
} GXRenderModeObj;

typedef struct JUTVideo {
    /* 0x00 */ void* vtable;
    /* 0x04 */ GXRenderModeObj* mRenderObj;
} JUTVideo;

/* A layout pane and its movement (see fn_80402940). */
typedef struct UnkPane {
    /* 0x00 */ u8 unk_0x00[0x04];
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ f32 mInitPosX;
    /* 0x0C */ f32 mInitPosY;
    /* 0x10 */ u8 unk_0x10[0x18 - 0x10];
    /* 0x18 */ f32 mWidth;
    /* 0x1C */ u8 unk_0x1C[0x22 - 0x1C];
    /* 0x22 */ s16 unk_0x22;
} UnkPane;

typedef struct UnkStruct_8043D034 {
    /* 0x000 */ u8 unk_0x000[0x40];
    /* 0x040 */ UnkPane* mPanes[12];
    /* 0x070 */ UnkPane* mTextPanes[2];
    /* 0x078 */ char mText[0x10B - 0x78];
    /* 0x10B */ u8 unk_0x10B; /* state */
    /* 0x10C */ u8 unk_0x10C; /* 1: the window is at the top of the screen */
} UnkStruct_8043D034;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkCamera* unk_0x24;
} UnkStruct_8053AB10;

typedef struct UnkClass_8053AED0 {
    /* 0x000 */ u8 unk_0x000[0xE8];
    /* 0x0E8 */ s32 unk_0xE8; /* message id */
    /* 0x0EC */ u8 unk_0x0EC[0xFC - 0xEC];
    /* 0x0FC */ s32 unk_0xFC; /* player + 1 */
    /* 0x100 */ s32 unk_0x100; /* number shown in the message */
    /* 0x104 */ u8 unk_0x104[0x10A - 0x104];
    /* 0x10A */ u8 unk_0x10A; /* a message is active */
} UnkClass_8053AED0;

extern JUTVideo* lbl_8053A980; /* JUTVideo::sManager */
extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkClass_8053AED0* lbl_8053AED0; /* global instance */
extern const f32 lbl_80543C88;          /* 0.0f */
extern const f32 lbl_80543CC0;          /* 16.0f */
extern const f32 lbl_80543CC4;          /* 100.0f */
extern const f32 lbl_80543CC8;          /* 13.0f */
extern const f32 lbl_80543CCC;          /* 1.0f */

char* fn_8006D9C0(char* dst, const char* src); /* strcpy */
char* fn_8009F0D0(J2DPane* textBox);           /* J2DTextBox::getStringPtr */
Vec3f* fn_8023E724(s32 player);                /* the player's position */
void fn_8030C5F0(UnkCamera* self, const Vec3f* pos, u8 useScissor, u8 normalized, Vec3f* out);
/* Writes the message to dst, padding its lines to width; returns the line count. */
s32 fn_803837A4(char* dst, s32 messageId, s32 player, s32 number, f32 width, f32 charWidth);
void fn_80402E08(UnkPane* self, f32 x, f32 y);

static inline void getMessageText(char* dst, s32 messageId, f32 width, s32 player, s32 number) {
    fn_803837A4(dst, messageId, player, number, width, lbl_80543CCC);
}

static inline int getFbWidth(JUTVideo* video) {
    return video->mRenderObj->fbWidth;
}

static inline int getEfbHeight(JUTVideo* video) {
    return video->mRenderObj->efbHeight;
}

void fn_8043D034(UnkStruct_8043D034* self) {
    int i;

    if (lbl_8053AED0->unk_0x10A) {
        Vec3f originScreenPos;
        Vec3f offsetScreenPos;
        Vec3f screenPos;
        Vec3f origin;
        Vec3f offset;
        u8 areas[4]; /* per player; 1: behind the lower window, 2: behind the upper one */
        f32 height;
        f32 y;

        for (i = 0; i < 12; i++) {
            self->mPanes[i]->unk_0x22 = 0;
        }

        fn_803837A4(self->mText, lbl_8053AED0->unk_0xE8, lbl_8053AED0->unk_0xFC, lbl_8053AED0->unk_0x100,
                    self->mTextPanes[0]->mWidth, lbl_80543CCC);

        for (i = 0; i < 2; i++) {
            fn_8006D9C0(fn_8009F0D0(self->mTextPanes[i]->mPane), self->mText);
        }

        origin.x = lbl_80543C88;
        origin.y = lbl_80543C88;
        origin.z = lbl_80543C88;
        fn_8030C5F0(lbl_8053AB10->unk_0x24, &origin, 0, 0, &originScreenPos);

        offset.x = lbl_80543C88;
        offset.y = lbl_80543CC0;
        offset.z = lbl_80543C88;
        fn_8030C5F0(lbl_8053AB10->unk_0x24, &offset, 0, 0, &offsetScreenPos);

        height = (offsetScreenPos.y - originScreenPos.y) + (getEfbHeight(lbl_8053A980) - self->mPanes[9]->mInitPosY);
        self->unk_0x10C = 0;

        for (i = 0; i < 4; i++) {
            fn_8030C5F0(lbl_8053AB10->unk_0x24, fn_8023E724(i), 0, 0, &screenPos);
            areas[i] = 0;
            if (screenPos.x > lbl_80543C88 && screenPos.x < getFbWidth(lbl_8053A980) && screenPos.y > lbl_80543C88 &&
                screenPos.y < getEfbHeight(lbl_8053A980)) {
                if (screenPos.y > getEfbHeight(lbl_8053A980) - height) {
                    areas[i] = 1;
                    self->unk_0x10C = 1;
                } else if (screenPos.y < height) {
                    areas[i] = 2;
                }
            }
        }

        if (self->unk_0x10C == 1) {
            for (i = 0; i < 4; i++) {
                if (areas[i] == 2) {
                    self->unk_0x10C = 0;
                }
            }
        }

        if (self->unk_0x10C == 0) {
            y = lbl_80543CC4;
        } else {
            y = lbl_80543CC8 - self->mPanes[9]->mInitPosY - lbl_80543CC4;
        }

        for (i = 0; i < 12; i++) {
            fn_80402E08(self->mPanes[i], lbl_80543C88, y);
        }

        self->unk_0x10B = 1;
    }
}
