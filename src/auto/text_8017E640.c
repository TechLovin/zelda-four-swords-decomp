// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkStruct_8017EAB4 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0x14];
    /* 0x3C */ Vec3f unk_0x3C;
    /* 0x48 */ u8 unk_0x48[0x74];
    /* 0xBC */ u8 unk_0xBC;
    /* 0xBD */ u8 unk_0xBD;
    /* 0xBE */ u8 unk_0xBE;
    /* 0xBF */ u8 unk_0xBF[0x35];
    /* 0xF4 */ u32 unk_0xF4;
} UnkStruct_8017EAB4;

typedef struct UnkStruct_8053AB10_30 {
    /* 0x000 */ u8 unk_0x000[0x284];
    /* 0x284 */ u8 unk_0x284;
    /* 0x285 */ u8 unk_0x285[0x7];
    /* 0x28C */ f32 unk_0x28C;
} UnkStruct_8053AB10_30;

typedef struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 unk_0x000[0x7F4];
    /* 0x7F4 */ u8 unk_0x7F4;
    /* 0x7F5 */ u8 unk_0x7F5;
    /* 0x7F6 */ u8 unk_0x7F6;
    /* 0x7F8 */ s32 unk_0x7F8;
    /* 0x7FC */ Vec3f unk_0x7FC;
} UnkStruct_8053AB10_24;

typedef struct UnkStruct_8053AB10_2C {
    /* 0x0 */ u8 unk_0x0[0x4];
    /* 0x4 */ u8 r;
    /* 0x5 */ u8 g;
    /* 0x6 */ u8 b;
    /* 0x7 */ u8 a;
} UnkStruct_8053AB10_2C;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
    /* 0x28 */ u8 unk_0x28[0x4];
    /* 0x2C */ UnkStruct_8053AB10_2C* unk_0x2C;
    /* 0x30 */ UnkStruct_8053AB10_30* unk_0x30;
} UnkStruct_8053AB10;

typedef struct UnkEffectIds_804A1210 {
    /* 0x0 */ u16 unk_0x0;
    /* 0x2 */ u16 unk_0x2;
} UnkEffectIds_804A1210;

typedef struct UnkActor_8017E640 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ void* unk_0x04;
    /* 0x008 */ u8 unk_0x08[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x48];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 unk_0x70[0x10];
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ s16 unk_0x94;
    /* 0x096 */ u8 unk_0x96[0x72];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x8];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x79];
    /* 0x196 */ u8 unk_0x196;
    /* 0x197 */ u8 unk_0x197[0x99];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234[6];
    /* 0x24C */ s32 unk_0x24C[7];
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ s32 unk_0x278;
    /* 0x27C */ s32 unk_0x27C;
    /* 0x280 */ f32 unk_0x280;
    /* 0x284 */ f32 unk_0x284;
    /* 0x288 */ f32 unk_0x288;
    /* 0x28C */ f32 unk_0x28C;
    /* 0x290 */ f32 unk_0x290;
    /* 0x294 */ Vec3f unk_0x294;
    /* 0x2A0 */ Vec3f unk_0x2A0;
    /* 0x2AC */ Vec3f unk_0x2AC;
    /* 0x2B8 */ s16 unk_0x2B8;
    /* 0x2BA */ u8 unk_0x2BA;
    /* 0x2BB */ u8 unk_0x2BB;
    /* 0x2BC */ UnkStruct_8017EAB4* unk_0x2BC[4];
    /* 0x2CC */ UnkStruct_8017EAB4* unk_0x2CC[4];
    /* 0x2DC */ UnkStruct_8017EAB4* unk_0x2DC;
} UnkActor_8017E640;

typedef struct UnkRect_8017EB94 {
    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
} UnkRect_8017EB94;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053DD28;

extern u8 fn_8030C2A8(void* self, const Vec3f* pos);


extern u8 lbl_804A1318[];
extern UnkEffectIds_804A1210 lbl_804A1210[2][4];

static inline UnkEffectIds_804A1210* getEffectIds(s32 set, u32 index) {
    return &lbl_804A1210[set][index];
}

extern const f32 lbl_8053DD38;
UnkStruct_8017EAB4* fn_8013CC50(void* layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

static inline void createEffects(UnkActor_8017E640* self) {
    s32 i;

    for (i = 0; i < 4; i++) {
        UnkEffectIds_804A1210* ids = getEffectIds(0, i);

        self->unk_0x2BC[i] = fn_8013CC50(self->unk_0x04, &self->mPos, ids->unk_0x0, 1, 2, NULL, NULL, 1, lbl_8053DD38);
        self->unk_0x2CC[i] = fn_8013CC50(self->unk_0x04, &self->mPos, ids->unk_0x2, 1, 2, NULL, NULL, 1, lbl_8053DD38);
        if (i != 0) {
            if (self->unk_0x2BC[i] != NULL) {
                self->unk_0x2BC[i]->unk_0xF4 |= 4;
            }
            if (self->unk_0x2CC[i] != NULL) {
                self->unk_0x2CC[i]->unk_0xF4 |= 4;
            }
        }
    }
}

extern u8 lbl_80539F88[8];
extern const f32 lbl_8053DD20;
extern const f32 lbl_8053DD24;
extern const f32 lbl_8053DD38;
extern const f32 lbl_8053DD3C;
extern const f32 lbl_8053DD54;
extern const f32 lbl_8053DD5C;
extern const f32 lbl_8053DD74;
extern const f32 lbl_8053DD7C;
extern const f32 lbl_8053DD94;
extern const f32 lbl_8053DDCC;
extern const f32 lbl_8053DDD0;
extern const f32 lbl_8053DDD4;
void fn_801EE434(UnkStruct_8017EAB4* arg0);
void* fn_802D6A9C(void);
void fn_802D7440(void* arg0, s32 arg1);
void fn_8022ADCC(void);
void* fn_801F856C(void);
UnkActor_8017E640* fn_801F666C(void* manager, s32 id);
void dtor_801F593C(UnkActor_8017E640* self, s16 flag);
void dtor_80084580(void* ptr);
UnkStruct_8017EAB4* fn_8013CC50(void* layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
#pragma exceptions on
UnkActor_8017E640* fn_8017E640(UnkActor_8017E640* self, s16 flag) {
    s32 id;
    s32 i;

    if (self != NULL) {
        self->vtable = lbl_804A1318;
        for (i = 0; i < 4; i++) {
            fn_801EE434(self->unk_0x2BC[i]);
            fn_801EE434(self->unk_0x2CC[i]);
        }
        fn_801EE434(self->unk_0x2DC);
        if (self->unk_0x90 == 0) {
            UnkStruct_8053AB10_2C* fade = lbl_8053AB10->unk_0x2C;

            fade->r = 255;
            fade->g = 255;
            fade->b = 255;
            fade->a = 0;
            fn_802D7440(fn_802D6A9C(), 1);
            fn_8022ADCC();
        }
        if (self->unk_0x90 == 10) {
            id = self->unk_0x274;
            if (id >= 0) {
                UnkActor_8017E640* actor = fn_801F666C(fn_801F856C(), id);

                if (actor != NULL && actor->unk_0x11C == 1) {
                    actor->unk_0x28C = lbl_8053DD5C;
                    actor->unk_0x278 = 0;
                    self->unk_0x274 = -1;
                }
            }
        }
        dtor_801F593C(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma exceptions on
#pragma use_lmw_stmw on
void fn_8017E770(UnkActor_8017E640* self) {
    s32 i;

    self->unk_0x94 = (self->unk_0x90 >> 4) & 0xF;
    self->unk_0x90 &= 0xF;
    for (i = 0; i < 7; i++) {
        self->unk_0x24C[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        self->unk_0x234[i] = 0;
    }
    self->unk_0x268 = 0;
    self->unk_0x196 = 1;
    self->unk_0x294.x = self->unk_0x294.y = self->unk_0x294.z = lbl_8053DD28;
    self->mPos.z = lbl_8053DD38;
    self->unk_0x280 = lbl_8053DD74;
    self->unk_0x28C = lbl_8053DD28;
    for (i = 0; i < 4; i++) {
        self->unk_0x2BC[i] = NULL;
        self->unk_0x2CC[i] = NULL;
    }
    self->unk_0x2DC = NULL;
    self->unk_0x2BB = lbl_80539F88[0];
    self->unk_0x274 = -1;
    self->unk_0x27C = 2;
    self->unk_0x26C = 210;
    self->unk_0x270 = 0;
    self->unk_0x108 = 10000;
    self->unk_0x2B8 = 0;
    self->unk_0x290 = lbl_8053DD54;
    self->unk_0x284 = lbl_8053DD28;
    self->unk_0x288 = lbl_8053DD28;
    self->unk_0x2AC.x = lbl_8053DD38;
    self->unk_0x2AC.y = lbl_8053DD38;
    self->unk_0x2AC.z = lbl_8053DD38;
    self->unk_0x278 = 0;
    self->unk_0x2A0.x = self->mPos.x;
    self->unk_0x2A0.y = self->mPos.y;
    self->unk_0x2A0.z = self->mPos.z;
    self->unk_0x2A0.y += lbl_8053DD3C;

    switch ((s32)self->unk_0x90) {
        case 0:
            self->unk_0x2AC.x = self->unk_0x2AC.y = self->unk_0x2AC.z = lbl_8053DD28;
            self->unk_0x290 = lbl_8053DD28;
            fn_802D7440(fn_802D6A9C(), 0);
        case 1:
        default:
            self->unk_0x60 = lbl_8053DD24;
            self->unk_0x64 = lbl_8053DD94;
            self->unk_0x68 = lbl_8053DD3C;
            self->unk_0x6C = lbl_8053DD7C;
            self->unk_0x80 = lbl_8053DD94;
            self->unk_0x84 = lbl_8053DD94;
            self->unk_0x88 = lbl_8053DD20;
            self->unk_0x8C = lbl_8053DD20;
            self->unk_0x114 = 2;
            self->unk_0x2BA = 1;
            self->unk_0x230 = 0;
            break;
        case 10:
            for (i = 0; i < 4; i++) {
                self->unk_0x2BC[i] = fn_8013CC50(self->unk_0x04, &self->mPos, lbl_804A1210[0][(u32)i].unk_0x0, 1, 2, NULL, NULL, 1, lbl_8053DD38);
                self->unk_0x2CC[i] = fn_8013CC50(self->unk_0x04, &self->mPos, lbl_804A1210[0][(u32)i].unk_0x2, 1, 2, NULL, NULL, 1, lbl_8053DD38);
                if (i != 0) {
                    if (self->unk_0x2BC[i] != NULL) {
                        self->unk_0x2BC[i]->unk_0xF4 |= 4;
                    }
                    if (self->unk_0x2CC[i] != NULL) {
                        self->unk_0x2CC[i]->unk_0xF4 |= 4;
                    }
                }
            }
            self->unk_0x118 = 4;
            self->unk_0x2AC.x = self->unk_0x2AC.y = self->unk_0x2AC.z = lbl_8053DD28;
            self->unk_0x2BA = 2;
            self->unk_0x60 = lbl_8053DDCC;
            self->unk_0x64 = lbl_8053DDCC;
            self->unk_0x68 = lbl_8053DDD0;
            self->unk_0x6C = lbl_8053DDD0;
            self->unk_0x80 = lbl_8053DDD4;
            self->unk_0x84 = lbl_8053DDD4;
            self->unk_0x88 = lbl_8053DD74;
            self->unk_0x8C = lbl_8053DD74;
            self->unk_0x230 = 26;
            break;
        case 11:
            self->unk_0x2BB = lbl_80539F88[4];
            self->unk_0x94 = 0;
            self->unk_0x118 = 2;
            self->unk_0x234[0] = 30;
            self->unk_0x2BA = 2;
            self->unk_0x60 = lbl_8053DDD4;
            self->unk_0x64 = lbl_8053DDD4;
            self->unk_0x68 = lbl_8053DD74;
            self->unk_0x6C = lbl_8053DD74;
            self->unk_0x80 = lbl_8053DDD4;
            self->unk_0x84 = lbl_8053DDD4;
            self->unk_0x88 = lbl_8053DD74;
            self->unk_0x8C = lbl_8053DD74;
            self->unk_0x230 = 27;
            break;
    }
}
#pragma use_lmw_stmw reset
#pragma exceptions reset

void fn_8017EAB4(UnkStruct_8017EAB4* self) {
    self->unk_0xF4 |= 1;
    self->unk_0x24 = 1;
}

void fn_8017EACC(UnkStruct_8017EAB4* self, u8 arg1, u8 arg2, u8 arg3) {
    self->unk_0xBC = arg1;
    self->unk_0xBD = arg2;
    self->unk_0xBE = arg3;
}

void fn_8017EADC(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void fn_8017EAF8(UnkStruct_8017EAB4* self, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&self->unk_0x3C.x = xy;
    self->unk_0x3C.z = z;
}

void fn_8017EB0C(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

BOOL fn_8017EB1C(f32 arg0) {
    UnkStruct_8053AB10_30* obj = lbl_8053AB10->unk_0x30;

    if (obj->unk_0x284 == 0) {
        obj->unk_0x284 = 1;
        obj->unk_0x28C = arg0;
    }
    return FALSE;
}

BOOL fn_8017EB44(const Vec3f* __restrict pos) {
    u8 result = FALSE;
    UnkStruct_8053AB10_24* obj = lbl_8053AB10->unk_0x24;

    if (obj->unk_0x7F5 == 0) {
        u8 start = TRUE;
        f32 x;
        f32 y;
        f32 z;

        obj->unk_0x7F4 = start;
        x = pos->x;
        obj->unk_0x7F8 = 4;
        y = pos->y;
        obj->unk_0x7FC.x = x;
        z = pos->z;
        obj->unk_0x7FC.y = y;
        obj->unk_0x7FC.z = z;
        obj->unk_0x7F6 = result;
        result = start;
    }
    return result;
}

#pragma exceptions on
BOOL fn_8017EB94(const UnkRect_8017EB94* __restrict rect) {
    UnkStruct_8053AB10_24* obj = lbl_8053AB10->unk_0x24;
    BOOL result = FALSE;
    Vec3f end;
    Vec3f start;

    fn_8017EB0C(&start, rect->x0, rect->y0, lbl_8053DD28);
    if (fn_8030C2A8(obj, &start)) {
        fn_8017EB0C(&end, rect->x1, rect->y1, lbl_8053DD28);
        if (fn_8030C2A8(obj, &end)) {
            result = TRUE;
        }
    }
    return result;
}
#pragma exceptions reset

