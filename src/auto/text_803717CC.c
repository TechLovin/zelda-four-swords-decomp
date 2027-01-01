// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on
#pragma cplusplus on

struct Vec2f {
    void set(f32 x_, f32 y_) {
        x = x_;
        y = y_;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
}; // size 0x8

struct Vec3f {
    void set(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkBox {
    UnkBox(f32 left, f32 top, f32 right, f32 bottom) {
        min.set(left, top);
        max.set(right, bottom);
    }

    bool contains(const Vec3f& pos) const {
        return pos.x >= min.x && pos.y >= min.y && pos.x < max.x && pos.y < max.y;
    }

    f32 getHeight() const {
        return max.y - min.y;
    }

    /* 0x0 */ Vec2f min;
    /* 0x8 */ Vec2f max;
}; // size 0x10

// same object as in text_8037100C.c
struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x244 - 0x234];
    /* 0x244 */ Vec3f unk_0x244; // center of the camera range
    /* 0x250 */ Vec3f unk_0x250; // its step per frame
    /* 0x25C */ f32 unk_0x25C;   // half height of the camera range
    /* 0x260 */ f32 unk_0x260;
    /* 0x264 */ Vec3f mPlayerPos[4];
    /* 0x294 */ u8 unk_0x294[0x324 - 0x294];
    /* 0x324 */ Vec3f unk_0x324;
    /* 0x330 */ u8 unk_0x330[0x399 - 0x330];
    /* 0x399 */ u8 unk_0x399;
    /* 0x39C */ s32 unk_0x39C; // player index
};

struct UnkStruct_8053AB10_24 {
    UnkBox getBox() const {
        return unk_0x164;
    }

    /* 0x000 */ u8 unk_0x000[0x10];
    /* 0x010 */ f32 unk_0x010;
    /* 0x014 */ u8 unk_0x014[0x20 - 0x14];
    /* 0x020 */ f32 unk_0x020;
    /* 0x024 */ u8 unk_0x024[0x164 - 0x24];
    /* 0x164 */ UnkBox unk_0x164;
    /* 0x174 */ u8 unk_0x174[0x179 - 0x174];
    /* 0x179 */ u8 unk_0x179;
    /* 0x17A */ u8 unk_0x17A[0x1D4 - 0x17A];
    /* 0x1D4 */ f32 unk_0x1D4;
    /* 0x1D8 */ f32 unk_0x1D8;
    /* 0x1DC */ u8 unk_0x1DC[0x840 - 0x1DC];
    /* 0x840 */ u8 unk_0x840;
    /* 0x844 */ Vec2f unk_0x844;
    /* 0x84C */ Vec2f unk_0x84C;
    /* 0x854 */ f32 unk_0x854;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
};

extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80542DC4; // 0.0f
extern const f32 lbl_80542DF4; // 2304.0f
extern const f32 lbl_80542DF8;
extern const f32 lbl_80542DFC;
extern const f32 lbl_80542E00;
extern const f32 lbl_80542E04; // 0.5f
extern const f32 lbl_80542E1C;
extern const f32 lbl_80542E28; // 1712.0f
extern const f32 lbl_80542E2C;
extern const f32 lbl_80542E30;
extern const f32 lbl_80542E34; // 60.0f
extern const f32 lbl_80542E38; // 1.0f
extern const f32 lbl_80542E3C; // -1.0f

void fn_8022CA6C(s32 index, s32 arg1, u8 arg2);
u8 fn_802300EC(s32 player);
u8 fn_80230188(s32 player);
s32 fn_80230AD4(s32 player);
void fn_80230C6C(s32 player);
u8 fn_8023ED8C(s32 player);
void fn_803721F4(UnkActor* self);
}

static inline bool isInBox(const Vec3f& pos, UnkBox box) {
    return box.contains(pos);
}

static inline f32 getHalfHeight(UnkBox box) {
    return box.getHeight() * lbl_80542E04;
}

static inline f32 getCameraHeight() {
    UnkBox box = lbl_8053AB10->unk_0x24->unk_0x164;
    return box.getHeight();
}

static inline void setCameraRange(UnkStruct_8053AB10_24* camera, f32 x0, f32 y0, f32 x1, f32 y1) {
    if (camera->unk_0x840 == 0) {
        camera->unk_0x840 = 1;
        camera->unk_0x844.x = x0;
        camera->unk_0x844.y = y0;
        camera->unk_0x84C.x = x1;
        camera->unk_0x84C.y = y1;
        camera->unk_0x854 = lbl_80542E38;
        camera->unk_0x1D4 = lbl_80542E3C;
        camera->unk_0x1D8 = lbl_80542E3C;
    }
}

extern "C" void fn_803717CC(UnkActor* self) {
    fn_803721F4(self);

    UnkBox area = UnkBox(lbl_80542E1C, lbl_80542E28, lbl_80542E2C, lbl_80542E30);
    if (area.contains(self->mPlayerPos[self->unk_0x39C])) {
        for (s32 i = 0; i < 4; i++) {
            if (fn_8023ED8C(i)) {
                fn_80230C6C(i);
            }
        }
        fn_8022CA6C(self->unk_0x39C, 5, 0);
        for (s32 i = 0; i < 4; i++) {
            if (!fn_80230188(i) && fn_802300EC(i)) {
                fn_80230AD4(i);
            }
        }

        self->unk_0x324.set(lbl_80542DF4, lbl_80542E00, lbl_80542DC4);
        self->unk_0x399 = 1;
        self->unk_0x230 = 1;

        UnkStruct_8053AB10_24* camera = lbl_8053AB10->unk_0x24;
        self->unk_0x244.x = -camera->unk_0x010;
        self->unk_0x244.y = -camera->unk_0x020;
        self->unk_0x244.z = lbl_80542DC4;
        self->unk_0x250.x = (lbl_80542DF4 - self->unk_0x244.x) / lbl_80542E34;
        self->unk_0x250.y = (lbl_80542DF8 - self->unk_0x244.y) / lbl_80542E34;

        UnkBox box = lbl_8053AB10->unk_0x24->unk_0x164;
        f32 height = box.getHeight();
        self->unk_0x25C = height * lbl_80542E04;
        self->unk_0x260 = lbl_80542DFC - self->unk_0x25C;

        f32 y, top, bottom, x;
        y = self->unk_0x244.y;
        bottom = y + self->unk_0x25C;
        top = y - self->unk_0x25C;
        x = self->unk_0x244.x;

        lbl_8053AB10->unk_0x24->unk_0x179 = 1;
        setCameraRange(lbl_8053AB10->unk_0x24, x, top, x, bottom);
    }
}
