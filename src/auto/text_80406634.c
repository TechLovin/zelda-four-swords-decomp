// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on
#pragma cplusplus on

typedef f32 Mtx[3][4];

struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
};

struct GXRenderModeObj {
    /* 0x00 */ s32 viTVmode;
    /* 0x04 */ u16 fbWidth;
    /* 0x06 */ u16 efbHeight;
};

struct JUTVideo {
    /* 0x00 */ void* vtable;
    /* 0x04 */ GXRenderModeObj* mRenderObj;
};

/* Class, slot and parameter names follow JSystem (inferred) */
class JKRArchive {
public:
    /* 0x08 */ virtual ~JKRArchive();
    /* 0x0C */ virtual void unmount();
    /* 0x10 */ virtual bool becomeCurrent(const char* path);
    /* 0x14 */ virtual void* getResource(const char* path);
    /* 0x18 */ virtual void* getResource(u32 type, const char* name);
};

struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0xBC];
    /* 0xBC */ GXColor mGlobalPrmColor;
};

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
};

struct UnkStruct_80405B10 {
    /* 0x000 */ u8 unk_0x000[0x308];
    /* 0x308 */ JPABaseEmitter* unk_0x308;
    /* 0x30C */ JPABaseEmitter* unk_0x30C;
    /* 0x310 */ u8 unk_0x310[0x340 - 0x310];
    /* 0x340 */ s32 unk_0x340; /* row of the tables */
    /* 0x344 */ u8 unk_0x344[0x348 - 0x344];
    /* 0x348 */ s32 unk_0x348; /* point of the row */
    /* 0x34C */ u8 unk_0x34C[0x3A0 - 0x34C];
    /* 0x3A0 */ f32 unk_0x3A0; /* scroll offset */
    /* 0x3A4 */ f32 unk_0x3A4;
    /* 0x3A8 */ u8 unk_0x3A8[0x400 - 0x3A8];
    /* 0x400 */ f32 mAlpha;
    /* 0x404 */ u8 unk_0x404[0x432 - 0x404];
    /* 0x432 */ s16 unk_0x432; /* animation timer */
};

union UnkColor {
    s32 value;
    GXColor rgba;
};

// Palette remapping: entry i is the palette drawn in place of palette i.
struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ UnkColor unk_0x10;
    /* 0x14 */ UnkColor unk_0x14;
};

// Optional draw parameters of fn_802F86CC.
struct UnkDrawParams {
    /* 0x00 */ UnkPaletteMap mPaletteMap;
    /* 0x18 */ Mtx* mMtx;
    /* 0x1C */ u8 unk_0x1C;
    /* 0x1D */ u8 unk_0x1D;
    /* 0x1E */ u8 unk_0x1E;
    /* 0x1F */ u8 unk_0x1F;
    /* 0x20 */ u8 unk_0x20;
    /* 0x21 */ u8 unk_0x21;
    /* 0x22 */ u8 unk_0x22;
    /* 0x23 */ u8 unk_0x23;
    /* 0x24 */ u8 unk_0x24;
    /* 0x25 */ u8 unk_0x25;
    /* 0x26 */ u8 unk_0x26;
    /* 0x28 */ s32 unk_0x28;
    /* 0x2C */ u8 unk_0x2C;
    /* 0x2D */ u8 unk_0x2D;
    /* 0x2E */ u8 unk_0x2E;
    /* 0x30 */ s32 unk_0x30;
    /* 0x34 */ s32 unk_0x34;
    /* 0x38 */ s32 unk_0x38;
};

struct UnkPoint {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
};

/* Constants of the original file; text_80405B10.c defines the first ones */
struct UnkStruct_8048C1F8 {
    /* 0x000 */ u8 unk_0x000[0x764];
    /* 0x764 */ UnkPoint mPoints[8][4];
    /* 0x7E4 */ u8 unk_0x7E4[0x970 - 0x7E4];
    /* 0x970 */ s32 mSprites[6];
    /* 0x988 */ u8 mColors[8][3];
    /* 0x9A0 */ u8 unk_0x9A0[0xA34 - 0x9A0];
    /* 0xA34 */ char mFileName[0x14]; /* "enemy_both2_sob.bin" */
};

extern "C" {
/* Constants of the original file, which also held text_80405B10.c; borders between the unused ones are guesses */
extern const s32 lbl_8048C1F8[8] = { 0x120, 0x121, 0x122, 0x123, 0x124, 0x125, 0x126, 0x127 };
extern const s32 lbl_8048C218[8] = { 0x244, 0x245, 0x246, 0x247, 0x248, 0x249, 0x24A, 0x24B };
extern const s32 lbl_8048C238[4][8] = {
    { 0, 4, 8, 12, 16, 20, 24, 28 },
    { 1, 5, 9, 14, 17, 21, 25, 29 },
    { 2, 6, 10, 13, 18, 22, 26, 30 },
    { 3, 7, 11, 15, 19, 23, 27, 31 },
};

/* Pane tags */
extern const u64 lbl_8048C2B8[8] = {
    'Pwarea01', 'Pwarea02', 'Pwarea03', 'Pwarea04', 'Pwarea05', 'Pwarea06', 'Pwarea07', 'Pwarea08',
};
extern const u64 lbl_8048C2F8[64] = {
    'Ppoint01', 'Ppoint02', 'Ppoint03', 'Ppoint04', 'Ppoint05', 'Ppoint06', 'Ppoint07', 'Ppoint08',
    'Ppoint09', 'Ppoint10', 'Ppoint11', 'Ppoint12', 'Ppoint13', 'Ppoint14', 'Ppoint15', 'Ppoint16',
    'Ppoint17', 'Ppoint18', 'Ppoint19', 'Ppoint20', 'Ppoint21', 'Ppoint22', 'Ppoint23', 'Ppoint24',
    'Ppoint25', 'Ppoint26', 'Ppoint27', 'Ppoint28', 'Ppoint29', 'Ppoint30', 'Ppoint31', 'Ppoint32',
    'Ppoint33', 'Ppoint34', 'Ppoint35', 'Ppoint36', 'Ppoint37', 'Ppoint38', 'Ppoint39', 'Ppoint40',
    'Ppoint41', 'Ppoint42', 'Ppoint43', 'Ppoint44', 'Ppoint45', 'Ppoint46', 'Ppoint47', 'Ppoint48',
    'Ppoint49', 'Ppoint50', 'Ppoint51', 'Ppoint52', 'Ppoint53', 'Ppoint54', 'Ppoint55', 'Ppoint56',
    'Ppoint57', 'Ppoint58', 'Ppoint59', 'Ppoint60', 'Ppoint61', 'Ppoint62', 'Ppoint63', 'Ppoint64',
};
extern const u64 lbl_8048C4F8[27] = {
    'Ndata11', 'Ndata12', 'Ndata13', 'Ndata14', 'Ndata15', 'Ndata16', 'Ndata17', 'Ndata18',
    'Ptink01', 'Ptink02', 'Ptink03', 'Ptink04', 'Ptink05', 'Ptink06', 'Ptink07', 'Ptink08',
    'Ttlv11', 'Ttlv12', 'Ptlvb11', 'Ptlvbk11', 'Ptlvb12', 'Ptlvbk12', 'Ptlvb13', 'Ptlvb14',
    'Ptlvb15', 'Ptlvbk13', 'Ptlvbk14',
};
extern const u64 lbl_8048C5D0[17] = {
    'Penback', 'Psky', 'Pclo04', 'Pclo03', 'Pclo02', 'Pmapca', 'Pmaptou', 'Pclo01', 'Penback1',
    'Plicu01', 'Plicu02', 'Plicu07', 'Plicu08', 'Plicu03', 'Plicu04', 'Plicu05', 'Plicu06',
};
extern const u64 lbl_8048C658[8][3] = {
    { 'Plv1b02', 'Plv1b01', 'Tlv01' },
    { 'Plv2b02', 'Plv2b01', 'Tlv02' },
    { 'Plv3b02', 'Plv3b01', 'Tlv03' },
    { 'Plv4b02', 'Plv4b01', 'Tlv04' },
    { 'Plv5b02', 'Plv5b01', 'Tlv05' },
    { 'Plv6b02', 'Plv6b01', 'Tlv06' },
    { 'Plv7b02', 'Plv7b01', 'Tlv07' },
    { 'Plv8b02', 'Plv8b01', 'Tlv08' },
};
extern const u64 lbl_8048C718[15] = {
    'Pbsk01', 'Pdot03', 'Pdot02', 'Pdot01', 'Pbsbb05', 'Pbsbb04', 'Pbsbb03', 'Pbsbb02',
    'Pbsbb01', 'Pbsb05', 'Pbsb04', 'Pbsb03', 'Pbsb02', 'Pbsb01', 'Pbs01',
};
extern const u64 lbl_8048C790[24] = {
    'Ppl01', 'Ppl02', 'Ppl03', 'Ppl04', 'Ppl05', 'Ppl06', 'Ppl07', 'Ppl08',
    'Ppl09', 'Ppl10', 'Ppl11', 'Ppl12', 'Ppl13', 'Ppl14', 'Ppl15', 'Ppl16',
    'Ppl17', 'Ppl18', 'Ppl19', 'Ppl20', 'Ppl21', 'Ppl22', 'Ppl23', 'Ppl24',
};

extern const f32 lbl_8048C850[7] = { 1034.0f, 1277.0f, 1277.0f, 1034.0f, 1216.0f, 1277.0f, 1034.0f };
extern const s16 lbl_8048C86C[8][2] = {
    { -138, -346 }, { 22, -103 }, { 303, 365 }, { 56, 0 }, { 29, -266 }, { 235, -137 }, { 10, -268 }, { -130, 0 },
};
extern const s32 lbl_8048C88C[8][3] = {
    { 0, 1, 3 }, { 0, 1, 3 }, { 0, 1, 3 }, { 0, 1, 3 }, { 0, 1, 3 }, { 0, 1, 3 }, { 0, 1, 3 }, { 0, 2, 3 },
};
extern const s32 lbl_8048C8EC[8] = { 2, 6, 10, 14, 18, 22, 26, 29 };

/* Directions that move the cursor forward / back, by row and position: first for three steps, then for two */
extern const u8 lbl_8048C90C[8][3] = {
    { 3, 3, 3 }, { 0, 1, 0 }, { 1, 1, 1 }, { 0, 0, 3 }, { 1, 1, 2 }, { 0, 1, 0 }, { 0, 0, 0 }, { 1, 1, 0 },
};
extern const u8 lbl_8048C924[8][3] = {
    { 1, 1, 1 }, { 2, 3, 2 }, { 3, 3, 3 }, { 2, 2, 1 }, { 3, 3, 0 }, { 2, 3, 2 }, { 2, 2, 2 }, { 3, 3, 2 },
};
extern const u8 lbl_8048C93C[8][2] = {
    { 3, 3 }, { 0, 0 }, { 1, 1 }, { 0, 3 }, { 1, 2 }, { 0, 1 }, { 0, 0 }, { 1, 0 },
};
extern const u8 lbl_8048C94C[8][2] = {
    { 1, 1 }, { 2, 2 }, { 3, 3 }, { 2, 1 }, { 3, 0 }, { 2, 3 }, { 2, 2 }, { 3, 2 },
};

/* Cursor positions on the map, 4 per row */
extern const UnkPoint lbl_8048C95C[8 * 4] = {
    { 482, 184 }, { 371, 243 }, { 296, 272 }, { 164, 335 },
    { 235, 332 }, { 281, 265 }, { 388, 268 }, { 373, 161 },
    { 155, 314 }, { 260, 243 }, { 381, 160 }, { 435, 156 },
    { 318, 348 }, { 352, 273 }, { 325, 182 }, { 200, 175 },
    { 179, 207 }, { 267, 146 }, { 365, 207 }, { 295, 316 },
    { 178, 315 }, { 206, 239 }, { 312, 284 }, { 347, 210 },
    { 308, 346 }, { 300, 257 }, { 250, 197 }, { 224, 152 },
    { 179, 302 }, { 261, 252 }, { 372, 310 }, { 412, 229 },
};
extern const UnkPoint lbl_8048C9DC[8] = {
    { 161, 238 }, { 354, 90 }, { 435, 90 }, { 196, 105 }, { 295, 250 }, { 352, 125 }, { 224, 92 }, { 417, 129 },
};

extern const char lbl_8048C9FC[] = "kk_rupyNum_00.bti";
extern const char lbl_8048CA10[] = "kk_rupyNum_01.bti";
extern const char lbl_8048CA24[] = "kk_rupyNum_02.bti";
extern const char lbl_8048CA38[] = "kk_rupyNum_03.bti";
extern const char lbl_8048CA4C[] = "kk_rupyNum_04.bti";
extern const char lbl_8048CA60[] = "kk_rupyNum_05.bti";
extern const char lbl_8048CA74[] = "kk_rupyNum_06.bti";
extern const char lbl_8048CA88[] = "kk_rupyNum_07.bti";
extern const char lbl_8048CA9C[] = "kk_rupyNum_08.bti";
extern const char lbl_8048CAB0[] = "kk_rupyNum_09.bti";

extern const u64 lbl_8048CAC8[18] = {
    'P34', 'P33', 'P32', 'P31', 'P73', 'P53', 'P52', 'P51', 'P43',
    'P23', 'P62', 'P72', 'P71', 'P42', 'P41', 'P61', 'P22', 'P21',
};
extern const s32 lbl_8048CB58[4] = { 0, 1, 2, 1 };

/* First animation frame of the cursor sprite, by kind */
extern const s32 lbl_8048CB68[6] = { 0x1D6, 0x1E8, 0x1D0, 0x1EE, 0x1E2, 0x1DC };
/* Effect color, by row */
extern const u8 lbl_8048CB80[8][3] = {
    { 45, 120, 255 }, { 200, 160, 40 }, { 75, 255, 45 }, { 30, 160, 190 }, { 255, 65, 55 }, { 220, 30, 220 }, { 0, 0, 0 }, { 0, 0, 0 },
};
extern const s32 lbl_8048CB98[29] = {
    0, 0, 0, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 6, 6, 6, 6,
};
extern const s32 lbl_8048CC0C[4] = { 0x3C, 0x3E, 0x3D, 0x3F };
extern const char lbl_8048CC1C[] = "player_sob.bin";
extern const char lbl_8048CC2C[] = "enemy_both2_sob.bin";

extern JUTVideo* lbl_8053A980; /* JUTVideo::sManager */
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80543898;
extern const f32 lbl_805438BC;
extern const f32 lbl_805438C4;
extern const f32 lbl_805438CC;
extern const f32 lbl_805438D8;
extern const f32 lbl_805438DC;

void fn_8005E8DC(s32 tevStage); /* GXSetTevDirect */
u8 fn_8013CB44(JPABaseEmitter* emitter, const Vec3f* pos, s32 layer, s32 priority, u8 checkHeight);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_802F86CC(void* arg0, Vec3f* pos, void* sob, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params);
void fn_80406634(UnkStruct_80405B10* self, s32 kind, u8 arg2);
}

static inline int getFbWidth(JUTVideo* video) {
    return video->mRenderObj->fbWidth;
}

static inline int getEfbHeight(JUTVideo* video) {
    return video->mRenderObj->efbHeight;
}

static inline void setGlobalPrmColor(JPABaseEmitter* emitter, u8 r, u8 g, u8 b) {
    emitter->mGlobalPrmColor.r = r;
    emitter->mGlobalPrmColor.g = g;
    emitter->mGlobalPrmColor.b = b;
}

static inline void setColorFromTable(JPABaseEmitter* emitter, const u8 (*colors)[3], s32 row) {
    setGlobalPrmColor(emitter, colors[row][0], colors[row][1], colors[row][2]);
}

static inline s16 getPointX(const UnkPoint* points, s32 index) {
    return points[index].x;
}

static inline s16 getPointY(const UnkPoint* points, s32 index) {
    return points[index].y;
}

static inline s32 getSprite(const s32* sprites, s32 kind) {
    return sprites[kind];
}

static inline void drawSprite(Vec3f* pos, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params) {
    void* sob = lbl_8053AAF8->unk_0xA4->getResource('SOB ', fileName);
    fn_802F86CC(lbl_8053AB10->unk_0x20, pos, sob, index, scaleX, scaleY, params);
}

static inline void UnkPaletteMap_init(UnkPaletteMap* self) {
    u8 i;

    self->unk_0x10.value = -1;
    self->unk_0x14.value = -1;
    for (i = 0; i < 16; i++) {
        self->mEntries[i] = i;
    }
}

static inline void UnkDrawParams_init(UnkDrawParams* self) {
    UnkPaletteMap_init(&self->mPaletteMap);
    self->mPaletteMap.unk_0x10.value = -1;
    self->mPaletteMap.unk_0x14.value = 0;
    self->mMtx = 0;
    self->unk_0x1C = 0;
    self->unk_0x1D = 0;
    self->unk_0x1E = 0;
    self->unk_0x1F = 1;
    self->unk_0x20 = 1;
    self->unk_0x21 = 0;
    self->unk_0x22 = 0;
    self->unk_0x23 = 0;
    self->unk_0x24 = 0;
    self->unk_0x25 = 0;
    self->unk_0x26 = 1;
    self->unk_0x28 = 3;
    self->unk_0x2C = 1;
    self->unk_0x2D = 0;
    self->unk_0x2E = 0;
    self->unk_0x30 = -1;
    self->unk_0x34 = 0;
    self->unk_0x38 = 2;
}

void fn_80406634(UnkStruct_80405B10* self, s32 kind, u8 arg2) {
    const UnkStruct_8048C1F8* tables = (const UnkStruct_8048C1F8*)&lbl_8048C1F8;
    UnkDrawParams params;
    Vec3f pos;
    f32 x;
    f32 y;

    UnkDrawParams_init(&params);

    self->unk_0x432++;
    if (self->unk_0x432 >= 6000) {
        self->unk_0x432 = 0;
    }

    x = getPointX(tables->mPoints[0], self->unk_0x348 + self->unk_0x340 * 4);
    y = getPointY(tables->mPoints[0], self->unk_0x348 + self->unk_0x340 * 4);
    if (!arg2) {
        y -= lbl_805438D8;
    }

    pos.x = self->unk_0x3A0 + x * (lbl_805438C4 / getFbWidth(lbl_8053A980));
    pos.y = self->unk_0x3A4 + y * (lbl_805438CC / getEfbHeight(lbl_8053A980));
    pos.z = lbl_80543898;

    fn_8005E8DC(0);
    fn_8005E8DC(1);
    fn_8005E8DC(2);
    fn_8005E8DC(3);

    params.unk_0x26 = 0;
    params.unk_0x1D = 1;
    params.unk_0x1C = 1;
    params.mPaletteMap.unk_0x10.rgba.a = lbl_805438DC * self->mAlpha;

    if (self->unk_0x308 == NULL) {
        self->unk_0x308 = fn_8013CC50(0, &pos, 0x32C, 1, 0, NULL, NULL, 1, lbl_805438BC);
        setColorFromTable(self->unk_0x308, tables->mColors, self->unk_0x340);
    } else {
        fn_8013CB44(self->unk_0x308, &pos, 1, 0, 1);
    }

    if (self->unk_0x30C == NULL) {
        self->unk_0x30C = fn_8013CC50(0, &pos, 0x184, 1, 0, NULL, NULL, 1, lbl_805438BC);
    } else {
        fn_8013CB44(self->unk_0x30C, &pos, 1, 0, 1);
    }

    drawSprite(&pos, tables->mFileName, getSprite(tables->mSprites, kind) + self->unk_0x432 % 6, lbl_805438BC, lbl_805438BC,
               &params);
}
