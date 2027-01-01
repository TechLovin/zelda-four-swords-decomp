/* Functions from 0x80356268 to 0x80356514, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct Box2f {
    /* 0x0 */ f32 minX;
    /* 0x4 */ f32 minY;
    /* 0x8 */ f32 maxX;
    /* 0xC */ f32 maxY;
} Box2f; // size 0x10

typedef struct UnkStruct_80356268 {
    /* 0x00 */ u8 unk_0x00;
    /* 0x04 */ Vec3f unk_0x04;
    /* 0x10 */ s32 unk_0x10;
} UnkStruct_80356268; // size 0x14

// The log actor of text_80354D64.c and text_80355610.c
typedef struct UnkActor_80356268 {
    /* 0x000 */ u8 unk_0x000[0x60];
    /* 0x060 */ Box2f mBounds; // relative to the position
    /* 0x070 */ Box2f unk_0x070;
    /* 0x080 */ Box2f unk_0x080;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0xB8 - 0x94];
    /* 0x0B8 */ s32 unk_0x0B8;
    /* 0x0BC */ u8 unk_0x0BC[0x1A4 - 0xBC];
    /* 0x1A4 */ s32 unk_0x1A4;
    /* 0x1A8 */ u8 unk_0x1A8[0x230 - 0x1A8];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234[4];
    /* 0x244 */ s32 unk_0x244[4];
    /* 0x254 */ s32 unk_0x254[4];
    /* 0x264 */ u8 unk_0x264[4];
    /* 0x268 */ UnkStruct_80356268 unk_0x268[4];
    /* 0x2B8 */ s32 unk_0x2B8;
    /* 0x2BC */ s32 unk_0x2BC;
    /* 0x2C0 */ s32 unk_0x2C0; // 1: the log is drawn turned by 90 degrees
    /* 0x2C4 */ s32 unk_0x2C4; // which log texture
    /* 0x2C8 */ s32 unk_0x2C8; // 0: log, 1: sprite
    /* 0x2CC */ u8 unk_0x2CC;
    /* 0x2D0 */ s32 unk_0x2D0;
    /* 0x2D4 */ Vec3f unk_0x2D4;
    /* 0x2E0 */ s32 unk_0x2E0;
} UnkActor_80356268;

extern const f32 lbl_80542790; // 0.0f
extern const f32 lbl_805427B4;
extern const f32 lbl_805427B8;
extern const f32 lbl_805427BC;
extern const f32 lbl_805427C0;
extern const f32 lbl_805427C4;
extern const f32 lbl_805427C8;
extern const f32 lbl_805427CC;
extern const f32 lbl_805427D0;
extern const f32 lbl_805427D4;
extern const f32 lbl_805427D8;
extern const f32 lbl_805427DC;

static inline void Box2f_set(Box2f* box, f32 minX, f32 minY, f32 maxX, f32 maxY) {
    box->minX = minX;
    box->minY = minY;
    box->maxX = maxX;
    box->maxY = maxY;
}
