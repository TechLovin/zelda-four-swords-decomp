// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

/* Class, slot and parameter names follow JSystem (inferred) */
class JKRArchive {
public:
    /* 0x08 */ virtual ~JKRArchive();
    /* 0x0C */ virtual void unmount();
    /* 0x10 */ virtual bool becomeCurrent(const char* path);
    /* 0x14 */ virtual void* getResource(const char* path);
    /* 0x18 */ virtual void* getResource(u32 type, const char* name);
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

/* header of a BTI texture */
struct ResTIMG {
    /* 0x00 */ u8 format;
    /* 0x01 */ u8 alphaEnabled;
    /* 0x02 */ u16 width;
    /* 0x04 */ u16 height;
    /* 0x06 */ u8 wrapS;
    /* 0x07 */ u8 wrapT;
    /* 0x08 */ u8 indexTexture;
    /* 0x09 */ u8 colorFormat;
    /* 0x0A */ u16 numColors;
    /* 0x0C */ u32 paletteOffset;
    /* 0x10 */ u8 mipmapEnabled;
    /* 0x11 */ u8 doEdgeLOD;
    /* 0x12 */ u8 biasClamp;
    /* 0x13 */ u8 maxAnisotropy;
    /* 0x14 */ u8 minFilter;
    /* 0x15 */ u8 magFilter;
    /* 0x16 */ u8 minLOD; /* signed, in 1/8 */
    /* 0x17 */ u8 maxLOD;
    /* 0x18 */ u8 mipmapCount;
    /* 0x1A */ s16 LODBias;
    /* 0x1C */ u32 imageOffset;
}; /* size = 0x20 */

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;

typedef enum GXTexFmt { GX_TF_I4, GX_TF_I8, GX_TF_IA4, GX_TF_IA8 } GXTexFmt; /* the rest isn't declared */
typedef enum GXTexWrapMode { GX_CLAMP, GX_REPEAT, GX_MIRROR } GXTexWrapMode;
typedef enum GXTexFilter { GX_NEAR, GX_LINEAR } GXTexFilter; /* the mipmap filters aren't declared */
typedef enum GXAnisotropy { GX_ANISO_1, GX_ANISO_2, GX_ANISO_4 } GXAnisotropy;
typedef enum GXTlutFmt { GX_TL_IA8, GX_TL_RGB565, GX_TL_RGB5A3 } GXTlutFmt;

/* GXInitTexObj */
void fn_8005D6E0(void* obj, const void* image, u16 width, u16 height, GXTexFmt format, GXTexWrapMode wrapS,
                 GXTexWrapMode wrapT, u8 mipmap);
/* GXInitTexObjCI */
void fn_8005D92C(void* obj, const void* image, u16 width, u16 height, GXTexFmt format, GXTexWrapMode wrapS,
                 GXTexWrapMode wrapT, u8 mipmap, u32 tlutName);
/* GXInitTexObjLOD */
void fn_8005D974(void* obj, u32 minFilter, u32 magFilter, f32 minLOD, f32 maxLOD, f32 lodBias, u8 biasClamp,
                 u8 doEdgeLOD, u32 maxAnisotropy);
/* GXInitTlutObj */
void fn_8005DCC8(void* tlutObj, const void* lut, u32 format, u16 numEntries);

f32 fn_801CB270(const char* name, void* texObj, void* tlutObj);

static inline GXTlutFmt getColorFormat(const ResTIMG* timg) {
    return (GXTlutFmt)timg->colorFormat;
}

static inline GXTexFilter getMinFilter(const ResTIMG* timg) {
    return (GXTexFilter)timg->minFilter;
}

static inline GXTexFilter getMagFilter(const ResTIMG* timg) {
    return (GXTexFilter)timg->magFilter;
}

static inline GXAnisotropy getMaxAnisotropy(const ResTIMG* timg) {
    return (GXAnisotropy)timg->maxAnisotropy;
}

static inline ResTIMG* getTimg(const char* name) {
    return (ResTIMG*)lbl_8053AAF8->unk_0xA4->getResource('TIMG', name);
}
}

f32 fn_801CB270(const char* name, void* texObj, void* tlutObj) {
    ResTIMG* timg = getTimg(name);
    bool mipmap = timg->mipmapEnabled > 0;
    u8* image = (u8*)timg;

    image += timg->imageOffset ? timg->imageOffset : 0x20;
    if (timg->indexTexture) {
        fn_8005D92C(texObj, image, timg->width, timg->height, (GXTexFmt)timg->format, (GXTexWrapMode)timg->wrapS,
                    (GXTexWrapMode)timg->wrapT, mipmap, 0);
        if (tlutObj != NULL) {
            u8* palette = (u8*)timg;

            palette += timg->paletteOffset;
            fn_8005DCC8(tlutObj, palette, timg->colorFormat, timg->numColors);
        }
    } else {
        fn_8005D6E0(texObj, image, timg->width, timg->height, (GXTexFmt)timg->format, (GXTexWrapMode)timg->wrapS,
                    (GXTexWrapMode)timg->wrapT, mipmap);
    }
    fn_8005D974(texObj, timg->minFilter, timg->magFilter, 0.125f * (s8)timg->minLOD, 0.125f * (s8)timg->maxLOD,
                0.01f * timg->LODBias, timg->biasClamp, timg->doEdgeLOD, timg->maxAnisotropy);
    return timg->height * (1.0f / timg->width);
}
