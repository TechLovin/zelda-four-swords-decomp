/* Functions from 0x80093758 to 0x80097048, found by decomp-toolkit. */
#include "common.h"

typedef enum GXCullMode {
    GX_CULL_NONE,
    GX_CULL_FRONT,
    GX_CULL_BACK,
    GX_CULL_ALL
} GXCullMode;

#pragma cplusplus on

class J2DPane;
struct J2DAnmTransform;
struct J2DAnmColor;
struct J2DAnmTexPattern;
struct J2DAnmTextureSRTKey;
struct J2DAnmTevRegKey;
struct J2DAnmVisibilityFull;
struct J2DAnmVtxColor;
struct JSUPtrLink;

/* What J2DPane::setAnimation dispatches on; names follow the overload each kind selects */
typedef enum J2DAnmKind {
    J2D_ANM_KIND_TRANSFORM = 0,
    J2D_ANM_KIND_COLOR = 1,
    J2D_ANM_KIND_TEX_PATTERN = 2,
    J2D_ANM_KIND_TEXTURE_SRT = 4,
    J2D_ANM_KIND_TEV_REG = 5,
    J2D_ANM_KIND_VISIBILITY = 6,
    J2D_ANM_KIND_VTX_COLOR = 7
} J2DAnmKind;

struct J2DAnmBase {
    J2DAnmKind getKind() const { return mKind; }

    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 mAttribute;
    /* 0x06 */ s16 mFrameMax;
    /* 0x08 */ f32 mFrame;
    /* 0x0C */ J2DAnmKind mKind;
}; // size 0x10

struct J3DTransformInfo {
    /* 0x00 */ f32 mScaleX;
    /* 0x04 */ f32 mScaleY;
    /* 0x08 */ f32 mScaleZ;
    /* 0x0C */ s16 mRotationX;
    /* 0x0E */ s16 mRotationY;
    /* 0x10 */ s16 mRotationZ;
    /* 0x14 */ f32 mTranslateX;
    /* 0x18 */ f32 mTranslateY;
    /* 0x1C */ f32 mTranslateZ;
}; // size 0x20

/* only the virtual functions; the data starts like J2DAnmBase */
struct J2DAnmTransform {
    /* 0x08 */ virtual ~J2DAnmTransform();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void getTransform(u16 index, J3DTransformInfo* info) const;
};

struct JSUPtrList;

extern "C" {
JSUPtrLink* fn_80086E2C(JSUPtrLink* self, void* object); /* JSUPtrLink::JSUPtrLink */
void fn_80086F44(JSUPtrList* self);                      /* JSUPtrList::initiate */
bool fn_80086F58(JSUPtrList* self, JSUPtrLink* link);    /* JSUPtrList::append */
JSUPtrLink* fn_80086E44(JSUPtrLink* self, s16 flag);     /* JSUPtrLink::~JSUPtrLink */
JSUPtrList* fn_80086EDC(JSUPtrList* self, s16 flag);     /* JSUPtrList::~JSUPtrList */
}

struct JSUPtrLink {
    void init(void* object) { fn_80086E2C(this, object); }
    void destroy() {
        if (this != 0) {
            fn_80086E44(this, 0);
        }
    }

    /* 0x00 */ void* mObject;
    /* 0x04 */ JSUPtrList* mList;
    /* 0x08 */ JSUPtrLink* mPrev;
    /* 0x0C */ JSUPtrLink* mNext;
}; // size 0x10

struct JSUPtrList {
    void init() { fn_80086F44(this); }
    void destroy() {
        if (this != 0) {
            fn_80086EDC(this, 0);
        }
    }

    /* 0x00 */ JSUPtrLink* mHead;
    /* 0x04 */ JSUPtrLink* mTail;
    /* 0x08 */ u32 mLength;
}; // size 0xC

/* JSUTree<J2DPane> */
struct JSUPaneTree : public JSUPtrList, public JSUPtrLink {
    void destroy();

    bool appendChild(JSUPaneTree* child) { return fn_80086F58(this, child); }

    J2DPane* getObject() const { return (J2DPane*)mObject; }
    JSUPaneTree* getFirstChild() const { return static_cast<JSUPaneTree*>(mHead); }
    JSUPaneTree* getEndChild() const { return 0; }
    JSUPaneTree* getNextChild() const { return static_cast<JSUPaneTree*>(mNext); }
    JSUPaneTree* getParent() const { return static_cast<JSUPaneTree*>(mList); }
}; // size 0x1C

/* JSUTreeIterator<J2DPane> */
class JSUPaneTreeIterator {
public:
    JSUPaneTreeIterator() : mTree(0) {}
    JSUPaneTreeIterator(JSUPaneTree* tree) : mTree(tree) {}

    JSUPaneTreeIterator& operator=(JSUPaneTree* tree) {
        mTree = tree;
        return *this;
    }
    bool operator!=(const JSUPaneTree* other) const { return mTree != other; }
    JSUPaneTreeIterator& operator++() {
        mTree = mTree->getNextChild();
        return *this;
    }
    JSUPaneTreeIterator operator++(int) {
        JSUPaneTreeIterator prev = *this;
        mTree = mTree->getNextChild();
        return prev;
    }
    J2DPane* operator->() const { return mTree->getObject(); }
    J2DPane* getObject() const { return mTree->getObject(); }

private:
    /* 0x00 */ JSUPaneTree* mTree;
};

/* JGeometry::TVec2<f32> */
struct TVec2 {
    TVec2() {}
    TVec2(f32 x_, f32 y_) { set(x_, y_); }

    void set(const TVec2& other) {
        x = other.x;
        y = other.y;
    }

    void set(f32 x_, f32 y_) {
        x = x_;
        y = y_;
    }

    void add(const TVec2& other) {
        x += other.x;
        y += other.y;
    }

    void add(f32 x_, f32 y_) {
        x += x_;
        y += y_;
    }

    void setMax(const TVec2& other) {
        if (x <= other.x) {
            x = other.x;
        }
        if (y <= other.y) {
            y = other.y;
        }
    }

    void setMin(const TVec2& other) {
        if (x >= other.x) {
            x = other.x;
        }
        if (y >= other.y) {
            y = other.y;
        }
    }

    bool isAbove(const TVec2& other) const { return (x >= other.x) && (y >= other.y) ? true : false; }

    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
};

/* JGeometry::TBox2<f32> */
struct TBox2 {
    TBox2() {}
    TBox2(f32 x0, f32 y0, f32 x1, f32 y1) {
        i.set(x0, y0);
        f.set(x1, y1);
    }
    TBox2(const TBox2& other) : i(other.i), f(other.f) {}

    void set(f32 x0, f32 y0, f32 x1, f32 y1) {
        i.set(x0, y0);
        f.set(x1, y1);
    }

    f32 getWidth() const { return f.x - i.x; }
    f32 getHeight() const { return f.y - i.y; }

    void addPos(f32 x, f32 y) {
        i.add(x, y);
        f.add(x, y);
    }

    void intersect(const TBox2& other) {
        i.setMax(other.i);
        f.setMin(other.f);
    }

    bool isValid() const { return f.isAbove(i); }

    void absolute() {
        if (!isValid()) {
            TBox2 box(*this);
            i.setMin(box.i);
            i.setMin(box.f);
            f.setMax(box.i);
            f.setMax(box.f);
        }
    }

    /* 0x00 */ TVec2 i;
    /* 0x08 */ TVec2 f;
};

/* names from JSystem, inferred */
class J2DPane {
public:
    /* 0x08 */ virtual ~J2DPane();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void add(f32 x, f32 y);
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void setCullBack(GXCullMode cullMode);
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void calcMtx();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual J2DPane* search(u64 tag);
    /* 0x40 */ virtual J2DPane* searchUserInfo(u64 tag);
    /* 0x44 */ virtual void makeMatrix(f32 x, f32 y);
    /* 0x48 */ virtual void makeMatrix(f32 x, f32 y, f32 offsetX, f32 offsetY);
    /* 0x4C */ virtual bool isUsed(const struct ResTIMG* timg);
    /* 0x50 */ virtual bool isUsed(const struct ResFONT* font);
    /* 0x54 */ virtual void clearAnmTransform();
    /* 0x58 */ virtual void unkVirtual_0x58();
    /* 0x5C */ virtual void setAnimation(J2DAnmBase* anm);
    /* 0x60 */ virtual void setAnimation(J2DAnmTransform* anm);
    /* 0x64 */ virtual void setAnimation(J2DAnmColor* anm);
    /* 0x68 */ virtual void setAnimation(J2DAnmTexPattern* anm);
    /* 0x6C */ virtual void setAnimation(J2DAnmTextureSRTKey* anm);
    /* 0x70 */ virtual void setAnimation(J2DAnmTevRegKey* anm);
    /* 0x74 */ virtual void setAnimation(J2DAnmVisibilityFull* anm);
    /* 0x78 */ virtual void setAnimation(J2DAnmVtxColor* anm);
    /* 0x7C */ virtual const J2DAnmTransform* animationTransform(const J2DAnmTransform* transform);
    /* 0x80 */ virtual void setAnimationVF(J2DAnmVisibilityFull* anm);
    /* 0x84 */ virtual void setVisibileAnimation(J2DAnmVisibilityFull* anm);
    /* 0x88 */ virtual void setAnimationVC(J2DAnmVtxColor* anm);
    /* 0x8C */ virtual void setVtxColorAnimation(J2DAnmVtxColor* anm);
    /* 0x90 */ virtual const J2DAnmTransform* animationPane(const J2DAnmTransform* transform);

    /* 0x04 */ u16 unk_0x04;
    /* 0x08 */ u32 mKind;
    /* 0x10 */ u64 mInfoTag;
    /* 0x18 */ u64 mUserInfoTag;
    /* 0x20 */ TBox2 mBounds;
    /* 0x30 */ TBox2 mGlobalBounds;
    /* 0x40 */ TBox2 mClipRect;
    /* 0x50 */ f32 mPositionMtx[3][4];
    /* 0x80 */ f32 mGlobalMtx[3][4];
    /* 0xB0 */ u8 mVisible;
    /* 0xB1 */ u8 mCullMode;
    /* 0xB2 */ u8 mAlpha;
    /* 0xB3 */ u8 mColorAlpha;
    /* 0xB4 */ u8 mIsInfluencedAlpha;
    /* 0xB5 */ u8 mConnected;
    /* 0xB6 */ s8 mRotateAxis; /* J2DRotateAxis */
    /* 0xB7 */ u8 mBasePosition;
    /* 0xB8 */ f32 mRotateX;
    /* 0xBC */ f32 mRotateY;
    /* 0xC0 */ f32 mRotateZ;
    /* 0xC4 */ f32 mRotateOffsetX;
    /* 0xC8 */ f32 mRotateOffsetY;
    /* 0xCC */ f32 mScaleX;
    /* 0xD0 */ f32 mScaleY;
    /* 0xD4 */ f32 mTranslateX;
    /* 0xD8 */ f32 mTranslateY;
    /* 0xDC */ JSUPaneTree mPaneTree;
    /* 0xF8 */ const J2DAnmTransform* mTransform;
};

class JSURandomInputStream;
extern "C" s32 fn_80086AF8(JSURandomInputStream* self, void* buffer, s32 length); /* JSURandomInputStream::read */
extern "C" s32 fn_80086BD8(JSURandomInputStream* self, s32 alignment);            /* JSUInputStream::align */

class JSURandomInputStream {
public:
    s32 read(void* buffer, s32 length) { return fn_80086AF8(this, buffer, length); }
    u32 read32b() {
        u32 value;
        read(&value, sizeof(value));
        return value;
    }
    s16 readS16() {
        s16 value;
        read(&value, sizeof(value));
        return value;
    }
    u16 read16b() {
        u16 value;
        read(&value, sizeof(value));
        return value;
    }
    u8 read8b() {
        u8 value;
        read(&value, sizeof(value));
        return value;
    }

    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual s32 getAvailable() const;
    /* 0x10 */ virtual s32 skip(s32 amount);
    /* 0x14 */ virtual u32 readData(void* buffer, s32 length);
    /* 0x18 */ virtual s32 getLength() const;
    /* 0x1C */ virtual s32 getPosition() const;
    /* 0x20 */ virtual s32 seekPos(s32 offset, s32 whence);
};

/* The header of a block in a screen resource */
struct J2DScrnBlockHeader {
    /* 0x00 */ u32 mTag;
    /* 0x04 */ s32 mSize;
}; // size 0x8

/* A pane block in a screen resource, read by J2DPane::makePaneExStream */
struct J2DScrnBlockPaneParameter {
    /* 0x00 */ J2DScrnBlockHeader mHeader;
    /* 0x08 */ u16 unk_0x08;
    /* 0x0A */ u16 unk_0x0A;
    /* 0x0C */ u8 mVisible;
    /* 0x0D */ u8 mBasePosition;
    /* 0x10 */ u64 mInfoTag;
    /* 0x18 */ u64 mUserInfoTag;
    /* 0x20 */ f32 mWidth;
    /* 0x24 */ f32 mHeight;
    /* 0x28 */ f32 mScaleX;
    /* 0x2C */ f32 mScaleY;
    /* 0x30 */ f32 mRotateX;
    /* 0x34 */ f32 mRotateY;
    /* 0x38 */ f32 mRotateZ;
    /* 0x3C */ f32 mTranslateX;
    /* 0x40 */ f32 mTranslateY;
}; // size 0x48

extern "C" {
s32 fn_80086AF8(JSURandomInputStream* self, void* buffer, s32 length);          /* JSURandomInputStream::read */
s32 fn_80086CC0(JSURandomInputStream* self, void* buffer, s32 length);          /* JSURandomInputStream::peek */
s32 fn_80086D7C(JSURandomInputStream* self, s32 offset, s32 whence);            /* JSURandomInputStream::seek */
void fn_80094ED8(J2DPane* self, J2DPane* parent, JSURandomInputStream* stream); /* J2DPane::makePaneStream */
void fn_80096684(J2DPane* self, J2DPane* parent, JSURandomInputStream* stream); /* J2DPane::makePaneExStream */
}

extern "C" {
extern u8 lbl_80499590[]; /* J2DPane vtable */

void fn_80094B2C(J2DPane* self, J2DPane* parent, bool visible, u64 tag, const TBox2& bounds); /* J2DPane::initialize */
}

typedef f32 Mtx[3][4];
typedef f32 Mtx44[4][4];

#define MTXDegToRad(a) (0.01745329252f * (a))

typedef enum J2DRotateAxis {
    ROTATE_X = 'x',
    ROTATE_Y = 'y',
    ROTATE_Z = 'z'
} J2DRotateAxis;

typedef enum GXProjectionType {
    GX_PERSPECTIVE,
    GX_ORTHOGRAPHIC
} GXProjectionType;

typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
    f32 f32;
} PPCWGPipe;

volatile PPCWGPipe GXWGFifo : 0xCC008000;

static inline void GXPosition3f32(const f32 x, const f32 y, const f32 z) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

static inline void GXColor1u32(const u32 color) {
    GXWGFifo.u32 = color;
}

struct J2DBlend {
    void set(u8 type, u8 srcFactor, u8 dstFactor) {
        mType = type;
        mSrcFactor = srcFactor;
        mDstFactor = dstFactor;
    }

    /* 0x00 */ u8 mType;
    /* 0x01 */ u8 mSrcFactor;
    /* 0x02 */ u8 mDstFactor;
}; // size 0x3

extern "C" {
void fn_8005ADB4(s32 fmt, s32 attr, s32 count, s32 type, u8 frac); /* GXSetVtxAttrFmt */
void fn_8005C24C(s32 type, s32 fmt, u16 count);                    /* GXBegin */
void fn_8005C3A4(u8 width, s32 texOffsets);                        /* GXSetLineWidth */
void fn_8005F48C(s32 type, s32 srcFactor, s32 dstFactor, s32 op);  /* GXSetBlendMode */
void fn_8005FDF4(const Mtx mtx, u32 id);                           /* GXLoadPosMtxImm */
}

class J2DGrafContext {
public:
    /* 0x08 */ virtual ~J2DGrafContext();
    /* 0x0C */ virtual void place(const TBox2& bounds);
    /* 0x10 */ virtual void place(f32 x, f32 y, f32 width, f32 height);
    /* 0x14 */ virtual void setPort();
    /* 0x18 */ virtual void setup2D();
    /* 0x1C */ virtual void setScissor();
    /* 0x20 */ virtual s32 getGrafType() const;
    /* 0x24 */ virtual void setLookat();

    void setColor(struct TColor color);
    void line(TVec2 start, TVec2 end);
    void moveTo(f32 x, f32 y) { moveTo(TVec2(x, y)); }
    void moveTo(TVec2 pos) { mPrevPos.set(pos); }
    void lineTo(f32 x, f32 y);

    /* 0x04 */ TBox2 mBounds;
    /* 0x14 */ TBox2 mScissorBounds;
    /* 0x24 */ u32 mColorTL;
    /* 0x28 */ u32 mColorTR;
    /* 0x2C */ u32 mColorBR;
    /* 0x30 */ u32 mColorBL;
    /* 0x34 */ u8 mLineWidth;
    /* 0x38 */ TVec2 mPrevPos;
    /* 0x40 */ Mtx44 mMtx44;
    /* 0x80 */ Mtx mPosMtx;
    /* 0xB0 */ J2DBlend unk_0xB0;
    /* 0xB3 */ J2DBlend mLinePart;
    /* 0xB6 */ J2DBlend mBoxPart;
}; // size 0xBC

class J2DOrthoGraph : public J2DGrafContext {
public:
    f32 getWidthPower() const { return mBounds.getWidth() / mOrtho.getWidth(); }
    f32 getHeightPower() const { return mBounds.getHeight() / mOrtho.getHeight(); }

    /* 0xBC */ TBox2 mOrtho;
    /* 0xCC */ f32 mNear;
    /* 0xD0 */ f32 mFar;
}; // size 0xD4

/* JUtility::TColor */
struct TColor {
    TColor(u32 color) { set(color); }

    void set(u32 color) { *(u32*)&r = color; }
    u32 toUInt32() const { return *(u32*)&r; }

    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ u8 a;
}; // size 0x4

extern "C" {
extern u8 lbl_80499520[]; /* J2DOrthoGraph vtable */
extern u8 lbl_80499548[]; /* J2DGrafContext vtable */

void fn_80046898(Mtx mtx);                                         /* PSMTXIdentity */
void fn_8005FDF4(const Mtx mtx, u32 id);                           /* GXLoadPosMtxImm */
void fn_8009447C(J2DGrafContext* self, TColor colorTL, TColor colorTR, TColor colorBR, TColor colorBL); /* J2DGrafContext::setColor */
void fn_80094598(J2DGrafContext* self, u8 lineWidth);              /* J2DGrafContext::setLineWidth */
void fn_800945C4(J2DGrafContext* self, const TBox2& box);          /* J2DGrafContext::fillBox */
void fn_800946C0(J2DGrafContext* self, const TBox2& box);          /* J2DGrafContext::drawFrame */
void fn_80093C18(const TBox2& box, TColor color);                  /* J2DFillBox */
void fn_80093D30(const TBox2& box, TColor color, u8 lineWidth);    /* J2DDrawFrame */

void fn_80046FB4(Mtx44 m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f); /* C_MTXOrtho */
void fn_8005FCC4(const Mtx44 mtx, GXProjectionType type);          /* GXSetProjection */
J2DGrafContext* fn_80093E64(J2DGrafContext* self, f32 x, f32 y, f32 width, f32 height); /* J2DGrafContext::J2DGrafContext */
void fn_80093F10(J2DGrafContext* self);                             /* J2DGrafContext::setPort */
void fn_800960C4(J2DPane* self, f32 angle);                         /* J2DPane::rotate(f32) */
void fn_80096EE0(J2DPane* self, const J2DAnmTransform* transform);
extern u8 lbl_80499590[];                                           /* J2DPane vtable */
JSUPtrLink* fn_80086E44(JSUPtrLink* self, s16 flag);                /* JSUPtrLink::~JSUPtrLink */
JSUPtrList* fn_80086EDC(JSUPtrList* self, s16 flag);                /* JSUPtrList::~JSUPtrList */
void fn_80094A1C(J2DPane* self);                                    /* J2DPane::initialize() */
void fn_80094CC4(J2DPane* self, u64 tag, const TBox2& bounds);      /* J2DPane::initialize(u64, const TBox2&) */
void fn_80095218(J2DPane* self, const J2DPane* parent);             /* J2DPane::changeUseTrans */
void fn_8006000C(f32 x, f32 y, f32 width, f32 height, f32 nearZ, f32 farZ); /* GXSetViewport */
}

/* Constructs the pane's tree node, with the pane as its object */
static inline void J2DPane_initTree(J2DPane* self) {
    JSUPaneTree* tree = &self->mPaneTree;
    tree->JSUPtrList::init();
    tree->JSUPtrLink::init(self);
}

/* JSUTree<J2DPane>::~JSUTree */
inline void JSUPaneTree::destroy() {
    if (this != 0) {
        JSUPtrLink::destroy();
        JSUPtrList::destroy();
    }
}

inline void J2DGrafContext::setColor(TColor color) {
    fn_8009447C(this, color, color, color, color);
}

extern "C" void fn_800947D0(J2DGrafContext* __restrict self, TVec2 pos); /* J2DGrafContext::lineTo(TVec2) */

inline void J2DGrafContext::lineTo(f32 x, f32 y) {
    fn_800947D0(this, TVec2(x, y));
}

inline void J2DGrafContext::line(TVec2 start, TVec2 end) {
    fn_8005F48C(mLinePart.mType, mLinePart.mSrcFactor, mLinePart.mDstFactor, 15); /* GX_LO_SET */
    fn_8005FDF4(mPosMtx, 0);
    fn_8005ADB4(0, 9, 1, 4, 0); /* GX_VA_POS, GX_POS_XYZ, GX_F32 */
    fn_8005C24C(0xA8, 0, 2);    /* GX_LINES */
    f32 z = 0.0f;
    GXPosition3f32(start.x, start.y, z);
    GXColor1u32(mColorTL);
    GXPosition3f32(end.x, end.y, z);
    GXColor1u32(mColorBR);
    fn_8005ADB4(0, 9, 1, 3, 0); /* GX_VA_POS, GX_POS_XYZ, GX_S16 */
}

/* A J2DOrthoGraph on the stack: its inline default constructor and destructor, with the vtables by address */
struct J2DDefaultOrthoGraph {
    J2DDefaultOrthoGraph() {
        fn_80093E64(getGraf(), 0.0f, 0.0f, 0.0f, 0.0f);
        vtable = lbl_80499520;
        getGraf()->setLookat();
    }
    ~J2DDefaultOrthoGraph() {
        vtable = lbl_80499520;
        vtable = lbl_80499548;
    }

    J2DGrafContext* getGraf() { return (J2DGrafContext*)this; }
    void setColor(TColor color) { fn_8009447C(getGraf(), color, color, color, color); }

    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[sizeof(J2DOrthoGraph) - 0x04];
}; // size 0xD4

/* The same with the base class's constructor and destructor on their own, as in the original classes */
struct J2DStackGrafContext {
    J2DStackGrafContext(f32 x, f32 y, f32 width, f32 height) { fn_80093E64(getGraf(), x, y, width, height); }
    ~J2DStackGrafContext() { vtable = lbl_80499548; }

    J2DGrafContext* getGraf() { return (J2DGrafContext*)this; }

    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[sizeof(J2DGrafContext) - 0x04];
}; // size 0xBC

struct J2DStackOrthoGraph : public J2DStackGrafContext {
    J2DStackOrthoGraph() : J2DStackGrafContext(0.0f, 0.0f, 0.0f, 0.0f) {
        vtable = lbl_80499520;
        getGraf()->setLookat();
    }
    ~J2DStackOrthoGraph() { vtable = lbl_80499520; }

    /* 0xBC */ TBox2 mOrtho;
    /* 0xCC */ f32 mNear;
    /* 0xD0 */ f32 mFar;
}; // size 0xD4

class JKRArchive;
struct J2DDataManage;

struct JUTResReference {
    JUTResReference() { mType = 0; }

    /* 0x000 */ u8 mType;
    /* 0x001 */ u8 mNameLength;
    /* 0x002 */ char mName[0x100];
}; // size 0x102

extern "C" {
void* fn_8009209C(JUTResReference* self, JSURandomInputStream* stream, u32 resType, JKRArchive* archive); /* JUTResReference::getResource */
void* fn_800A6938(J2DDataManage* self, JSURandomInputStream* stream); /* J2DDataManage::get */
extern J2DDataManage* lbl_8053A9B0;                                  /* J2DScreen::mDataManage */
}

/* JGeometry::TVec2<f32>::zero */
extern "C" void fn_80093758(TVec2* self) {
    self->set(0.0f, 0.0f);
}

#pragma cplusplus reset

extern u8 lbl_80499548[];
void dtor_80084580(void* ptr);
void* fn_80093768(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_80499548;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus on
/* J2DOrthoGraph::J2DOrthoGraph(f32, f32, f32, f32, f32, f32) */
extern "C" J2DOrthoGraph* fn_800937B0(J2DOrthoGraph* self, f32 x, f32 y, f32 width, f32 height, f32 far, f32 near) {
    fn_80093E64(self, x, y, width, height);
    *(void**)self = lbl_80499520;
    self->mOrtho = TBox2(0.0f, 0.0f, width, height);
    self->mNear = -near;
    self->mFar = -far;
    self->setLookat();
    return self;
}

/* J2DOrthoGraph::setPort */
extern "C" void fn_80093894(J2DOrthoGraph* self) {
    fn_80093F10(self);
    fn_80046FB4(self->mMtx44, self->mOrtho.i.y, self->mOrtho.f.y, self->mOrtho.i.x, self->mOrtho.f.x, self->mNear, self->mFar);
    fn_8005FCC4(self->mMtx44, GX_ORTHOGRAPHIC);
}

/* J2DOrthoGraph::setOrtho */
extern "C" void fn_800938EC(J2DOrthoGraph* __restrict self, const TBox2* __restrict bounds, f32 far, f32 near) {
    self->mOrtho = *bounds;
    self->mNear = -near;
    self->mFar = -far;
}

#pragma cplusplus on
extern "C" void fn_80093920(J2DOrthoGraph* self) {
    fn_80046898(self->mPosMtx);
    fn_8005FDF4(self->mPosMtx, 0);
}

extern "C" void fn_8009395C(J2DOrthoGraph* self, TBox2* dst, const TBox2* src) {
    f32 widthPower = self->getWidthPower();
    f32 heightPower = self->getHeightPower();
    f32 ix = self->mBounds.i.x >= 0.0f ? self->mBounds.i.x : 0.0f;
    f32 iy = self->mBounds.i.y >= 0.0f ? self->mBounds.i.y : 0.0f;
    f32 x0 = widthPower * (src->i.x - self->mOrtho.i.x) + ix;
    f32 x1 = widthPower * (src->f.x - self->mOrtho.i.x) + ix;
    f32 y0 = heightPower * (src->i.y - self->mOrtho.i.y) + iy;
    f32 y1 = heightPower * (src->f.y - self->mOrtho.i.y) + iy;

    dst->set(x0, y0, x1, y1);
    dst->intersect(self->mScissorBounds);
}

extern "C" void fn_80093A68(f32 x1, f32 y1, f32 x2, f32 y2, TColor color, int lineWidth) {
    J2DStackOrthoGraph graf;
    fn_80094598(graf.getGraf(), lineWidth);
    graf.getGraf()->setColor(color);
    graf.getGraf()->moveTo(x1, y1);
    graf.getGraf()->lineTo(x2, y2);
}

#pragma cplusplus on
extern "C" void fn_80093BD0(f32 x, f32 y, f32 width, f32 height, TColor color) {
    fn_80093C18(TBox2(x, y, x + width, y + height), color);
}
#pragma cplusplus reset
extern "C" void fn_80093C18(const TBox2& box, TColor color) {
    J2DStackOrthoGraph graf;
    graf.getGraf()->setColor(color);
    fn_800945C4(graf.getGraf(), box);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80093CE4(f32 x, f32 y, f32 width, f32 height, const TColor color, u8 lineWidth) {
    fn_80093D30(TBox2(x, y, x + width, y + height), color, lineWidth);
}
#pragma cplusplus reset
extern "C" void fn_80093D30(const TBox2& box, TColor color, u8 lineWidth) {
    J2DStackOrthoGraph graf;
    graf.getGraf()->setColor(color);
    fn_80094598(graf.getGraf(), lineWidth);
    fn_800946C0(graf.getGraf(), box);
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

s32 fn_80093E14(void) {
    return 1;
}

#pragma cplusplus on
extern "C" void fn_80093E1C(J2DGrafContext* self, f32 x, f32 y, f32 width, f32 height) {
    self->place(TBox2(x, y, x + width, y + height));
}

#pragma cplusplus on
extern "C" J2DGrafContext* fn_80093E64(J2DGrafContext* self, f32 x, f32 y, f32 width, f32 height) {
    *(void**)self = lbl_80499548;
    self->mBounds.set(x, y, x + width, y + height);
    self->mScissorBounds.set(x, y, x + width, y + height);
    self->mColorTL = 0xFFFFFFFF;
    self->mColorTR = 0xFFFFFFFF;
    self->mColorBR = 0xFFFFFFFF;
    self->mColorBL = 0xFFFFFFFF;
    self->setColor(TColor(0xFFFFFFFF));
    fn_80094598(self, 6);
    return self;
}
#pragma cplusplus reset
extern "C" void fn_80093F10(J2DGrafContext* self) {
    self->setScissor();
    self->setup2D();

    f32 x0 = self->mBounds.i.x;
    f32 y0 = self->mBounds.i.y;
    f32 x1 = self->mBounds.f.x;
    f32 y1 = self->mBounds.f.y;
    if (x0 < 0.0f) {
        x0 = 0.0f;
    }
    if (y0 < 0.0f) {
        y0 = 0.0f;
    }
    fn_8006000C(x0, y0, x1 - x0, y1 - y0, 0.0f, 1.0f);
}

#pragma cplusplus on
extern "C" {
void fn_8005A464(s32 attr, s32 type);                                  /* GXSetVtxDesc */
void fn_8005AD7C(void);                                                /* GXClearVtxDesc */
void fn_8005B6BC(s32 coord, s32 func, s32 src, u32 mtx, u8 normalize, u32 postMtx); /* GXSetTexCoordGen2 */
void fn_8005B93C(u8 numTexGens);                                       /* GXSetNumTexGens */
void fn_8005C46C(s32 cullMode);                                        /* GXSetCullMode */
void fn_8005D3C8(u8 numChans);                                         /* GXSetNumChans */
void fn_8005D404(s32 chan, u8 enable, s32 ambSrc, s32 matSrc, u32 lightMask, s32 diffuseFunc, s32 attnFunc); /* GXSetChanCtrl */
void fn_8005E8B8(u8 numIndStages);                                     /* GXSetNumIndStages */
void fn_8005E8DC(s32 tevStage);                                        /* GXSetTevDirect */
void fn_8005E9E0(s32 tevStage, s32 mode);                              /* GXSetTevOp */
void fn_8005EEB0(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);      /* GXSetAlphaCompare */
void fn_8005EF80(s32 tevStage, s32 coord, u32 map, s32 color);         /* GXSetTevOrder */
void fn_8005F11C(u8 numTevStages);                                     /* GXSetNumTevStages */
void fn_8005F538(u8 enable, s32 func, u8 update);                      /* GXSetZMode */
void fn_8005F56C(u8 beforeTex);                                        /* GXSetZCompLoc */
void fn_8005FE94(u32 id);                                              /* GXSetCurrentMtx */
void fn_8005FEC8(const Mtx mtx, u32 id, s32 type);                     /* GXLoadTexMtxImm */
}

/* J2DGrafContext::setup2D */
extern "C" void fn_80093FA0(J2DGrafContext* self) {
    fn_8005E8B8(0);
    for (int i = 0; i < 16; i++) {
        fn_8005E8DC(i);
    }
    fn_8005F56C(FALSE);
    fn_8005EEB0(4, 0, 1, 4, 0); /* GX_GREATER, GX_AOP_OR, GX_GREATER */
    fn_8005F538(FALSE, 3, FALSE); /* GX_LEQUAL */
    fn_8005E9E0(0, 4); /* GX_PASSCLR */
    fn_8005D3C8(1);
    fn_8005F11C(1);
    fn_8005B93C(0);
    fn_8005EF80(0, 0xFF, 0xFF, 4); /* GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0 */
    fn_8005C46C(GX_CULL_NONE);
    fn_8005FDF4(self->mPosMtx, 0);

    Mtx texMtx;
    fn_80046898(texMtx);
    fn_8005FEC8(texMtx, 0x3C, 0); /* GX_IDENTITY, GX_MTX3x4 */
    fn_8005D404(4, FALSE, 0, 1, 0, 0, 2); /* GX_COLOR0A0, GX_SRC_REG, GX_SRC_VTX, GX_DF_NONE, GX_AF_NONE */
    fn_8005D404(5, FALSE, 0, 0, 0, 0, 2); /* GX_COLOR1A1, GX_SRC_REG, GX_SRC_REG, GX_DF_NONE, GX_AF_NONE */
    fn_8005FE94(0);
    fn_8005B6BC(0, 1, 4, 0x3C, FALSE, 0x7D); /* GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_PTIDENTITY */
    fn_8005ADB4(0, 9, 1, 3, 0);    /* GX_VA_POS, GX_POS_XYZ, GX_S16 */
    fn_8005ADB4(0, 11, 1, 5, 0);   /* GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8 */
    fn_8005ADB4(0, 13, 1, 2, 15);  /* GX_VA_TEX0, GX_TEX_ST, GX_U16 */
    fn_8005ADB4(0, 14, 1, 2, 15);  /* GX_VA_TEX1, GX_TEX_ST, GX_U16 */
    fn_8005C3A4(self->mLineWidth, 0);
    fn_8005AD7C();
    fn_8005A464(9, 1);  /* GX_VA_POS, GX_DIRECT */
    fn_8005A464(11, 1); /* GX_VA_CLR0, GX_DIRECT */
    fn_8005A464(13, 0); /* GX_VA_TEX0, GX_NONE */
}

#pragma cplusplus on
extern "C" {
u32 fn_80067334(f64 value);                                 /* __cvt_fp2unsigned */
f64 fn_8006FB68(f64 x);                                     /* ceil */
void fn_800600C0(u32 left, u32 top, u32 width, u32 height); /* GXSetScissor */
}

/* J2DGrafContext::setScissor */
extern "C" void fn_8009417C(J2DGrafContext* self) {
    TBox2 screen(0.0f, 0.0f, 1024.0f, 1024.0f);
    TBox2 box(self->mScissorBounds);

    self->mScissorBounds.intersect(screen);
    box.absolute();
    box.intersect(screen);
    if (box.isValid()) {
        f32 x0 = fn_80067334(box.i.x);
        f32 y0 = fn_80067334(box.i.y);
        f32 x1 = fn_8006FB68(box.f.x);
        f32 y1 = fn_8006FB68(box.f.y);
        fn_800600C0(fn_80067334(x0), fn_80067334(y0), fn_80067334(x1 - x0), fn_80067334(y1 - y0));
    } else {
        fn_800600C0(0, 0, 0, 0);
    }
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
/* J2DGrafContext::scissor */
extern "C" void fn_80094424(J2DGrafContext* __restrict self, const TBox2* __restrict bounds) {
    self->mScissorBounds = *bounds;
}

/* J2DGrafContext::place */
extern "C" void fn_80094448(J2DGrafContext* __restrict self, const TBox2* __restrict bounds) {
    self->mBounds = *bounds;
    self->mScissorBounds = *bounds;
}

#pragma cplusplus on
extern "C" void fn_8009447C(J2DGrafContext* __restrict self, TColor colorTL, TColor colorTR, TColor colorBR, TColor colorBL) {
    *(TColor*)&self->mColorTL = colorTL;
    *(TColor*)&self->mColorTR = colorTR;
    *(TColor*)&self->mColorBR = colorBR;
    *(TColor*)&self->mColorBL = colorBL;
    self->unk_0xB0.set(1, 4, 5); /* GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA */
    self->mLinePart.set(1, 4, 5);
    self->mBoxPart.set(1, 4, 5);
    if ((u8)self->mColorTL == 0xFF) {
        self->unk_0xB0.set(0, 1, 0); /* GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO */
        if ((u8)self->mColorBR == 0xFF) {
            self->mLinePart.set(0, 1, 0);
            if ((u8)self->mColorTR == 0xFF && (u8)self->mColorBL == 0xFF) {
                self->mBoxPart.set(0, 1, 0);
            }
        }
    }
}
#pragma cplusplus reset
/* J2DGrafContext::setLineWidth */
extern "C" void fn_80094598(J2DGrafContext* self, u8 width) {
    self->mLineWidth = width;
    fn_8005C3A4(self->mLineWidth, 0);
}

/* J2DGrafContext::fillBox */
extern "C" void fn_800945C4(J2DGrafContext* self, const TBox2& box) {
    fn_8005F48C(self->mBoxPart.mType, self->mBoxPart.mSrcFactor, self->mBoxPart.mDstFactor, 15); /* GX_LO_SET */
    fn_8005FDF4(self->mPosMtx, 0);
    fn_8005ADB4(0, 9, 1, 4, 0); /* GX_VA_POS, GX_POS_XYZ, GX_F32 */
    fn_8005C24C(0x80, 0, 4);    /* GX_QUADS */
    f32 x0 = box.i.x;
    f32 y0 = box.i.y;
    f32 x1 = box.f.x;
    f32 y1 = box.f.y;
    GXPosition3f32(x0, y0, 0.0f);
    GXColor1u32(self->mColorTL);
    GXPosition3f32(x1, y0, 0.0f);
    GXColor1u32(self->mColorTR);
    GXPosition3f32(x1, y1, 0.0f);
    GXColor1u32(self->mColorBL);
    GXPosition3f32(x0, y1, 0.0f);
    GXColor1u32(self->mColorBR);
    fn_8005ADB4(0, 9, 1, 3, 0); /* GX_VA_POS, GX_POS_XYZ, GX_S16 */
}

extern "C" void fn_800946C0(J2DGrafContext* self, const TBox2& box) {
    fn_8005F48C(self->mBoxPart.mType, self->mBoxPart.mSrcFactor, self->mBoxPart.mDstFactor, 15); /* GX_LO_SET */
    fn_8005FDF4(self->mPosMtx, 0);
    fn_8005ADB4(0, 9, 1, 4, 0); /* GX_VA_POS, GX_POS_XYZ, GX_F32 */
    fn_8005C24C(0xB0, 0, 5);    /* GX_LINESTRIP */
    f32 x0 = box.i.x;
    f32 y0 = box.i.y;
    f32 z = 0.0f;
    f32 x1 = box.f.x;
    f32 y1 = box.f.y;
    GXPosition3f32(x0, y0, z);
    GXColor1u32(self->mColorTL);
    GXPosition3f32(x1, y0, z);
    GXColor1u32(self->mColorTR);
    GXPosition3f32(x1, y1, z);
    GXColor1u32(self->mColorBL);
    GXPosition3f32(x0, y1, z);
    GXColor1u32(self->mColorBR);
    GXPosition3f32(x0, y0, z);
    GXColor1u32(self->mColorTL);
    fn_8005ADB4(0, 9, 1, 3, 0); /* GX_VA_POS, GX_POS_XYZ, GX_S16 */
}

extern "C" void fn_800947D0(J2DGrafContext* __restrict self, TVec2 pos) {
    self->line(self->mPrevPos, pos);
    self->mPrevPos.x = pos.x;
    self->mPrevPos.y = pos.y;
}

#pragma cplusplus reset

s32 fn_800948D4(void) {
    return 0;
}

void fn_800948DC(void) {

}

#pragma cplusplus on
extern "C" J2DPane* fn_800948E0(J2DPane* self) {
    *(void**)self = lbl_80499590;
    JSUPaneTree* tree = &self->mPaneTree;
    fn_80086F44(tree);
    tree->JSUPtrLink::init(self);
    self->mTransform = 0;
    self->mKind = 'PAN1';
    self->mVisible = true;
    self->mInfoTag = 0;
    self->mUserInfoTag = 0;
    self->mBounds.set(0.0f, 0.0f, 0.0f, 0.0f);
    fn_80094A1C(self);
    fn_80095218(self, 0);
    self->calcMtx();
    return self;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800949A0(J2DPane* self) {
    if (self->mPaneTree.getParent() != 0) {
        self->makeMatrix(self->mTranslateX, self->mTranslateY);
    }
}

#pragma cplusplus on
extern "C" void fn_800949E0(J2DPane* self, f32 x, f32 y) {
    self->makeMatrix(x, y, -self->mBounds.i.x, -self->mBounds.i.y);
}

#pragma cplusplus on
extern "C" void fn_80094A1C(J2DPane* self) {
    self->unk_0x04 = 0xFFFF;
    self->mRotateX = 0.0f;
    self->mRotateY = 0.0f;
    self->mRotateZ = 0.0f;
    self->mRotateOffsetX = 0.0f;
    self->mRotateOffsetY = 0.0f;
    self->mBasePosition = 0;
    self->mRotateAxis = ROTATE_Z;
    self->mScaleX = 1.0f;
    self->mScaleY = 1.0f;
    self->mCullMode = GX_CULL_NONE;
    self->mAlpha = 255;
    self->mIsInfluencedAlpha = TRUE;
    self->mColorAlpha = 255;
    self->mConnected = FALSE;
    self->calcMtx();
}

#pragma cplusplus on
#pragma use_lmw_stmw on
/* J2DPane::J2DPane(J2DPane*, bool, u64, const TBox2&) */
extern "C" J2DPane* fn_80094AA4(J2DPane* self, J2DPane* parent, bool visible, u64 tag, const TBox2& bounds) {
    *(void**)self = lbl_80499590;
    JSUPaneTree& tree = self->mPaneTree;
    tree.JSUPtrList::init();
    tree.JSUPtrLink::init(self);
    self->mTransform = 0;
    fn_80094B2C(self, parent, visible, tag, bounds);
    return self;
}

#pragma cplusplus on
extern "C" void fn_80094B2C(J2DPane* self, J2DPane* parent, bool visible, u64 tag, const TBox2& bounds) {
    f32 x0 = bounds.i.x;
    f32 y0 = bounds.i.y;
    f32 x1 = bounds.f.x;
    f32 y1 = bounds.f.y;

    self->mKind = 'PAN1';
    self->mVisible = visible;
    self->mInfoTag = tag;
    self->mUserInfoTag = 0;
    self->mBounds.set(x0, y0, x1, y1);
    if (parent != 0) {
        parent->mPaneTree.appendChild(&self->mPaneTree);
    }
    fn_80094A1C(self);
    fn_80095218(self, parent);
    self->calcMtx();
}
#pragma cplusplus reset

#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" J2DPane* fn_80094C4C(J2DPane* self, u64 tag, const TBox2& bounds) {
    *(void**)self = lbl_80499590;
    J2DPane_initTree(self);
    self->mTransform = 0;
    fn_80094CC4(self, tag, bounds);
    return self;
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset
extern "C" void fn_80094CC4(J2DPane* __restrict self, u64 tag, const TBox2& __restrict bounds) {
    self->mKind = 'PAN1';
    self->mVisible = true;
    self->mInfoTag = tag;
    self->mUserInfoTag = 0;
    self->mBounds.i.set(bounds.i);
    self->mBounds.f.set(bounds.f);
    fn_80094A1C(self);
    fn_80095218(self, 0);
    self->calcMtx();
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" J2DPane* fn_80094DB8(J2DPane* self, J2DPane* parent, JSURandomInputStream* stream, bool isEx) {
    *(void**)self = lbl_80499590;
    J2DPane_initTree(self);
    self->mTransform = 0;
    if (!isEx) {
        s32 position = stream->getPosition();
        J2DScrnBlockHeader header;
        fn_80086AF8(stream, &header, sizeof(header));
        self->mKind = header.mTag;
        position += header.mSize;
        fn_80094ED8(self, parent, stream);
        fn_80086D7C(stream, position, 0);
    } else {
        s32 position = stream->getPosition();
        J2DScrnBlockHeader header;
        fn_80086CC0(stream, &header, sizeof(header));
        self->mKind = header.mTag;
        position += header.mSize;
        fn_80096684(self, parent, stream);
        fn_80086D7C(stream, position, 0);
    }
    return self;
}

extern "C" void fn_80094ED8(J2DPane* self, J2DPane* parent, JSURandomInputStream* stream) {
    u8 paramCount;

    stream->read(&paramCount, sizeof(paramCount));
    stream->read(&self->mVisible, sizeof(self->mVisible));
    stream->skip(2);
    self->mInfoTag = stream->read32b();

    f32 x0 = stream->readS16();
    f32 y0 = stream->readS16();
    f32 x1 = x0 + stream->readS16();
    f32 y1 = y0 + stream->readS16();
    self->mBounds.set(x0, y0, x1, y1);

    paramCount -= 6;
    self->mRotateX = 0.0f;
    self->mRotateY = 0.0f;
    self->mRotateZ = 0.0f;
    if (paramCount != 0) {
        self->mRotateZ = stream->read16b();
        paramCount--;
    }
    if (paramCount != 0) {
        self->mBasePosition = stream->read8b();
        paramCount--;
    } else {
        self->mBasePosition = 0;
    }
    self->mRotateAxis = ROTATE_Z;
    self->mAlpha = 255;
    if (paramCount != 0) {
        self->mAlpha = stream->read8b();
        paramCount--;
    }
    self->mIsInfluencedAlpha = TRUE;
    if (paramCount != 0) {
        self->mIsInfluencedAlpha = stream->read8b() != 0;
        paramCount--;
    }
    fn_80086BD8(stream, 4);

    if (parent != 0) {
        parent->mPaneTree.appendChild(&self->mPaneTree);
    }
    self->mCullMode = GX_CULL_NONE;
    self->mColorAlpha = 255;
    self->mConnected = FALSE;
    self->unk_0x04 = 0xFFFF;
    self->mScaleX = 1.0f;
    self->mScaleY = 1.0f;
    self->mUserInfoTag = 0;
    fn_80095218(self, parent);
    self->calcMtx();
}

#pragma use_lmw_stmw reset
#pragma cplusplus reset

extern "C" void fn_80095218(J2DPane* self, const J2DPane* parent) {
    f32 offsetX = 0.0f;
    f32 offsetY = 0.0f;

    if (self->mBasePosition % 3 == 1) {
        offsetX = self->mBounds.getWidth() / 2;
    } else if (self->mBasePosition % 3 == 2) {
        offsetX = self->mBounds.getWidth();
    }

    if (self->mBasePosition / 3 == 1) {
        offsetY = self->mBounds.getHeight() / 2;
    } else if (self->mBasePosition / 3 == 2) {
        offsetY = self->mBounds.getHeight();
    }

    self->mTranslateX = self->mBounds.i.x + offsetX;
    self->mTranslateY = self->mBounds.i.y + offsetY;
    self->mRotateOffsetX = offsetX;
    self->mRotateOffsetY = offsetY;
    self->mBounds.addPos(-self->mTranslateX, -self->mTranslateY);

    if (parent != 0) {
        u8 parentBasePosition = parent->mBasePosition;
        f32 parentWidth = parent->mBounds.getWidth();
        f32 parentHeight = parent->mBounds.getHeight();

        if (parentBasePosition % 3 == 1) {
            self->mTranslateX -= parentWidth / 2;
        } else if (parentBasePosition % 3 == 2) {
            self->mTranslateX -= parentWidth;
        }

        if (parentBasePosition / 3 == 1) {
            self->mTranslateY -= parentHeight / 2;
        } else if (parentBasePosition / 3 == 2) {
            self->mTranslateY -= parentHeight;
        }
    }
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" J2DPane* fn_800953D4(J2DPane* self, s16 flag) {
    if (self != 0) {
        *(void**)self = lbl_80499590;
        JSUPaneTreeIterator iter;
        iter = self->mPaneTree.getFirstChild();
        while (iter != self->mPaneTree.getEndChild()) {
            delete (iter++).getObject();
        }
        if (&self->mPaneTree != 0) {
            if (&self->mPaneTree.mObject != 0) {
                fn_80086E44((JSUPtrLink*)&self->mPaneTree.mObject, 0);
            }
            self->mPaneTree.JSUPtrList::destroy();
        }
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern "C" J2DPane* fn_80096668(J2DPane* self); /* J2DPane::getParentPane */

/* J2DPane::appendChild */
extern "C" bool fn_800954B4(J2DPane* self, J2DPane* child) {
    if (child == 0) {
        return false;
    }
    J2DPane* parent = fn_80096668(child);
    bool result = self->mPaneTree.appendChild(&child->mPaneTree);
    if (result && parent == 0) {
        child->add(self->mBounds.i.x, self->mBounds.i.y);
        child->calcMtx();
    }
    return result;
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

void fn_80095BC4(void) {

}

void fn_80095BC8(void) {

}

#pragma cplusplus on
extern "C" J2DPane* fn_800965F8(J2DPane* self); /* J2DPane::getFirstChildPane */
extern "C" J2DPane* fn_80096630(J2DPane* self); /* J2DPane::getNextChildPane */
extern "C" void fn_80095BCC(J2DPane* self, const TBox2& bounds) {
    TBox2 box;

    if (0.0f == self->mBounds.i.x) {
        f32 left = bounds.i.x;
        box.i.x = 0.0f;
        box.f.x = bounds.f.x - left;
        self->mTranslateX = left;
    } else if (0.0f == self->mBounds.f.x) {
        f32 right = bounds.f.x;
        box.i.x = -(right - bounds.i.x);
        box.f.x = 0.0f;
        self->mTranslateX = right;
    } else {
        box.f.x = bounds.getWidth() / 2;
        box.i.x = -box.f.x;
        self->mTranslateX = (bounds.i.x + bounds.f.x) / 2;
    }

    if (0.0f == self->mBounds.i.y) {
        f32 top = bounds.i.y;
        box.i.y = 0.0f;
        box.f.y = bounds.f.y - top;
        self->mTranslateY = top;
    } else if (0.0f == self->mBounds.f.y) {
        f32 bottom = bounds.f.y;
        box.i.y = -(bottom - bounds.i.y);
        box.f.y = 0.0f;
        self->mTranslateY = bottom;
    } else {
        box.f.y = bounds.getHeight() / 2;
        box.i.y = -box.f.y;
        self->mTranslateY = (bounds.i.y + bounds.f.y) / 2;
    }

    f32 offsetX = box.i.x - self->mBounds.i.x;
    f32 offsetY = box.i.y - self->mBounds.i.y;
    for (J2DPane* child = fn_800965F8(self); child != 0; child = fn_80096630(child)) {
        child->mTranslateX += offsetX;
        child->mTranslateY += offsetY;
        if (0.0f != offsetX || 0.0f != offsetY) {
            child->calcMtx();
        }
    }

    self->mBounds = box;
    J2DPane* parent = fn_80096668(self);
    if (parent != 0) {
        self->mTranslateX += parent->mBounds.i.x;
        self->mTranslateY += parent->mBounds.i.y;
    }
    self->calcMtx();
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" {
extern TBox2 lbl_80536C40; /* J2DPane::static_mBounds */

void fn_80095BCC(J2DPane* self, const TBox2& bounds); /* J2DPane::place */
J2DPane* fn_80096668(J2DPane* self);                  /* J2DPane::getParentPane */
}

/* J2DPane::move */
extern "C" void fn_80095E14(J2DPane* self, f32 x, f32 y) {
    f32 width = self->mBounds.getWidth();
    f32 height = self->mBounds.getHeight();
    fn_80095BCC(self, TBox2(x, y, x + width, y + height));
}

/* J2DPane::add */
extern "C" void fn_80095E68(J2DPane* self, f32 x, f32 y) {
    self->mTranslateX += x;
    self->mTranslateY += y;
    self->calcMtx();
}

extern "C" void fn_80095BCC(J2DPane* self, const TBox2& bounds); /* J2DPane::place */
extern "C" void fn_80095EAC(J2DPane* self, f32 width, f32 height) {
    TBox2 box(self->mBounds);
    box.addPos(self->mTranslateX, self->mTranslateY);
    J2DPane* parent = fn_80096668(self);
    if (parent != 0) {
        box.addPos(-parent->mBounds.i.x, -parent->mBounds.i.y);
    }
    box.f.x = box.i.x + width;
    box.f.y = box.i.y + height;
    fn_80095BCC(self, box);
}

/* J2DPane::getBounds */
extern "C" TBox2* fn_80095FB4(J2DPane* self) {
    lbl_80536C40 = self->mBounds;
    lbl_80536C40.addPos(self->mTranslateX, self->mTranslateY);
    J2DPane* parent = fn_80096668(self);
    if (parent != 0) {
        lbl_80536C40.addPos(-parent->mBounds.i.x, -parent->mBounds.i.y);
    }
    return &lbl_80536C40;
}
#pragma cplusplus reset

#pragma cplusplus on
/* J2DPane::rotate */
extern "C" void fn_80096094(J2DPane* self, f32 offsetX, f32 offsetY, J2DRotateAxis axis, f32 angle) {
    self->mRotateOffsetX = offsetX;
    self->mRotateOffsetY = offsetY;
    self->mRotateAxis = axis;
    fn_800960C4(self, angle);
}

/* J2DPane::rotate */
extern "C" void fn_800960C4(J2DPane* self, f32 angle) {
    if (self->mRotateAxis == ROTATE_X) {
        self->mRotateX = angle;
    } else if (self->mRotateAxis == ROTATE_Y) {
        self->mRotateY = angle;
    } else {
        self->mRotateZ = angle;
    }
    self->calcMtx();
}

/* J2DPane::getRotate */
extern "C" f32 fn_8009611C(const J2DPane* self) {
    if (self->mRotateAxis == ROTATE_X) {
        return self->mRotateX;
    } else if (self->mRotateAxis == ROTATE_Y) {
        return self->mRotateY;
    } else {
        return self->mRotateZ;
    }
}
#pragma cplusplus reset

#pragma cplusplus on
/* J2DPane::clip */
extern "C" void fn_8009614C(J2DPane* self, const TBox2& bounds) {
    TBox2 box(bounds);

    box.addPos(self->mGlobalBounds.i.x, self->mGlobalBounds.i.y);
    self->mClipRect.intersect(box);
}
#pragma cplusplus reset

#pragma cplusplus on
/* J2DPane::search */
extern "C" J2DPane* fn_800961C8(J2DPane* self, u64 tag) {
    if (tag == self->mInfoTag) {
        return self;
    }
    for (JSUPaneTreeIterator iter(self->mPaneTree.getFirstChild()); iter != self->mPaneTree.getEndChild(); ++iter) {
        J2DPane* pane = iter->search(tag);
        if (pane != 0) {
            return pane;
        }
    }
    return 0;
}

/* J2DPane::searchUserInfo */
extern "C" J2DPane* fn_80096278(J2DPane* self, u64 tag) {
    if (tag == self->mUserInfoTag) {
        return self;
    }
    for (JSUPaneTreeIterator iter(self->mPaneTree.getFirstChild()); iter != self->mPaneTree.getEndChild(); ++iter) {
        J2DPane* pane = iter->searchUserInfo(tag);
        if (pane != 0) {
            return pane;
        }
    }
    return 0;
}

/* J2DPane::isUsed(const ResTIMG*) */
extern "C" bool fn_80096328(J2DPane* self, const ResTIMG* img) {
    for (JSUPaneTreeIterator iter(self->mPaneTree.getFirstChild()); iter != self->mPaneTree.getEndChild(); ++iter) {
        if (iter->isUsed(img)) {
            return true;
        }
    }
    return false;
}

/* J2DPane::isUsed(const ResFONT*) */
extern "C" bool fn_800963B0(J2DPane* self, const ResFONT* font) {
    for (JSUPaneTreeIterator iter(self->mPaneTree.getFirstChild()); iter != self->mPaneTree.getEndChild(); ++iter) {
        if (iter->isUsed(font)) {
            return true;
        }
    }
    return false;
}

#pragma cplusplus on
extern "C" {
void fn_800468F8(const Mtx a, const Mtx b, Mtx ab);             /* PSMTXConcat */
void fn_80046ABC(Mtx m, char axis, f32 rad);                    /* PSMTXRotRad */
void fn_80046CFC(Mtx m, f32 x, f32 y, f32 z);                   /* PSMTXTrans */
void fn_80046D30(const Mtx src, Mtx dst, f32 x, f32 y, f32 z);  /* PSMTXTransApply */
void fn_80046DA4(const Mtx src, Mtx dst, f32 x, f32 y, f32 z);  /* PSMTXScaleApply */
}

/* J2DPane::makeMatrix(f32, f32, f32, f32) */
extern "C" void fn_80096438(J2DPane* self, f32 x, f32 y, f32 offsetX, f32 offsetY) {
    f32 rotateX = self->mRotateOffsetX - offsetX;
    f32 rotateY = self->mRotateOffsetY - offsetY;
    Mtx rotMtxX;
    Mtx rotMtxY;
    Mtx rotMtxZ;
    Mtx rotMtx;
    Mtx transMtx;
    Mtx mtx;

    fn_80046CFC(transMtx, -rotateX, -rotateY, 0.0f);
    fn_80046ABC(rotMtxX, 'x', MTXDegToRad(self->mRotateX));
    fn_80046ABC(rotMtxY, 'y', MTXDegToRad(self->mRotateY));
    fn_80046ABC(rotMtxZ, 'z', MTXDegToRad(-self->mRotateZ));
    fn_800468F8(rotMtxZ, rotMtxX, mtx);
    fn_800468F8(rotMtxY, mtx, rotMtx);
    fn_80046DA4(transMtx, self->mPositionMtx, self->mScaleX, self->mScaleY, 1.0f);
    fn_800468F8(rotMtx, self->mPositionMtx, mtx);
    fn_80046D30(mtx, self->mPositionMtx, x + rotateX, y + rotateY, 0.0f);
}
#pragma cplusplus reset

extern "C" void fn_80096578(J2DPane* self, GXCullMode cullMode) {
    self->mCullMode = cullMode;
    for (JSUPaneTreeIterator iter(self->mPaneTree.getFirstChild()); iter != self->mPaneTree.getEndChild(); ++iter) {
        iter->setCullBack(cullMode);
    }
}
#pragma cplusplus reset

void fn_800965F0(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0xB2) = arg1;
}

#pragma cplusplus on
extern "C" J2DPane* fn_800965F8(J2DPane* self) {
    if (self->mPaneTree.getFirstChild() == 0) {
        return 0;
    }
    return self->mPaneTree.getFirstChild()->getObject();
}

#pragma cplusplus on
extern "C" J2DPane* fn_80096630(J2DPane* self) {
    if (self->mPaneTree.getNextChild() == 0) {
        return 0;
    }
    return self->mPaneTree.getNextChild()->getObject();
}

#pragma cplusplus on
extern "C" J2DPane* fn_80096668(J2DPane* self) {
    if (self->mPaneTree.getParent() == 0) {
        return 0;
    }
    return self->mPaneTree.getParent()->getObject();
}

extern "C" void fn_80096684(J2DPane* self, J2DPane* parent, JSURandomInputStream* stream) {
    J2DScrnBlockPaneParameter info;

    stream->getPosition();
    fn_80086AF8(stream, &info, sizeof(info));
    self->unk_0x04 = info.unk_0x0A;
    self->mVisible = info.mVisible != 0;
    self->mInfoTag = info.mInfoTag;
    self->mUserInfoTag = info.mUserInfoTag;
    self->mScaleX = info.mScaleX;
    self->mScaleY = info.mScaleY;
    self->mRotateX = info.mRotateX;
    self->mRotateY = info.mRotateY;
    self->mRotateZ = info.mRotateZ;
    self->mTranslateX = info.mTranslateX;
    self->mTranslateY = info.mTranslateY;
    self->mRotateAxis = ROTATE_Z;

    if (info.mBasePosition % 3 == 0) {
        self->mRotateOffsetX = 0.0f;
    } else if (info.mBasePosition % 3 == 1) {
        self->mRotateOffsetX = info.mWidth / 2;
    } else {
        self->mRotateOffsetX = info.mWidth;
    }

    if (info.mBasePosition / 3 == 0) {
        self->mRotateOffsetY = 0.0f;
    } else if (info.mBasePosition / 3 == 1) {
        self->mRotateOffsetY = info.mHeight / 2;
    } else {
        self->mRotateOffsetY = info.mHeight;
    }

    self->mBounds.set(-self->mRotateOffsetX, -self->mRotateOffsetY, info.mWidth - self->mRotateOffsetX,
                      info.mHeight - self->mRotateOffsetY);
    self->mBasePosition = info.mBasePosition;
    self->mAlpha = 255;
    self->mIsInfluencedAlpha = FALSE;
    if (parent != 0) {
        parent->mPaneTree.appendChild(&self->mPaneTree);
    }
    self->mCullMode = GX_CULL_NONE;
    self->mColorAlpha = 255;
    self->mConnected = FALSE;
    self->calcMtx();
}

/* J2DCast_F32_TO_S16: to fixed point with fracBits fractional bits, clamped */
extern "C" s16 fn_80096890(f32 value, u8 fracBits) {
    if (fracBits >= 15) {
        return 0;
    }
    f32 magnitude = value;
    if (value < 0.0f) {
        magnitude = -value;
    }
    s32 fixed = magnitude * (1 << fracBits);
    if (fixed >= 0x8000) {
        if (value < 0.0f) {
            return -0x8000;
        }
        return 0x7FFF;
    }
    if (value < 0.0f) {
        return ~fixed + 1;
    }
    return fixed;
}

#pragma cplusplus on
extern "C" void* fn_80096948(J2DPane* self, JSURandomInputStream* stream, u32 resType, JKRArchive* archive) {
    JUTResReference resRef;
    void* resource;

    if (archive == 0) {
        if (lbl_8053A9B0 == 0) {
            resource = fn_8009209C(&resRef, stream, resType, 0);
        } else {
            s32 position = stream->getPosition();
            resource = fn_8009209C(&resRef, stream, resType, 0);
            if (resource == 0) {
                fn_80086D7C(stream, position, 0);
                resource = fn_800A6938(lbl_8053A9B0, stream);
            }
        }
    } else {
        s32 position = stream->getPosition();
        resource = fn_8009209C(&resRef, stream, resType, archive);
        if (resource == 0) {
            fn_80086D7C(stream, position, 0);
            resource = fn_8009209C(&resRef, stream, resType, 0);
        }
        if (resource == 0 && lbl_8053A9B0 != 0) {
            fn_80086D7C(stream, position, 0);
            resource = fn_800A6938(lbl_8053A9B0, stream);
        }
    }
    return resource;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80096A94(J2DPane* self, J2DAnmBase* anm) {
    if (anm != 0) {
        switch (anm->getKind()) {
            case J2D_ANM_KIND_TRANSFORM:
                self->setAnimation((J2DAnmTransform*)anm);
                break;
            case J2D_ANM_KIND_COLOR:
                self->setAnimation((J2DAnmColor*)anm);
                break;
            case J2D_ANM_KIND_VTX_COLOR:
                self->setAnimation((J2DAnmVtxColor*)anm);
                break;
            case J2D_ANM_KIND_TEXTURE_SRT:
                self->setAnimation((J2DAnmTextureSRTKey*)anm);
                break;
            case J2D_ANM_KIND_TEX_PATTERN:
                self->setAnimation((J2DAnmTexPattern*)anm);
                break;
            case J2D_ANM_KIND_VISIBILITY:
                self->setAnimation((J2DAnmVisibilityFull*)anm);
                break;
            case J2D_ANM_KIND_TEV_REG:
                self->setAnimation((J2DAnmTevRegKey*)anm);
                break;
        }
    }
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

void fn_80096B64(void) {

}

void fn_80096B68(void) {

}

void fn_80096B6C(void) {

}

void fn_80096B70(void) {

}

void fn_80096B74(void) {

}

void fn_80096B78(void) {

}

void fn_80096B7C(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0xF8) = arg1;
}

#pragma cplusplus on
extern "C" void fn_80096B84(J2DPane* self) {
    if (self->mTransform != 0) {
        self->animationTransform(self->mTransform);
    }
}

#pragma cplusplus on
extern "C" void fn_80096BBC(J2DPane* self) {
    self->setAnimation((J2DAnmTransform*)0);
    for (JSUPaneTreeIterator iter(self->mPaneTree.getFirstChild()); iter != self->mPaneTree.getEndChild(); ++iter) {
        iter->clearAnmTransform();
    }
}

#pragma cplusplus on
extern "C" const J2DAnmTransform* fn_80096C38(J2DPane* self, const J2DAnmTransform* transform) {
    const J2DAnmTransform* anm = transform;

    if (self->mTransform != 0) {
        anm = self->mTransform;
    }
    for (JSUPaneTreeIterator iter(self->mPaneTree.getFirstChild()); iter != self->mPaneTree.getEndChild(); ++iter) {
        iter->animationTransform(anm);
    }
    fn_80096EE0(self, anm);
    return anm;
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80096CD8(J2DPane* self, J2DAnmVisibilityFull* anm) {
    self->setVisibileAnimation(anm);
    for (JSUPaneTreeIterator iter(self->mPaneTree.getFirstChild()); iter != self->mPaneTree.getEndChild(); ++iter) {
        iter->setAnimationVF(anm);
    }
}

#pragma cplusplus on
extern "C" void fn_80096D60(J2DPane* self, J2DAnmVisibilityFull* anm) {
    self->setAnimation(anm);
}

#pragma cplusplus on
extern "C" void fn_80096D8C(J2DPane* self, J2DAnmVtxColor* anm) {
    self->setVtxColorAnimation(anm);
    for (JSUPaneTreeIterator iter(self->mPaneTree.getFirstChild()); iter != self->mPaneTree.getEndChild(); ++iter) {
        iter->setAnimationVC(anm);
    }
}

#pragma cplusplus on
extern "C" void fn_80096E14(J2DPane* self, J2DAnmVtxColor* anm) {
    self->setAnimation(anm);
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
extern "C" const J2DAnmTransform* fn_80096E40(J2DPane* self, const J2DAnmTransform* transform) {
    const J2DAnmTransform* anm = transform;

    if (self->mTransform != 0) {
        anm = self->mTransform;
    }
    for (JSUPaneTreeIterator iter(self->mPaneTree.getFirstChild()); iter != self->mPaneTree.getEndChild(); ++iter) {
        iter->animationPane(anm);
    }
    fn_80096EE0(self, anm);
    return anm;
}

extern "C" void fn_80096EE0(J2DPane* self, const J2DAnmTransform* transform) {
    if (self->unk_0x04 != 0xFFFF && transform != 0) {
        J3DTransformInfo info;
        transform->getTransform(self->unk_0x04, &info);
        self->mScaleX = info.mScaleX;
        self->mScaleY = info.mScaleZ;
        self->mRotateX = 360.0f * (u16)info.mRotationX / 65535.0f;
        self->mRotateY = 360.0f * (u16)info.mRotationZ / 65535.0f;
        self->mRotateZ = 360.0f * (u16)info.mRotationY / 65535.0f;
        self->mTranslateX = info.mTranslateX;
        self->mTranslateY = info.mTranslateZ;
        self->calcMtx();
    }
}

#pragma cplusplus reset

void fn_80096FE8(void) {

}

s32 fn_80096FEC(void) {
    return 0x10;
}

#pragma cplusplus on
extern "C" void fn_80096FF4(J2DPane* self, u8 cullBack) {
    GXCullMode mode = GX_CULL_NONE;
    if (cullBack) {
        mode = GX_CULL_BACK;
    }
    self->setCullBack(mode);
}
#pragma cplusplus reset

#pragma cplusplus on
/* J2DPane::setConnectParent */
extern "C" s32 fn_80097030(J2DPane* self) {
    self->mConnected = FALSE;
    return FALSE;
}
#pragma cplusplus reset

void fn_80097040(void) {

}

void fn_80097044(void) {

}

