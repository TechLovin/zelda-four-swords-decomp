/* Functions from 0x8008E6A4 to 0x80093598, found by decomp-toolkit. */
#include "common.h"
typedef struct CStick {
    /* 0x0 */ f32 mPosX;
    /* 0x4 */ f32 mPosY;
    /* 0x8 */ f32 mValue;
    /* 0xC */ s16 mAngle;
} CStick;

typedef struct CButton {
    /* 0x00 */ u32 mButton;
    /* 0x04 */ u32 mTrigger;
    /* 0x08 */ u32 mRelease;
    /* 0x0C */ u8 mAnalogA;
    /* 0x0D */ u8 mAnalogB;
    /* 0x0E */ u8 mTriggerLeft;
    /* 0x0F */ u8 mTriggerRight;
    /* 0x10 */ f32 mAnalogL;
    /* 0x14 */ f32 mAnalogR;
    /* 0x18 */ u32 mRepeat;
    /* 0x1C */ u32 mRepeatTimer;
    /* 0x20 */ u32 mRepeatCount;
    /* 0x24 */ u32 mRepeatMask;
    /* 0x28 */ u32 mRepeatDelay;
    /* 0x2C */ u32 mRepeatRate;
} CButton;

typedef struct GlobalObject {
    u8 unk_0x0[0x10];
} GlobalObject;


typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

/* INF1 block of a BFN font resource */
typedef struct ResFontInf1 {
    /* 0x00 */ u32 magic;
    /* 0x04 */ u32 size;
    /* 0x08 */ u16 fontType;
    /* 0x0A */ u16 ascent;
    /* 0x0C */ u16 descent;
    /* 0x0E */ u16 width;
    /* 0x10 */ u16 leading;
    /* 0x12 */ u16 defaultCode;
} ResFontInf1;

/* JUTFont::TWidth */
typedef struct JUTFontWidth {
    /* 0x0 */ u8 unk_0x0;
    /* 0x1 */ u8 unk_0x1;
} JUTFontWidth;

/* WID1 block of a BFN font resource */
typedef struct ResFontWid1 {
    /* 0x00 */ u32 magic;
    /* 0x04 */ u32 size;
    /* 0x08 */ u16 startCode;
    /* 0x0A */ u16 endCode;
    /* 0x0C */ JUTFontWidth widths[1]; /* endCode - startCode + 1 entries */
} ResFontWid1;

/* GLY1 block of a BFN font resource */
typedef struct ResFontGly1 {
    /* 0x00 */ u32 magic;
    /* 0x04 */ u32 size;
    /* 0x08 */ u16 startCode;
    /* 0x0A */ u16 endCode;
    /* 0x0C */ u16 cellWidth;
    /* 0x0E */ u16 cellHeight;
    /* 0x10 */ u32 textureSize;
    /* 0x14 */ u16 textureFormat;
    /* 0x16 */ u16 numRows;
    /* 0x18 */ u16 numColumns;
    /* 0x1A */ u16 textureWidth;
    /* 0x1C */ u16 textureHeight;
    /* 0x1E */ u16 unk_0x1E;
    /* 0x20 */ u8 data[1]; /* textureSize bytes per page */
} ResFontGly1;

/* MAP1 block of a BFN font resource */
typedef struct ResFontMap1 {
    /* 0x00 */ u32 magic;
    /* 0x04 */ u32 size;
    /* 0x08 */ u16 mappingMethod;
    /* 0x0A */ u16 startCode;
    /* 0x0C */ u16 endCode;
    /* 0x0E */ u16 numEntries;
    /* 0x10 */ u16 entries[1]; /* numEntries values, or code / glyph pairs for method 3 */
} ResFontMap1;

/* start of every block of a BFN font resource */
typedef struct ResFontBlock {
    /* 0x00 */ s32 magic;
    /* 0x04 */ u32 size;
} ResFontBlock;

/* header of a BFN font resource, followed by its blocks */
typedef struct ResFONT {
    /* 0x00 */ u32 magic;
    /* 0x04 */ u32 version;
    /* 0x08 */ u32 fileSize;
    /* 0x0C */ u32 numBlocks;
    /* 0x10 */ u8 unk_0x10[0x10];
} ResFONT; /* size = 0x20 */

typedef struct JUTResFont JUTResFont;
typedef BOOL (*IsLeadByteFunc)(s32 chr);

#pragma cplusplus on
/* JUTFont's virtual functions (names from JSystem, inferred) */
class JUTFont {
public:
    /* 0x08 */ virtual ~JUTFont();
    /* 0x0C */ virtual void setGX();
    /* 0x10 */ virtual void setGX(const void* color1, const void* color2);
    /* 0x14 */ virtual f32 drawChar_scale(f32 x, f32 y, f32 width, f32 height, int chr, bool flag);
    /* 0x18 */ virtual int getLeading() const;
    /* 0x1C */ virtual int getAscent() const;
    /* 0x20 */ virtual int getDescent() const;
    /* 0x24 */ virtual int getHeight() const;
    /* 0x28 */ virtual int getWidth() const;
    /* 0x2C */ virtual void getWidthEntry(int chr, JUTFontWidth* width) const;
    /* 0x30 */ virtual int getCellWidth() const;
    /* 0x34 */ virtual int getCellHeight() const;
    /* 0x38 */ virtual int getFontType() const;
    /* 0x3C */ virtual void* getResFont() const;
    /* 0x40 */ virtual bool isLeadByte(int chr) const;
    /* 0x44 */ virtual void loadImage(int code, s32 texMapID);
};

/* The virtual function JUTResFont adds; its fields are in JUTResFont below */
class JUTResFontVirtual : public JUTFont {
public:
    /* 0x48 */ virtual void setBlock();
};
#pragma cplusplus reset

/* JUTResFont */
struct JUTResFont {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 mValid;
    /* 0x05 */ u8 mFixed;
    /* 0x08 */ s32 mFixedWidth;
    /* 0x0C */ u32 mColor1; /* JUtility::TColor, top left */
    /* 0x10 */ u32 mColor2; /* top right */
    /* 0x14 */ u32 mColor3; /* bottom left */
    /* 0x18 */ u32 mColor4; /* bottom right */
    /* 0x1C */ s32 mWidth;
    /* 0x20 */ s32 mHeight;
    /* 0x24 */ u8 mTexObj[0x20]; /* GXTexObj */
    /* 0x44 */ s32 mTexPageIdx;
    /* 0x48 */ ResFONT* mResFont;
    /* 0x4C */ ResFontInf1* mInf1Ptr;
    /* 0x50 */ void** mpMemBlocks;
    /* 0x54 */ ResFontWid1** mpWidthBlocks;
    /* 0x58 */ ResFontGly1** mpGlyphBlocks;
    /* 0x5C */ ResFontMap1** mpMapBlocks;
    /* 0x60 */ u16 mWid1BlockNum;
    /* 0x62 */ u16 mGly1BlockNum;
    /* 0x64 */ u16 mMap1BlockNum;
    /* 0x66 */ u16 unk_0x66;
    /* 0x68 */ u16 mMaxCode;
    /* 0x6C */ const IsLeadByteFunc* mIsLeadByte;
}; /* size = 0x70 */

extern u8 lbl_80499428[]; /* JUTFont's vtable */
extern u8 lbl_804994C0[]; /* JUTResFont's vtable */

s32 fn_80091D0C(const JUTResFont* self, s32 chr); /* JUTResFont::getFontCode */

void* fn_80084514(u32 size, void* heap, s32 alignment);            /* operator new[] */
void fn_800845A4(void* ptr);                                       /* operator delete[] */
void fn_8008CC6C(JUTResFont* self);                                /* JUTFont::initialize_state */
void fn_80090EF0(JUTResFont* self);                                /* JUTResFont::deleteMemBlocks_ResFont */
void fn_80090F14(JUTResFont* self);                                /* JUTResFont::initialize_state */
u8 fn_80090FC0(JUTResFont* self, const void* resFont, void* heap); /* JUTResFont::protected_initiate */

/* JUTFont::~JUTFont */
static inline void JUTFont_destroy(JUTResFont* self) {
    if (self != NULL) {
        self->vtable = lbl_80499428;
    }
}

/* JUTResReference */
typedef struct JUTResReference {
    /* 0x00 */ u8 mType;
    /* 0x01 */ u8 mNameLength;
    /* 0x02 */ char mName[0x100];
} JUTResReference;

/* JUTProcBar::CTime */
typedef struct JUTProcBarTime {
    /* 0x00 */ u32 mTick;
    /* 0x04 */ u32 mCost;
    /* 0x08 */ u32 mMaxCost;
    /* 0x0C */ u32 unk_0x0C;
    /* 0x10 */ u8 mR;
    /* 0x11 */ u8 mG;
    /* 0x12 */ u8 mB;
} JUTProcBarTime;

/* JUTProcBar (names from JSystem, inferred) */
typedef struct JUTProcBar {
    /* 0x000 */ JUTProcBarTime mIdle;
    /* 0x014 */ JUTProcBarTime mGp;
    /* 0x028 */ JUTProcBarTime mCpu;
    /* 0x03C */ JUTProcBarTime mGpWait;
    /* 0x050 */ JUTProcBarTime mWholeLoop;
    /* 0x064 */ JUTProcBarTime mUsers[8];
    /* 0x104 */ s32 mCostFrame;
    /* 0x108 */ u32 unk_0x108;
    /* 0x10C */ u8 mVisible;
    /* 0x110 */ s32 unk_0x110;
    /* 0x114 */ s32 mBarWidth;
    /* 0x118 */ s32 mPosX;
    /* 0x11C */ s32 mPosY;
    /* 0x120 */ s32 mWidth;
    /* 0x124 */ s32 mUserPosition;
    /* 0x128 */ s32 unk_0x128;
    /* 0x12C */ void* mWatchHeap;
    /* 0x130 */ u8 mHeapBarVisible;
} JUTProcBar;

typedef struct GXRenderModeObj {
    /* 0x00 */ s32 viTVmode;
    /* 0x04 */ u16 fbWidth;
    /* 0x06 */ u16 efbHeight;
    /* 0x08 */ u16 xfbHeight;
} GXRenderModeObj; /* only the start is declared, size = 0x3C */

typedef void* OSMessage;
typedef struct OSThread OSThread;

typedef struct OSThreadQueue {
    /* 0x0 */ OSThread* head;
    /* 0x4 */ OSThread* tail;
} OSThreadQueue;

typedef struct OSMessageQueue {
    /* 0x00 */ OSThreadQueue queueSend;
    /* 0x08 */ OSThreadQueue queueReceive;
    /* 0x10 */ OSMessage* msgArray;
    /* 0x14 */ s32 msgCount;
    /* 0x18 */ s32 firstIndex;
    /* 0x1C */ s32 usedCount;
} OSMessageQueue; /* size = 0x20 */

typedef void (*VIRetraceCallback)(u32 retraceCount);

/* JUTVideo (names from JSystem, inferred) */
struct JUTVideo;

typedef struct JUTVideoVtable {
    /* 0x00 */ void* unk_0x00[2];
    /* 0x08 */ struct JUTVideo* (*dtor)(struct JUTVideo* self, s16 flag);
} JUTVideoVtable;

typedef struct JUTVideo {
    /* 0x00 */ JUTVideoVtable* vtable;
    /* 0x04 */ const GXRenderModeObj* mRenderObj;
    /* 0x08 */ u32 unk_0x08;
    /* 0x0C */ u32 mRetraceCount;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ s32 unk_0x18;
    /* 0x1C */ VIRetraceCallback mPreRetraceCallback;
    /* 0x20 */ VIRetraceCallback mPostRetraceCallback;
    /* 0x24 */ VIRetraceCallback mPreCallback;
    /* 0x28 */ VIRetraceCallback mPostCallback;
    /* 0x2C */ u8 mSetBlack;
    /* 0x30 */ s32 mSetBlackFrameCount;
    /* 0x34 */ OSMessage mMessage;
    /* 0x38 */ OSMessageQueue mMessageQueue;
} JUTVideo; /* only the start is known */

/* JUTXfb (names from JSystem, inferred) */
void* fn_80084370(u32 size); /* operator new */
#pragma cplusplus on
typedef struct JUTXfb {
    inline JUTXfb(void* heap, s32 bufferNum);
    void* operator new(u32 size) { return fn_80084370(size); }

    /* 0x00 */ void* mBuffer[3];
    /* 0x0C */ u8 mXfbAllocated[3];
    /* 0x10 */ s32 mBufferNum;
    /* 0x14 */ s16 mDrawingXfbIndex;
    /* 0x16 */ s16 mDrawnXfbIndex;
    /* 0x18 */ s16 mDisplayingXfbIndex;
    /* 0x1C */ s32 mSDrawingFlag;
} JUTXfb; /* size = 0x20 */
#pragma cplusplus reset

extern JUTVideo* lbl_8053A980; /* JUTVideo::sManager */
extern JUTXfb* lbl_8053A998;   /* JUTXfb::sManager */

void* fn_80084370(u32 size);                         /* operator new */
void fn_8004C228(void);                              /* VIWaitForRetrace */
void fn_8004C6F0(const GXRenderModeObj* mode);       /* VIConfigure */
void fn_8004CF18(void);                              /* VIFlush */
void fn_8004D048(void* fb);                          /* VISetNextFrameBuffer */
u32 fn_8004D140(void);                               /* VIGetRetraceCount */
VIRetraceCallback fn_8004BA50(VIRetraceCallback callback); /* VISetPreRetraceCallback */
VIRetraceCallback fn_8004BA94(VIRetraceCallback callback); /* VISetPostRetraceCallback */
BOOL fn_80042F1C(OSMessageQueue* queue, OSMessage message, s32 flags); /* OSSendMessage */
void fn_8005BD44(void);                              /* GXSetDrawDone */
extern u8 lbl_8053A98C;                              /* sDrawWaiting */
extern void* lbl_8053A990;                           /* static frameBuffer of preRetraceProc */
extern s8 lbl_8053A994;                              /* its guard */
typedef struct JUTDirectPrint JUTDirectPrint;
extern JUTDirectPrint* lbl_8053A8F8;                 /* JUTDirectPrint::sDirectPrint */
void fn_80089C70(JUTDirectPrint* self, void* frameBuffer, u16 width, u16 height); /* JUTDirectPrint::changeFrameBuffer */
void* fn_8004D0B4(void);                             /* VIGetNextFrameBuffer */
void fn_8005CE08(void* dest, u8 clear);              /* GXCopyDisp */
void fn_8005BA0C(void);                              /* GXFlush */
extern JUTVideoVtable lbl_80499510[];                /* JUTVideo vtable */
extern u32 lbl_8053A984;                             /* JUTVideo::sVideoLastTick */
extern u32 lbl_8053A988;                             /* JUTVideo::sVideoInterval */
void fn_8004BD78(void);                              /* VIInit */
void fn_8004D0C4(BOOL black);                        /* VISetBlack */
void fn_80042EBC(OSMessageQueue* queue, OSMessage* buffer, s32 count); /* OSInitMessageQueue */
void (*fn_8005C094(void (*callback)(void)))(void);   /* GXSetDrawDoneCallback */
JUTVideo* fn_80092B38(JUTVideo* self, const GXRenderModeObj* mode);    /* JUTVideo::JUTVideo */
void fn_80092C94(u32 retraceCount);                  /* JUTVideo::preRetraceProc */
void fn_80092EFC(void);                              /* JUTVideo::drawDoneCallback */
void fn_80092F84(u32 retraceCount);                  /* JUTVideo::postRetraceProc */
void fn_80092FD0(JUTVideo* self, const GXRenderModeObj* mode);         /* JUTVideo::setRenderMode */
void fn_8005BE5C(void);                                         /* GXPixModeSync */
void fn_8005C584(u16 left, u16 top, u16 width, u16 height);     /* GXSetTexCopySrc */
void fn_8005C634(u16 width, u16 height, s32 format, u8 mipmap); /* GXSetTexCopyDst */
void fn_8005CF70(void* dest, u8 clear);                         /* GXCopyTex */
u16 fn_8005C7E0(u16 efbHeight, f32 yScale);          /* GXGetNumXfbLines */
f32 fn_8005C870(u16 efbHeight, u16 xfbHeight);       /* GXGetYScaleFactor */
void fn_80093198(JUTXfb* self, u16 width, u16 height, void* heap, s32 bufferNum); /* JUTXfb::initiate */

extern JUTProcBar* lbl_8053A968; /* JUTProcBar::sManager */
extern f32 lbl_80539DB0;
extern f32 lbl_80539DB4;
extern const f32 lbl_8053B8C8; /* 8.0f */
extern const f32 lbl_8053B8CC; /* 10.0f */

u32 OSGetTick(void);
void dtor_80084580(void* ptr); /* operator delete */
void fn_8008EED8(JUTProcBar* self);
void fn_800906EC(JUTProcBar* self);

static inline void JUTProcBarTime_start(JUTProcBarTime* self, u8 r, u8 g, u8 b) {
    self->mR = r;
    self->mG = g;
    self->mB = b;
    self->mTick = OSGetTick();
}

static inline void JUTProcBar_delete(JUTProcBar* self) {
    if (self != NULL) {
        lbl_8053A968 = NULL;
        dtor_80084580(self);
    }
}

static inline void JUTXfb_clearIndex(JUTXfb* self) {
    self->mDrawingXfbIndex = -1;
    self->mDrawnXfbIndex = -1;
    self->mDisplayingXfbIndex = -1;
}

static inline void* JUTXfb_getDrawnXfb(const JUTXfb* self) {
    if (self->mDrawnXfbIndex >= 0) {
        return self->mBuffer[self->mDrawnXfbIndex];
    }
    return NULL;
}

static inline void* JUTXfb_getDisplayingXfb(const JUTXfb* self) {
    if (self->mDisplayingXfbIndex >= 0) {
        return self->mBuffer[self->mDisplayingXfbIndex];
    }
    return NULL;
}

#pragma cplusplus on
/* JUTVideo's virtual destructor */
class JUTVideoInterface {
public:
    /* 0x08 */ virtual ~JUTVideoInterface();
};

static inline void JUTVideo_delete(JUTVideo* self) {
    delete (JUTVideoInterface*)self;
}
#pragma cplusplus reset

static inline u16 JUTVideo_getFbWidth(const JUTVideo* self) {
    return self->mRenderObj->fbWidth;
}

static inline u16 JUTVideo_getEfbHeight(const JUTVideo* self) {
    return self->mRenderObj->efbHeight;
}

static inline u16 JUTVideo_getXfbHeight(const JUTVideo* self) {
    return self->mRenderObj->xfbHeight;
}

#pragma cplusplus on
inline JUTXfb::JUTXfb(void* heap, s32 bufferNum) {
    mBufferNum = bufferNum;
    JUTXfb_clearIndex(this);
    mSDrawingFlag = 99;

    u16 efbHeight = JUTVideo_getEfbHeight(lbl_8053A980);
    u16 width = JUTVideo_getFbWidth(lbl_8053A980);
    u16 xfbHeight = JUTVideo_getXfbHeight(lbl_8053A980);
    f32 yScale = fn_8005C870(efbHeight, xfbHeight);
    u16 lines = fn_8005C7E0(efbHeight, yScale);
    fn_80093198(this, width, lines, heap, bufferNum);
}
#pragma cplusplus reset

static inline void JUTXfb_delete(JUTXfb* self) {
    if (self != NULL) {
        s32 i;

        for (i = 0; i < 3; i++) {
            if (self->mXfbAllocated[i] && self->mBuffer[i] != NULL) {
                dtor_80084580(self->mBuffer[i]);
            }
        }
        lbl_8053A998 = NULL;
        dtor_80084580(self);
    }
}

/* JMath::TAtanTable::get_: y / x is in 0..1 */
static inline f32 TAtanTable_get(const f32* table, f32 y, f32 x) {
    if (0.0f == x) {
        return 0.0f;
    }
    return table[(int)(0.5f + 1024.0f * y / x)];
}

/* JMath::TAtanTable::atan2_, in radians */
static inline f32 TAtanTable_atan2(const f32* table, f32 y, f32 x) {
    if (y >= 0.0f) {
        if (x >= 0.0f) {
            if (x >= y) {
                return TAtanTable_get(table, y, x);
            } else {
                return 1.5707964f - TAtanTable_get(table, x, y);
            }
        } else {
            x = -x;
            if (x < y) {
                return 1.5707964f + TAtanTable_get(table, x, y);
            } else {
                return 3.1415927f - TAtanTable_get(table, y, x);
            }
        }
    } else {
        y = -y;
        if (x < 0.0f) {
            x = -x;
            if (x >= y) {
                return -3.1415927f + TAtanTable_get(table, y, x);
            } else {
                return -1.5707964f - TAtanTable_get(table, x, y);
            }
        } else {
            if (x < y) {
                return -1.5707964f + TAtanTable_get(table, x, y);
            } else {
                return -TAtanTable_get(table, y, x);
            }
        }
    }
}

static inline u8 JSUHiByte(u16 value) {
    return value >> 8;
}

static inline u8 JSULoByte(u16 value) {
    return value;
}

/* names from JSystem, inferred */
typedef struct ResNTABEntry {
    /* 0x0 */ u16 mKeyCode;
    /* 0x2 */ u16 mOffs;
} ResNTABEntry;

typedef struct ResNTAB {
    /* 0x0 */ u16 mEntryNum;
    /* 0x2 */ u16 mPad;
    /* 0x4 */ ResNTABEntry mEntries[1];
} ResNTAB;

typedef struct JUTNameTab {
    /* 0x0 */ void* vtable;
    /* 0x4 */ const ResNTAB* mNameTable;
    /* 0x8 */ u32 unk_0x08;
    /* 0xC */ u16 mNameNum;
} JUTNameTab; /* size = 0x10 */

static inline const char* ResNTAB_getName(const ResNTAB* self, u16 index) {
    return (const char*)self + self->mEntries[index].mOffs;
}

/* JUTGraphFifo (names from JSystem, inferred) */
typedef struct JUTGraphFifo {
    /* 0x00 */ void* vtable;
    /* 0x04 */ void* mFifo; /* GXFifoObj* */
    /* 0x08 */ void* mBase;
    /* 0x0C */ u32 mSize;
} JUTGraphFifo; /* size = 0x10 */

extern u8 lbl_8053A958; /* JUTGraphFifo::sInitiated */

void* fn_800838C8(void* heap, u32 size, int alignment);      /* JKRHeap::alloc */
void* GXInit(void* base, u32 size);
void GXInitFifoBase(void* fifo, void* base, u32 size);
void fn_80059D2C(void* fifo, void* readPtr, void* writePtr); /* GXInitFifoPtrs */
void fn_8005DD00(void* tlutObj, u32 tlutName);               /* GXLoadTlut */
JUTResFont* fn_8008CC40(JUTResFont* self);                   /* JUTFont::JUTFont */
u8 fn_80090F40(JUTResFont* self, const void* resFont, void* heap); /* JUTResFont::initiate */

extern u8 lbl_804994A0[];          /* JUTGraphFifo vtable */
extern u8 lbl_804994B0[];          /* JUTNameTab vtable */
extern void* lbl_8053A8A8;         /* JKRHeap::sSystemHeap */
extern JUTGraphFifo* lbl_8053A95C; /* JUTGraphFifo::sCurrentFifo */
extern u8 lbl_8053A960[5];         /* JUTGraphFifo::mGpStatus */

void fn_8005A048(void* fifo);                                                    /* GXSaveCPUFifo */
void fn_8005A144(u8* overhi, u8* underlow, u8* readIdle, u8* cmdIdle, u8* brkpt); /* GXGetGPStatus */
void fn_8008393C(void* heap, void* ptr);                                         /* JKRHeap::free */
void fn_8008E9B8(JUTNameTab* self, const ResNTAB* nameTable);                    /* JUTNameTab::setResource */

typedef struct ResTLUT {
    /* 0x00 */ u8 mFormat;
    /* 0x01 */ u8 mTransparency;
    /* 0x02 */ u16 mNumColors;
    /* 0x04 */ u8 unk_0x04[0x1C];
} ResTLUT; /* size = 0x20, followed by the colors */

typedef struct JUTPalette {
    /* 0x00 */ u8 mTlutObj[0xC]; /* GXTlutObj */
    /* 0x0C */ u8 mTlutName;
    /* 0x0D */ u8 mFormat;
    /* 0x10 */ void* mColorTable;
    /* 0x14 */ u16 mNumColors;
    /* 0x16 */ u8 mTransparency;
} JUTPalette; /* size = 0x18 */

/* header of a BTI texture */
typedef struct ResTIMG {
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
    /* 0x16 */ s8 minLOD;
    /* 0x17 */ s8 maxLOD;
    /* 0x18 */ u8 mipmapCount;
    /* 0x1A */ s16 LODBias;
    /* 0x1C */ u32 imageOffset;
} ResTIMG; /* size = 0x20 */

/* JUTTexture (names from JSystem, inferred) */
typedef struct JUTTexture {
    /* 0x00 */ u8 mTexObj[0x20]; /* GXTexObj */
    /* 0x20 */ ResTIMG* mTexInfo;
    /* 0x24 */ void* mTexData;
    /* 0x28 */ JUTPalette* mEmbPalette;
    /* 0x2C */ JUTPalette* mAttachedPalette;
    /* 0x30 */ u8 mWrapS;
    /* 0x31 */ u8 mWrapT;
    /* 0x32 */ u8 mMinFilter;
    /* 0x33 */ u8 mMagFilter;
    /* 0x34 */ u16 mMinLOD;
    /* 0x36 */ u16 mMaxLOD;
    /* 0x38 */ s16 mLODBias;
    /* 0x3A */ u8 mTlutName;
    /* 0x3B */ u8 mFlags;
    /* 0x3C */ ResTIMG* mOwnTexInfo; /* allocated by the width/height/format constructor */
} JUTTexture; /* size = 0x40 */

/* JUTTexture::mFlags */
#define JUTTEXTURE_OWNS_TEXINFO 0x1
#define JUTTEXTURE_OWNS_PALETTE 0x2

void DCFlushRange(void* addr, u32 length);
void* fn_800844C4(u32 size, s32 alignment); /* operator new[] */
/* GXGetTexBufferSize */
u32 fn_8005D4BC(u16 width, u16 height, u32 format, u8 mipmap, u8 maxLOD);
/* GXInitTexObjCI */
void fn_8005D92C(void* obj, const void* image, u16 width, u16 height, s32 format, s32 wrapS, s32 wrapT, u8 mipmap,
                 u32 tlutName);
void fn_8005DC74(void* obj, s32 mapID);                                    /* GXLoadTexObj */
void fn_800923D8(JUTTexture* self, const ResTIMG* img, u8 tlutName);       /* JUTTexture::storeTIMG */
void fn_80092798(JUTTexture* self);              /* JUTTexture::initTexObj() */
void fn_80092888(JUTTexture* self, u32 tlutName); /* JUTTexture::initTexObj(GXTlut) */
typedef enum GXTexFmt { GX_TF_I4, GX_TF_I8, GX_TF_IA4, GX_TF_IA8 } GXTexFmt; /* the rest isn't declared */
typedef enum GXTexWrapMode { GX_CLAMP, GX_REPEAT, GX_MIRROR } GXTexWrapMode;
typedef enum GXTexFilter { GX_NEAR, GX_LINEAR } GXTexFilter; /* the mipmap filters aren't declared */
typedef enum GXAnisotropy { GX_ANISO_1, GX_ANISO_2, GX_ANISO_4 } GXAnisotropy;

/* GXInitTexObj */
void fn_8005D6E0(void* obj, const void* image, u16 width, u16 height, s32 format, s32 wrapS, s32 wrapT, u8 mipmap);
/* GXInitTexObjLOD */
void fn_8005D974(void* obj, GXTexFilter minFilter, GXTexFilter magFilter, f32 minLOD, f32 maxLOD, f32 lodBias,
                 u8 biasClamp, u8 doEdgeLOD, GXAnisotropy maxAnisotropy);

s32 fn_8006D828(const char* a, const char* b);                              /* strcmp */
void fn_80041FB4(const char* file, int line, const char* msg, ...);         /* OSPanic */
void fn_8005DCC8(void* tlutObj, void* lut, s32 format, u16 numEntries);     /* GXInitTlutObj */
u16 fn_8008EABC(const JUTNameTab* self, const char* name);                  /* JUTNameTab::calcKeyCode */

void fn_8005D3C8(u8 numChans);                                              /* GXSetNumChans */
void fn_8005F11C(u8 numStages);                                             /* GXSetNumTevStages */
void fn_8005B93C(u8 numTexGens);                                            /* GXSetNumTexGens */
void fn_8005EF80(s32 stage, s32 coord, u32 map, s32 color);                 /* GXSetTevOrder */
/* GXSetChanCtrl */
void fn_8005D404(s32 chan, u8 enable, s32 ambSrc, s32 matSrc, u32 lightMask, s32 diffFn, s32 attnFn);
void fn_8005E9E0(s32 stage, s32 mode);                                      /* GXSetTevOp */
void fn_8005F48C(s32 type, s32 srcFactor, s32 dstFactor, s32 op);           /* GXSetBlendMode */
void fn_8005ADB4(s32 fmt, s32 attr, s32 count, s32 type, u8 frac);          /* GXSetVtxAttrFmt */
void fn_8005AD7C(void);                                                     /* GXClearVtxDesc */
void fn_8005A464(s32 attr, s32 type);                                       /* GXSetVtxDesc */
void fn_8005C24C(s32 type, s32 fmt, u16 count);                             /* GXBegin */

typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
    s16 s16;
    f32 f32;
} PPCWGPipe;

#define GXWGFifo (*(volatile PPCWGPipe*)0xCC008000)

static inline void GXPosition3f32(const f32 x, const f32 y, const f32 z) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

static inline void GXColor1u32(const u32 color) {
    GXWGFifo.u32 = color;
}

static inline void GXTexCoord2u16(const u16 s, const u16 t) {
    GXWGFifo.u16 = s;
    GXWGFifo.u16 = t;
}

void* memcpy(void* dst, const void* src, u32 n);

s32 fn_80086AF8(void* stream, void* buffer, s32 length);
void* fn_800921F8(JUTResReference* self, u32 resType, void* archive);

extern void* fn_80086EDC(GlobalObject* object, s16 flag);
void* fn_8008E6A4(GlobalObject* object, s16 flag) {
    if (object != NULL) {
        fn_80086EDC(object, 0);
        if (flag > 0) {
            dtor_80084580(object);
        }
    }
    return object;
}

extern const f32 lbl_8053B8A0;     /* 0.0f */
void fn_8008E6F8(CStick* self) {
    self->mPosX = lbl_8053B8A0;
    self->mPosY = lbl_8053B8A0;
    self->mValue = lbl_8053B8A0;
    self->mAngle = 0;
}

void fn_8008E714(CButton* self) {
    self->mButton = 0;
    self->mTrigger = 0;
    self->mRelease = 0;
    self->mRepeat = 0;
    self->mAnalogA = 0;
    self->mAnalogB = 0;
    self->mTriggerLeft = 0;
    self->mTriggerRight = 0;
    self->mRepeatTimer = 0;
    self->mRepeatCount = 0;
    self->mRepeatMask = 0;
    self->mRepeatDelay = 0;
    self->mRepeatRate = 0;
}

void* fn_8008E750(GlobalObject* object, s16 flag) {
    if (object != NULL) {
        fn_80086EDC(object, 0);
        if (flag > 0) {
            dtor_80084580(object);
        }
    }
    return object;
}

JUTGraphFifo* fn_8008E7A4(JUTGraphFifo* self, u32 size) {
    self->vtable = lbl_804994A0;
    self->mSize = (size + 0x1F) & ~0x1F;
    if (lbl_8053A958) {
        self->mFifo = fn_800838C8(lbl_8053A8A8, self->mSize + 0x80, 0x20);
        self->mBase = (u8*)self->mFifo + 0x80;
        GXInitFifoBase(self->mFifo, self->mBase, self->mSize);
        fn_80059D2C(self->mFifo, self->mBase, self->mBase);
    } else {
        self->mBase = fn_800838C8(lbl_8053A8A8, self->mSize + 0xA0, 0x20);
        self->mBase = (void*)(((u32)self->mBase + 0x1F) & ~0x1F);
        self->mFifo = GXInit(self->mBase, self->mSize);
        lbl_8053A958 = TRUE;
        lbl_8053A95C = self;
    }
    return self;
}

#pragma use_lmw_stmw on
JUTGraphFifo* fn_8008E880(JUTGraphFifo* self, s16 flag) {
    if (self != NULL) {
        self->vtable = lbl_804994A0;
        fn_8005A048(lbl_8053A95C->mFifo);
        do {
            fn_8005A144(&lbl_8053A960[0], &lbl_8053A960[1], &lbl_8053A960[2], &lbl_8053A960[3], &lbl_8053A960[4]);
        } while (lbl_8053A960[2] == 0);
        if (lbl_8053A95C == self) {
            lbl_8053A95C = NULL;
        }
        fn_8008393C(lbl_8053A8A8, self->mBase);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

JUTNameTab* fn_8008E93C(JUTNameTab* self) {
    self->vtable = lbl_804994B0;
    fn_8008E9B8(self, NULL);
    return self;
}

JUTNameTab* fn_8008E97C(JUTNameTab* self, const ResNTAB* nameTable) {
    self->vtable = lbl_804994B0;
    fn_8008E9B8(self, nameTable);
    return self;
}

void fn_8008E9B8(JUTNameTab* self, const ResNTAB* nameTable) {
    self->mNameTable = nameTable;
    if (nameTable != NULL) {
        self->mNameNum = nameTable->mEntryNum;
        self->unk_0x08 = (u32)&nameTable->mEntries[self->mNameNum];
    } else {
        self->mNameNum = 0;
        self->unk_0x08 = 0;
    }
}

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
s32 fn_8008E9F4(const JUTNameTab* self, const char* name) {
    const ResNTAB* nameTable;
    const ResNTABEntry* entry;
    u16 keyCode;
    u16 nameNum;
    u16 i;

    entry = self->mNameTable->mEntries;
    keyCode = fn_8008EABC(self, name);
    nameTable = self->mNameTable;
    nameNum = self->mNameNum;
    for (i = 0; i < nameNum; entry++, i++) {
        if (entry->mKeyCode == keyCode && fn_8006D828(ResNTAB_getName(nameTable, i), name) == 0) {
            return i;
        }
    }
    return -1;
}
#pragma use_lmw_stmw reset
const char* fn_8008EA8C(const JUTNameTab* self, u16 index) {
    if (index < self->mNameNum) {
        return ResNTAB_getName(self->mNameTable, index);
    }
    return NULL;
}

u16 fn_8008EABC(const JUTNameTab* self, const char* name) {
    u32 keyCode = 0;

    while (*name != '\0') {
        keyCode = keyCode * 3 + *name++;
    }
    return keyCode;
}

extern u8 lbl_804994B0[];
void* fn_8008EAEC(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_804994B0;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_8008EB34(JUTPalette* self, u8 tlutName, ResTLUT* tlut) {
    if (tlut == NULL) {
        fn_80041FB4("JUTPalette.cpp", 35, "JUTTexture: TLUT is NULL\n");
    }
    self->mTlutName = tlutName;
    self->mFormat = tlut->mFormat;
    self->mTransparency = tlut->mTransparency;
    self->mNumColors = tlut->mNumColors;
    self->mColorTable = tlut + 1;
    fn_8005DCC8(self->mTlutObj, self->mColorTable, self->mFormat, self->mNumColors);
}

void fn_8008EBCC(JUTPalette* self, s32 tlutName, u8 format, u8 transparency, u16 numColors, void* colorTable) {
    self->mTlutName = tlutName;
    self->mFormat = format;
    self->mTransparency = transparency;
    self->mNumColors = numColors;
    self->mColorTable = colorTable;
    fn_8005DCC8(self->mTlutObj, self->mColorTable, self->mFormat, self->mNumColors);
}

BOOL fn_8008EC0C(JUTPalette* self) {
    BOOL hasColors = self->mNumColors != 0;

    if (hasColors) {
        fn_8005DD00(self->mTlutObj, self->mTlutName);
    }
    return hasColors;
}

void fn_8008EC50(JUTProcBarTime* self) {
    self->mCost = 0;
    self->mMaxCost = 0;
    self->unk_0x0C = 0;
}

void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */
JUTProcBar* fn_8008EC64(void) {
    if (lbl_8053A968 == NULL) {
        JUTProcBar* bar = (JUTProcBar*)fn_80084370(sizeof(JUTProcBar));

        if (bar != NULL) {
            s32 efbHeight;

            fn_8008EC50(&bar->mIdle);
            fn_8008EC50(&bar->mGp);
            fn_8008EC50(&bar->mCpu);
            fn_8008EC50(&bar->mGpWait);
            fn_8008EC50(&bar->mWholeLoop);
            fn_80066FFC(bar->mUsers, fn_8008EC50, NULL, sizeof(JUTProcBarTime), 8);
            bar->mVisible = TRUE;
            bar->mHeapBarVisible = TRUE;
            bar->unk_0x108 = 0;
            efbHeight = JUTVideo_getEfbHeight(lbl_8053A980);
            if (efbHeight > 400) {
                bar->mBarWidth = 2;
                bar->mPosX = 39;
                bar->mPosY = efbHeight - 40;
                bar->mWidth = 562;
                bar->mUserPosition = efbHeight - 70;
            } else {
                bar->mBarWidth = 1;
                bar->mPosX = 39;
                bar->mPosY = efbHeight - 20;
                bar->mWidth = 562;
                bar->mUserPosition = efbHeight - 35;
            }
            bar->unk_0x110 = 1;
            bar->unk_0x128 = 0;
            bar->mWatchHeap = NULL;
        }
        lbl_8053A968 = bar;
    }
    return lbl_8053A968;
}

void fn_8008ED94(void) {
    if (lbl_8053A968 != NULL) {
        JUTProcBar_delete(lbl_8053A968);
    }
    lbl_8053A968 = NULL;
}

void fn_8008EDD4(void) {
    JUTProcBarTime_start(&lbl_8053A968->mIdle, 255, 129, 30);
    JUTProcBarTime_start(&lbl_8053A968->mCpu, 255, 129, 30);
    JUTProcBarTime_start(&lbl_8053A968->mGp, 255, 129, 30);
    JUTProcBarTime_start(&lbl_8053A968->mWholeLoop, 255, 129, 30);
    lbl_8053A968->mCostFrame = 0;
    lbl_80539DB0 = lbl_8053B8C8;
    lbl_80539DB4 = lbl_8053B8CC;
}

void fn_8008EEA4(JUTProcBar* self) {
    fn_8008EED8(self);
    fn_800906EC(self);
}

JUTResFont* fn_80090DF0(JUTResFont* self, const void* resFont, void* heap) {
    fn_8008CC40(self);
    self->vtable = lbl_804994C0;
    fn_80090F14(self);
    fn_8008CC6C(self);
    fn_80090F40(self, resFont, heap);
    return self;
}

JUTResFont* dtor_80090E64(JUTResFont* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804994C0;
        if (self->mValid) {
            fn_80090EF0(self);
            fn_80090F14(self);
            fn_8008CC6C(self);
        }
        JUTFont_destroy(self);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_80090EF0(JUTResFont* self) {
    fn_800845A4(self->mpMemBlocks);
}

void fn_80090F14(JUTResFont* self) {
    self->mResFont = NULL;
    self->mpMemBlocks = NULL;
    self->mpWidthBlocks = NULL;
    self->mpGlyphBlocks = NULL;
    self->mpMapBlocks = NULL;
    self->mWidth = 0;
    self->mHeight = 0;
    self->mTexPageIdx = -1;
}

u8 fn_80090F40(JUTResFont* self, const void* resFont, void* heap) {
    if (!fn_80090FC0(self, resFont, heap)) {
        fn_80090EF0(self);
        fn_80090F14(self);
        fn_8008CC6C(self);
        self->mValid = FALSE;
        return FALSE;
    }
    return TRUE;
}

void fn_800910F8(JUTResFont* self); /* JUTResFont::countBlock */
#pragma cplusplus on
extern "C" u8 fn_80090FC0(JUTResFont* self, const void* resFont, void* heap) {
    fn_80090EF0(self);
    fn_80090F14(self);
    fn_8008CC6C(self);

    if (resFont == NULL) {
        return FALSE;
    }

    self->mResFont = (ResFONT*)resFont;
    self->mValid = TRUE;
    fn_800910F8(self);

    self->mpMemBlocks = (void**)fn_80084514(
        (self->mWid1BlockNum + self->mGly1BlockNum + self->mMap1BlockNum) * sizeof(void*), heap, 0);
    if (self->mpMemBlocks == NULL) {
        return FALSE;
    }

    void** blocks = self->mpMemBlocks;
    if (self->mWid1BlockNum != 0) {
        self->mpWidthBlocks = (ResFontWid1**)blocks;
        blocks += self->mWid1BlockNum;
    }
    if (self->mGly1BlockNum != 0) {
        self->mpGlyphBlocks = (ResFontGly1**)blocks;
        blocks += self->mGly1BlockNum;
    }
    if (self->mMap1BlockNum != 0) {
        self->mpMapBlocks = (ResFontMap1**)blocks;
    }

    ((JUTResFontVirtual*)self)->setBlock();
    return TRUE;
}
#pragma cplusplus reset

void fn_80089084(const char* message); /* JUTReportConsole */
extern const char lbl_8045EDEC[];      /* "JUTResFont: Unknown data block\n" */
void fn_800910F8(JUTResFont* self) {
    ResFontBlock* block;
    u32 i;

    self->mWid1BlockNum = 0;
    self->mGly1BlockNum = 0;
    self->mMap1BlockNum = 0;

    block = (ResFontBlock*)(self->mResFont + 1);
    for (i = 0; i < self->mResFont->numBlocks; i++) {
        switch (block->magic) {
            case 'WID1':
                self->mWid1BlockNum++;
                break;
            case 'GLY1':
                self->mGly1BlockNum++;
                break;
            case 'MAP1':
                self->mMap1BlockNum++;
                break;
            case 'INF1':
                break;
            default:
                fn_80089084(lbl_8045EDEC);
                break;
        }
        block = (ResFontBlock*)((u8*)block + block->size);
    }
}

void fn_80089084(const char* message);        /* JUTReportConsole */
extern const IsLeadByteFunc lbl_8045EDE0[];   /* JUTResFont::saoAboutEncoding_ */
extern const char lbl_8045EE0C[];             /* "Unknown data block\n" */
#pragma use_lmw_stmw on
void fn_80091204(JUTResFont* self) {
    s32 widthNum = 0;
    s32 glyphNum = 0;
    s32 mapNum = 0;
    ResFontBlock* block;
    u32 i;

    self->mMaxCode = 0xFFFF;
    block = (ResFontBlock*)(self->mResFont + 1);
    for (i = 0; i < self->mResFont->numBlocks; i++) {
        switch (block->magic) {
            case 'INF1':
                self->mInf1Ptr = (ResFontInf1*)block;
                self->mIsLeadByte = &lbl_8045EDE0[self->mInf1Ptr->fontType];
                break;
            case 'WID1':
                self->mpWidthBlocks[widthNum] = (ResFontWid1*)block;
                widthNum++;
                break;
            case 'GLY1':
                self->mpGlyphBlocks[glyphNum] = (ResFontGly1*)block;
                glyphNum++;
                break;
            case 'MAP1':
                self->mpMapBlocks[mapNum] = (ResFontMap1*)block;
                if (self->mMaxCode > self->mpMapBlocks[mapNum]->startCode) {
                    self->mMaxCode = self->mpMapBlocks[mapNum]->startCode;
                }
                mapNum++;
                break;
            default:
                fn_80089084(lbl_8045EE0C);
                break;
        }
        block = (ResFontBlock*)((u8*)block + block->size);
    }
}
#pragma use_lmw_stmw reset

void fn_80091340(void) {
    fn_8005D3C8(1);
    fn_8005F11C(1);
    fn_8005B93C(1);
    fn_8005EF80(0, 0, 0, 4);          /* GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0 */
    fn_8005D404(4, 0, 0, 1, 0, 0, 2); /* GX_COLOR0A0, GX_SRC_REG, GX_SRC_VTX, GX_DF_NONE, GX_AF_NONE */
    fn_8005E9E0(0, 0);                /* GX_MODULATE */
    fn_8005F48C(1, 4, 5, 15);         /* GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET */
    fn_8005ADB4(0, 9, 1, 3, 0);       /* GX_VA_POS, GX_POS_XYZ, GX_S16 */
    fn_8005ADB4(0, 11, 1, 5, 0);      /* GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8 */
    fn_8005ADB4(0, 13, 1, 2, 15);     /* GX_VA_TEX0, GX_TEX_ST, GX_U16 */
    fn_8005AD7C();
    fn_8005A464(9, 1);
    fn_8005A464(11, 1);
    fn_8005A464(13, 1);
}

#pragma cplusplus on
struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
};

/* JUtility::TColor */
struct JUTColor : public GXColor {
    JUTColor() { set(0xFFFFFFFF); }
    JUTColor(u32 color) { set(color); }

    void set(u32 color) { *(u32*)&r = color; }
    operator u32() const { return *(u32*)&r; }
};

extern "C" {
void fn_8005EBC4(s32 reg, GXColor color);                                  /* GXSetTevColor */
void fn_8005EA6C(s32 stage, s32 a, s32 b, s32 c, s32 d);                   /* GXSetTevColorIn */
void fn_8005EAB0(s32 stage, s32 a, s32 b, s32 c, s32 d);                   /* GXSetTevAlphaIn */
void fn_8005EAF4(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 outReg); /* GXSetTevColorOp */
void fn_8005EB5C(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 outReg); /* GXSetTevAlphaOp */
}

/* JUTResFont::setGX(JUTColor, JUTColor) */
extern "C" void fn_80091438(JUTFont* self, JUTColor color1, JUTColor color2) {
    if (color1 == 0 && color2 == 0xFFFFFFFF) {
        self->setGX();
    } else {
        fn_8005D3C8(1);
        fn_8005F11C(2);
        fn_8005B93C(1);
        fn_8005EF80(0, 0, 0, 0xFF);       /* GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL */
        fn_8005D404(4, 0, 0, 1, 0, 0, 2); /* GX_COLOR0A0, GX_SRC_REG, GX_SRC_VTX, GX_DF_NONE, GX_AF_NONE */
        fn_8005EBC4(1, color1);           /* GX_TEVREG0 */
        fn_8005EBC4(2, color2);           /* GX_TEVREG1 */
        fn_8005EA6C(0, 2, 4, 8, 15);      /* GX_CC_C0, GX_CC_C1, GX_CC_TEXC, GX_CC_ZERO */
        fn_8005EAB0(0, 1, 2, 4, 7);       /* GX_CA_A0, GX_CA_A1, GX_CA_TEXA, GX_CA_ZERO */
        fn_8005EAF4(0, 0, 0, 0, 1, 0);
        fn_8005EB5C(0, 0, 0, 0, 1, 0);
        fn_8005EF80(1, 0xFF, 0xFF, 4);    /* GX_TEVSTAGE1, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0 */
        fn_8005EA6C(1, 15, 0, 10, 15);    /* GX_CC_ZERO, GX_CC_CPREV, GX_CC_RASC, GX_CC_ZERO */
        fn_8005EAB0(1, 7, 0, 5, 7);       /* GX_CA_ZERO, GX_CA_APREV, GX_CA_RASA, GX_CA_ZERO */
        fn_8005EAF4(1, 0, 0, 0, 1, 0);
        fn_8005EB5C(1, 0, 0, 0, 1, 0);
        fn_8005F48C(1, 4, 5, 15);         /* GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET */
        fn_8005ADB4(0, 9, 1, 3, 0);       /* GX_VA_POS, GX_POS_XYZ, GX_S16 */
        fn_8005ADB4(0, 11, 1, 5, 0);      /* GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8 */
        fn_8005ADB4(0, 13, 1, 2, 15);     /* GX_VA_TEX0, GX_TEX_ST, GX_U16 */
        fn_8005AD7C();
        fn_8005A464(9, 1);
        fn_8005A464(11, 1);
        fn_8005A464(13, 1);
    }
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_80091AF0(JUTFont* self, int chr, s32 texMapID, JUTFontWidth* width); /* JUTResFont::loadFont */
extern "C" f32 fn_80091678(JUTResFont* self, f32 x, f32 y, f32 scaleX, f32 scaleY, int chr, bool flag) {
    const JUTFont* font = (const JUTFont*)self;
    JUTFontWidth width;
    f32 x1;
    f32 x2;
    f32 advance;

    fn_80091AF0((JUTFont*)self, chr, 0, &width); /* GX_TEXMAP0 */

    if (self->mFixed || !flag) {
        x1 = x;
    } else {
        x1 = x - width.unk_0x0 * (scaleX / font->getCellWidth());
    }

    advance = self->mFixedWidth * (scaleX / font->getCellWidth());
    if (!self->mFixed) {
        if (!flag) {
            advance = (width.unk_0x1 + width.unk_0x0) * (scaleX / font->getCellWidth());
        } else {
            advance = width.unk_0x1 * (scaleX / font->getCellWidth());
        }
    }

    x2 = x1 + scaleX;
    f32 y1 = y - font->getAscent() * (scaleY / font->getHeight());
    f32 y2 = y + font->getDescent() * (scaleY / font->getHeight());

    s32 u1 = (self->mWidth * 0x8000) / self->mpGlyphBlocks[self->unk_0x66]->textureWidth;
    s32 v1 = (self->mHeight * 0x8000) / self->mpGlyphBlocks[self->unk_0x66]->textureHeight;
    s32 u2 = ((self->mWidth + self->mpGlyphBlocks[self->unk_0x66]->cellWidth) * 0x8000) /
             self->mpGlyphBlocks[self->unk_0x66]->textureWidth;
    s32 v2 = ((self->mHeight + self->mpGlyphBlocks[self->unk_0x66]->cellHeight) * 0x8000) /
             self->mpGlyphBlocks[self->unk_0x66]->textureHeight;

    fn_8005ADB4(0, 9, 1, 4, 0); /* GX_VA_POS, GX_POS_XYZ, GX_F32 */
    fn_8005C24C(0x80, 0, 4);    /* GX_QUADS */

    f32 z = 0.0f;
    GXPosition3f32(x1, y1, z);
    GXColor1u32(self->mColor1);
    GXTexCoord2u16(u1, v1);

    GXPosition3f32(x2, y1, z);
    GXColor1u32(self->mColor2);
    GXTexCoord2u16(u2, v1);

    GXPosition3f32(x2, y2, z);
    GXColor1u32(self->mColor4);
    GXTexCoord2u16(u2, v2);

    GXPosition3f32(x1, y2, z);
    GXColor1u32(self->mColor3);
    GXTexCoord2u16(u1, v2);

    fn_8005ADB4(0, 9, 1, 3, 0); /* GX_VA_POS, GX_POS_XYZ, GX_S16 */
    return advance;
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus reset

u16 fn_80091A7C(void *arg0) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0x4C), u16 *, 0xC);
}

#pragma cplusplus on
extern "C" s32 fn_80091A88(const JUTFont* self) {
    return self->getAscent() + self->getDescent();
}
#pragma cplusplus reset

u16 fn_80091AE4(void *arg0) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0x4C), u16 *, 0xA);
}

#pragma cplusplus on
extern "C" void fn_80091AF0(JUTFont* self, int chr, s32 texMapID, JUTFontWidth* width) {
    if (width != 0) {
        self->getWidthEntry(chr, width);
    }
    int code = fn_80091D0C((const JUTResFont*)self, chr);
    self->loadImage(code, texMapID);
}
#pragma cplusplus reset

#pragma cplusplus on
/* JUTResFont::getWidthEntry */
extern "C" void fn_80091B78(const JUTResFont* self, s32 chr, JUTFontWidth* __restrict width) {
    s32 code = fn_80091D0C(self, chr);

    width->unk_0x0 = 0;
    width->unk_0x1 = self->mInf1Ptr->width;
    ResFontWid1** blocks = self->mpWidthBlocks;
    for (int i = 0; i < self->mWid1BlockNum; i++) {
        if (blocks[i]->startCode <= code && code <= blocks[i]->endCode) {
            const JUTFontWidth* entry = &blocks[i]->widths[code - blocks[i]->startCode];

            width->unk_0x0 = entry->unk_0x0;
            width->unk_0x1 = entry->unk_0x1;
            break;
        }
    }
}

/* JUTResFont::getCellWidth */
extern "C" int fn_80091C38(const JUTResFont* self) {
    if (self->mpGlyphBlocks != NULL && self->mpGlyphBlocks[0] != NULL) {
        return self->mpGlyphBlocks[0]->cellWidth;
    }
    return ((const JUTFont*)self)->getWidth();
}
#pragma cplusplus reset
u16 fn_80091C84(void *arg0) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0x4C), u16 *, 0xE);
}

#pragma cplusplus on
extern "C" int fn_80091C90(const JUTResFont* self) {
    if (self->mpGlyphBlocks != NULL && self->mpGlyphBlocks[0] != NULL) {
        return self->mpGlyphBlocks[0]->cellHeight;
    }
    return ((const JUTFont*)self)->getHeight();
}
#pragma cplusplus reset
BOOL fn_80091CDC(const JUTResFont* self, s32 chr) {
    return (*self->mIsLeadByte)(chr);
}

#pragma cplusplus on
extern "C" s32 fn_80092044(const JUTResFont* self, s32 chr, u16* leadPtr); /* JUTResFont::convertSjis */
extern "C" const u16 lbl_8045EE20[]; /* full-width codes of the ASCII characters from 0x20 */
extern "C" s32 fn_80091D0C(const JUTResFont* self, s32 chr) {
    s32 code = self->mInf1Ptr->defaultCode;

    if (((const JUTFont*)self)->getFontType() == 2 && self->mMaxCode >= 0x8000U && chr >= 0x20 && chr < 0x7FU) {
        chr = lbl_8045EE20[chr - 0x20];
    }

    ResFontMap1** blocks = self->mpMapBlocks;
    for (int i = 0; i < self->mMap1BlockNum; i++) {
        if (blocks[i]->startCode <= chr && chr <= blocks[i]->endCode) {
            ResFontMap1* map = blocks[i];

            if (map->mappingMethod == 0) {
                code = chr - map->startCode;
            } else if (map->mappingMethod == 2) {
                code = map->entries[chr - map->startCode];
            } else if (map->mappingMethod == 3) {
                u16* entries = map->entries;
                int low = 0;
                int high = map->numEntries - 1;

                while (high >= low) {
                    int mid = (high + low) / 2;

                    if (chr < entries[mid * 2]) {
                        high = mid - 1;
                    } else if (chr > entries[mid * 2]) {
                        low = mid + 1;
                    } else {
                        code = entries[mid * 2 + 1];
                        break;
                    }
                }
            } else if (map->mappingMethod == 1) {
                u16* lead = 0;

                if (map->numEntries == 1) {
                    lead = map->entries;
                }
                code = fn_80092044(self, chr, lead);
            }
            break;
        }
    }
    return code;
}
#pragma cplusplus reset

u16 fn_80091EB8(void *arg0) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0x4C), u16 *, 8);
}

extern const f32 lbl_8053B910; /* 0.0f */
void fn_80091EC4(JUTResFont* self, s32 code, s32 texMapID) {
    s32 i;
    s32 pageCells;
    s32 page;
    s32 cell;
    s32 column;
    s32 row;

    for (i = 0; i < self->mGly1BlockNum; i++) {
        if (self->mpGlyphBlocks[i]->startCode <= code && code <= self->mpGlyphBlocks[i]->endCode) {
            code -= self->mpGlyphBlocks[i]->startCode;
            break;
        }
    }

    if (i == self->mGly1BlockNum) {
        return;
    }

    pageCells = self->mpGlyphBlocks[i]->numRows * self->mpGlyphBlocks[i]->numColumns;
    page = code / pageCells;
    cell = code % pageCells;
    column = cell % self->mpGlyphBlocks[i]->numRows;
    row = cell / self->mpGlyphBlocks[i]->numRows;
    self->mWidth = column * self->mpGlyphBlocks[i]->cellWidth;
    self->mHeight = row * self->mpGlyphBlocks[i]->cellHeight;

    if (page != self->mTexPageIdx || i != self->unk_0x66) {
        fn_8005D6E0(self->mTexObj, &self->mpGlyphBlocks[i]->data[page * self->mpGlyphBlocks[i]->textureSize],
                    self->mpGlyphBlocks[i]->textureWidth, self->mpGlyphBlocks[i]->textureHeight,
                    self->mpGlyphBlocks[i]->textureFormat, GX_CLAMP, GX_CLAMP, 0);
        fn_8005D974(self->mTexObj, GX_LINEAR, GX_LINEAR, lbl_8053B910, lbl_8053B910, lbl_8053B910, 0, 0, GX_ANISO_1);
        self->mTexPageIdx = page;
        self->unk_0x66 = i;
    }
    fn_8005DC74(self->mTexObj, texMapID);
}

#pragma cplusplus on
s32 fn_80092044(u8 arg1, u16 *arg2) {
    s32 var_r6;
    u16 var_r3;

    var_r6 = arg1 - 0x40;
    if (var_r6 >= 0x40) {
        var_r6 -= 1;
    }
    var_r3 = 0x31C;
    if (arg2 != NULL) {
        var_r3 = *arg2;
    }
    return var_r6 + ((((u8) (arg1 >> 8U) - 0x88) * 0xBC) - 0x5E + var_r3);
}
#pragma cplusplus reset
void* fn_80092088(JUTResFont* self) {
    return self->mResFont;
}

s32 fn_80092090(JUTResFont* self) {
    return self->mInf1Ptr->leading;
}

void* fn_8009209C(JUTResReference* self, void* stream, u32 resType, void* archive) {
    fn_80086AF8(stream, &self->mType, 1);
    fn_80086AF8(stream, &self->mNameLength, 1);
    fn_80086AF8(stream, self->mName, self->mNameLength);
    if (self->mType == 2 || self->mType == 3 || self->mType == 4) {
        self->mName[self->mNameLength] = '\0';
    }
    return fn_800921F8(self, resType, archive);
}

void* fn_80092154(JUTResReference* __restrict self, const void* data, u32 resType, void* archive) {
    const JUTResReference* src = data;

    self->mType = src->mType;
    self->mNameLength = src->mNameLength;
    if (self->mNameLength != 0) {
        memcpy(self->mName, src->mName, self->mNameLength);
    }
    if (self->mType == 2 || self->mType == 3 || self->mType == 4) {
        self->mName[self->mNameLength] = '\0';
    }
    return fn_800921F8(self, resType, archive);
}

void* fn_8007CC98(u32 type, const char* name, void* archive); /* JKRFileLoader::getGlbResource(type, name, archive) */
void* fn_80083254(const char* path);                          /* JKRFileLoader::getGlbResource(path) */
void* fn_800832A0(const char* name, void* fileLoader);        /* JKRFileLoader::getGlbResource(name, loader) */
void* fn_800921F8(JUTResReference* self, u32 resType, void* archive) {
    void* resource = NULL;

    switch (self->mType) {
        case 1:
            break;
        case 2:
            resource = fn_8007CC98(resType, self->mName, archive);
            break;
        case 3:
            resource = fn_800832A0(self->mName, archive);
            break;
        case 4:
            resource = fn_80083254(self->mName);
            break;
    }
    return resource;
}

#pragma use_lmw_stmw on
JUTTexture* fn_80092270(JUTTexture* self, s32 width, s32 height, s32 format) {
    u32 size;
    ResTIMG* texInfo;

    self->mFlags = (self->mFlags & JUTTEXTURE_OWNS_PALETTE) | JUTTEXTURE_OWNS_TEXINFO;
    size = fn_8005D4BC(width, height, format, FALSE, 1);
    self->mOwnTexInfo = fn_800844C4(size + sizeof(ResTIMG), 0x20);
    texInfo = self->mOwnTexInfo;
    texInfo->format = format;
    texInfo->alphaEnabled = 0;
    texInfo->width = width;
    texInfo->height = height;
    texInfo->wrapS = 0;
    texInfo->wrapT = 0;
    texInfo->indexTexture = 0;
    texInfo->colorFormat = 0;
    texInfo->numColors = 0;
    texInfo->paletteOffset = 0;
    texInfo->mipmapEnabled = 0;
    texInfo->doEdgeLOD = 0;
    texInfo->biasClamp = 0;
    texInfo->maxAnisotropy = 0;
    texInfo->minFilter = 1;
    texInfo->magFilter = 1;
    texInfo->minLOD = 0;
    texInfo->maxLOD = 0;
    texInfo->mipmapCount = 1;
    texInfo->LODBias = 0;
    texInfo->imageOffset = sizeof(ResTIMG);
    self->mEmbPalette = NULL;
    fn_800923D8(self, texInfo, 0);
    DCFlushRange(self->mTexData, size);
    return self;
}
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
JUTTexture* dtor_80092364(JUTTexture* self, s16 shouldDelete) {
    if (self != NULL) {
        if (self->mFlags & JUTTEXTURE_OWNS_TEXINFO) {
            fn_800845A4(self->mOwnTexInfo);
        }
        if (self->mFlags & JUTTEXTURE_OWNS_PALETTE) {
            dtor_80084580(self->mEmbPalette);
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_800926F0(JUTTexture* self, JUTPalette* palette); /* JUTTexture::attachPalette */
#pragma dont_inline on
void fn_800923D8(JUTTexture* self, const ResTIMG* img, u8 tlutName) {
    if (img != NULL && tlutName < 16) {
        self->mTexInfo = (ResTIMG*)img;
        self->mTexData = (u8*)self->mTexInfo + self->mTexInfo->imageOffset;
        if (self->mTexInfo->imageOffset == 0) {
            self->mTexData = (u8*)self->mTexInfo + sizeof(ResTIMG);
        }
        self->mAttachedPalette = NULL;
        self->mTlutName = 0;
        self->mWrapS = self->mTexInfo->wrapS;
        self->mWrapT = self->mTexInfo->wrapT;
        self->mMinFilter = self->mTexInfo->minFilter;
        self->mMagFilter = self->mTexInfo->magFilter;
        self->mMinLOD = self->mTexInfo->minLOD;
        self->mMaxLOD = self->mTexInfo->maxLOD;
        self->mLODBias = self->mTexInfo->LODBias;

        if (self->mTexInfo->numColors == 0) {
            fn_80092798(self);
        } else {
            s32 tlut;

            if (self->mTexInfo->numColors > 256) {
                tlut = tlutName % 4 + 16; /* GX_BIGTLUT0 */
            } else {
                tlut = tlutName;
            }
            if (self->mEmbPalette == NULL || !(self->mFlags & JUTTEXTURE_OWNS_PALETTE)) {
                JUTPalette* palette = fn_80084370(sizeof(JUTPalette));

                if (palette != NULL) {
                    fn_8008EBCC(palette, tlut, self->mTexInfo->colorFormat, self->mTexInfo->alphaEnabled,
                                self->mTexInfo->numColors, (u8*)self->mTexInfo + self->mTexInfo->paletteOffset);
                }
                self->mEmbPalette = palette;
                self->mFlags = (self->mFlags & JUTTEXTURE_OWNS_TEXINFO) | JUTTEXTURE_OWNS_PALETTE;
            } else {
                fn_8008EBCC(self->mEmbPalette, tlut, self->mTexInfo->colorFormat, self->mTexInfo->alphaEnabled,
                            self->mTexInfo->numColors, (u8*)self->mTexInfo + self->mTexInfo->paletteOffset);
            }
            fn_800926F0(self, self->mEmbPalette);
        }
    }
}
#pragma dont_inline reset

/* JUTTexture::storeTIMG with a palette and a GXTlut */
void fn_800925B8(JUTTexture* self, const ResTIMG* img, JUTPalette* palette, s32 tlutName);

void fn_80092584(JUTTexture* self, const ResTIMG* img, JUTPalette* palette) {
    s32 tlutName;

    if (palette != NULL) {
        tlutName = palette->mTlutName;
    } else {
        tlutName = 0;
    }
    fn_800925B8(self, img, palette, tlutName);
}

void fn_80092748(JUTTexture* self); /* JUTTexture::init */
#pragma dont_inline on
void fn_800925B8(JUTTexture* self, const ResTIMG* img, JUTPalette* palette, s32 tlutName) {
    if (img != NULL) {
        self->mTexInfo = (ResTIMG*)img;
        self->mTexData = (u8*)self->mTexInfo + self->mTexInfo->imageOffset;
        if (self->mTexInfo->imageOffset == 0) {
            self->mTexData = (u8*)self->mTexInfo + sizeof(ResTIMG);
        }
        if (self->mFlags & JUTTEXTURE_OWNS_PALETTE) {
            dtor_80084580(self->mEmbPalette);
        }
        self->mEmbPalette = palette;
        self->mFlags &= JUTTEXTURE_OWNS_TEXINFO;
        self->mAttachedPalette = NULL;
        if (palette != NULL) {
            self->mTlutName = tlutName;
            if (tlutName != palette->mTlutName) {
                fn_8008EBCC(palette, tlutName, palette->mFormat, palette->mTransparency, palette->mNumColors,
                            palette->mColorTable);
            }
        }
        self->mWrapS = self->mTexInfo->wrapS;
        self->mWrapT = self->mTexInfo->wrapT;
        self->mMinFilter = self->mTexInfo->minFilter;
        self->mMagFilter = self->mTexInfo->magFilter;
        self->mMinLOD = self->mTexInfo->minLOD;
        self->mMaxLOD = self->mTexInfo->maxLOD;
        self->mLODBias = self->mTexInfo->LODBias;
        fn_80092748(self);
    }
}
#pragma dont_inline reset

void fn_800926F0(JUTTexture* self, JUTPalette* palette) {
    if (self->mTexInfo->indexTexture) {
        if (palette == NULL && self->mEmbPalette != NULL) {
            self->mAttachedPalette = self->mEmbPalette;
        } else {
            self->mAttachedPalette = palette;
        }
        fn_80092888(self, self->mAttachedPalette->mTlutName);
    }
}

void fn_80092748(JUTTexture* self) {
    if (self->mTexInfo->numColors == 0) {
        fn_80092798(self);
    } else if (self->mEmbPalette != NULL) {
        self->mAttachedPalette = self->mEmbPalette;
        fn_80092888(self, self->mAttachedPalette->mTlutName);
    }
}

#pragma cplusplus on
void fn_80092798(JUTTexture* self) {
    BOOL mipmap = self->mTexInfo->mipmapEnabled > 0;
    u8* image = (u8*)self->mTexInfo;

    image += self->mTexInfo->imageOffset ? self->mTexInfo->imageOffset : 0x20;
    fn_8005D6E0(self->mTexObj, image, self->mTexInfo->width, self->mTexInfo->height,
                (GXTexFmt)self->mTexInfo->format, (GXTexWrapMode)self->mWrapS, (GXTexWrapMode)self->mWrapT, mipmap);
    fn_8005D974(self->mTexObj, (GXTexFilter)self->mMinFilter, (GXTexFilter)self->mMagFilter, self->mMinLOD / 8.0f,
                self->mMaxLOD / 8.0f, self->mLODBias / 100.0f, self->mTexInfo->biasClamp, self->mTexInfo->doEdgeLOD,
                (GXAnisotropy)self->mTexInfo->maxAnisotropy);
}

#pragma cplusplus on
extern "C" void fn_80092888(JUTTexture* self, u32 tlutName) {
    bool mipmap = self->mTexInfo->mipmapEnabled > 0;

    self->mTlutName = tlutName;
    const u8* image = (const u8*)self->mTexInfo;
    image += self->mTexInfo->imageOffset ? self->mTexInfo->imageOffset : 0x20;
    fn_8005D92C(self->mTexObj, image, self->mTexInfo->width, self->mTexInfo->height, self->mTexInfo->format,
                self->mWrapS, self->mWrapT, mipmap, tlutName);
    fn_8005D974(self->mTexObj, (GXTexFilter)self->mMinFilter, (GXTexFilter)self->mMagFilter, self->mMinLOD / 8.0f,
                self->mMaxLOD / 8.0f, self->mLODBias / 100.0f, self->mTexInfo->biasClamp, self->mTexInfo->doEdgeLOD,
                (GXAnisotropy)self->mTexInfo->maxAnisotropy);
}
#pragma cplusplus reset

/* JUTTexture::load. The original has fn_8008EC0C (JUTPalette) in another file, so it isn't inlined here:
 * drop dont_inline once this file is split. */
#pragma dont_inline on
#pragma cplusplus on
extern "C" void fn_80092984(JUTTexture* self, s32 mapID) {
    if (self->mAttachedPalette != NULL) {
        fn_8008EC0C(self->mAttachedPalette);
    }
    fn_8005DC74(self->mTexObj, mapID);
}
#pragma cplusplus reset
#pragma dont_inline reset

#pragma cplusplus on
extern "C" void fn_800929D4(JUTTexture* self, s32 left, s32 top, s32 format, bool mipmap, u8 clear) {
    if (self->mFlags & JUTTEXTURE_OWNS_TEXINFO) {
        if (mipmap) {
            fn_8005C584(left, top, self->mTexInfo->width << 1, self->mTexInfo->height << 1);
        } else {
            fn_8005C584(left, top, self->mTexInfo->width, self->mTexInfo->height);
        }
        fn_8005C634(self->mTexInfo->width, self->mTexInfo->height, format, mipmap);
        fn_8005CF70(self->mTexData, clear);
        fn_8005BE5C();
    }
}

#pragma cplusplus on
extern "C" JUTVideo* fn_80092A98(const GXRenderModeObj* mode) {
    if (lbl_8053A980 == NULL) {
        JUTVideo* video = (JUTVideo*)fn_80084370(sizeof(JUTVideo));

        if (video != NULL) {
            video = fn_80092B38(video, mode);
        }
        lbl_8053A980 = video;
    }
    return lbl_8053A980;
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset
void fn_80092AF0(void) {
    if (lbl_8053A980 != NULL) {
        JUTVideo_delete(lbl_8053A980);
        lbl_8053A980 = NULL;
    }
}
JUTVideo* fn_80092B38(JUTVideo* self, const GXRenderModeObj* mode) {
    self->vtable = lbl_80499510;
    self->mRenderObj = NULL;
    fn_8004BD78();
    self->mSetBlack = 1;
    self->mSetBlackFrameCount = 2;
    fn_80092FD0(self, mode);
    fn_8004D0C4(TRUE);
    fn_8004CF18();
    self->unk_0x08 = 0;
    self->mRetraceCount = fn_8004D140();
    self->unk_0x10 = 1;
    self->unk_0x18 = 0;
    lbl_8053A984 = OSGetTick();
    lbl_8053A988 = 670000;
    self->mPreRetraceCallback = fn_8004BA50(fn_80092C94);
    self->mPostRetraceCallback = fn_8004BA94(fn_80092F84);
    self->mPreCallback = NULL;
    self->mPostCallback = NULL;
    fn_80042EBC(&self->mMessageQueue, &self->mMessage, 1);
    fn_8005C094(fn_80092EFC);
    return self;
}

JUTVideo* fn_80092C2C(JUTVideo* self, s16 flag) {
    if (self != NULL) {
        self->vtable = lbl_80499510;
        fn_8004BA50(self->mPreRetraceCallback);
        fn_8004BA94(self->mPostRetraceCallback);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_80092C94(u32 retraceCount) {
    JUTXfb* xfb;
    u32 tick;

    if (lbl_8053A980->mPreCallback != NULL) {
        lbl_8053A980->mPreCallback(retraceCount);
    }

    tick = OSGetTick();
    xfb = lbl_8053A998;
    lbl_8053A988 = tick - lbl_8053A984;
    lbl_8053A984 = tick;

    if (xfb == NULL) {
        fn_8004D0C4(TRUE);
        fn_8004CF18();
        return;
    }

    if (!lbl_8053A994) {
        lbl_8053A990 = NULL;
        lbl_8053A994 = 1;
    }

    if (lbl_8053A990 != NULL) {
        const GXRenderModeObj* renderMode = lbl_8053A980->mRenderObj;

        fn_80089C70(lbl_8053A8F8, lbl_8053A990, renderMode->fbWidth, renderMode->efbHeight);
    }

    if (lbl_8053A980->mSetBlack == TRUE) {
        s32 frameCount = lbl_8053A980->mSetBlackFrameCount;

        if (frameCount > 0) {
            frameCount--;
        }
        lbl_8053A980->mSetBlackFrameCount = frameCount;
        lbl_8053A980->mSetBlack = frameCount != 0;
        fn_8004D0C4(TRUE);
        fn_8004CF18();
        return;
    }

    if (xfb == NULL) {
        fn_8004D0C4(TRUE);
        fn_8004CF18();
        return;
    }

    if (xfb->mBufferNum == 3 || xfb->mBufferNum == 2) {
        if (!lbl_8053A98C) {
            s16 index = xfb->mDrawnXfbIndex;

            xfb->mDisplayingXfbIndex = index;
            if (index < 0) {
                fn_8004D0C4(TRUE);
                fn_8004CF18();
            } else {
                fn_8004D048(JUTXfb_getDisplayingXfb(xfb));
                fn_8004CF18();
                fn_8004D0C4(FALSE);
                lbl_8053A990 = JUTXfb_getDisplayingXfb(xfb);
            }
        }
    } else if (xfb->mBufferNum == 1) {
        if (xfb->mSDrawingFlag == 0) {
            s16 index = xfb->mDrawnXfbIndex;

            if (index >= 0) {
                xfb->mDisplayingXfbIndex = index;
                fn_8005CE08(JUTXfb_getDisplayingXfb(xfb), TRUE);
                fn_8005BA0C();
                xfb->mSDrawingFlag = 2;
                lbl_8053A990 = JUTXfb_getDisplayingXfb(xfb);
                if (fn_8004D0B4() != NULL) {
                    fn_8004D0C4(FALSE);
                }
            } else {
                fn_8004D0C4(TRUE);
            }
        }
        fn_8004CF18();
    }
}

void fn_80092EC8(void) {
    lbl_8053A98C = 1;
    fn_8005BD44();
}

void fn_80092EF0(void) {
    lbl_8053A98C = 0;
}

void fn_80092EFC(void) {
    JUTXfb* xfb = lbl_8053A998;

    if (xfb == NULL) {
        return;
    }
    lbl_8053A98C = 0;
    if (xfb->mBufferNum == 1 && xfb->mSDrawingFlag == 1) {
        xfb->mSDrawingFlag = 0;
        if (JUTXfb_getDrawnXfb(xfb) != NULL) {
            fn_8004D048(JUTXfb_getDrawnXfb(xfb));
            fn_8004CF18();
        }
    }
}

void fn_80092F84(u32 retraceCount) {
    if (lbl_8053A980->mPostCallback != NULL) {
        lbl_8053A980->mPostCallback(retraceCount);
    }
    fn_80042F1C(&lbl_8053A980->mMessageQueue, (OSMessage)fn_8004D140(), 0);
}

void fn_80092FD0(JUTVideo* self, const GXRenderModeObj* mode) {
    if (self->mRenderObj != NULL && mode->viTVmode != self->mRenderObj->viTVmode) {
        self->mSetBlack = TRUE;
        self->mSetBlackFrameCount = 4;
    }
    self->mRenderObj = mode;
    fn_8004C6F0(self->mRenderObj);
    fn_8004CF18();
    if (self->mSetBlack) {
        fn_8004C228();
        fn_8004C228();
    }
}

void fn_80093048(void) {

}

void fn_8009304C(JUTXfb* self) {
    self->mDrawingXfbIndex = -1;
    self->mDrawnXfbIndex = -1;
    self->mDisplayingXfbIndex = -1;
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" JUTXfb* fn_80093060(void* heap, s32 bufferNum) {
    if (lbl_8053A998 == NULL) {
        lbl_8053A998 = new JUTXfb(heap, bufferNum);
    }
    return lbl_8053A998;
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

void fn_80093108(void) {
    JUTXfb_delete(lbl_8053A998);
    lbl_8053A998 = NULL;
}

extern void* lbl_8053A8A8;                              /* JKRHeap::sSystemHeap */
void fn_80093198(JUTXfb* self, u16 width, u16 height, void* heap, s32 bufferNum) {
    s32 size;

    if (heap == NULL) {
        heap = lbl_8053A8A8;
    }
    size = (u16)((width + 15) & ~15) * height * 2;

    self->mBuffer[0] = fn_80084514(size, heap, 0x20);
    self->mXfbAllocated[0] = TRUE;
    if (bufferNum >= 2) {
        self->mBuffer[1] = fn_80084514(size, heap, 0x20);
        self->mXfbAllocated[1] = TRUE;
    } else {
        self->mBuffer[1] = NULL;
        self->mXfbAllocated[1] = FALSE;
    }
    if (bufferNum >= 3) {
        self->mBuffer[2] = fn_80084514(size, heap, 0x20);
        self->mXfbAllocated[2] = TRUE;
    } else {
        self->mBuffer[2] = NULL;
        self->mXfbAllocated[2] = FALSE;
    }
}

f32 fn_80093280(const Vec3f* vec) {
    f32 square = vec->x * vec->x + vec->y * vec->y + vec->z * vec->z;

    if (square == 0.0f) {
        return square;
    }
    return square * (f32)__frsqrte(square);
}

void fn_800932AC(const Vec3f* a, const Vec3f* b, Vec3f* dst, f32 scale) {
    dst->x = a->x * scale + b->x;
    dst->y = a->y * scale + b->y;
    dst->z = a->z * scale + b->z;
}

void fn_800932D4(const f32 (*src)[4], f32 (*dst)[4], f32 xScale, f32 yScale, f32 zScale) {
    s32 i;

    for (i = 0; i < 3; i++) {
        dst[i][0] = src[i][0] * xScale;
        dst[i][1] = src[i][1] * yScale;
        dst[i][2] = src[i][2] * zScale;
        dst[i][3] = src[i][3];
    }
}

void fn_80093338(s32 *arg0, s32 arg1) {
    *arg0 = arg1;
}

f32 fn_80093340(const f32* table, f32 y, f32 x) {
    return TAtanTable_atan2(table, y, x);
}

