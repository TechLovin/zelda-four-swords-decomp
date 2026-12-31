// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkBox {
    /* 0x0 */ f32 unk_0x0;
    /* 0x4 */ f32 unk_0x4;
    /* 0x8 */ f32 unk_0x8;
    /* 0xC */ f32 unk_0xC;
} UnkBox;

typedef struct UnkActor_80124448 {
    /* 0x000 */ u8 unk_0x000[0x11D];
    /* 0x11D */ u8 unk_0x11D;
} UnkActor_80124448;

#pragma cplusplus on

/* Same object as in text_80121ABC.c. */
class UnkStruct_80124448 {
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
    /* 0x78 */ virtual void unkVirtual_0x78();
    /* 0x7C */ virtual void unkVirtual_0x7C();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkBox unk_0x060;
    /* 0x070 */ UnkBox unk_0x070;
    /* 0x080 */ UnkBox unk_0x080;
    /* 0x090 */ u8 unk_0x090[0xB8 - 0x90];
    /* 0x0B8 */ s32 unk_0x0B8;
    /* 0x0BC */ u8 unk_0x0BC[0x198 - 0xBC];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x332 - 0x19C];
    /* 0x332 */ u8 unk_0x332;
    /* 0x333 */ u8 unk_0x333[0x360 - 0x333];
    /* 0x360 */ s32 count;
    /* 0x364 */ s32 ids[1]; // ids of the 'LIMT' actors, real length unknown
};

extern "C" {
extern s32 lbl_80539F30; /* actor id, -1 when there is none */
extern const f32 lbl_8053C9B0;
extern const f32 lbl_8053C9BC;
extern const f32 lbl_8053CA34;
extern const f32 lbl_8053CA38;

void fn_801F5938(UnkStruct_80124448* self);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
void* fn_802D6A9C(void);
void fn_802D7440(void* self, s32 arg1);
void fn_80124448(UnkStruct_80124448* self);
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    dst->z = z;
    *(__vec2x32float__*)&dst->x = xy;
}

static inline void UnkBox_set(UnkBox* box, f32 a, f32 b, f32 c, f32 d) {
    box->unk_0x0 = a;
    box->unk_0x4 = b;
    box->unk_0x8 = c;
    box->unk_0xC = d;
}

static inline void UnkBox_copy(UnkBox* dst, const UnkBox* src) {
    dst->unk_0x0 = src->unk_0x0;
    dst->unk_0x4 = src->unk_0x4;
    dst->unk_0x8 = src->unk_0x8;
    dst->unk_0xC = src->unk_0xC;
}

static inline UnkActor_80124448* getActor(s32 id) {
    return (UnkActor_80124448*)fn_801F666C(fn_801F856C(), id);
}

/* fn_80121ABC without its first statement */
static inline void createActors(UnkStruct_80124448* self) {
    self->unkVirtual_0x7C();
    if (self->unk_0x332 != 0) {
        s32 id;
        s32 i;
        Vec3f pos;

        Vec3f_copy(&pos, &self->mPos);
        pos.x -= lbl_8053C9BC;
        for (i = 0; i < self->count; i++) {
            pos.x += lbl_8053C9B0;
            self->ids[i] = fn_801F9484(fn_801F856C(), 'LIMT', self->mLayer, &pos, 0, -1, -1);
            id = self->ids[i];
            if (id < 0) {
                break;
            }
            UnkActor_80124448* actor = getActor(id);
            if (actor != NULL) {
                actor->unk_0x11D = 0;
            }
        }
    }
}

static inline BOOL createActor(UnkStruct_80124448* self, s32 index, const Vec3f* pos) {
    self->ids[index] = fn_801F9484(fn_801F856C(), 'LIMT', self->mLayer, pos, 0, -1, -1);
    s32 id = self->ids[index];
    if (id < 0) {
        return FALSE;
    }
    UnkActor_80124448* actor = getActor(id);
    if (actor != NULL) {
        actor->unk_0x11D = 0;
    }
    return TRUE;
}

static inline void createActors2(UnkStruct_80124448* self) {
    self->unkVirtual_0x7C();
    if (self->unk_0x332 != 0) {
        Vec3f pos;

        Vec3f_copy(&pos, &self->mPos);
        pos.x -= lbl_8053C9BC;
        for (s32 i = 0; i < self->count; i++) {
            pos.x += lbl_8053C9B0;
            if (!createActor(self, i, &pos)) {
                break;
            }
        }
    }
}

static inline void createActors3(UnkStruct_80124448* self) {
    s32 id;
    s32 i;
    UnkActor_80124448* actor;
    Vec3f pos;

    self->unkVirtual_0x7C();
    if (self->unk_0x332 == 0) {
        return;
    }
    Vec3f_copy(&pos, &self->mPos);
    pos.x -= lbl_8053C9BC;
    for (i = 0; i < self->count; i++) {
        pos.x += lbl_8053C9B0;
        id = self->ids[i] = fn_801F9484(fn_801F856C(), 'LIMT', self->mLayer, &pos, 0, -1, -1);
        if (id < 0) {
            return;
        }
        actor = getActor(id);
        if (actor != NULL) {
            actor->unk_0x11D = 0;
        }
    }
}

void fn_80124448(UnkStruct_80124448* self) {
    fn_801F5938(self);
    lbl_80539F30 = self->mId;
    self->unkVirtual_0x64();
    UnkBox_set(&self->unk_0x060, lbl_8053CA34, lbl_8053CA34, lbl_8053CA38, lbl_8053CA38);
    UnkBox_copy(&self->unk_0x070, &self->unk_0x060);
    UnkBox_copy(&self->unk_0x080, &self->unk_0x060);
    self->unk_0x0B8 = 2;
    self->unkVirtual_0x70();
    self->unkVirtual_0x74();
    fn_802D7440(fn_802D6A9C(), 0);
    if (self->unk_0x332 != 0) {
        createActors3(self);
    }
}
