#ifndef _FCFONT_H_
#define _FCFONT_H_

#include <stdint.h>
#include <tchar.h>

typedef enum _FcFont_Errors_e {
	FCFONT_ERROR_NOERROR,
#ifdef _FCLIBS_ERROR_FONT
	FCLIBS_ERROR_FONT = _FCLIBS_ERROR_FONT,
#endif
	FCFONT_ERROR_WINAPI,
	FCFONT_ERROR_FCFILE,
	FCFONT_ERROR_FCIMAGE,
	FCFONT_ERROR_NOTTRUETYPE,
	FCFONT_ERROR_TABLEOUTOFMEMORY,
	FCFONT_ERROR_MALLOCOUTOFMEMORY,
	FCFONT_ERROR_TABLECHECKSUM,
	FCFONT_ERROR_TABLENOTFOUND,
	FCFONT_ERROR_FUNCTIONPARAMETER,
	FCFONT_ERROR_FcFont_GetSystemFonts_malloc
} FcErrors_e;

typedef enum _FcFont_Type_e {
	FCFONT_TYPE_NONE,
	FCFONT_TYPE_TrueType,
	FCFONT_TYPE_OpenType
} FcFont_Type_e;

typedef size_t FcError_t;
typedef size_t FcFont_Type_t;


#define FCFONTDEF static inline

typedef struct _FcFont_TrueType_Metrics_t {
	uint32_t mID;
	int32_t mX;
	int32_t mY;
	int32_t mAdvanceWidth;
	int32_t mLineHeight;
	int32_t mLeftSideBearing;
	int32_t mRightSideBearing;
	int32_t mAscenderScale;
	int32_t mDescenderScale;
}FcFont_TrueType_Metrics_t;

typedef union _FcFont_Metrics_u {
	FcFont_TrueType_Metrics_t mMetricsTrueType;
}FcFont_Metrics_u;

typedef struct FcFont_TrueType_systemFonts_t {
	size_t mNumberFonts;
	struct {
		_TCHAR* name;
		_TCHAR* data;
	} mFont[1];
} FcFont_TrueType_systemFonts_t;


typedef union _FcFont_type_u {
	struct _FcFont_TrueType_t* mTrueType;
} FcFont_Type_u;

typedef struct _FcFont_t {
	FcFont_Type_t mType;
	FcFont_Type_u mFontData;
} FcFont_t;

typedef struct _FcFont_Metrics_t {
	int32_t mX;
	int32_t mY;
	int32_t mAdvanceWidth;
	int32_t mLineHeight;
	int32_t mLeftSideBearing;
	int32_t mRightSideBearing;
	int32_t mAscenderScale;
	int32_t mDescenderScale;
}FcFont_Metrics_t;

typedef struct _FcImage_FcFont_RGBA_t {
	size_t    mWidth;
	size_t    mHeight;
	uint8_t   mData[1][4];
} FcImage_FcFont_RGBA_t;

typedef struct FcFont_Atlas_Config_t {
	uint32_t mWidth;
	uint32_t mHeight;
	uint32_t mPixelSize;
	uint32_t mSpread;
	bool     mIsSDF;
} FcFont_Atlas_Config_t;

typedef struct FcFont_Atlas_Glyph_t {
	uint32_t mGlyphID;
	uint32_t mUnicode;
	uint32_t mX;
	uint32_t mY;
	uint32_t mWidth;
	uint32_t mHeight;
	int32_t  mOffsetX;
	int32_t  mOffsetY;
	int32_t  mAdvanceWidth;
} FcFont_Atlas_Glyph_t;

typedef struct FcFont_Atlas_t {
	FcFont_Atlas_Config_t		mConfig;
	FcImage_FcFont_RGBA_t*		mImage;
	FcFont_Atlas_Glyph_t*		mGlyphs;
	uint32_t					mGlyphCount;
	uint8_t						mData[1];   
} FcFont_Atlas_t;


FCFONTDEF FcError_t FcFont_Atlas_getFontAtlas(FcFont_Atlas_t** ppAtlas, FcFont_t* pFont, size_t mHeightFont, uint32_t SDF_Spread, _TCHAR* pUnicode, size_t lengthUnicode);

FCFONTDEF FcError_t FcFont_Atlas_test();
FCFONTDEF void FcFont_Atlas_Free(FcFont_Atlas_t** ppAtlas);
FCFONTDEF FcImage_FcFont_RGBA_t*		FcFont_Atlas_getImage(const FcFont_Atlas_t* pAtlas);
FCFONTDEF const FcFont_Atlas_Glyph_t*	FcFont_Atlas_FindGlyphByID(const FcFont_Atlas_t* pAtlas, uint32_t glyphID);
FCFONTDEF const FcFont_Atlas_Glyph_t*	FcFont_Atlas_FindGlyphByUnicode(const FcFont_Atlas_t* pAtlas, uint32_t unicode);

FCFONTDEF FcError_t FcFont_Atlas_SaveBMP(const FcImage_FcFont_RGBA_t* pImage, const _TCHAR* pFileName);

FCFONTDEF FcError_t FcFont(FcFont_t* pFont, const _TCHAR* pNameFont);
FCFONTDEF size_t FcFont_getNumberGlyph(FcFont_t* pFont);
FCFONTDEF void FcFont_free(FcFont_t* pFont);
FCFONTDEF uint32_t FcFont_selectGlyph(const FcFont_t* pFont, uint32_t unicode);
FCFONTDEF int32_t  FcFont_getAdvanceWidth(const FcFont_t* pFont, uint32_t heightFont, uint32_t id, uint32_t glyphID);
FCFONTDEF FcError_t FcFont_GetSystemFonts_malloc(FcFont_TrueType_systemFonts_t** resultFontFiles);
FCFONTDEF FcError_t FcFont_GetSystemFontFile_malloc(const _TCHAR* faceName, _TCHAR** resultFontFile);

FCFONTDEF void FcFont_GetSystemFontFile_free(TCHAR* resultFontFile) { free(resultFontFile); }
FCFONTDEF void FcFont_GetSystemFonts_free(FcFont_TrueType_systemFonts_t** resultFontsFile) { if (resultFontsFile) { if (*resultFontsFile) { free(*resultFontsFile); *resultFontsFile = NULL; } } }
FCFONTDEF FcError_t FcFont_getMetrics(const FcFont_t* pFont, FcFont_Metrics_t* pMetrics, uint32_t startX, uint32_t startY, uint32_t pixels, uint32_t id);

#include <string.h>
#include <float.h>

#if defined(_WIN32) || defined(_WIN64)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#else
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>
#endif

#ifdef _MSC_VER
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <sal.h>
#ifdef _WIN32

#ifndef UNICODE
#define UNICODE
#endif
#include <tchar.h>
#endif
#endif

#ifndef _MSC_VER
#ifdef _WIN32

#ifndef UNICODE
#define UNICODE
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <Windows.h>
#include <tchar.h>

#endif

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

#define _In_z_
#define _In_
#define _Inout_
#define _Out_
#define _Pre_maybenull_
#define _Post_invalid_
#define _Ret_maybenull_
#define _In_reads_bytes_(length)
#endif


#define FCFONTSAFECALL(Error, Function, Error_Code) \
    do { \
        if (!(Function)) { \
            Error = (Error_Code); \
            goto gError; \
        } \
    } while(0)

#define FCFONTSAFECALLF(mError, Function) \
    do { \
        mError = (Function); \
        if (mError) { \
            goto gError; \
        } \
    } while(0)

#define FCFONTSAFECALLFE(mError, returnValue, Function, Error_Code) \
    do { \
        if (!((returnValue) = (Function))) { \
            mError = (Error_Code); \
            goto gError; \
        } \
    } while(0)

#define _USE_MATH_DEFINES
#include <math.h>

#ifndef max
#define max(x, y) (((x) < (y)) ? (y) : (x))
#endif

#ifndef min
#define min(x, y) (((x) > (y)) ? (y) : (x))
#endif

#define FCFONT_ALIGN16(mSize) ((mSize) == 0 ? 0u : (((uintptr_t)(mSize) + 15u) & ~((uintptr_t)15u)))
#define FCFONT_ALIGN64(mSize) ((mSize) == 0 ? 0u : (((uintptr_t)(mSize) + 63u) & ~((uintptr_t)63u)))

FCFONTDEF uint8_t* FcFont_Align16(const uint8_t * ptr) {
	return (uint8_t*)(((uintptr_t)ptr + 15) & ~(uintptr_t)15);
}

FCFONTDEF uint8_t* FcFont_Align64(const uint8_t * ptr) {
	return (uint8_t*)(((uintptr_t)ptr + 63) & ~(uintptr_t)63);
}

FCFONTDEF size_t FcFont_CeilPow2(size_t x) {
	if (x <= 1) return 1;
#if defined(__GNUC__) || defined(__clang__)
	int leadingZeros = __builtin_clzll((unsigned long long)x - 1);
	size_t result = (size_t)1 << (sizeof(size_t) * 8 - leadingZeros);
	return result;
#else
	size_t result = 1;
	while (result < x) {
		result <<= 1;
	}
	return result;
#endif
}


#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
#include <stdalign.h>
#ifndef ALIGNED
#define ALIGNED(value, str, x) alignas(value) str x
#endif
#ifndef ALIGNED8
#define ALIGNED8(str, x)       alignas(8) str x
#endif
#ifndef ALIGNED16
#define ALIGNED16(str, x)      alignas(16) str x
#endif
#ifndef ALIGNED32
#define ALIGNED32(str, x)      alignas(32) str x
#endif
#ifndef ALIGNED64
#define ALIGNED64(str, x)      alignas(64) str x
#endif
#elif defined(__GNUC__) || defined(__clang__)
#ifndef ALIGNED
#define ALIGNED(value, str, x) str x __attribute__ ((aligned(value)))
#endif
#ifndef ALIGNED8
#define ALIGNED8(str, x)       str x __attribute__ ((aligned(8)))
#endif
#ifndef ALIGNED16
#define ALIGNED16(str, x)      str x __attribute__ ((aligned(16)))
#endif
#ifndef ALIGNED32
#define ALIGNED32(str, x)      str x __attribute__ ((aligned(32)))
#endif
#ifndef ALIGNED64
#define ALIGNED64(str, x)      str x __attribute__ ((aligned(64)))
#endif
#elif defined(_MSC_VER)
#ifndef ALIGNED
#define ALIGNED(value, str, x) __declspec(align(value)) str x
#endif
#ifndef ALIGNED8
#define ALIGNED8(str, x)       __declspec(align(8)) str x
#endif
#ifndef ALIGNED16
#define ALIGNED16(str, x)      __declspec(align(16)) str x
#endif
#ifndef ALIGNED32
#define ALIGNED32(str, x)      __declspec(align(32)) str x
#endif
#ifndef ALIGNED64
#define ALIGNED64(str, x)      __declspec(align(64)) str x
#endif
#else
#define ALIGNED(value, str, x) str x
#define ALIGNED8(str, x)       str x
#define ALIGNED16(str, x)      str x
#define ALIGNED32(str, x)      str x
#define ALIGNED64(str, x)      str x
#endif

typedef struct _FcFont_TrueType_GLYF_size_t {
	uint16_t numberGlyph;
	uint32_t flags;
	uint32_t mSize;
	uint32_t instructions;
	uint32_t endCounter;
	uint32_t parameters;
	uint32_t glyphIndex;
	uint32_t onCurve; 
} FcFont_TrueType_GLYF_size_t;

typedef struct _FcFont_TrueType_Size_t {
	uint32_t mSize;
	FcFont_TrueType_GLYF_size_t glyf;
	uint32_t head;
	uint32_t hhea;
	uint32_t hmtx;
	uint32_t cmap;
	uint32_t maxp;
} FcFont_TrueType_Size_t;

#define TrueTypeLocaFormat16 0
#define TrueTypeLocaFormat32 1

#pragma pack(push, 1)
typedef union _FcFont_TrueType_LOCA_t {
	uint16_t glyphOffsets16[2];
	uint32_t glyphOffsets32[1];
} FcFont_TrueType_LOCA_t;
#pragma pack(pop)

typedef ALIGNED(4, struct, _FcFont_TrueType_MAXP_t {
	uint32_t version;
	uint16_t numGlyphs;
	uint16_t maxPoints;
	uint16_t maxContours;
	uint16_t maxCompositePoints;
	uint16_t maxCompositeContours;
	uint16_t maxZones;
	uint16_t maxTwilightPoints;
	uint16_t maxStorage;
	uint16_t maxFunctionDefs;
	uint16_t maxInstructionDefs;
	uint16_t maxStackElements;
	uint16_t maxSizeOfInstructions;
	uint16_t maxComponentElements;
	uint16_t maxComponentDepth;
} FcFont_TrueType_MAXP_t);

#pragma pack(push, 1)
typedef struct FcFont_TrueType_MAXP_table_t {
	uint32_t version;               /* 0x00010000 для TrueType (1.0) или 0x00005000 для CFF (0.5) */
	uint16_t numGlyphs;             /* Общее количество глифов в шрифте */
	uint16_t maxPoints;             /* Максимальное количество точек в простом глифе */
	uint16_t maxContours;           /* Максимальное количество контуров в простом глифе */
	uint16_t maxCompositePoints;    /* Максимальное количество точек в составном глифе */
	uint16_t maxCompositeContours;  /* Максимальное количество контуров в составном глифе */
	uint16_t maxZones;              /* Максимальное количество зон хинтинга (1 — если нет twilight, 2 — если есть) */
	uint16_t maxTwilightPoints;     /* Максимальное количество точек в сумеречной зоне (Twilight Zone) */
	uint16_t maxStorage;            /* Максимальное количество ячеек памяти Storage Area */
	uint16_t maxFunctionDefs;       /* Максимальное количество определений функций (FDEF) */
	uint16_t maxInstructionDefs;    /* Максимальное количество определений инструкций (IDEF) */
	uint16_t maxStackElements;      /* Максимальная глубина стека инструкций */
	uint16_t maxSizeOfInstructions; /* Максимальный размер бинарных инструкций хинтинга для любого глифа */
	uint16_t maxComponentElements;  /* Максимальное количество компонентов на верхнем уровне составного глифа */
	uint16_t maxComponentDepth;     /* Максимальный уровень вложенности составных глифов (1 — базовый) */
} FcFont_TrueType_MAXP_table_t;
#pragma pack(pop)


struct hMetrics_t {
	uint16_t advanceWidth;
	int16_t leftSideBearing;
};

typedef struct FcFont_TrueType_HMTX_table_t {
	struct hMetrics_t hMetrics[1];
	uint16_t leftSideBearing[1];
} FcFont_TrueType_HMTX_table_t;

typedef struct FcFont_TrueType_HHEA_table_t {
	uint16_t majorVersion;
	uint16_t minorVersion;
	int16_t ascender;
	int16_t descender;
	int16_t lineGap;
	uint16_t advanceWidthMax;
	int16_t minLeftSideBearing;
	int16_t minRightSideBearing;
	int16_t xMaxExtent;
	int16_t caretSlopeRise;
	int16_t caretSlopeRun;
	int16_t caretOffset;
	int16_t reserved[4];
	int16_t metricDataFormat;
	uint16_t numOfLongHorMetrics;
} FcFont_TrueType_HHEA_table_t;

typedef struct _FcFont_TrueType_HEAD_table_t {
	uint32_t version;
	uint32_t font_revision;
	uint32_t checksum_adjustment;
	uint32_t magic_number;
	uint16_t flags;
	uint16_t units_per_em;
	int32_t created[2];
	int32_t modified[2];
	int16_t x_min;
	int16_t y_min;
	int16_t x_max;
	int16_t y_max;
	uint16_t mac_style;
	uint16_t lowest_rec_ppem;
	int16_t font_direction_hint;
	int16_t locFormat;
	int16_t glyph_data_format;
	int16_t mReserved;
} FcFont_TrueType_HEAD_table_t;

#pragma pack(push, 1)
struct FcFont_TrueType_CMAP_offset_table_t {
	uint16_t platformId;
	uint16_t platformSpecificationId;
	uint32_t offset;
};

typedef struct FcFont_TrueType_CMAP_table_t {
	uint16_t                                   version;
	uint16_t                                   numberSubtables;
	struct FcFont_TrueType_CMAP_offset_table_t subtables[1];
} FcFont_TrueType_CMAP_table_t;
#pragma pack(pop)

typedef struct FcFont_TrueType_Tables_t {
	const FcFont_TrueType_LOCA_t* loca;
	const FcFont_TrueType_MAXP_table_t* maxp;
	const FcFont_TrueType_HMTX_table_t* hmtx;
	const FcFont_TrueType_HHEA_table_t* hhea;
	const FcFont_TrueType_HEAD_table_t* head;
	const FcFont_TrueType_CMAP_table_t* cmap;
	uint8_t* glyf;
	uint32_t head_length;
	uint32_t hhea_length;
	uint32_t maxp_length;
	uint32_t hmtx_length;
	uint32_t cmap_length;
	uint32_t loca_length;
	uint32_t glyf_length;
	uint32_t reserved_align;
} FcFont_TrueType_Tables_t;


typedef ALIGNED64(struct, _FcFont_TrueType_HEAD_t {
	uint32_t version;
	uint32_t font_revision;
	uint32_t checksum_adjustment;
	uint32_t magic_number;
	int64_t created;
	int64_t modified;
	uint16_t flags;
	uint16_t units_per_em;
	int16_t x_min;
	int16_t y_min;
	int16_t x_max;
	int16_t y_max;
	uint16_t mac_style;
	uint16_t lowest_rec_ppem;
	int16_t font_direction_hint;
	int16_t locFormat;
	int16_t glyph_data_format;
	int16_t mReserved[5];
} FcFont_TrueType_HEAD_t);

typedef ALIGNED32(struct, _FcFont_TrueType_HHEA_t {
	uint16_t majorVersion;
	uint16_t minorVersion;
	int16_t ascender;
	int16_t descender;
	int16_t lineGap;
	uint16_t advanceWidthMax;
	int16_t minLeftSideBearing;
	int16_t minRightSideBearing;
	int16_t xMaxExtent;
	int16_t caretSlopeRise;
	int16_t caretSlopeRun;
	int16_t caretOffset;
	int16_t reserved[2];
	int16_t metricDataFormat;
	uint16_t numOfLongHorMetrics;
} FcFont_TrueType_HHEA_t);

typedef ALIGNED64(struct, FcFont_TrueType_HMTX_t {
	struct hMetrics_t* hMetrics;
	int16_t* leftSideBearing;
} FcFont_TrueType_HMTX_t);


#define FCFONT_GLYPH_NOT_FOUND 0xFFFFFFFFu 

enum FcFont_TrueType_CMAP_platform_e {
	Unicode,
	Macintosh,
	Microsoft = 3
};
enum FcFont_TrueType_CMAP_UnicodeEncodingPlatform_e {
	Unicode_1_0,
	Unicode_1_1,
	Unicode_ISO_IEC_10646,
	Unicode_2_0_BMP,
	Unicode_2_0_Full,
	Unicode_Variation_Sequences,
	Unicode_Full_Repertoire
};
enum FcFont_TrueType_CMAP_MicrosoftEncodingPlatform_e {
	Microsoft_Symbol,
	Microsoft_Unicode_BMP,
	Microsoft_ShiftJIS,
	Microsoft_PRC,
	Microsoft_BigFive,
	Microsoft_Wansung,
	Microsoft_Johab,
	Microsoft_Unicode_full_repertoire = 10
};

struct FcFont_TrueType_CMAP0_t {
	uint8_t glyphIdArray[256];
};
struct FcFont_TrueType_CMAP4_subheader_t {
	uint16_t endCode, startCode, idRangeOffset;
	int16_t idDelta;
};

struct FcFont_TrueType_CMAP4_t {
	uint16_t segCountX2;
	uint16_t searchRange;
	uint16_t entrySelector;
	uint16_t rangeShift;
	const uint16_t* glyphId;
	size_t glyphIdCount;
	struct FcFont_TrueType_CMAP4_subheader_t code[1];
};

struct FcFont_TrueType_CMAP12_group_t {
	uint32_t startCharCode;
	uint32_t endCharCode;
	uint32_t startGlyphId;
};
struct FcFont_TrueType_CMAP12_t {
	uint16_t format;
	uint16_t reserved;
	uint32_t length;
	uint32_t language;
	uint32_t nGroups;
	struct FcFont_TrueType_CMAP12_group_t groups[1];
};
struct FcFont_TrueType_CMAP_subtable12_raw_t {
	uint16_t format;
	uint16_t reserved;
	uint32_t length;
	uint32_t language;
	uint32_t nGroups;
};
union FcFont_TrueType_CMAP_subtable_t {
	struct FcFont_TrueType_CMAP0_t* _0;
	struct FcFont_TrueType_CMAP4_t* _4;
	struct FcFont_TrueType_CMAP12_t* _12;
};
typedef struct FcFont_TrueType_CMAP_Data_t {
	uint16_t platformId;
	uint16_t platformSpecificationId;
	uint16_t format;
	uint16_t language;
	uint32_t offset;
	union FcFont_TrueType_CMAP_subtable_t cmap;
} FcFont_TrueType_CMAP_Data_t;

typedef ALIGNED64(struct, FcFont_TrueType_CMAP_t {

	uint16_t version;
	uint16_t numberSubtables;

	FcFont_TrueType_CMAP_Data_t subtables[1];
} FcFont_TrueType_CMAP_t);

struct FcFont_TrueType_CMAP_subtable4_t {
	uint16_t segCountX2;
	uint16_t searchRange;
	uint16_t entrySelector;
	uint16_t rangeShift;
	uint16_t endCode_startCode_idDelta_idRangeOffset_glyphIdArray[1];
};
struct FcFont_TrueType_CMAP_subtable_header_t {
	uint16_t format;
	uint16_t length;
	uint16_t language;
	union {
		struct FcFont_TrueType_CMAP0_t _0;
		struct FcFont_TrueType_CMAP_subtable4_t _4;
	} table;
};



#define GLYPH_FLAGS_ON_CURVE_POINT 0x01u
#define GLYPH_FLAGS_X_SHORT_VECTOR 0x02u
#define GLYPH_FLAGS_Y_SHORT_VECTOR 0x04u
#define GLYPH_FLAGS_REPEAT_FLAG 0x08u
#define GLYPH_FLAGS_X_IS_SAME_OR_POSITIVE_X_SHORT_VECTOR 0x10u
#define GLYPH_FLAGS_Y_IS_SAME_OR_POSITIVE_Y_SHORT_VECTOR 0x20u
#define GLYPH_FLAGS_OVERLAP_SIMPLE 0x40u
#define GLYPH_FLAGS_RESERVED 0x80u

#define GLYPH_COMPOSITE_ARG_1_AND_2_ARE_WORDS 0x0001u
#define GLYPH_COMPOSITE_ARGS_ARE_XY_VALUES 0x0002u
#define GLYPH_COMPOSITE_ROUND_XY_TO_GRID 0x0004u
#define GLYPH_COMPOSITE_WE_HAVE_A_SCALE 0x0008u
#define GLYPH_COMPOSITE_MORE_COMPONENTS 0x0020u
#define GLYPH_COMPOSITE_WE_HAVE_AN_X_AND_Y_SCALE 0x0040u
#define GLYPH_COMPOSITE_WE_HAVE_A_TWO_BY_TWO 0x0080u
#define GLYPH_COMPOSITE_WE_HAVE_INSTRUCTIONS 0x0100u
#define GLYPH_COMPOSITE_USE_MY_METRICS 0x0200u
#define GLYPH_COMPOSITE_OVERLAP_COMPOUND 0x0400u
#define GLYPH_COMPOSITE_SCALED_COMPONENT_OFFSET 0x0800u
#define GLYPH_COMPOSITE_UNSCALED_COMPONENT_OFFSET 0x1000u
#define GLYPH_COMPOSITE_RESERVED 0xE010u

#define GLYPH_COMPOSITE_VEC3                                                   \
(GLYPH_COMPOSITE_ARG_1_AND_2_ARE_WORDS | GLYPH_COMPOSITE_WE_HAVE_A_SCALE)
#define GLYPH_COMPOSITE_VEC4                                                   \
(GLYPH_COMPOSITE_ARG_1_AND_2_ARE_WORDS |                                     \
GLYPH_COMPOSITE_WE_HAVE_AN_X_AND_Y_SCALE)
#define GLYPH_COMPOSITE_VEC6                                                   \
(GLYPH_COMPOSITE_ARG_1_AND_2_ARE_WORDS | GLYPH_COMPOSITE_WE_HAVE_A_TWO_BY_TWO)

#define GLYPH_COMPOSITE_TRANSLATE16_SCALE_A                                    \
(GLYPH_COMPOSITE_ARGS_ARE_XY_VALUES | GLYPH_COMPOSITE_VEC3)
#define GLYPH_COMPOSITE_TRANSLATE16_SCALE_XY                                   \
(GLYPH_COMPOSITE_ARGS_ARE_XY_VALUES | GLYPH_COMPOSITE_VEC4)
#define GLYPH_COMPOSITE_TRANSLATE16_SCALE_XY01                                 \
(GLYPH_COMPOSITE_ARGS_ARE_XY_VALUES | GLYPH_COMPOSITE_VEC6)

typedef union FcFont_TrueType_GLYF_Parameters_t FcFont_TrueType_GLYF_Parameters_t;

typedef ALIGNED(4, struct, _FcFont_TrueType_GLYF_simple_parameters_t {
	int16_t x;
	int16_t y;
}FcFont_TrueType_GLYF_simple_parameters_t);

typedef ALIGNED(32, struct, _FcFont_TrueType_GLYF_composite_parameters_t {
	int32_t scale01;
	int32_t scale10;
	int32_t xscale;
	int32_t yscale;
	int32_t xtranslate;
	int32_t ytranslate;
	int32_t point1;
	int32_t point2;
} FcFont_TrueType_GLYF_composite_parameters_t);

typedef struct _FcFont_TrueType_Glyph_size_t {
	uint16_t numberGlyph;
	uint32_t flags;
	uint32_t mSize;
	uint32_t instructions;
	uint32_t endCounter;
	uint32_t parameters;
	uint32_t glyphIndex;
} FcFont_TrueType_Glyph_size_t;

typedef struct FcFont_TrueType_GLYF_simple_t {
	int16_t number_contours;
	int16_t x_min;
	int16_t y_min;
	int16_t x_max;
	int16_t y_max;
	uint16_t numberInstructions;
	uint16_t number_points;
	uint16_t* endContours;
	uint8_t* instructions;
	uint8_t* m_flags;
	uint8_t* on_curve; 
	FcFont_TrueType_GLYF_simple_parameters_t* parameters;
} FcFont_TrueType_GLYF_simple_t;

typedef struct FcFont_TrueType_GLYF_composite_t {
	int16_t number_contours;
	int16_t x_min;
	int16_t y_min;
	int16_t x_max;
	int16_t y_max;
	uint16_t numberInstructions;
	uint16_t composite_number;
	uint16_t* mGlyphIndex;
	uint8_t* instructions;
	FcFont_TrueType_GLYF_composite_parameters_t* parameters;
} FcFont_TrueType_GLYF_composite_t;

union FcFont_TrueType_GLYF_Parameters_t {
	struct FcFont_TrueType_GLYF_simple_t simple;
	struct FcFont_TrueType_GLYF_composite_t composite;
};
typedef ALIGNED64(struct, _FcFont_TrueType_GLYF_t {
	uint16_t number_glyph;
	union FcFont_TrueType_GLYF_Parameters_t ptr_glyph[1];
} FcFont_TrueType_GLYF_t);



#define FCFONT_ATLAS_FLAG_VALID           0x00000001u  /* глиф валиден и готов к растеризации */
#define FCFONT_ATLAS_FLAG_COMPOSITE       0x00000002u  /* глиф является составным (composite) */
#define FCFONT_ATLAS_FLAG_EMPTY           0x00000004u  /* глиф пустой (пробел, non-marking) */
#define FCFONT_ATLAS_FLAG_OUT_OF_BOUNDS   0x00000008u  /* BBox вышел за пределы атласа */
#define FCFONT_ATLAS_FLAG_NEGATIVE_BBOX   0x00000010u  /* BBox содержит отрицательные координаты */

typedef struct _FcFont_glyph_getInfo_curve2_t {
	size_t mNumberSimpleGlyph;
	size_t mNumberCurve;
	ptrdiff_t mBBox_xMin;
	ptrdiff_t mBBox_yMin;
	ptrdiff_t mBBox_xMax;
	ptrdiff_t mBBox_yMax;

	ptrdiff_t mGlyph_xMin;
	ptrdiff_t mGlyph_yMin;
	ptrdiff_t mGlyph_xMax;
	ptrdiff_t mGlyph_yMax;

	ptrdiff_t mGlyphWidth;
} FcFont_glyph_getInfo_curve2_t;

typedef struct {
	float x0, y0;
	float x1, y1;
	bool mIsQuadBezier;
	float cx, cy;
} FcEdge_t;

struct FcFont_Composite_SubTask_t {
	size_t mSubGlyphID;
	float mTransform[2][4];
};


typedef enum _FcFont_TrueType_type_e {
	TRUE_TYPE_TRUE_OSX = 0x74727565,
	TRUE_TYPE_PostScript = 0x74797031,
	TRUE_TYPE_OpenType = 0x4F54544F,
	TRUE_TYPE_TRUE_WinAbobe = 0x00010000,
	HMTX = 1752003704,
	NAME = 1851878757,
	OS2 = 1869819698,
	POST = 1886352244,
	MAXP = 1835104368,
	LOCA = 1819239265,
	HHEA = 1751672161,
	HEAD = 1751474532,
	GLYF = 1735162214,
	CMAP = 1668112752,
} _FcFont_TrueType_type_e;


struct FcFont_TrueType_Offset_t {
	uint32_t tag;
	uint32_t checksum;
	uint32_t offset;
	uint32_t length;
};
typedef struct _FcFont_TrueType_Header_t {
	uint32_t sfntVersion;
	uint16_t numTables;
	uint16_t searchRange;
	uint16_t entrySelector;
	uint16_t rangeShift;
	struct FcFont_TrueType_Offset_t tables[1];
} FcFont_TrueType_Header_t;

typedef struct _FcFont_TrueType_t {
	FcFont_TrueType_HEAD_t* head;
	FcFont_TrueType_CMAP_t* cmap;
	FcFont_TrueType_HHEA_t* hhea;
	FcFont_TrueType_MAXP_t* maxp;
	FcFont_TrueType_HMTX_t* hmtx;
	FcFont_TrueType_GLYF_t* glyf;
}FcFont_TrueType_t;

FCFONTDEF FcError_t FcFont_TrueType(_In_ const _TCHAR* pName, _Out_ FcFont_TrueType_t** pFont);
FCFONTDEF void FcFont_TrueType_free(_Pre_maybenull_ _Post_invalid_  FcFont_TrueType_t* pFont);

FCFONTDEF FcImage_FcFont_RGBA_t* FcImage_FcFont_RGBA(size_t mWidth, size_t mHeight);
FCFONTDEF void            FcImage_FcFont_RGBA_free(FcImage_FcFont_RGBA_t* pImage);

FCFONTDEF FcFont_TrueType_Metrics_t FcFont_TrueType_getMetrics(const FcFont_TrueType_t* pFont, uint32_t startX, uint32_t startY, uint32_t heightFont, uint32_t id);
FCFONTDEF uint32_t FcFont_TrueType_CMAP_find(const FcFont_TrueType_t* pTable, uint32_t unicode);
FCFONTDEF FcError_t FcFont_TrueType_Size(_Out_ FcFont_TrueType_Size_t* pSize, _In_ FcFont_TrueType_Tables_t* pTables, _In_ int8_t swap_byte);
FCFONTDEF _Ret_maybenull_ FcFont_TrueType_t* FcFont_TrueType_Malloc(_In_ FcFont_TrueType_Size_t* pSize);
FCFONTDEF void FcFont_TrueType_Free(_Pre_maybenull_ _Post_invalid_ FcFont_TrueType_t* ptr);

FCFONTDEF FcError_t FcFont_TrueType_Metrics(const FcFont_t* pFont, FcFont_Metrics_u* pMetrics, uint32_t startX, uint32_t startY, uint32_t heightFont, uint32_t id);


FCFONTDEF FcError_t FcFont_TrueType_Tables(FcFont_TrueType_Tables_t* dst, const FcFont_TrueType_Header_t* header, const size_t file_size, int8_t byte_swap);

FCFONTDEF size_t FcFont_TrueType_HHEA_size(void);
FCFONTDEF size_t FcFont_TrueType_HEAD_size();
FCFONTDEF size_t FcFont_TrueType_MAXP_size(void);
FCFONTDEF size_t FcFont_TrueType_HMTX_size(const FcFont_TrueType_HMTX_table_t* pHMTX, const FcFont_TrueType_HHEA_table_t* pHHEA, const FcFont_TrueType_MAXP_table_t* pMAXP, int8_t swap_byte);
FCFONTDEF size_t FcFont_TrueType_CMAP_size(const struct FcFont_TrueType_CMAP_table_t* pTable, size_t cmapLength, int8_t swapByte);
FCFONTDEF FcFont_TrueType_GLYF_size_t FcFont_TrueType_GLYF_size(
	const uint8_t* pGLYF,
	size_t glyfTableLength,
	const FcFont_TrueType_MAXP_table_t* pMAXP,
	const FcFont_TrueType_LOCA_t* pLOCA,
	size_t locaLength,
	int16_t locFormat,
	size_t glyphLength,
	int8_t byte_swap
);
FCFONTDEF void FcFont_TrueType_MAXP(
	const FcFont_TrueType_MAXP_table_t* src,
	size_t src_length,
	FcFont_TrueType_MAXP_t* dst,
	int8_t swap_byte
);
FCFONTDEF void FcFont_TrueType_HHEA(
	const FcFont_TrueType_HHEA_table_t* pSrc,
	size_t src_length,
	FcFont_TrueType_HHEA_t* pDst,
	int8_t swap_byte
);

FCFONTDEF void FcFont_TrueType_HEAD(
	const FcFont_TrueType_HEAD_table_t* src,
	size_t src_length,
	FcFont_TrueType_HEAD_t* dst,
	_In_ int8_t byte_swap
);
FCFONTDEF void FcFont_TrueType_HMTX(
	const uint8_t* pRawHMTX,
	size_t hmtxLength,
	const FcFont_TrueType_HHEA_table_t* pHHEA,
	const FcFont_TrueType_MAXP_table_t* pMAXP,
	FcFont_TrueType_HMTX_t* dst,
	int8_t swap_byte
);
FCFONTDEF void FcFont_TrueType_CMAP(const struct FcFont_TrueType_CMAP_table_t* src, size_t cmapLength, FcFont_TrueType_CMAP_t* dst, int8_t swapByte);
FCFONTDEF void FcFont_TrueType_LOCA(const FcFont_TrueType_LOCA_t* src_loca_raw, uint32_t* dst_offsets, int16_t index_to_loc_format, uint32_t numGlyphs, int8_t byte_swap);
FCFONTDEF void FcFont_TrueType_GLYF(
	const uint8_t* pSrc,
	FcFont_TrueType_GLYF_t* dst,
	const FcFont_TrueType_LOCA_t* pLOCA,
	const FcFont_TrueType_MAXP_table_t* pMAXP,
	const FcFont_TrueType_GLYF_size_t* pSize,
	size_t glyfSize,
	int16_t locFormat,
	int8_t byte_swap
);



FCFONTDEF FcError_t FcFont(FcFont_t* pFont, const _TCHAR* pNameFont) {
	FcError_t mError = FCFONT_ERROR_NOERROR;
	if (!pFont) {
		mError = FCFONT_ERROR_FUNCTIONPARAMETER;
		goto gError;
	}
	mError = FcFont_TrueType(pNameFont, &pFont->mFontData.mTrueType);
	if (mError == FCFONT_ERROR_NOTTRUETYPE) {
		//OpenType
		//mError = FcFont_OpenType(pNameFont, &pFont->mFontData.mOpenType);
	}
	else {
		pFont->mType = FCFONT_TYPE_TrueType;
	}
	if (mError)
		goto gError;
gError:
	return mError;
}


FCFONTDEF bool FcFont_GetGlyphBox(const FcFont_t* pFont, uint32_t heightFont, uint32_t unicode, uint32_t glyphID, float* x0, float* y0, float* x1, float* y1) {
	const FcFont_TrueType_t* mFontTT;
	uint32_t mGlyphID;
	int32_t mLinespace;
	bool mResult;
	FCFONTSAFECALL(mResult, (pFont), false);
	switch (pFont->mType) {
	case FCFONT_TYPE_TrueType:
		mFontTT = pFont->mFontData.mTrueType;
		if (!glyphID && unicode != 0) {
			mGlyphID = FcFont_TrueType_CMAP_find(mFontTT, unicode);
		}
		else {
			mGlyphID = glyphID;
		}
		if (mGlyphID == FCFONT_GLYPH_NOT_FOUND) {
			mGlyphID = 0;
		}

		if (mGlyphID >= mFontTT->glyf->number_glyph || mGlyphID >= mFontTT->maxp->numGlyphs) {
			return false;
		}

		mLinespace = mFontTT->hhea->ascender - mFontTT->hhea->descender + mFontTT->hhea->lineGap;
		if (mLinespace <= 0) {
			mLinespace = (ptrdiff_t)mFontTT->head->units_per_em;
			if (mLinespace <= 0) mLinespace = 2048;
		}
	
		if (x1)
			*x1 = (float)mFontTT->glyf->ptr_glyph[mGlyphID].composite.x_max * heightFont / mLinespace;
		if (x0)
			*x0 = (float)mFontTT->glyf->ptr_glyph[mGlyphID].composite.x_min * heightFont / mLinespace;
		if (y1)
			*y1 = (float)mFontTT->glyf->ptr_glyph[mGlyphID].composite.y_max * heightFont / mLinespace;
		if (y0)
			*y0 = (float)mFontTT->glyf->ptr_glyph[mGlyphID].composite.y_min * heightFont / mLinespace;

		mResult = true;
		break;
	case FCFONT_TYPE_OpenType:
		mResult = true;
		break;
	}
	
gError:
	return mResult;
}

FCFONTDEF int32_t FcFont_getAdvanceWidth(const FcFont_t* pFont, uint32_t heightFont, uint32_t unicode, uint32_t glyphID) {
	const FcFont_TrueType_t* mFontTT;
	uint32_t mGlyphID;
	int64_t mLinespace;
	int32_t mAdvanceWidth = 0;
	FCFONTSAFECALL(mAdvanceWidth, (pFont), 0);
	switch (pFont->mType) {
	case FCFONT_TYPE_TrueType:
		mFontTT = pFont->mFontData.mTrueType;
		if (!glyphID && unicode != 0) {
			mGlyphID = FcFont_TrueType_CMAP_find(mFontTT, unicode);
		}
		else {
			mGlyphID = glyphID;
		}
		if (mGlyphID == FCFONT_GLYPH_NOT_FOUND) {
			mGlyphID = 0;
		}

		if (mGlyphID >= mFontTT->glyf->number_glyph || mGlyphID >= mFontTT->maxp->numGlyphs) {
			return mAdvanceWidth;
		}

		mLinespace = mFontTT->hhea->ascender - mFontTT->hhea->descender + mFontTT->hhea->lineGap;
		if (mLinespace <= 0) {
			mLinespace = (int64_t)mFontTT->head->units_per_em;
			if (mLinespace <= 0) mLinespace = 2048;
		}
		if (mGlyphID < mFontTT->hhea->numOfLongHorMetrics) {
			mAdvanceWidth = (int32_t)mFontTT->hmtx->hMetrics[mGlyphID].advanceWidth;
		}
		else {
			if (mFontTT->hhea->numOfLongHorMetrics == 0) {
				return mAdvanceWidth;
			}
			mAdvanceWidth = (int32_t)mFontTT->hmtx->hMetrics[mFontTT->hhea->numOfLongHorMetrics - 1u].advanceWidth;

		}
		mAdvanceWidth = mAdvanceWidth * (int64_t)heightFont / mLinespace;
		break;
	case FCFONT_TYPE_OpenType:
		break;
	}
gError:
	return mAdvanceWidth;
}

FCFONTDEF size_t FcFont_getNumberGlyph(FcFont_t* pFont) {
	size_t mNumberGlyph;
	FCFONTSAFECALL(mNumberGlyph, (pFont), 0);
	switch (pFont->mType) {
	case FCFONT_TYPE_TrueType:
		mNumberGlyph = pFont->mFontData.mTrueType->glyf->number_glyph;
		break;
	case FCFONT_TYPE_OpenType:
		break;
	}
gError:
	return mNumberGlyph;
}

FCFONTDEF void FcFont_free(FcFont_t* pFont) {
	size_t i;
	FCFONTSAFECALL(i, (pFont), 0);
	switch (pFont->mType) {
	case FCFONT_TYPE_TrueType:
		FcFont_TrueType_free(pFont->mFontData.mTrueType);
		pFont->mFontData.mTrueType = NULL;
		pFont->mType = FCFONT_TYPE_NONE;
		break;
	case FCFONT_TYPE_OpenType:
		break;
	}

gError:
	return;
}

FCFONTDEF uint32_t FcFont_selectGlyph(const FcFont_t* pFont, uint32_t unicode) {
	uint32_t i;
	FCFONTSAFECALL(i, (pFont), 0);
	switch (pFont->mType) {
	case FCFONT_TYPE_TrueType:
		i = FcFont_TrueType_CMAP_find(pFont->mFontData.mTrueType, unicode);
		break;
	case FCFONT_TYPE_OpenType:
		break;
	}
gError:
	return i;
}


FCFONTDEF FcError_t FcFont_getMetrics(const FcFont_t* pFont, FcFont_Metrics_t* pMetrics, uint32_t startX, uint32_t startY, uint32_t pixels, uint32_t id) {
	FcError_t mError = FCFONT_ERROR_NOERROR; 
	FcFont_Metrics_u mMetrics;

	memset(&mMetrics, 0, sizeof(mMetrics));

	FCFONTSAFECALL(mError, (pFont), FCFONT_ERROR_FUNCTIONPARAMETER);
	FCFONTSAFECALL(mError, (pMetrics), FCFONT_ERROR_FUNCTIONPARAMETER);

	memset(pMetrics, 0, sizeof(FcFont_Metrics_t));

	switch (pFont->mType) {
	case FCFONT_TYPE_TrueType:
		mError = FcFont_TrueType_Metrics(pFont, &mMetrics, startX, startY, pixels, id);
		if (mError != FCFONT_ERROR_NOERROR) {
			goto gError;
		}
		pMetrics->mAdvanceWidth = mMetrics.mMetricsTrueType.mAdvanceWidth;
		pMetrics->mAscenderScale = mMetrics.mMetricsTrueType.mAscenderScale;
		pMetrics->mDescenderScale = mMetrics.mMetricsTrueType.mDescenderScale;
		pMetrics->mLeftSideBearing = mMetrics.mMetricsTrueType.mLeftSideBearing;
		pMetrics->mLineHeight = mMetrics.mMetricsTrueType.mLineHeight;
		pMetrics->mRightSideBearing = mMetrics.mMetricsTrueType.mRightSideBearing;
		pMetrics->mX = mMetrics.mMetricsTrueType.mX;
		pMetrics->mY = mMetrics.mMetricsTrueType.mY;
		break;
	case FCFONT_TYPE_OpenType:
		mError = FCFONT_ERROR_FCIMAGE; 
		goto gError;
	default:
		mError = FCFONT_ERROR_FUNCTIONPARAMETER;
		goto gError;
	}

gError:
	return mError;
}



FCFONTDEF FcError_t FcFont_TrueType_Metrics(const FcFont_t* pFont, FcFont_Metrics_u* pMetrics, uint32_t startX, uint32_t startY, uint32_t heightFont, uint32_t id) {
	FcError_t mError;
	mError = FCFONT_ERROR_NOERROR;
	if (!pFont || !pMetrics) {
		mError = FCFONT_ERROR_FUNCTIONPARAMETER;
		goto gError;
	}

	pMetrics->mMetricsTrueType = FcFont_TrueType_getMetrics(
		pFont->mFontData.mTrueType,
		startX,
		startY,
		heightFont,
		id
	);

gError:
	return mError;
}

FCFONTDEF FcError_t FcFont_TrueType(_In_ const _TCHAR* pName, _Out_ FcFont_TrueType_t** pFont) {
	FcError_t mError;
	FcFont_TrueType_Size_t mSize;
	FcFont_TrueType_Tables_t mTables;
	FcFile_t mFile;

	if (!pFont) {
		return FCFONT_ERROR_FUNCTIONPARAMETER;
	}
	*pFont = NULL;

	memset(&mSize, 0, sizeof(mSize));
	memset(&mTables, 0, sizeof(mTables));
	memset(&mFile, 0, sizeof(mFile));

	mError = FcFile(&mFile, pName);
	if (mError) {
		goto gError;
	}

	mError = FcFont_TrueType_Tables(&mTables, (FcFont_TrueType_Header_t*)mFile.memory.ptr8, mFile.mSize, 1);
	if (mError != FCFONT_ERROR_NOERROR) {
		goto gError;
	}

	mError = FcFont_TrueType_Size(&mSize, &mTables, 1);
	if (mError != FCFONT_ERROR_NOERROR) {
		goto gError;
	}

	*pFont = FcFont_TrueType_Malloc(&mSize);
	if (*pFont == NULL) {
		mError = FCFONT_ERROR_MALLOCOUTOFMEMORY;
		goto gError;
	}

	FcFont_TrueType_HEAD(mTables.head, mTables.head_length, (*pFont)->head, 1);
	FcFont_TrueType_HHEA(mTables.hhea, mTables.hhea_length, (*pFont)->hhea, 1);
	FcFont_TrueType_MAXP(mTables.maxp, mTables.maxp_length, (*pFont)->maxp, 1);
	FcFont_TrueType_HMTX((const uint8_t*)mTables.hmtx, mTables.hmtx_length, mTables.hhea, mTables.maxp, (*pFont)->hmtx, 1);
	FcFont_TrueType_CMAP(mTables.cmap, mTables.cmap_length, (*pFont)->cmap, 1);
	FcFont_TrueType_GLYF(mTables.glyf, (*pFont)->glyf, mTables.loca, mTables.maxp, &mSize.glyf, mTables.glyf_length, mTables.head->locFormat, 1);

	FcFile_Free(&mFile);


	return mError;

gError:
	FcFile_Free(&mFile);
	if (*pFont != NULL) {
		FcFont_TrueType_free(*pFont);
		*pFont = NULL;
	}
	return mError;
}

FCFONTDEF void FcFont_TrueType_free(_Pre_maybenull_ _Post_invalid_  FcFont_TrueType_t* pFont) {
	if (pFont) {
		free(pFont);;
	}
}

FCFONTDEF float FcFont_Math_Length(float x0, float y0, float x1, float y1) {
	float dx = x0 - x1;
	float dy = y0 - y1;
	return sqrtf(dx * dx + dy * dy);
}

#define MIX(a, b, t)             ((a) * (1.0f - (t)) + ((b) * (t)))
#define LERP(a, b, t)            ((a) + ((b) - (a)) * (t))
#define CLAMP(minVal, maxVal, x) (fminf(fmaxf((float)(x), (float)(minVal)), (float)(maxVal)))
#define LENGTH(x0, y0, x1, y1) FcFont_Math_Length((float)(x0), (float)(y0), (float)(x1), (float)(y1))


FCFONTDEF uint16_t FcFont_read_u16(const uint8_t* p, int byte_swap) {
	uint16_t result;
	if (byte_swap) {
		result = ((uint16_t)p[0] << 8) | ((uint16_t)p[1] << 0);
	}
	else {
		result = ((uint16_t)p[1] << 8) | ((uint16_t)p[0] << 0);
	}
	return result;
}

FCFONTDEF int16_t FcFont_read_s16(const uint8_t* p, int byte_swap) {
	int16_t result;
	if (byte_swap) {
		result = (int16_t)(((uint16_t)p[0] << 8) | ((uint16_t)p[1] << 0));
	}
	else {
		result = (int16_t)(((uint16_t)p[1] << 8) | ((uint16_t)p[0] << 0));
	}
	return result;
}

FCFONTDEF uint32_t FcFont_read_u32(const uint8_t* p, int byte_swap) {
	uint32_t result;
	if (byte_swap) {
		result = ((uint32_t)p[0] << 24) |
			((uint32_t)p[1] << 16) |
			((uint32_t)p[2] << 8) |
			((uint32_t)p[3] << 0);
	}
	else {
		result = ((uint32_t)p[3] << 24) |
			((uint32_t)p[2] << 16) |
			((uint32_t)p[1] << 8) |
			((uint32_t)p[0] << 0);
	}
	return result;
}

FCFONTDEF int32_t FcFont_read_s32(const uint8_t* p, int byte_swap) {
	int32_t result;
	if (byte_swap) {
		result = (int32_t)(((uint32_t)p[0] << 24) |
			((uint32_t)p[1] << 16) |
			((uint32_t)p[2] << 8) |
			((uint32_t)p[3] << 0));
	}
	else {
		result = (int32_t)(((uint32_t)p[3] << 24) |
			((uint32_t)p[2] << 16) |
			((uint32_t)p[1] << 8) |
			((uint32_t)p[0] << 0));
	}
	return result;
}

FCFONTDEF float FcFont_read_f32(const uint8_t* p, int byte_swap) {
	uint32_t u_word;
	float f_val;
	if (byte_swap) {
		u_word = ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | ((uint32_t)p[3] << 0);
	}
	else {
		u_word = ((uint32_t)p[3] << 24) | ((uint32_t)p[2] << 16) | ((uint32_t)p[1] << 8) | ((uint32_t)p[0] << 0);
	}
	memcpy(&f_val, &u_word, sizeof(float));
	return f_val;
}

FCFONTDEF int64_t FcFont_read_s64(const uint8_t* p, int byte_swap) {
	uint64_t high;
	uint64_t low;
	int64_t result;

	if (byte_swap) {
		high = ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | (uint32_t)p[3];
		low = ((uint32_t)p[4] << 24) | ((uint32_t)p[5] << 16) | ((uint32_t)p[6] << 8) | (uint32_t)p[7];
	}
	else {
		high = ((uint32_t)p[7] << 24) | ((uint32_t)p[6] << 16) | ((uint32_t)p[5] << 8) | (uint32_t)p[4];
		low = ((uint32_t)p[3] << 24) | ((uint32_t)p[2] << 16) | ((uint32_t)p[1] << 8) | (uint32_t)p[0];
	}

	uint64_t u_result = (high << 32) | low;
	memcpy(&result, &u_result, sizeof(result)); 
	return result;
}



static inline uint64_t FcFont_Math_all64_flag8_safe(const uint8_t* ptr, size_t byte_offset, uint8_t flag) {
	uint64_t val;
	memcpy(&val, ptr + byte_offset, sizeof(uint64_t));
	uint64_t mask = (uint64_t)flag;
	mask |= (mask << 8);
	mask |= (mask << 16);
	mask |= (mask << 32);
	return val & mask;
}
#define all64_flag8(ptr, byte_offset, flag) FcFont_Math_all64_flag8_safe((const uint8_t*)(ptr), (byte_offset), (uint8_t)(flag))

FCFONTDEF uint32_t FcFont_check_checksum_table(const uint8_t* tableData, uint32_t tableLength, int byte_swap)
{
	if (!tableData) return 0;

	uint32_t nWords = (tableLength + 3u) / 4u;
	uint32_t sum = 0;

	for (uint32_t i = 0; i < nWords; i++) {
		uint32_t wordOffset = i * 4u;

		uint32_t w = 0;
		if (wordOffset + 4u <= tableLength) {
			w = FcFont_read_u32(tableData + wordOffset, byte_swap);
		}
		else {
			uint8_t tmp[4] = { 0,0,0,0 };
			uint32_t rem = (wordOffset < tableLength) ? (tableLength - wordOffset) : 0u;
			for (uint32_t k = 0; k < rem && k < 4u; k++) 
				tmp[k] = tableData[wordOffset + k];
			w = ((uint32_t)tmp[0] << 24) |
				((uint32_t)tmp[1] << 16) |
				((uint32_t)tmp[2] << 8) |
				((uint32_t)tmp[3] << 0);
		}
		sum += w;
	}

	return sum;
}

FCFONTDEF uint32_t FcFont_check_checksum_head(const uint8_t* headData, uint32_t headLength, int byte_swap)
{
	const uint32_t adjOffInHead = 8;

	if (!headData || headLength < adjOffInHead + 4) return 0;

	uint32_t nWords = (headLength + 3u) / 4u;
	uint32_t sum = 0;

	for (uint32_t i = 0; i < nWords; i++) {
		uint32_t wordOffset = i * 4u;

		uint32_t w = 0;
		if (wordOffset + 4u <= headLength) {
			w = FcFont_read_u32(headData + wordOffset, byte_swap);
		}
		else {
			uint8_t tmp[4] = { 0,0,0,0 };
			uint32_t rem = (wordOffset < headLength) ? (headLength - wordOffset) : 0u;
			for (uint32_t k = 0; k < rem && k < 4u; k++) tmp[k] = headData[wordOffset + k];
			w = ((uint32_t)tmp[0] << 24) |
				((uint32_t)tmp[1] << 16) |
				((uint32_t)tmp[2] << 8) |
				((uint32_t)tmp[3] << 0);
		}

		if (wordOffset == adjOffInHead) w = 0;
		sum += w;
	}

	return sum;
}



FCFONTDEF FcError_t FcFont_TrueType_Tables(
	FcFont_TrueType_Tables_t* dst,
	const FcFont_TrueType_Header_t* header,
	const size_t file_size,
	int8_t byte_swap
) {
	uint32_t i;
	const uint8_t* mTable;
	size_t baseHeaderSize;
	uint32_t sfntVersion;
	uint16_t numTables;
	const uint8_t* pOffsetTableRaw;
	uint32_t tag;
	uint32_t checksum;
	uint32_t offset;
	uint32_t length;
	uint32_t calculatedSum;

	baseHeaderSize = offsetof(FcFont_TrueType_Header_t, tables);
	if (!dst || !header || file_size < baseHeaderSize) {
		return FCFONT_ERROR_FUNCTIONPARAMETER;
	}

	memset(dst, 0, sizeof(*dst));

	sfntVersion = FcFont_read_u32((const uint8_t*)&header->sfntVersion, byte_swap);
	numTables = FcFont_read_u16((const uint8_t*)&header->numTables, byte_swap);

	if (sfntVersion != TRUE_TYPE_TRUE_WinAbobe && sfntVersion != TRUE_TYPE_TRUE_OSX && sfntVersion != 0x4F54544F) {
		return FCFONT_ERROR_NOTTRUETYPE;
	}

	if (numTables > (file_size - baseHeaderSize) / sizeof(struct FcFont_TrueType_Offset_t)) {
		return FCFONT_ERROR_TABLEOUTOFMEMORY;
	}

	for (i = 0; i < numTables; i++) {
		pOffsetTableRaw = (const uint8_t*)header->tables + (i * sizeof(struct FcFont_TrueType_Offset_t));

		tag = FcFont_read_u32(pOffsetTableRaw + offsetof(struct FcFont_TrueType_Offset_t, tag), byte_swap);
		checksum = FcFont_read_u32(pOffsetTableRaw + offsetof(struct FcFont_TrueType_Offset_t, checksum), byte_swap);
		offset = FcFont_read_u32(pOffsetTableRaw + offsetof(struct FcFont_TrueType_Offset_t, offset), byte_swap);
		length = FcFont_read_u32(pOffsetTableRaw + offsetof(struct FcFont_TrueType_Offset_t, length), byte_swap);

		if (offset > file_size || length > file_size - offset) {
			return FCFONT_ERROR_TABLEOUTOFMEMORY;
		}

		mTable = ((const uint8_t*)header + offset);

		if (tag == HMTX || tag == LOCA || tag == HHEA || tag == MAXP || tag == CMAP || tag == GLYF || tag == HEAD) {
			calculatedSum = 0;

			if (tag == HEAD) {
				calculatedSum = FcFont_check_checksum_head(mTable, length, byte_swap);
			}
			else {
				calculatedSum = FcFont_check_checksum_table(mTable, length, byte_swap);
			}

			if (calculatedSum != checksum) {
				return FCFONT_ERROR_TABLECHECKSUM;
			}
		}

		switch (tag) {
		case HMTX:
			dst->hmtx = (const FcFont_TrueType_HMTX_table_t*)mTable;
			dst->hmtx_length = length;
			break;
		case LOCA:
			dst->loca = (const FcFont_TrueType_LOCA_t*)mTable;
			dst->loca_length = length;
			break;
		case HHEA:
			dst->hhea = (const FcFont_TrueType_HHEA_table_t*)mTable;
			dst->hhea_length = length;
			break;
		case MAXP:
			dst->maxp = (const FcFont_TrueType_MAXP_table_t*)mTable;
			dst->maxp_length = length;
			break;
		case HEAD:
			dst->head = (const FcFont_TrueType_HEAD_table_t*)mTable;
			dst->head_length = length;
			break;
		case CMAP:
			dst->cmap = (const FcFont_TrueType_CMAP_table_t*)mTable;
			dst->cmap_length = length;
			break;
		case GLYF:
			dst->glyf = (uint8_t*)mTable;
			dst->glyf_length = length;
			break;
		default:
			break;
		}
	}

	if (!dst->glyf || !dst->cmap || !dst->head || !dst->maxp || !dst->hhea || !dst->loca || !dst->hmtx) {
		return FCFONT_ERROR_TABLENOTFOUND;
	}

	return FCFONT_ERROR_NOERROR;
}



FCFONTDEF FcError_t FcFont_TrueType_Size(
	_Out_ FcFont_TrueType_Size_t* pSize,
	_In_ FcFont_TrueType_Tables_t* pTables,
	_In_ int8_t byte_swap)
{
	FcError_t mError = FCFONT_ERROR_NOERROR;
	int16_t mLocFormat;
	uint16_t mNumGlyphs;
	uint32_t baseStructureSize;
	uint32_t sizesToAdd[6];
	FCFONTSAFECALL(mError, (pSize && pTables && pTables->head && pTables->maxp), FCFONT_ERROR_FUNCTIONPARAMETER);

	memset(pSize, 0, sizeof(FcFont_TrueType_Size_t));

	mLocFormat = FcFont_read_s16((const uint8_t*)&pTables->head->locFormat, byte_swap);
	mNumGlyphs = FcFont_read_u16((const uint8_t*)&pTables->maxp->numGlyphs, byte_swap);

	pSize->head = (uint32_t)FcFont_TrueType_HEAD_size();
	pSize->hhea = (uint32_t)FcFont_TrueType_HHEA_size();
	pSize->maxp = (uint32_t)FcFont_TrueType_MAXP_size();
	pSize->hmtx = (uint32_t)FcFont_TrueType_HMTX_size(pTables->hmtx, pTables->hhea, pTables->maxp, byte_swap);
	pSize->cmap = (uint32_t)FcFont_TrueType_CMAP_size(pTables->cmap, pTables->cmap_length, byte_swap);
	pSize->glyf = FcFont_TrueType_GLYF_size(pTables->glyf, pTables->glyf_length, pTables->maxp, pTables->loca, pTables->loca_length, mLocFormat, pTables->glyf_length, byte_swap);

	baseStructureSize = (uint32_t)(2 * FCFONT_ALIGN64(sizeof(struct _FcFont_TrueType_t)));
	pSize->mSize = baseStructureSize;

	sizesToAdd[0] = (uint32_t)FCFONT_ALIGN64(pSize->head);
	sizesToAdd[1] = (uint32_t)FCFONT_ALIGN64(pSize->hhea);
	sizesToAdd[2] = (uint32_t)FCFONT_ALIGN64(pSize->maxp);
	sizesToAdd[3] = (uint32_t)FCFONT_ALIGN64(pSize->hmtx);
	sizesToAdd[4] = (uint32_t)FCFONT_ALIGN64(pSize->cmap);
	sizesToAdd[5] = (uint32_t)FCFONT_ALIGN64(pSize->glyf.mSize);


	for (size_t i = 0; i < sizeof(sizesToAdd) / sizeof(sizesToAdd[0]); i++) {
		if (UINT32_MAX - pSize->mSize < sizesToAdd[i]) {
			mError = FCFONT_ERROR_TABLEOUTOFMEMORY;
			goto gError;
		}
		pSize->mSize += sizesToAdd[i];
	}

gError:
	return mError;
}




FCFONTDEF _Ret_maybenull_ FcFont_TrueType_t* FcFont_TrueType_Malloc(_In_ FcFont_TrueType_Size_t* pSize) {
	if (!pSize || pSize->mSize == 0) {
		return NULL;
	}

	FcFont_TrueType_t* dst = (FcFont_TrueType_t*)malloc((size_t)pSize->mSize);
	if (!dst) {
		return NULL;
	}

	memset(dst, 0, (size_t)pSize->mSize);

	union {
		FcFont_TrueType_HEAD_t* head;
		FcFont_TrueType_HHEA_t* hhea;
		FcFont_TrueType_MAXP_t* maxp;
		FcFont_TrueType_HMTX_t* hmtx;
		FcFont_TrueType_CMAP_t* cmap;
		FcFont_TrueType_GLYF_t* glyf;
		uint8_t* ptr8;
	} m_ptr_table;
	m_ptr_table.ptr8 = FcFont_Align64((const uint8_t*)(dst + 1));
	dst->head = m_ptr_table.head;
	m_ptr_table.ptr8 += FCFONT_ALIGN64(pSize->head);
	dst->hhea = m_ptr_table.hhea;
	m_ptr_table.ptr8 += FCFONT_ALIGN64(pSize->hhea);
	dst->maxp = m_ptr_table.maxp;
	m_ptr_table.ptr8 += FCFONT_ALIGN64(pSize->maxp);
	dst->hmtx = m_ptr_table.hmtx;
	m_ptr_table.ptr8 += FCFONT_ALIGN64(pSize->hmtx);
	dst->cmap = m_ptr_table.cmap;
	m_ptr_table.ptr8 += FCFONT_ALIGN64(pSize->cmap);
	dst->glyf = m_ptr_table.glyf;
	uintptr_t usedMemory = (uintptr_t)m_ptr_table.ptr8 - (uintptr_t)dst;
	if (usedMemory + FCFONT_ALIGN64(pSize->glyf.mSize) > pSize->mSize) {
		free(dst);
		return NULL;
	}

	return dst;
}

FCFONTDEF void FcFont_TrueType_HEAD(
	const FcFont_TrueType_HEAD_table_t* src,
	size_t src_length, 
	FcFont_TrueType_HEAD_t* dst,
	_In_ int8_t byte_swap
) {
	const uint8_t* pRaw;
	if (!src || !dst || src_length < 54) {
		return;
	}
	pRaw = (const uint8_t*)src;
	dst->version = FcFont_read_u32(pRaw + offsetof(FcFont_TrueType_HEAD_table_t, version), byte_swap);
	dst->font_revision = FcFont_read_u32(pRaw + offsetof(FcFont_TrueType_HEAD_table_t, font_revision), byte_swap);
	dst->checksum_adjustment = FcFont_read_u32(pRaw + offsetof(FcFont_TrueType_HEAD_table_t, checksum_adjustment), byte_swap);
	dst->magic_number = FcFont_read_u32(pRaw + offsetof(FcFont_TrueType_HEAD_table_t, magic_number), byte_swap);
	dst->flags = FcFont_read_u16(pRaw + offsetof(FcFont_TrueType_HEAD_table_t, flags), byte_swap);
	dst->units_per_em = FcFont_read_u16(pRaw + offsetof(FcFont_TrueType_HEAD_table_t, units_per_em), byte_swap);
	dst->created = FcFont_read_s64(pRaw + offsetof(FcFont_TrueType_HEAD_table_t, created), byte_swap);
	dst->modified = FcFont_read_s64(pRaw + offsetof(FcFont_TrueType_HEAD_table_t, modified), byte_swap);
	dst->x_min = FcFont_read_s16(pRaw + offsetof(FcFont_TrueType_HEAD_table_t, x_min), byte_swap);
	dst->y_min = FcFont_read_s16(pRaw + offsetof(FcFont_TrueType_HEAD_table_t, y_min), byte_swap);
	dst->x_max = FcFont_read_s16(pRaw + offsetof(FcFont_TrueType_HEAD_table_t, x_max), byte_swap);
	dst->y_max = FcFont_read_s16(pRaw + offsetof(FcFont_TrueType_HEAD_table_t, y_max), byte_swap);
	dst->mac_style = FcFont_read_u16(pRaw + offsetof(FcFont_TrueType_HEAD_table_t, mac_style), byte_swap);
	dst->lowest_rec_ppem = FcFont_read_u16(pRaw + offsetof(FcFont_TrueType_HEAD_table_t, lowest_rec_ppem), byte_swap);
	dst->font_direction_hint = FcFont_read_s16(pRaw + offsetof(FcFont_TrueType_HEAD_table_t, font_direction_hint), byte_swap);
	dst->locFormat = FcFont_read_s16(pRaw + offsetof(FcFont_TrueType_HEAD_table_t, locFormat), byte_swap);
	dst->glyph_data_format = FcFont_read_s16(pRaw + offsetof(FcFont_TrueType_HEAD_table_t, glyph_data_format), byte_swap);
}

FCFONTDEF size_t FcFont_TrueType_HEAD_size(void) {
	return sizeof(FcFont_TrueType_HEAD_t);
}

FCFONTDEF void FcFont_TrueType_HHEA(
	const FcFont_TrueType_HHEA_table_t* pSrc,
	size_t src_length, 
	FcFont_TrueType_HHEA_t* pDst,
	int8_t swap_byte
) {
	const uint8_t* pRaw;
	if (!pSrc || !pDst || src_length < 36) {
		return;
	}

	pRaw = (const uint8_t*)pSrc;
	pDst->majorVersion = FcFont_read_u16(pRaw + offsetof(FcFont_TrueType_HHEA_table_t, majorVersion), swap_byte);
	pDst->minorVersion = FcFont_read_u16(pRaw + offsetof(FcFont_TrueType_HHEA_table_t, minorVersion), swap_byte);
	pDst->ascender = FcFont_read_s16(pRaw + offsetof(FcFont_TrueType_HHEA_table_t, ascender), swap_byte);
	pDst->descender = FcFont_read_s16(pRaw + offsetof(FcFont_TrueType_HHEA_table_t, descender), swap_byte);
	pDst->lineGap = FcFont_read_s16(pRaw + offsetof(FcFont_TrueType_HHEA_table_t, lineGap), swap_byte);
	pDst->advanceWidthMax = FcFont_read_u16(pRaw + offsetof(FcFont_TrueType_HHEA_table_t, advanceWidthMax), swap_byte);
	pDst->minLeftSideBearing = FcFont_read_s16(pRaw + offsetof(FcFont_TrueType_HHEA_table_t, minLeftSideBearing), swap_byte);
	pDst->minRightSideBearing = FcFont_read_s16(pRaw + offsetof(FcFont_TrueType_HHEA_table_t, minRightSideBearing), swap_byte);
	pDst->xMaxExtent = FcFont_read_s16(pRaw + offsetof(FcFont_TrueType_HHEA_table_t, xMaxExtent), swap_byte);
	pDst->caretSlopeRise = FcFont_read_s16(pRaw + offsetof(FcFont_TrueType_HHEA_table_t, caretSlopeRise), swap_byte);
	pDst->caretSlopeRun = FcFont_read_s16(pRaw + offsetof(FcFont_TrueType_HHEA_table_t, caretSlopeRun), swap_byte);
	pDst->caretOffset = FcFont_read_s16(pRaw + offsetof(FcFont_TrueType_HHEA_table_t, caretOffset), swap_byte);
	pDst->metricDataFormat = FcFont_read_s16(pRaw + offsetof(FcFont_TrueType_HHEA_table_t, metricDataFormat), swap_byte);
	pDst->numOfLongHorMetrics = FcFont_read_u16(pRaw + offsetof(FcFont_TrueType_HHEA_table_t, numOfLongHorMetrics), swap_byte);
}

FCFONTDEF size_t FcFont_TrueType_HHEA_size(void) {
	return sizeof(FcFont_TrueType_HHEA_t);
}

FCFONTDEF void FcFont_TrueType_MAXP(
	const FcFont_TrueType_MAXP_table_t* src,
	size_t src_length, 
	FcFont_TrueType_MAXP_t* dst,
	int8_t swap_byte
) {
	const uint8_t* pRaw;
	uint32_t version;

	if (!src || !dst || src_length < 6) {
		return;
	}

	pRaw = (const uint8_t*)src;
	memset(dst, 0, sizeof(FcFont_TrueType_MAXP_t));

	version = FcFont_read_u32(pRaw + offsetof(FcFont_TrueType_MAXP_table_t, version), swap_byte);
	dst->version = version;
	dst->numGlyphs = FcFont_read_u16(pRaw + offsetof(FcFont_TrueType_MAXP_table_t, numGlyphs), swap_byte);

	dst->maxComponentDepth = 1;

	if (version == 0x00010000 && src_length >= 32) {
		dst->maxPoints = FcFont_read_u16(pRaw + offsetof(FcFont_TrueType_MAXP_table_t, maxPoints), swap_byte);
		dst->maxContours = FcFont_read_u16(pRaw + offsetof(FcFont_TrueType_MAXP_table_t, maxContours), swap_byte);
		dst->maxCompositePoints = FcFont_read_u16(pRaw + offsetof(FcFont_TrueType_MAXP_table_t, maxCompositePoints), swap_byte);
		dst->maxCompositeContours = FcFont_read_u16(pRaw + offsetof(FcFont_TrueType_MAXP_table_t, maxCompositeContours), swap_byte);
		dst->maxZones = FcFont_read_u16(pRaw + offsetof(FcFont_TrueType_MAXP_table_t, maxZones), swap_byte);
		dst->maxTwilightPoints = FcFont_read_u16(pRaw + offsetof(FcFont_TrueType_MAXP_table_t, maxTwilightPoints), swap_byte);
		dst->maxStorage = FcFont_read_u16(pRaw + offsetof(FcFont_TrueType_MAXP_table_t, maxStorage), swap_byte);
		dst->maxFunctionDefs = FcFont_read_u16(pRaw + offsetof(FcFont_TrueType_MAXP_table_t, maxFunctionDefs), swap_byte);
		dst->maxInstructionDefs = FcFont_read_u16(pRaw + offsetof(FcFont_TrueType_MAXP_table_t, maxInstructionDefs), swap_byte);
		dst->maxStackElements = FcFont_read_u16(pRaw + offsetof(FcFont_TrueType_MAXP_table_t, maxStackElements), swap_byte);
		dst->maxSizeOfInstructions = FcFont_read_u16(pRaw + offsetof(FcFont_TrueType_MAXP_table_t, maxSizeOfInstructions), swap_byte);
		dst->maxComponentElements = FcFont_read_u16(pRaw + offsetof(FcFont_TrueType_MAXP_table_t, maxComponentElements), swap_byte);
		dst->maxComponentDepth = FcFont_read_u16(pRaw + offsetof(FcFont_TrueType_MAXP_table_t, maxComponentDepth), swap_byte);
	}
}

FCFONTDEF size_t FcFont_TrueType_MAXP_size(void) {
	return sizeof(FcFont_TrueType_MAXP_t);
}

FCFONTDEF void FcFont_TrueType_HMTX(
	const uint8_t* pRawHMTX,            
	size_t hmtxLength,                  
	const FcFont_TrueType_HHEA_table_t* pHHEA,
	const FcFont_TrueType_MAXP_table_t* pMAXP, 
	FcFont_TrueType_HMTX_t* dst,
	int8_t swap_byte
) {
	uint32_t numLongMetrics;
	uint32_t totalGlyphs;
	uint32_t remainingGlyphs;
	uint32_t i;
	const uint8_t* pRawLSB;

	if (!pRawHMTX || !pHHEA || !pMAXP || !dst || hmtxLength == 0) {
		return;
	}

	numLongMetrics = (uint32_t)FcFont_read_u16((uint8_t*) &pHHEA->numOfLongHorMetrics, swap_byte);
	totalGlyphs = (uint32_t)FcFont_read_u16((uint8_t*)&pMAXP->numGlyphs, swap_byte);

	uint8_t* pByteStart = (uint8_t*)dst;

	dst->hMetrics = (struct hMetrics_t*)FcFont_Align16(pByteStart + FCFONT_ALIGN16(sizeof(FcFont_TrueType_HMTX_t)));
	size_t hMetricsAllocSize = FCFONT_ALIGN16(numLongMetrics * sizeof(struct hMetrics_t));
	dst->leftSideBearing = (int16_t*)FcFont_Align16((uint8_t*)dst->hMetrics + hMetricsAllocSize);

	for (i = 0; i < numLongMetrics; i++) {
		uint32_t offset = i * 4u;
		if (offset + 4u > hmtxLength) {
		
			return;
		}
		dst->hMetrics[i].advanceWidth = FcFont_read_u16(pRawHMTX + offset + 0u, swap_byte);
		dst->hMetrics[i].leftSideBearing = FcFont_read_s16(pRawHMTX + offset + 2u, swap_byte);
	}

	if (totalGlyphs > numLongMetrics) {
		uint32_t lsbStartOffset = numLongMetrics * 4u;
		remainingGlyphs = totalGlyphs - numLongMetrics;

		for (i = 0; i < remainingGlyphs; i++) {
			uint32_t offset = lsbStartOffset + (i * 2u);
			if (offset + 2u > hmtxLength) {
				return;
			}
			dst->leftSideBearing[i] = FcFont_read_s16(pRawHMTX + offset, swap_byte);
		}
	}
}

FCFONTDEF size_t FcFont_TrueType_HMTX_size(
	const FcFont_TrueType_HMTX_table_t* pHMTX,
	const FcFont_TrueType_HHEA_table_t* pHHEA,
	const FcFont_TrueType_MAXP_table_t* pPMAXP,
	int8_t swap_byte
) {
	uint16_t numLongMetrics;
	uint16_t totalGlyphs;
	size_t neededSize;

	(void)pHMTX;
	if (!pHHEA || !pPMAXP) {
		return 0;
	}

	numLongMetrics = FcFont_read_u16((const uint8_t*)&pHHEA->numOfLongHorMetrics, swap_byte);
	totalGlyphs = FcFont_read_u16((const uint8_t*)&pPMAXP->numGlyphs, swap_byte);
	neededSize = FCFONT_ALIGN16(sizeof(FcFont_TrueType_HMTX_t));
	neededSize += FCFONT_ALIGN16((size_t)numLongMetrics * sizeof(struct hMetrics_t));

	if (totalGlyphs > numLongMetrics) {
		neededSize += FCFONT_ALIGN16((size_t)(totalGlyphs - numLongMetrics) * sizeof(uint16_t));
	}

	return FCFONT_ALIGN64(neededSize);
}


FCFONTDEF size_t FcFont_TrueType_CMAP_size(const struct FcFont_TrueType_CMAP_table_t* pTable, size_t cmapLength, int8_t swapByte) {
	size_t mSize;
	uint16_t mNumberSubtables;
	uint16_t mMI;
	uint16_t mI;
	uint32_t mSubtableOffset;
	uint32_t prevOffset;
	const uint8_t* pSubtableRaw;
	uint16_t mSubtableFormat;
	uint16_t segCountX2;
	uint16_t mSegCount;
	uint16_t mSubtableLength;
	size_t mFixedHeadersBytes;
	size_t mJEnd;
	uint32_t mNGroups;
	const uint8_t* pSubEntryRaw;
	const uint8_t* pPrevEntryRaw;

	if (!pTable || cmapLength < offsetof(struct FcFont_TrueType_CMAP_table_t, subtables)) {
		return 0;
	}

	mSize = offsetof(FcFont_TrueType_CMAP_t, subtables);
	mNumberSubtables = FcFont_read_u16((const uint8_t*)&pTable->numberSubtables, swapByte);

	if (mNumberSubtables > (SIZE_MAX - mSize) / sizeof(FcFont_TrueType_CMAP_Data_t)) {
		return 0;
	}
	mSize += (size_t)mNumberSubtables * sizeof(FcFont_TrueType_CMAP_Data_t);

	for (mMI = 0; mMI < mNumberSubtables; mMI++) {
		if (offsetof(struct FcFont_TrueType_CMAP_table_t, subtables) + (mMI * 8u) + 8u > cmapLength) {
			return 0; 
		}

		pSubEntryRaw = (const uint8_t*)pTable->subtables + (mMI * 8u);
		mSubtableOffset = FcFont_read_u32(pSubEntryRaw + 4u, swapByte);

		if (mSubtableOffset >= cmapLength) {
			continue;
		}

		for (mI = 0; mI < mMI; mI++) {
			pPrevEntryRaw = (const uint8_t*)pTable->subtables + (mI * 8u);
			prevOffset = FcFont_read_u32(pPrevEntryRaw + 4u, swapByte);
			if (prevOffset == mSubtableOffset) {
				break;
			}
		}
		if (mI < mMI) {
			continue; 
		}

		pSubtableRaw = (const uint8_t*)pTable + mSubtableOffset;

		if (mSubtableOffset + 2u > cmapLength) {
			continue;
		}
		mSubtableFormat = FcFont_read_u16(pSubtableRaw, swapByte);

		switch (mSubtableFormat) {
		case 0:
			if (mSubtableOffset + 6u + 256u > cmapLength) continue; 
			mSize = FCFONT_ALIGN16(mSize) + sizeof(struct FcFont_TrueType_CMAP0_t);
			break;

		case 4:
			if (mSubtableOffset + 14u > cmapLength) continue;
			segCountX2 = FcFont_read_u16(pSubtableRaw + 6u, swapByte);
			mSegCount = segCountX2 / 2u;
			if (mSegCount == 0) {
				break;
			}

			mSubtableLength = FcFont_read_u16(pSubtableRaw + 2u, swapByte);

			if (mSubtableOffset + mSubtableLength > cmapLength) {
				mSubtableLength = (uint16_t)(cmapLength - mSubtableOffset);
			}

			mFixedHeadersBytes = 6u + 8u + (size_t)(mSegCount * 2u) * 4u;
			mJEnd = (size_t)mSegCount;

			if ((size_t)mSubtableLength > mFixedHeadersBytes) {
				mJEnd += ((size_t)mSubtableLength - mFixedHeadersBytes) / 2u;
			}

			mSize = FCFONT_ALIGN16(mSize) + sizeof(struct FcFont_TrueType_CMAP4_t);
			if (mSegCount > 1) {
				mSize += (size_t)(mSegCount - 1u) * sizeof(struct FcFont_TrueType_CMAP4_subheader_t);
			}
			mSize = FCFONT_ALIGN16(mSize);

			if (mJEnd > (size_t)mSegCount) {
				mSize += FCFONT_ALIGN16((mJEnd - (size_t)mSegCount) * sizeof(uint16_t));
			}
			break;

		case 12:
			if (mSubtableOffset + 16u > cmapLength) continue;
			mNGroups = FcFont_read_u32(pSubtableRaw + 12u, swapByte);

			if (mSubtableOffset + 16u + ((size_t)mNGroups * 12u) > cmapLength) {
				mNGroups = (uint32_t)((cmapLength - (mSubtableOffset + 16u)) / 12u);
			}

			mSize = FCFONT_ALIGN16(mSize) + sizeof(struct FcFont_TrueType_CMAP12_t);
			if (mNGroups > 1) {
				mSize += (size_t)(mNGroups - 1u) * sizeof(struct FcFont_TrueType_CMAP12_group_t);
			}
			break;

		default:
			break;
		}
	}

	return FCFONT_ALIGN64(mSize);
}


FCFONTDEF void FcFont_TrueType_CMAP(const struct FcFont_TrueType_CMAP_table_t* src, size_t cmapLength, FcFont_TrueType_CMAP_t* dst, int8_t swapByte) {
	uint16_t nSubs;
	uint16_t i;
	uint16_t k;
	uint16_t w;
	uint8_t* pFreeMemory;
	uint32_t offset;
	int32_t prevIdx;
	const uint8_t* pSubtableRaw;
	uint16_t format;
	uint16_t length;
	uint16_t language;
	const uint8_t* pSubEntryRaw;

	struct FcFont_TrueType_CMAP0_t* c0;

	uint16_t segCountX2;
	uint16_t segCount;
	struct FcFont_TrueType_CMAP4_t* c4;
	const uint8_t* pSrcEndCode;
	const uint8_t* pSrcStartCode;
	const uint8_t* pSrcIdDelta;
	const uint8_t* pSrcIdRangeOffset;
	size_t fixedBytes;
	size_t tailWords;
	const uint8_t* pSrcGlyphIdArray;

	uint32_t nGroups;
	struct FcFont_TrueType_CMAP12_t* c12;
	const uint8_t* pSrcGroups;
	uint32_t g;

	if (!src || !dst || cmapLength < 4) {
		return;
	}

	dst->version = FcFont_read_u16((const uint8_t*)&src->version, swapByte);
	dst->numberSubtables = FcFont_read_u16((const uint8_t*)&src->numberSubtables, swapByte);

	nSubs = dst->numberSubtables;
	if (nSubs == 0) {
		return;
	}

	for (i = 0; i < nSubs; i++) {
		if (offsetof(struct FcFont_TrueType_CMAP_table_t, subtables) + (i * 8u) + 8u > cmapLength) {
			dst->numberSubtables = i; 
			nSubs = i;
			break;
		}
		pSubEntryRaw = (const uint8_t*)src->subtables + (i * 8u);
		dst->subtables[i].platformId = FcFont_read_u16(pSubEntryRaw + 0u, swapByte);
		dst->subtables[i].platformSpecificationId = FcFont_read_u16(pSubEntryRaw + 2u, swapByte);

		offset = FcFont_read_u32(pSubEntryRaw + 4u, swapByte);
		dst->subtables[i].offset = offset;
	}

	pFreeMemory = (uint8_t*)FcFont_Align64((const uint8_t*)(&dst->subtables[nSubs]));

	for (i = 0; i < nSubs; i++) {
		offset = dst->subtables[i].offset;
		if (offset >= cmapLength) continue;

		prevIdx = -1;
		for (k = 0; k < i; k++) {
			if (dst->subtables[k].offset == offset) {
				prevIdx = (int32_t)k;
				break;
			}
		}
		if (prevIdx != -1) {
			dst->subtables[i].format = dst->subtables[prevIdx].format;
			dst->subtables[i].language = dst->subtables[prevIdx].language;
			dst->subtables[i].cmap = dst->subtables[prevIdx].cmap;
			continue;
		}

		pSubtableRaw = (const uint8_t*)src + offset;
		if (offset + 6u > cmapLength) continue;

		format = FcFont_read_u16(pSubtableRaw + 0u, swapByte);
		length = FcFont_read_u16(pSubtableRaw + 2u, swapByte);
		language = FcFont_read_u16(pSubtableRaw + 4u, swapByte);

		if (offset + length > cmapLength) {
			length = (uint16_t)(cmapLength - offset);
		}

		dst->subtables[i].format = format;
		dst->subtables[i].language = language;

		if (format == 0) {
			if (offset + 6u + 256u > cmapLength) continue;
			pFreeMemory = FcFont_Align16(pFreeMemory);
			c0 = (struct FcFont_TrueType_CMAP0_t*)pFreeMemory;
			pFreeMemory += sizeof(struct FcFont_TrueType_CMAP0_t);

			memcpy(c0->glyphIdArray, pSubtableRaw + 6u, 256u);
			dst->subtables[i].cmap._0 = c0;
		}
		else if (format == 4) {
			if (offset + 14u > cmapLength) continue;
			segCountX2 = FcFont_read_u16(pSubtableRaw + 6u, swapByte);
			segCount = segCountX2 / 2u;
			if (segCount == 0) {
				continue;
			}

			fixedBytes = 6u + 8u + (size_t)(segCount * 2u) * 4u;
			if (offset + fixedBytes > cmapLength) continue;

			pFreeMemory = FcFont_Align16(pFreeMemory);
			c4 = (struct FcFont_TrueType_CMAP4_t*)pFreeMemory;

			pFreeMemory += sizeof(struct FcFont_TrueType_CMAP4_t);
			if (segCount > 1) {
				pFreeMemory += (size_t)(segCount - 1u) * sizeof(struct FcFont_TrueType_CMAP4_subheader_t);
			}

			c4->segCountX2 = segCountX2;
			c4->searchRange = FcFont_read_u16(pSubtableRaw + 8u, swapByte);
			c4->entrySelector = FcFont_read_u16(pSubtableRaw + 10u, swapByte);
			c4->rangeShift = FcFont_read_u16(pSubtableRaw + 12u, swapByte);

			pSrcEndCode = pSubtableRaw + 14u;
			pSrcStartCode = pSrcEndCode + (size_t)segCount * 2u + 2u;
			pSrcIdDelta = pSrcStartCode + (size_t)segCount * 2u;
			pSrcIdRangeOffset = pSrcIdDelta + (size_t)segCount * 2u;

			for (k = 0; k < segCount; k++) {
				c4->code[k].endCode = FcFont_read_u16(pSrcEndCode + k * 2u, swapByte);
				c4->code[k].startCode = FcFont_read_u16(pSrcStartCode + k * 2u, swapByte);
				c4->code[k].idDelta = FcFont_read_s16(pSrcIdDelta + k * 2u, swapByte);
				c4->code[k].idRangeOffset = FcFont_read_u16(pSrcIdRangeOffset + k * 2u, swapByte);
			}

			if ((size_t)length > fixedBytes) {
				tailWords = ((size_t)length - fixedBytes) / 2u;

				if (offset + fixedBytes + (tailWords * 2u) > cmapLength) {
					tailWords = (cmapLength - (offset + fixedBytes)) / 2u;
				}

				pFreeMemory = FcFont_Align16(pFreeMemory);
				c4->glyphId = (const uint16_t*)pFreeMemory;
				c4->glyphIdCount = tailWords;
				pFreeMemory += FCFONT_ALIGN16(tailWords * sizeof(uint16_t));

				pSrcGlyphIdArray = pSrcIdRangeOffset + (size_t)segCount * 2u;
				for (w = 0; w < (uint16_t)tailWords; w++) {
					((uint16_t*)c4->glyphId)[w] = FcFont_read_u16(pSrcGlyphIdArray + w * 2u, swapByte);
				}
			}
			else {
				c4->glyphId = NULL;
				c4->glyphIdCount = 0;
			}
			dst->subtables[i].cmap._4 = c4;
		}
		else if (format == 12) {
			if (offset + 16u > cmapLength) continue;
			nGroups = FcFont_read_u32(pSubtableRaw + 12u, swapByte);

			if (offset + 16u + ((size_t)nGroups * 12u) > cmapLength) {
				nGroups = (uint32_t)((cmapLength - (offset + 16u)) / 12u);
			}

			pFreeMemory = FcFont_Align16(pFreeMemory);
			c12 = (struct FcFont_TrueType_CMAP12_t*)pFreeMemory;

			pFreeMemory += sizeof(struct FcFont_TrueType_CMAP12_t);
			if (nGroups > 1) {
				pFreeMemory += (size_t)(nGroups - 1u) * sizeof(struct FcFont_TrueType_CMAP12_group_t);
			}

			c12->format = 12u;
			c12->reserved = 0u;
			c12->length = (uint32_t)length;
			c12->language = (uint32_t)language;
			c12->nGroups = nGroups;

			pSrcGroups = pSubtableRaw + 16u;
			for (g = 0; g < nGroups; g++) {
				c12->groups[g].startCharCode = FcFont_read_u32(pSrcGroups + g * 12u + 0u, swapByte);
				c12->groups[g].endCharCode = FcFont_read_u32(pSrcGroups + g * 12u + 4u, swapByte);
				c12->groups[g].startGlyphId = FcFont_read_u32(pSrcGroups + g * 12u + 8u, swapByte);
			}
			dst->subtables[i].cmap._12 = c12;
		}
	}
}


FCFONTDEF uint32_t FcFont_TrueType_CMAP0_findIndex(const struct FcFont_TrueType_CMAP0_t* pData, uint32_t unicode) {
	if (!pData) {
		return FCFONT_GLYPH_NOT_FOUND;
	}
	if (unicode < 256) {
		return (uint32_t)pData->glyphIdArray[unicode];
	}
	return FCFONT_GLYPH_NOT_FOUND;
}

FCFONTDEF uint32_t FcFont_TrueType_CMAP4_findIndex(const struct FcFont_TrueType_CMAP4_t* pData, uint32_t unicode) {
	int32_t mLow;
	int32_t mHigh;
	int32_t mSearch;
	int32_t mMid;

	uint16_t mCount;
	uint16_t mIdRangeOffset;
	uint16_t mGlyphId;
	int16_t mIdDelta;

	uint32_t mResult;

	if (!pData || unicode > 0xFFFF) {
		return FCFONT_GLYPH_NOT_FOUND;
	}

	mCount = pData->segCountX2 / 2;
	if (mCount == 0) {
		return FCFONT_GLYPH_NOT_FOUND;
	}

	mLow = 0;
	mHigh = (int)mCount - 1;
	mSearch = -1;

	while (mLow <= mHigh) {
		mMid = mLow + (mHigh - mLow) / 2;
		if (unicode <= pData->code[mMid].endCode) {
			mSearch = mMid;
			mHigh = mMid - 1;
		}
		else {
			mLow = mMid + 1;
		}
	}

	if (mSearch == -1 || unicode < pData->code[mSearch].startCode) {
		return FCFONT_GLYPH_NOT_FOUND;
	}

	mResult = 0;
	mIdRangeOffset = pData->code[mSearch].idRangeOffset;
	mIdDelta = pData->code[mSearch].idDelta;

	if (mIdRangeOffset != 0) {
		ptrdiff_t mIndexCalc = (ptrdiff_t)(unicode - pData->code[mSearch].startCode) +
			(ptrdiff_t)(mIdRangeOffset / 2) -
			(ptrdiff_t)(mCount - mSearch);

		if (mIndexCalc < 0 || (size_t)mIndexCalc >= pData->glyphIdCount) {
			return FCFONT_GLYPH_NOT_FOUND;
		}

		if (pData->glyphId) {
			mGlyphId = pData->glyphId[mIndexCalc]; 
			if (mGlyphId != 0) {
				mResult = (uint32_t)((mGlyphId + mIdDelta) & 0xFFFFu);
			}
			else {
				mResult = 0;
			}
		}
	}
	else {
		mResult = (uint32_t)((mIdDelta + unicode) & 0xFFFFu);
	}

	return mResult;
}



FCFONTDEF uint32_t FcFont_TrueType_CMAP12_findIndex(const struct FcFont_TrueType_CMAP12_t* pData, uint32_t unicode) {
	int32_t mLow;
	int32_t mHigh;
	int32_t mFoundGroup;
	int32_t mMid;
	uint32_t mGlyphID;

	if (!pData || pData->nGroups == 0) {
		return FCFONT_GLYPH_NOT_FOUND;
	}
	mLow = 0;
	mHigh = (int32_t)pData->nGroups - 1;
	mFoundGroup = -1;
	while (mLow <= mHigh) {
		mMid = mLow + (mHigh - mLow) / 2;

		if (unicode >= pData->groups[mMid].startCharCode && unicode <= pData->groups[mMid].endCharCode) {
			mFoundGroup = mMid;
			break;
		}
		else if (unicode < pData->groups[mMid].startCharCode) {
			mHigh = mMid - 1;
		}
		else {
			mLow = mMid + 1;
		}
	}
	if (mFoundGroup == -1) {
		return FCFONT_GLYPH_NOT_FOUND;
	}
	mGlyphID = pData->groups[mFoundGroup].startGlyphId + (unicode - pData->groups[mFoundGroup].startCharCode);
	return mGlyphID;
}


FCFONTDEF uint32_t FcFont_TrueType_CMAP_find(const FcFont_TrueType_t* pTable, uint32_t unicode) {
	size_t mI;
	uint32_t mGlyphID;
	uint16_t mFormat;
	uint16_t mNumberSubtables;

	if (!pTable || !pTable->cmap) {
		return 0;
	}

	mNumberSubtables = pTable->cmap->numberSubtables;

	for (mI = 0; mI < mNumberSubtables; mI++) {
		mFormat = pTable->cmap->subtables[mI].format;
		if (mFormat == 12) {
			mGlyphID = FcFont_TrueType_CMAP12_findIndex(pTable->cmap->subtables[mI].cmap._12, unicode);
			if (mGlyphID != FCFONT_GLYPH_NOT_FOUND) {
				return mGlyphID;
			}
		}
	}

	for (mI = 0; mI < mNumberSubtables; mI++) {
		mFormat = pTable->cmap->subtables[mI].format;
		if (mFormat == 4) {
			mGlyphID = FcFont_TrueType_CMAP4_findIndex(pTable->cmap->subtables[mI].cmap._4, unicode);
			if (mGlyphID != FCFONT_GLYPH_NOT_FOUND) {
				return mGlyphID;
			}
		}
		else if (mFormat == 0) {
			mGlyphID = FcFont_TrueType_CMAP0_findIndex(pTable->cmap->subtables[mI].cmap._0, unicode);
			if (mGlyphID != FCFONT_GLYPH_NOT_FOUND) {
				return mGlyphID;
			}
		}
	}

	return 0;
}


FCFONTDEF uint32_t FcFont_TrueType_get_glyph_offset(uint16_t glyph_index, int16_t format, const FcFont_TrueType_LOCA_t* loca, int8_t swapByte) {
	if (format == 0) {
		const uint16_t* short_offsets = (const uint16_t*)loca;
		uint16_t short_offset = FcFont_read_u16((const uint8_t*)(short_offsets + glyph_index), swapByte);
		return (uint32_t)short_offset * 2;
	}
	else {
		const uint32_t* long_offsets = (const uint32_t*)loca;
		return FcFont_read_u32((const uint8_t*)(long_offsets + glyph_index), swapByte);
	}
}

FCFONTDEF FcFont_TrueType_GLYF_size_t FcFont_TrueType_GLYF_size(
	const uint8_t* pGLYF,
	size_t glyfTableLength,
	const FcFont_TrueType_MAXP_table_t* pMAXP,
	const FcFont_TrueType_LOCA_t* pLOCA,
	size_t locaLength,
	int16_t locFormat,
	size_t glyphLength,
	int8_t byte_swap
) {
	FcFont_TrueType_GLYF_size_t m_size;
	memset(&m_size, 0, sizeof(FcFont_TrueType_GLYF_size_t));

	if (!pGLYF || !pMAXP || !pLOCA || locaLength == 0 || glyfTableLength == 0) {
		return m_size;
	}

	const uint8_t* pMaxpBytes = (const uint8_t*)pMAXP;
	uint16_t m_numberGlyph = FcFont_read_u16(pMaxpBytes + offsetof(FcFont_TrueType_MAXP_table_t, numGlyphs), byte_swap);
	m_size.numberGlyph = m_numberGlyph;

	const uint8_t* pLocaBytes = (const uint8_t*)pLOCA;
	size_t requiredLocaSize = (locFormat == 0) ? ((size_t)m_numberGlyph + 1u) * 2u : ((size_t)m_numberGlyph + 1u) * 4u;
	if (locaLength < requiredLocaSize) {
		return m_size;
	}

	for (uint16_t i = 0; i < m_numberGlyph; i++) {
		uint32_t offset_start = 0;
		uint32_t offset_end = 0;

		if (locFormat == 0) {
			offset_start = (uint32_t)FcFont_read_u16(pLocaBytes + (i * 2u), byte_swap) * 2u;
			offset_end = (uint32_t)FcFont_read_u16(pLocaBytes + ((i + 1u) * 2u), byte_swap) * 2u;
		}
		else {
			offset_start = FcFont_read_u32(pLocaBytes + (i * 4u), byte_swap);
			offset_end = FcFont_read_u32(pLocaBytes + ((i + 1u) * 4u), byte_swap);
		}

		if (offset_start >= offset_end || offset_end > glyfTableLength) {
			continue;
		}

		size_t currentGlyphSize = offset_end - offset_start;
		const uint8_t* pGlyfData = pGLYF + offset_start;

		if (currentGlyphSize < 2u) continue;

		int16_t number_contours = FcFont_read_s16(pGlyfData, byte_swap);

		if (number_contours >= 0) {
			if (number_contours == 0) continue;

			size_t requiredHeader = 10u + ((size_t)number_contours * 2u);
			if (currentGlyphSize < requiredHeader) continue;

			if (UINT32_MAX - m_size.endCounter < (uint32_t)number_contours * 2u) return m_size;
			m_size.endCounter += number_contours * sizeof(uint16_t);

			const uint8_t* pEndContours = pGlyfData + 10u;
			uint16_t last_point_idx = FcFont_read_u16(pEndContours + (number_contours - 1) * 2u, byte_swap);
			uint16_t number_points = last_point_idx + 1u;

			const uint8_t* pNumInstr = pEndContours + (number_contours * 2u);
			if ((size_t)(pNumInstr - pGlyfData) + 2u > currentGlyphSize) continue;
			uint16_t numberInstructions = FcFont_read_u16(pNumInstr, byte_swap);

			if (UINT32_MAX - m_size.instructions < numberInstructions) return m_size;
			m_size.instructions += numberInstructions * sizeof(uint8_t);

			uint16_t implicit_count = 0;
			uint8_t first_point_flag = 0;
			uint8_t prev_point_flag = 0;
			bool has_points = false;
			uint16_t pts_parsed = 0;
			const uint8_t* pFlagsSrc = pNumInstr + 2u + numberInstructions;

			while (pts_parsed < number_points && (size_t)(pFlagsSrc - pGlyfData) < currentGlyphSize) {
				uint8_t flag = *pFlagsSrc++;
				if (!has_points) {
					first_point_flag = flag;
					has_points = true;
				}
				else {
					if (!(prev_point_flag & GLYPH_FLAGS_ON_CURVE_POINT) && !(flag & GLYPH_FLAGS_ON_CURVE_POINT)) {
						implicit_count++;
					}
				}
				prev_point_flag = flag;
				pts_parsed++;
				if (flag & GLYPH_FLAGS_REPEAT_FLAG) {
					if ((size_t)(pFlagsSrc - pGlyfData) >= currentGlyphSize) break;
					uint8_t repeat_count = *pFlagsSrc++;
					if (!(flag & GLYPH_FLAGS_ON_CURVE_POINT)) {
						implicit_count += repeat_count;
					}
					pts_parsed += repeat_count;
				}
			}
			if (pts_parsed == number_points && has_points) {
				if (!(prev_point_flag & GLYPH_FLAGS_ON_CURVE_POINT) && !(first_point_flag & GLYPH_FLAGS_ON_CURVE_POINT)) {
					implicit_count++;
				}
			}
			uint32_t expanded_points = (uint32_t)number_points + implicit_count;

			if (UINT32_MAX - m_size.flags < expanded_points) return m_size;
			m_size.flags += expanded_points * sizeof(uint8_t);

			if (UINT32_MAX - m_size.onCurve < expanded_points) return m_size;
			m_size.onCurve += expanded_points * sizeof(uint8_t);

			m_size.parameters = (uint32_t)(((uintptr_t)m_size.parameters + 31u) & ~((uintptr_t)31u));
			if (UINT32_MAX - m_size.parameters < expanded_points * sizeof(FcFont_TrueType_GLYF_simple_parameters_t)) return m_size;
			m_size.parameters += expanded_points * sizeof(FcFont_TrueType_GLYF_simple_parameters_t);
		}
		else {
			if (currentGlyphSize < 10u) continue;

			const uint8_t* pCompData = pGlyfData + 10u;
			uint16_t comp_flags = 0;
			uint16_t local_composite_count = 0;

			do {
				if ((size_t)(pCompData - pGlyfData) + 4u > currentGlyphSize || local_composite_count > 256u) {
					break;
				}
				comp_flags = FcFont_read_u16(pCompData, byte_swap);
				local_composite_count++;
				pCompData += 2u;
				pCompData += 2u;

				if (comp_flags & GLYPH_COMPOSITE_ARG_1_AND_2_ARE_WORDS) {
					pCompData += 4u;
				}
				else {
					pCompData += 2u;
				}

				if (comp_flags & GLYPH_COMPOSITE_WE_HAVE_A_SCALE) {
					pCompData += 2u;
				}
				else if (comp_flags & GLYPH_COMPOSITE_WE_HAVE_AN_X_AND_Y_SCALE) {
					pCompData += 4u;
				}
				else if (comp_flags & GLYPH_COMPOSITE_WE_HAVE_A_TWO_BY_TWO) {
					pCompData += 8u;
				}
			} while ((comp_flags & GLYPH_COMPOSITE_MORE_COMPONENTS) && (size_t)(pCompData - pGlyfData) < currentGlyphSize);

			if (UINT32_MAX - m_size.glyphIndex < (uint32_t)local_composite_count * 2u) return m_size;
			m_size.glyphIndex += local_composite_count * sizeof(uint16_t);

			m_size.parameters = (uint32_t)(((uintptr_t)m_size.parameters + 31u) & ~((uintptr_t)31u));
			if (UINT32_MAX - m_size.parameters < (uint32_t)local_composite_count * sizeof(FcFont_TrueType_GLYF_composite_parameters_t)) return m_size;
			m_size.parameters += local_composite_count * sizeof(FcFont_TrueType_GLYF_composite_parameters_t);

			if (comp_flags & GLYPH_COMPOSITE_WE_HAVE_INSTRUCTIONS) {
				if ((size_t)(pCompData - pGlyfData) + 2u <= currentGlyphSize) {
					uint16_t numberInstructions = FcFont_read_u16(pCompData, byte_swap);
					if (UINT32_MAX - m_size.instructions < numberInstructions) return m_size;
					m_size.instructions += numberInstructions * sizeof(uint8_t);
				}
			}
		}
	}

	m_size.mSize = (uint32_t)offsetof(FcFont_TrueType_GLYF_t, ptr_glyph);
	uint32_t alignedGlyphParams = (uint32_t)FCFONT_ALIGN16(m_numberGlyph * sizeof(union FcFont_TrueType_GLYF_Parameters_t));
	if (UINT32_MAX - m_size.mSize < alignedGlyphParams) return m_size;
	m_size.mSize += alignedGlyphParams;

	m_size.instructions = (uint32_t)FCFONT_ALIGN16(m_size.instructions);
	m_size.endCounter = (uint32_t)FCFONT_ALIGN16(m_size.endCounter);
	m_size.glyphIndex = (uint32_t)FCFONT_ALIGN16(m_size.glyphIndex);
	m_size.flags = (uint32_t)FCFONT_ALIGN16(m_size.flags);
	m_size.onCurve = (uint32_t)FCFONT_ALIGN16(m_size.onCurve);
	m_size.parameters = (uint32_t)(((uintptr_t)m_size.parameters + 31u) & ~((uintptr_t)31u));

	uint32_t tailSizes[] = { m_size.instructions, m_size.endCounter, m_size.glyphIndex, m_size.flags, m_size.onCurve, m_size.parameters };
	for (size_t i = 0; i < sizeof(tailSizes) / sizeof(tailSizes[0]); i++) {
		if (UINT32_MAX - m_size.mSize < tailSizes[i]) {
			memset(&m_size, 0, sizeof(m_size));
			return m_size;
		}
		m_size.mSize += tailSizes[i];
	}

	return m_size;
}

FCFONTDEF void FcFont_TrueType_GLYF(
	const uint8_t* pSrc,
	FcFont_TrueType_GLYF_t* dst,
	const FcFont_TrueType_LOCA_t* pLOCA,
	const FcFont_TrueType_MAXP_table_t* pMAXP,
	const FcFont_TrueType_GLYF_size_t* pSize,
	size_t glyfSize,
	int16_t locFormat,
	int8_t byte_swap
) {
	if (!pSrc || !dst || !pLOCA || !pMAXP || !pSize || glyfSize == 0) return;

	uint16_t num_glyphs = pSize->numberGlyph;
	dst->number_glyph = num_glyphs;

	uint8_t* pPoolBase = (uint8_t*)dst + offsetof(FcFont_TrueType_GLYF_t, ptr_glyph);
	pPoolBase += FCFONT_ALIGN16(num_glyphs * sizeof(union FcFont_TrueType_GLYF_Parameters_t));

	uint8_t* pInstructionsPool = pPoolBase;
	uint8_t* pEndCounterPool = pInstructionsPool + FCFONT_ALIGN16(pSize->instructions);
	uint8_t* pGlyphIndexPool = pEndCounterPool + FCFONT_ALIGN16(pSize->endCounter);
	uint8_t* pFlagsPool = pGlyphIndexPool + FCFONT_ALIGN16(pSize->glyphIndex);
	uint8_t* pOnCurvePool = pFlagsPool + FCFONT_ALIGN16(pSize->flags);
	uint8_t* pParametersPool = pOnCurvePool + FCFONT_ALIGN16(pSize->onCurve);

	uint8_t* pCurrInstructions = pInstructionsPool;
	uint16_t* pCurrEndCounter = (uint16_t*)pEndCounterPool;
	uint16_t* pCurrGlyphIndex = (uint16_t*)pGlyphIndexPool;
	uint8_t* pCurrFlags = pFlagsPool;
	uint8_t* pCurrOnCurve = pOnCurvePool;
	uint8_t* pCurrParamsByte = pParametersPool;

	const uint8_t* pLocaBytes = (const uint8_t*)pLOCA;

	for (uint16_t i = 0; i < num_glyphs; i++) {
		uint32_t offset_start = 0;
		uint32_t offset_end = 0;

		if (locFormat == 0) {
			offset_start = (uint32_t)FcFont_read_u16(pLocaBytes + (i * 2u), byte_swap) * 2u;
			offset_end = (uint32_t)FcFont_read_u16(pLocaBytes + ((i + 1u) * 2u), byte_swap) * 2u;
		}
		else {
			offset_start = FcFont_read_u32(pLocaBytes + (i * 4u), byte_swap);
			offset_end = FcFont_read_u32(pLocaBytes + ((i + 1u) * 4u), byte_swap);
		}

		if (offset_start >= offset_end || offset_end > glyfSize) {
			dst->ptr_glyph[i].simple.number_contours = 0;
			continue;
		}

		size_t glyphBytesLimit = offset_end - offset_start;
		const uint8_t* pGlyfData = pSrc + offset_start;

		if (glyphBytesLimit < 10u) {
			dst->ptr_glyph[i].simple.number_contours = 0;
			continue;
		}

		int16_t number_contours = FcFont_read_s16(pGlyfData, byte_swap);
		int16_t x_min = FcFont_read_s16(pGlyfData + 2u, byte_swap);
		int16_t y_min = FcFont_read_s16(pGlyfData + 4u, byte_swap);
		int16_t x_max = FcFont_read_s16(pGlyfData + 6u, byte_swap);
		int16_t y_max = FcFont_read_s16(pGlyfData + 8u, byte_swap);

		if (number_contours >= 0) {
			if (number_contours == 0 || glyphBytesLimit < (10u + (size_t)number_contours * 2u)) {
				dst->ptr_glyph[i].simple.number_contours = 0;
				continue;
			}

			struct FcFont_TrueType_GLYF_simple_t* s = &dst->ptr_glyph[i].simple;
			s->number_contours = number_contours;
			s->x_min = x_min; s->y_min = y_min; s->x_max = x_max; s->y_max = y_max;

			s->endContours = pCurrEndCounter;
			s->instructions = pCurrInstructions;
			s->m_flags = pCurrFlags;
			s->on_curve = pCurrOnCurve;

			pCurrParamsByte = (uint8_t*)(((uintptr_t)pCurrParamsByte + 31u) & ~((uintptr_t)31u));
			s->parameters = (FcFont_TrueType_GLYF_simple_parameters_t*)pCurrParamsByte;

			const uint8_t* pEndContoursSrc = pGlyfData + 10u;
			for (int16_t c_idx = 0; c_idx < number_contours; c_idx++) {
				s->endContours[c_idx] = FcFont_read_u16(pEndContoursSrc + (c_idx * 2u), byte_swap);
			}
			pCurrEndCounter += number_contours;

			uint16_t number_points = s->endContours[number_contours - 1] + 1u;

			const uint8_t* pNumInstrSrc = pEndContoursSrc + (number_contours * 2u);
			if ((size_t)(pNumInstrSrc - pGlyfData) + 2u > glyphBytesLimit) {
				s->number_points = 0; s->number_contours = 0; continue;
			}

			uint16_t numberInstructions = FcFont_read_u16(pNumInstrSrc, byte_swap);
			s->numberInstructions = numberInstructions;

			const uint8_t* pInstrSrc = pNumInstrSrc + 2u;
			if (numberInstructions > 0 && (size_t)(pInstrSrc - pGlyfData) + numberInstructions <= glyphBytesLimit) {
				memcpy(s->instructions, pInstrSrc, numberInstructions);
				pCurrInstructions += numberInstructions;
			}
			else if (numberInstructions > 0) {
				s->numberInstructions = 0;
			}

			uint16_t implicit_count = 0;
			uint8_t first_point_flag = 0;
			uint8_t prev_point_flag = 0;
			bool has_points = false;
			uint16_t pts_parsed = 0;
			const uint8_t* pFlagsSrcCount = pInstrSrc + numberInstructions;

			while (pts_parsed < number_points && (size_t)(pFlagsSrcCount - pGlyfData) < glyphBytesLimit) {
				uint8_t flag = *pFlagsSrcCount++;
				if (!has_points) {
					first_point_flag = flag;
					has_points = true;
				}
				else {
					if (!(prev_point_flag & GLYPH_FLAGS_ON_CURVE_POINT) && !(flag & GLYPH_FLAGS_ON_CURVE_POINT)) {
						implicit_count++;
					}
				}
				prev_point_flag = flag;
				pts_parsed++;
				if (flag & GLYPH_FLAGS_REPEAT_FLAG) {
					if ((size_t)(pFlagsSrcCount - pGlyfData) >= glyphBytesLimit) break;
					uint8_t repeat_count = *pFlagsSrcCount++;
					if (!(flag & GLYPH_FLAGS_ON_CURVE_POINT)) {
						implicit_count += repeat_count;
					}
					pts_parsed += repeat_count;
				}
			}
			if (pts_parsed == number_points && has_points) {
				if (!(prev_point_flag & GLYPH_FLAGS_ON_CURVE_POINT) && !(first_point_flag & GLYPH_FLAGS_ON_CURVE_POINT)) {
					implicit_count++;
				}
			}
			uint16_t expanded_points = number_points + implicit_count;

			const uint8_t* pFlagsSrc = pInstrSrc + numberInstructions;
			pts_parsed = 0;
			while (pts_parsed < number_points && (size_t)(pFlagsSrc - pGlyfData) < glyphBytesLimit) {
				uint8_t flag = *pFlagsSrc++;
				s->m_flags[pts_parsed] = flag;
				s->on_curve[pts_parsed] = (flag & GLYPH_FLAGS_ON_CURVE_POINT) ? 1 : 0;
				pts_parsed++;
				if (flag & GLYPH_FLAGS_REPEAT_FLAG) {
					uint8_t repeat_count = *pFlagsSrc++;
					for (uint8_t r = 0; r < repeat_count && pts_parsed < number_points; r++) {
						s->m_flags[pts_parsed] = flag;
						s->on_curve[pts_parsed] = (flag & GLYPH_FLAGS_ON_CURVE_POINT) ? 1 : 0;
						pts_parsed++;
					}
				}
			}

			if (pts_parsed < number_points) {
				s->number_points = 0; s->number_contours = 0; continue;
			}

			const uint8_t* pCoordsSrc = pFlagsSrc;
			int32_t absolute_x = 0;
			for (uint16_t p = 0; p < number_points; p++) {
				uint8_t flag = s->m_flags[p];
				if (flag & GLYPH_FLAGS_X_SHORT_VECTOR) {
					if ((size_t)(pCoordsSrc - pGlyfData) + 1u > glyphBytesLimit) {
						s->number_points = 0; s->number_contours = 0; continue;
					}
					uint8_t delta_x = *pCoordsSrc++;
					if (flag & GLYPH_FLAGS_X_IS_SAME_OR_POSITIVE_X_SHORT_VECTOR) absolute_x += delta_x;
					else absolute_x -= delta_x;
				}
				else {
					if (!(flag & GLYPH_FLAGS_X_IS_SAME_OR_POSITIVE_X_SHORT_VECTOR)) {
						if ((size_t)(pCoordsSrc - pGlyfData) + 2u > glyphBytesLimit) {
							s->number_points = 0; s->number_contours = 0; continue;
						}
						int16_t delta_x = FcFont_read_s16(pCoordsSrc, byte_swap);
						pCoordsSrc += 2u;
						absolute_x += delta_x;
					}
				}
				s->parameters[p].x = (int16_t)absolute_x;
			}

			int32_t absolute_y = 0;
			for (uint16_t p = 0; p < number_points; p++) {
				uint8_t flag = s->m_flags[p];
				if (flag & GLYPH_FLAGS_Y_SHORT_VECTOR) {
					if ((size_t)(pCoordsSrc - pGlyfData) + 1u > glyphBytesLimit) {
						s->number_points = 0; s->number_contours = 0; continue;
					}
					uint8_t delta_y = *pCoordsSrc++;
					if (flag & GLYPH_FLAGS_Y_IS_SAME_OR_POSITIVE_Y_SHORT_VECTOR) absolute_y += delta_y;
					else absolute_y -= delta_y;
				}
				else {
					if (!(flag & GLYPH_FLAGS_Y_IS_SAME_OR_POSITIVE_Y_SHORT_VECTOR)) {
						if ((size_t)(pCoordsSrc - pGlyfData) + 2u > glyphBytesLimit) {
							s->number_points = 0; s->number_contours = 0; continue;
						}
						int16_t delta_y = FcFont_read_s16(pCoordsSrc, byte_swap);
						pCoordsSrc += 2u;
						absolute_y += delta_y;
					}
				}
				s->parameters[p].y = (int16_t)absolute_y;
			}

			int32_t read_idx = number_points - 1;
			int32_t write_idx = expanded_points - 1;
			int16_t c_idx = number_contours - 1;

			while (c_idx >= 0) {
				uint16_t current_orig_end = FcFont_read_u16(pEndContoursSrc + c_idx * 2u, byte_swap);
				uint16_t current_orig_start = (c_idx == 0) ? 0 : FcFont_read_u16(pEndContoursSrc + (c_idx - 1) * 2u, byte_swap) + 1;

				uint16_t expanded_end = (uint16_t)write_idx;

				for (int32_t itr = current_orig_end; itr >= current_orig_start; itr--) {
					uint16_t orig_pt_idx = (uint16_t)itr;
					int16_t orig_x = s->parameters[orig_pt_idx].x;
					int16_t orig_y = s->parameters[orig_pt_idx].y;
					uint8_t orig_flag = s->on_curve[orig_pt_idx];

					s->parameters[write_idx].x = orig_x;
					s->parameters[write_idx].y = orig_y;
					s->on_curve[write_idx] = orig_flag;
					s->m_flags[write_idx] = s->m_flags[orig_pt_idx];
					write_idx--;

					uint16_t prev_idx = (orig_pt_idx == current_orig_start) ? current_orig_end : orig_pt_idx - 1;
					uint8_t prev_flag = s->on_curve[prev_idx];

					if (!orig_flag && !prev_flag) {
						int16_t imp_x = (orig_x + s->parameters[prev_idx].x) / 2;
						int16_t imp_y = (orig_y + s->parameters[prev_idx].y) / 2;

						s->parameters[write_idx].x = imp_x;
						s->parameters[write_idx].y = imp_y;
						s->on_curve[write_idx] = 1;
						s->m_flags[write_idx] = GLYPH_FLAGS_ON_CURVE_POINT;
						write_idx--;
					}
				}
				s->endContours[c_idx] = expanded_end;
				c_idx--;
			}
			s->number_points = expanded_points;

			pCurrFlags += expanded_points;
			pCurrOnCurve += expanded_points;
			pCurrParamsByte += expanded_points * sizeof(FcFont_TrueType_GLYF_simple_parameters_t);
		}
		else {
			struct FcFont_TrueType_GLYF_composite_t* c = &dst->ptr_glyph[i].composite;
			c->number_contours = number_contours;
			c->x_min = x_min; c->y_min = y_min; c->x_max = x_max; c->y_max = y_max;

			c->mGlyphIndex = pCurrGlyphIndex;
			pCurrParamsByte = (uint8_t*)(((uintptr_t)pCurrParamsByte + 31u) & ~((uintptr_t)31u));
			c->parameters = (FcFont_TrueType_GLYF_composite_parameters_t*)pCurrParamsByte;
			c->instructions = pCurrInstructions;

			const uint8_t* pCompData = pGlyfData + 10u;
			uint16_t comp_flags = 0;
			uint16_t comp_idx = 0;

			do {
				if ((size_t)(pCompData - pGlyfData) + 4u > glyphBytesLimit || comp_idx >= 256u) {
					break;
				}
				comp_flags = FcFont_read_u16(pCompData, byte_swap);
				uint16_t glyph_index = FcFont_read_u16(pCompData + 2u, byte_swap);
				c->mGlyphIndex[comp_idx] = glyph_index;

				int32_t arg1 = 0, arg2 = 0;
				int32_t xscale = 1 << 14, yscale = 1 << 14;
				int32_t scale01 = 0, scale10 = 0;

				pCompData += 4u;

				if (comp_flags & GLYPH_COMPOSITE_ARG_1_AND_2_ARE_WORDS) {
					if ((size_t)(pCompData - pGlyfData) + 4u > glyphBytesLimit) break;
					if (comp_flags & GLYPH_COMPOSITE_ARGS_ARE_XY_VALUES) {
						arg1 = FcFont_read_s16(pCompData, byte_swap);
						arg2 = FcFont_read_s16(pCompData + 2u, byte_swap);
					}
					else {
						arg1 = FcFont_read_u16(pCompData, byte_swap);
						arg2 = FcFont_read_u16(pCompData + 2u, byte_swap);
					}
					pCompData += 4u;
				}
				else {
					if ((size_t)(pCompData - pGlyfData) + 2u > glyphBytesLimit) break;
					if (comp_flags & GLYPH_COMPOSITE_ARGS_ARE_XY_VALUES) {
						arg1 = (int8_t)pCompData[0];
						arg2 = (int8_t)pCompData[1];
					}
					else {
						arg1 = pCompData[0];
						arg2 = pCompData[1];
					}
					pCompData += 2u;
				}

				if (comp_flags & GLYPH_COMPOSITE_WE_HAVE_A_SCALE) {
					if ((size_t)(pCompData - pGlyfData) + 2u > glyphBytesLimit) break;
					xscale = (int32_t)FcFont_read_s16(pCompData, byte_swap);
					yscale = xscale;
					pCompData += 2u;
				}
				else if (comp_flags & GLYPH_COMPOSITE_WE_HAVE_AN_X_AND_Y_SCALE) {
					if ((size_t)(pCompData - pGlyfData) + 4u > glyphBytesLimit) break;
					xscale = (int32_t)FcFont_read_s16(pCompData, byte_swap);
					yscale = (int32_t)FcFont_read_s16(pCompData + 2u, byte_swap);
					pCompData += 4u;
				}
				else if (comp_flags & GLYPH_COMPOSITE_WE_HAVE_A_TWO_BY_TWO) {
					if ((size_t)(pCompData - pGlyfData) + 8u > glyphBytesLimit) break;
					xscale = (int32_t)FcFont_read_s16(pCompData, byte_swap);
					scale01 = (int32_t)FcFont_read_s16(pCompData + 2u, byte_swap);
					scale10 = (int32_t)FcFont_read_s16(pCompData + 4u, byte_swap);
					yscale = (int32_t)FcFont_read_s16(pCompData + 6u, byte_swap);
					pCompData += 8u;
				}

				c->parameters[comp_idx].xscale = xscale;
				c->parameters[comp_idx].yscale = yscale;
				c->parameters[comp_idx].scale01 = scale01;
				c->parameters[comp_idx].scale10 = scale10;

				if (comp_flags & GLYPH_COMPOSITE_ARGS_ARE_XY_VALUES) {
					c->parameters[comp_idx].xtranslate = arg1;
					c->parameters[comp_idx].ytranslate = arg2;
					c->parameters[comp_idx].point1 = -1;
					c->parameters[comp_idx].point2 = -1;
				}
				else {
					c->parameters[comp_idx].xtranslate = 0;
					c->parameters[comp_idx].ytranslate = 0;
					c->parameters[comp_idx].point1 = arg1;
					c->parameters[comp_idx].point2 = arg2;
				}

				comp_idx++;
			} while (comp_flags & GLYPH_COMPOSITE_MORE_COMPONENTS);

			c->composite_number = comp_idx;
			pCurrGlyphIndex += comp_idx;
			pCurrParamsByte += comp_idx * sizeof(FcFont_TrueType_GLYF_composite_parameters_t);

			if (comp_flags & GLYPH_COMPOSITE_WE_HAVE_INSTRUCTIONS) {
				if ((size_t)(pCompData - pGlyfData) + 2u <= glyphBytesLimit) {
					uint16_t numberInstructions = FcFont_read_u16(pCompData, byte_swap);
					c->numberInstructions = numberInstructions;
					const uint8_t* pCompInstrSrc = pCompData + 2u;
					if (numberInstructions > 0 && (size_t)(pCompInstrSrc - pGlyfData) + numberInstructions <= glyphBytesLimit) {
						memcpy(c->instructions, pCompInstrSrc, numberInstructions);
						pCurrInstructions += numberInstructions;
					}
					else {
						c->numberInstructions = 0;
					}
				}
				else {
					c->numberInstructions = 0;
				}
			}
			else {
				c->numberInstructions = 0;
			}
		}
	}
}

FCFONTDEF FcFont_TrueType_Metrics_t FcFont_TrueType_getMetrics(
	_In_ const FcFont_TrueType_t* pFont,
	uint32_t startX,
	uint32_t startY,
	uint32_t heightFont,
	uint32_t id
) {
	FcFont_TrueType_Metrics_t mMetrics = { 0 };

	if (!pFont || !pFont->hhea || !pFont->hmtx || !pFont->glyf || !pFont->head || !pFont->maxp) {
		return mMetrics;
	}

	const FcFont_TrueType_HHEA_t* hhea = pFont->hhea;
	const FcFont_TrueType_HMTX_t* hmtx = pFont->hmtx;
	const FcFont_TrueType_GLYF_t* glyf = pFont->glyf;
	const FcFont_TrueType_MAXP_t* maxp = pFont->maxp;

	uint32_t glyphID = FcFont_TrueType_CMAP_find(pFont, id);
	if (glyphID == FCFONT_GLYPH_NOT_FOUND) {
		glyphID = 0;
	}

	if (glyphID >= glyf->number_glyph || glyphID >= maxp->numGlyphs) {
		return mMetrics;
	}

	int32_t x0 = (int32_t)glyf->ptr_glyph[glyphID].simple.x_min;
	int32_t x1 = (int32_t)glyf->ptr_glyph[glyphID].simple.x_max;
	int32_t y0 = (int32_t)glyf->ptr_glyph[glyphID].simple.y_min;
	int32_t y1 = (int32_t)glyf->ptr_glyph[glyphID].simple.y_max;

	int32_t mAdvanceWidth = 0;
	int32_t mLeftSideBearing = 0;

	if (glyphID < hhea->numOfLongHorMetrics) {
		mAdvanceWidth = (int32_t)hmtx->hMetrics[glyphID].advanceWidth;
		mLeftSideBearing = (int32_t)hmtx->hMetrics[glyphID].leftSideBearing;
	}
	else {
		if (hhea->numOfLongHorMetrics == 0) {
			return mMetrics;
		}
		mAdvanceWidth = (int32_t)hmtx->hMetrics[hhea->numOfLongHorMetrics - 1u].advanceWidth;

		if (hmtx->leftSideBearing) {
			mLeftSideBearing = (int32_t)hmtx->leftSideBearing[glyphID - hhea->numOfLongHorMetrics];
		}
		else {
			mLeftSideBearing = 0;
		}
	}


	int32_t mOriginalRSB = mAdvanceWidth - mLeftSideBearing - (x1 - x0);

	int64_t safeAscender = (int64_t)hhea->ascender;
	int64_t safeDescender = (int64_t)hhea->descender;
	int64_t safeLineGap = (int64_t)hhea->lineGap;

	int64_t mLinespace = safeAscender - safeDescender + safeLineGap;
	if (mLinespace <= 0) {
		mLinespace = (int64_t)pFont->head->units_per_em;
		if (mLinespace <= 0) mLinespace = 2048;
	}

	int64_t mScalePixel = (int64_t)heightFont;

	int32_t mScaledDescender = (int32_t)((safeDescender * mScalePixel) / mLinespace);
	int32_t mScaledLineGap = (int32_t)((safeLineGap * mScalePixel) / mLinespace);

	mAdvanceWidth = (int32_t)(((int64_t)mAdvanceWidth * mScalePixel) / mLinespace);
	mLeftSideBearing = (int32_t)(((int64_t)mLeftSideBearing * mScalePixel) / mLinespace);
	int32_t mRightSideBearing = (int32_t)(((int64_t)mOriginalRSB * mScalePixel) / mLinespace);

	int32_t screenX = (int32_t)startX;
	int32_t screenY = (int32_t)startY + mScaledLineGap - mScaledDescender;

	mMetrics.mID = glyphID;
	mMetrics.mX = screenX;
	mMetrics.mY = screenY;
	mMetrics.mLineHeight = (int32_t)mScalePixel;
	mMetrics.mAscenderScale = (int32_t)mScalePixel;
	mMetrics.mDescenderScale = (int32_t)mLinespace;
	mMetrics.mLeftSideBearing = mLeftSideBearing;
	mMetrics.mRightSideBearing = mRightSideBearing;
	mMetrics.mAdvanceWidth = mAdvanceWidth;

	mMetrics.mX = screenX + mLeftSideBearing;

	return mMetrics;
}


FCFONTDEF FcImage_FcFont_RGBA_t* FcImage_FcFont_RGBA(size_t mWidth, size_t mHeight) {
	FcImage_FcFont_RGBA_t* pImage;
	size_t mTotalPixels;
	size_t mMemorySize;
	if (mWidth == 0 || mHeight == 0) {
		return NULL;
	}

	mTotalPixels = mWidth * mHeight;

	mMemorySize = sizeof(FcImage_FcFont_RGBA_t) + (mTotalPixels - 1) * sizeof(uint8_t) * 4;

	pImage = (FcImage_FcFont_RGBA_t*)malloc(mMemorySize);
	if (!pImage) {
		return NULL;
	}

	pImage->mWidth = mWidth;
	pImage->mHeight = mHeight;

	memset(pImage->mData, 0, mTotalPixels * sizeof(uint8_t) * 4);

	return pImage;
}

FCFONTDEF void FcImage_FcFont_RGBA_free(FcImage_FcFont_RGBA_t* pImage) {
	if (pImage) {
		free(pImage);
	}
}


FCFONTDEF FcImage_FcFont_RGBA_t* FcFont_Atlas_getImage(const FcFont_Atlas_t* pAtlas)
{
	if (!pAtlas) {
		return NULL;
	}

	return pAtlas->mImage;
}

typedef struct FcAtlas_Edge_t {
	float x0, y0, x1, y1;
} FcAtlas_Edge_t;

typedef struct FcAtlas_EdgeList_t {
	FcAtlas_Edge_t* edges;
	size_t count;
	size_t cap;
} FcAtlas_EdgeList_t;

typedef struct FcAtlas_Transform_t {
	float a, b;
	float c, d;
	float tx, ty;
} FcAtlas_Transform_t;

typedef struct FcAtlas_RasterCtx_t {
	const FcFont_TrueType_t* tt;
	float scale;
	float x0Pixel;
	float y1Pixel;
	float originX;
	float originY;
	FcAtlas_EdgeList_t* edges;
} FcAtlas_RasterCtx_t;

FCFONTDEF void FcAtlas_EdgeList_Init(FcAtlas_EdgeList_t* pList)
{
	if (!pList) return;
	pList->edges = NULL;
	pList->count = 0;
	pList->cap = 0;
}

FCFONTDEF void FcAtlas_EdgeList_Free(FcAtlas_EdgeList_t* pList)
{
	if (!pList) return;
	if (pList->edges) {
		free(pList->edges);
		pList->edges = NULL;
	}
	pList->count = 0;
	pList->cap = 0;
}

FCFONTDEF int FcAtlas_EdgeList_Add(
	FcAtlas_EdgeList_t* pList,
	float x0, float y0,
	float x1, float y1)
{
	FcAtlas_Edge_t* tmp;
	size_t newCap;
	if (!pList) return -1;

	if (x0 == x1 && y0 == y1) {
		return 0;
	}

	if (pList->count == pList->cap) {
		newCap = pList->cap ? (pList->cap * 2u) : 256u;

		if (newCap < pList->cap) {
			return -1;
		}

		tmp = (FcAtlas_Edge_t*)realloc(pList->edges, newCap * sizeof(FcAtlas_Edge_t));
		if (!tmp) {
			return -1;
		}

		pList->edges = tmp;
		pList->cap = newCap;
	}

	pList->edges[pList->count].x0 = x0;
	pList->edges[pList->count].y0 = y0;
	pList->edges[pList->count].x1 = x1;
	pList->edges[pList->count].y1 = y1;
	pList->count++;

	return 0;
}

FCFONTDEF void FcAtlas_TransformCompose(
	FcAtlas_Transform_t* out,
	const FcAtlas_Transform_t* parent,
	const FcAtlas_Transform_t* child)
{
	float a, b, c, d, tx, ty;

	if (!out || !parent || !child) return;

	a = parent->a * child->a + parent->b * child->c;
	b = parent->a * child->b + parent->b * child->d;
	c = parent->c * child->a + parent->d * child->c;
	d = parent->c * child->b + parent->d * child->d;

	tx = parent->a * child->tx + parent->b * child->ty + parent->tx;
	ty = parent->c * child->tx + parent->d * child->ty + parent->ty;

	out->a = a;
	out->b = b;
	out->c = c;
	out->d = d;
	out->tx = tx;
	out->ty = ty;
}

FCFONTDEF void FcAtlas_MapRootToPixel(
	const FcAtlas_RasterCtx_t* ctx,
	float xRoot,
	float yRoot,
	float* outX,
	float* outY)
{
	float xp, yp;

	if (!ctx || !outX || !outY) return;

	xp = xRoot * ctx->scale;
	yp = yRoot * ctx->scale;

	*outX = ctx->originX + (xp - ctx->x0Pixel);
	*outY = ctx->originY + (ctx->y1Pixel - yp);
}


FCFONTDEF void FcAtlas_TransformIdentity(FcAtlas_Transform_t* t)
{
	if (!t) return;
	t->a = 1.0f; t->b = 0.0f;
	t->c = 0.0f; t->d = 1.0f;
	t->tx = 0.0f; t->ty = 0.0f;
}

FCFONTDEF void FcAtlas_TransformPoint(
	const FcAtlas_Transform_t* t,
	float x, float y,
	float* outX, float* outY)
{
	if (!t || !outX || !outY) return;
	*outX = t->a * x + t->b * y + t->tx;
	*outY = t->c * x + t->d * y + t->ty;
}

FCFONTDEF void FcAtlas_TransformAndMap(
	const FcAtlas_RasterCtx_t* ctx,
	const FcAtlas_Transform_t* tr,
	float x,
	float y,
	float* outX,
	float* outY)
{
	float rx, ry;

	if (!ctx || !tr || !outX || !outY) return;

	FcAtlas_TransformPoint(tr, x, y, &rx, &ry);
	FcAtlas_MapRootToPixel(ctx, rx, ry, outX, outY);
}

FCFONTDEF int FcAtlas_AddLine(
	FcAtlas_RasterCtx_t* ctx,
	const FcAtlas_Transform_t* tr,
	float x0, float y0,
	float x1, float y1)
{
	float ax, ay, bx, by;

	if (!ctx || !tr || !ctx->edges) return -1;

	FcAtlas_TransformAndMap(ctx, tr, x0, y0, &ax, &ay);
	FcAtlas_TransformAndMap(ctx, tr, x1, y1, &bx, &by);

	return FcAtlas_EdgeList_Add(ctx->edges, ax, ay, bx, by);
}

FCFONTDEF int FcAtlas_AddQuad(
	FcAtlas_RasterCtx_t* ctx,
	const FcAtlas_Transform_t* tr,
	float x0, float y0,
	float cx, float cy,
	float x1, float y1)
{
	float q0x, q0y;
	float qcx, qcy;
	float q1x, q1y;
	float devx, devy, d;
	int segments;
	int i;
	float prevX, prevY;

	if (!ctx || !tr || !ctx->edges) return -1;

	FcAtlas_TransformAndMap(ctx, tr, x0, y0, &q0x, &q0y);
	FcAtlas_TransformAndMap(ctx, tr, cx, cy, &qcx, &qcy);
	FcAtlas_TransformAndMap(ctx, tr, x1, y1, &q1x, &q1y);

	devx = qcx - (q0x + q1x) * 0.5f;
	devy = qcy - (q0y + q1y) * 0.5f;
	d = sqrtf(devx * devx + devy * devy);

	segments = (int)(d / 0.25f) + 1;
	if (segments < 2) segments = 2;
	if (segments > 64) segments = 64;

	prevX = q0x;
	prevY = q0y;

	for (i = 1; i <= segments; ++i) {
		float t = (float)i / (float)segments;
		float u = 1.0f - t;
		float qx = u * u * q0x + 2.0f * u * t * qcx + t * t * q1x;
		float qy = u * u * q0y + 2.0f * u * t * qcy + t * t * q1y;

		int err = FcAtlas_EdgeList_Add(ctx->edges, prevX, prevY, qx, qy);
		if (err) return err;

		prevX = qx;
		prevY = qy;
	}

	return 0;
}

FCFONTDEF int FcAtlas_FlattenSimple(
	FcAtlas_RasterCtx_t* ctx,
	const FcAtlas_Transform_t* tr,
	const FcFont_TrueType_GLYF_simple_t* s)
{
	size_t start;
	int16_t c;

	if (!ctx || !tr || !s) return -1;
	if (!s->endContours || !s->parameters || !s->on_curve) return 0;
	if (s->number_points == 0 || s->number_contours <= 0) return 0;

	start = 0;

	for (c = 0; c < s->number_contours; ++c) {
		size_t end = (size_t)s->endContours[c];
		size_t count;
		size_t first;
		size_t k;
		size_t pos;
		size_t processed;
		size_t guard;
		float curX, curY;

		if (end >= (size_t)s->number_points) {
			end = (size_t)s->number_points - 1u;
		}

		if (end < start) {
			start = end + 1u;
			continue;
		}

		count = end - start + 1u;
		if (count < 2u) {
			start = end + 1u;
			continue;
		}

		first = (size_t)-1;
		for (k = 0; k < count; ++k) {
			if (s->on_curve[start + k]) {
				first = k;
				break;
			}
		}

		if (first == (size_t)-1) {
			start = end + 1u;
			continue;
		}

		pos = first;
		curX = (float)s->parameters[start + pos].x;
		curY = (float)s->parameters[start + pos].y;
		processed = 0;
		guard = 0;

		while (processed < count && guard < (count * 4u + 16u)) {
			size_t nextPos = (pos + 1u) % count;
			size_t nextIdx = start + nextPos;

			guard++;

			if (s->on_curve[nextIdx]) {
				float nx = (float)s->parameters[nextIdx].x;
				float ny = (float)s->parameters[nextIdx].y;

				int err = FcAtlas_AddLine(ctx, tr, curX, curY, nx, ny);
				if (err) return err;

				curX = nx;
				curY = ny;
				pos = nextPos;
				processed++;
			}
			else {
				size_t afterPos = (nextPos + 1u) % count;
				size_t afterIdx = start + afterPos;

				float ctrlX = (float)s->parameters[nextIdx].x;
				float ctrlY = (float)s->parameters[nextIdx].y;

				if (s->on_curve[afterIdx]) {
					float endX = (float)s->parameters[afterIdx].x;
					float endY = (float)s->parameters[afterIdx].y;

					int err = FcAtlas_AddQuad(
						ctx, tr,
						curX, curY,
						ctrlX, ctrlY,
						endX, endY);
					if (err) return err;

					curX = endX;
					curY = endY;
					pos = afterPos;
					processed += 2u;
				}
				else {
					float endX = (ctrlX + (float)s->parameters[afterIdx].x) * 0.5f;
					float endY = (ctrlY + (float)s->parameters[afterIdx].y) * 0.5f;

					int err = FcAtlas_AddQuad(
						ctx, tr,
						curX, curY,
						ctrlX, ctrlY,
						endX, endY);
					if (err) return err;

					curX = endX;
					curY = endY;
					pos = nextPos;
					processed++;
				}
			}
		}

		start = end + 1u;
	}

	return 0;
}



FCFONTDEF int FcAtlas_FlattenGlyph(
	FcAtlas_RasterCtx_t* ctx,
	const FcAtlas_Transform_t* parent,
	uint32_t glyphID,
	int depth)
{
	const union FcFont_TrueType_GLYF_Parameters_t* g;
	int16_t contours;

	if (!ctx || !parent || !ctx->tt) return -1;
	if (depth > 32) return 0;

	if (!ctx->tt->glyf || !ctx->tt->maxp) {
		return 0;
	}

	if (glyphID >= (uint32_t)ctx->tt->glyf->number_glyph ||
		glyphID >= (uint32_t)ctx->tt->maxp->numGlyphs) {
		return 0;
	}

	g = &ctx->tt->glyf->ptr_glyph[glyphID];
	contours = g->simple.number_contours;

	if (contours > 0) {
		return FcAtlas_FlattenSimple(ctx, parent, &g->simple);
	}

	if (contours < 0) {
		const FcFont_TrueType_GLYF_composite_t* comp = &g->composite;
		uint16_t i;

		if (!comp->mGlyphIndex || !comp->parameters) {
			return 0;
		}

		for (i = 0; i < comp->composite_number; ++i) {
			uint32_t childID = (uint32_t)comp->mGlyphIndex[i];
			const FcFont_TrueType_GLYF_composite_parameters_t* p =
				&comp->parameters[i];

			FcAtlas_Transform_t local;
			FcAtlas_Transform_t combined;

			local.a = (float)p->xscale / 16384.0f;
			local.b = (float)p->scale01 / 16384.0f;
			local.c = (float)p->scale10 / 16384.0f;
			local.d = (float)p->yscale / 16384.0f;

			if (p->point1 == -1 && p->point2 == -1) {
				local.tx = (float)p->xtranslate;
				local.ty = (float)p->ytranslate;
			}
			else {
				local.tx = 0.0f;
				local.ty = 0.0f;
			}

			FcAtlas_TransformCompose(&combined, parent, &local);

			{
				int err = FcAtlas_FlattenGlyph(ctx, &combined, childID, depth + 1);
				if (err) return err;
			}
		}
	}

	return 0;
}

FCFONTDEF float FcAtlas_DistanceToEdge(
	float px,
	float py,
	const FcAtlas_Edge_t* e)
{
	float vx, vy;
	float wx, wy;
	float len2;
	float t;
	float dx, dy;

	if (!e) return FLT_MAX;

	vx = e->x1 - e->x0;
	vy = e->y1 - e->y0;
	wx = px - e->x0;
	wy = py - e->y0;

	len2 = vx * vx + vy * vy;
	t = 0.0f;

	if (len2 > 1e-8f) {
		t = (wx * vx + wy * vy) / len2;
		if (t < 0.0f) t = 0.0f;
		if (t > 1.0f) t = 1.0f;
	}

	dx = px - (e->x0 + t * vx);
	dy = py - (e->y0 + t * vy);

	return sqrtf(dx * dx + dy * dy);
}

FCFONTDEF FcError_t FcFont_Atlas_RasterGlyph(
	FcFont_Atlas_t* pAtlas,
	const FcFont_TrueType_t* tt,
	const FcFont_Atlas_Glyph_t* pGlyph,
	uint32_t glyphID,
	uint32_t heightFont,
	uint32_t spread)
{
	const FcFont_Atlas_Glyph_t* glyph;
	int64_t linespace;
	float scale;
	float bx0, by0, bx1, by1;
	int32_t ix0, iy0, ix1, iy1;
	FcAtlas_EdgeList_t edges;
	FcAtlas_RasterCtx_t ctx;
	FcAtlas_Transform_t identity;
	int mFlattenError;
	uint32_t imgW, imgH;
	uint32_t xEnd, yEnd;
	uint32_t x, y;
	int makeSDF;

	if (!pAtlas || !tt || !pAtlas->mImage || !pAtlas->mGlyphs) {
		return FCFONT_ERROR_FUNCTIONPARAMETER;
	}

	//if (glyphID >= pAtlas->mGlyphCount) {
	//	return FCFONT_ERROR_FUNCTIONPARAMETER;
	//}

	glyph = pGlyph;

	if (glyph->mWidth == 0 || glyph->mHeight == 0) {
		return FCFONT_ERROR_NOERROR;
	}

	if (!tt->hhea || !tt->head || !tt->glyf || !tt->maxp) {
		return FCFONT_ERROR_FUNCTIONPARAMETER;
	}

	if (glyphID >= (uint32_t)tt->glyf->number_glyph ||
		glyphID >= (uint32_t)tt->maxp->numGlyphs) {
		return FCFONT_ERROR_NOERROR;
	}

	linespace =
		(int64_t)tt->hhea->ascender -
		(int64_t)tt->hhea->descender +
		(int64_t)tt->hhea->lineGap;


	if (linespace <= 0) {
		linespace = (int64_t)tt->head->units_per_em;
		if (linespace <= 0) {
			linespace = 2048;
		}
	}

	scale = (float)heightFont / (float)linespace;


	bx0 = (float)tt->glyf->ptr_glyph[glyphID].composite.x_min * scale;
	by0 = (float)tt->glyf->ptr_glyph[glyphID].composite.y_min * scale;
	bx1 = (float)tt->glyf->ptr_glyph[glyphID].composite.x_max * scale;
	by1 = (float)tt->glyf->ptr_glyph[glyphID].composite.y_max * scale;

	ix0 = (int32_t)floorf(bx0);
	iy0 = (int32_t)floorf(by0);
	ix1 = (int32_t)ceilf(bx1);
	iy1 = (int32_t)ceilf(by1);

	if (ix1 <= ix0 || iy1 <= iy0) {
		return FCFONT_ERROR_NOERROR;
	}

	FcAtlas_EdgeList_Init(&edges);


	ctx.tt = tt;
	ctx.scale = scale;
	ctx.x0Pixel = (float)ix0;
	ctx.y1Pixel = (float)iy1;
	ctx.originX = (float)glyph->mX + (float)spread;
	ctx.originY = (float)glyph->mY + (float)spread;
	ctx.edges = &edges;

	FcAtlas_TransformIdentity(&identity);

	mFlattenError = FcAtlas_FlattenGlyph(&ctx, &identity, glyphID, 0);
	if (mFlattenError != 0) {
		FcAtlas_EdgeList_Free(&edges);
		return FCFONT_ERROR_MALLOCOUTOFMEMORY;
	}

	if (edges.count == 0) {
		FcAtlas_EdgeList_Free(&edges);
		return FCFONT_ERROR_NOERROR;
	}

	imgW = (uint32_t)pAtlas->mImage->mWidth;
	imgH = (uint32_t)pAtlas->mImage->mHeight;

	if (glyph->mX >= imgW || glyph->mY >= imgH) {
		FcAtlas_EdgeList_Free(&edges);
		return FCFONT_ERROR_NOERROR;
	}

	xEnd = glyph->mX + glyph->mWidth;
	yEnd = glyph->mY + glyph->mHeight;

	if (xEnd > imgW) xEnd = imgW;
	if (yEnd > imgH) yEnd = imgH;

	makeSDF = (pAtlas->mConfig.mIsSDF && spread > 0);

	if (makeSDF) {
		for (y = glyph->mY; y < yEnd; ++y) {
			for (x = glyph->mX; x < xEnd; ++x) {
				float px = (float)x + 0.5f;
				float py = (float)y + 0.5f;

				int winding = 0;
				float minDist = FLT_MAX;
				size_t e;

				for (e = 0; e < edges.count; ++e) {
					const FcAtlas_Edge_t* ed = &edges.edges[e];

					if ((ed->y0 > py) != (ed->y1 > py)) {
						float t = (py - ed->y0) / (ed->y1 - ed->y0);
						float xi = ed->x0 + t * (ed->x1 - ed->x0);

						if (xi > px) {
							winding += (ed->y1 > ed->y0) ? 1 : -1;
						}
					}

					{
						float d = FcAtlas_DistanceToEdge(px, py, ed);
						if (d < minDist) {
							minDist = d;
						}
					}
				}

				if (minDist != FLT_MAX) {
					float signedDist = (winding != 0) ? minDist : -minDist;
					float norm = 0.5f + signedDist / (2.0f * (float)spread);
					uint8_t alpha;

					if (norm < 0.0f) norm = 0.0f;
					if (norm > 1.0f) norm = 1.0f;

					alpha = (uint8_t)(norm * 255.0f + 0.5f);

					if (alpha != 0) {
						size_t pixelIndex = (size_t)(yEnd - y + glyph->mY) * (size_t)imgW + (size_t)x;
						if (pixelIndex > (size_t)imgW * (size_t)imgH)
							continue;
						pAtlas->mImage->mData[pixelIndex][0] = 0;
						pAtlas->mImage->mData[pixelIndex][1] = 0;
						pAtlas->mImage->mData[pixelIndex][2] = 0;
						pAtlas->mImage->mData[pixelIndex][3] = alpha;
					}
				}
			}
		}
	}
	else {
		const int samples = 2;
		const int totalSamples = samples * samples;

		for (y = glyph->mY; y < yEnd; ++y) {
			for (x = glyph->mX; x < xEnd; ++x) {
				int covered = 0;
				int sy, sx;

				for (sy = 0; sy < samples; ++sy) {
					float py = (float)y + ((float)sy + 0.5f) / (float)samples;

					for (sx = 0; sx < samples; ++sx) {
						float px = (float)x + ((float)sx + 0.5f) / (float)samples;
						int winding = 0;
						size_t e;

						for (e = 0; e < edges.count; ++e) {
							const FcAtlas_Edge_t* ed = &edges.edges[e];

							if ((ed->y0 > py) != (ed->y1 > py)) {
								float t = (py - ed->y0) / (ed->y1 - ed->y0);
								float xi = ed->x0 + t * (ed->x1 - ed->x0);

								if (xi > px) {
									winding += (ed->y1 > ed->y0) ? 1 : -1;
								}
							}
						}

						if (winding != 0) {
							covered++;
						}
					}
				}

				if (covered > 0) {
					uint8_t alpha = (uint8_t)((covered * 255) / totalSamples);
					size_t pixelIndex = (size_t)(yEnd - y + glyph->mY) * (size_t)imgW + (size_t)x;

					if (pixelIndex > (size_t)imgW * (size_t)imgH)
						continue;
					pAtlas->mImage->mData[pixelIndex][0] = alpha;
					pAtlas->mImage->mData[pixelIndex][1] = alpha;
					pAtlas->mImage->mData[pixelIndex][2] = alpha;
					pAtlas->mImage->mData[pixelIndex][3] = alpha;
				}
			}
		}
	}

	FcAtlas_EdgeList_Free(&edges);
	return FCFONT_ERROR_NOERROR;
}


FCFONTDEF FcError_t FcFont_Atlas_getFontAtlas(FcFont_Atlas_t** ppAtlas, FcFont_t* pFont, size_t mHeightFont, uint32_t SDF_Spread, _TCHAR* pUnicode, size_t lengthUnicode) {
	FcFont_TrueType_t* pTT_Font;
	size_t i, mGlyphCount, mWidth, mHeight, mArea, mSize, mNumberGlyph;
	uint8_t* pData;
	float x0, y0, x1, y1, mBBoxWidth, mBBoxHeight;
	uint32_t mPenX, mPenY, mPackH, mPackW, mGlyphID;
	int32_t mX0, mX1, mY0, mY1, _mY0, _mY1;
	float scale;
	float baseline;
	int64_t linespace;
	FcError_t mError = FCFONT_ERROR_NOERROR;
	if (!ppAtlas ||
		!pFont) {
		mError = FCFONT_ERROR_FUNCTIONPARAMETER;
		goto gError;
	}

	pTT_Font = pFont->mFontData.mTrueType;
	mGlyphCount = FcFont_getNumberGlyph(pFont);
	mNumberGlyph = mGlyphCount;
	mGlyphCount = lengthUnicode ? lengthUnicode : mGlyphCount;

	linespace =
		(int64_t)pTT_Font->hhea->ascender -
		(int64_t)pTT_Font->hhea->descender +
		(int64_t)pTT_Font->hhea->lineGap;


	if (linespace <= 0) {
		linespace = (int64_t)pTT_Font->head->units_per_em;
		if (linespace <= 0) {
			linespace = 2048;
		}
	}
	scale = (float)mHeightFont / (float)linespace;
	baseline = scale * ((int64_t)-pTT_Font->hhea->descender + (int64_t)pTT_Font->hhea->lineGap);

	mBBoxWidth = (float)pTT_Font->head->x_max * scale -
				(float)pTT_Font->head->x_min * scale;
	mBBoxHeight = (float)pTT_Font->head->y_max * scale -
				(float)pTT_Font->head->y_min * scale;

	for (mHeight = mWidth = i = 0; i < mGlyphCount; i++) {

		if (!FcFont_GetGlyphBox(pFont, mHeightFont, lengthUnicode ? pUnicode[i] : 0, lengthUnicode ? 0 : i, &x0, &y0, &x1, &y1)) {
			continue;
		}

		mX0 = (int32_t)floorf(x0);
		mY0 = (int32_t)floorf(y0);
		mX1 = (int32_t)ceilf(x1);
		mY1 = (int32_t)ceilf(y1);

		mX0 = (uint32_t)(mX1 - mX0);
		mY0 = (uint32_t)(mY1 - mY0);

		if (mX0 == 0 || mY0 == 0) {
			continue;
		}

		mWidth += (uint32_t)mX0 + 2u * SDF_Spread + 1u;
		mHeight = max(mHeight, (uint32_t)mBBoxHeight + 2u * SDF_Spread + 1u);
	}

	mWidth = (mWidth > 0) ? FcFont_CeilPow2(mWidth) : 64;
	mHeight = (mHeight > 0) ? FcFont_CeilPow2(mHeight) : 64;

	mSize = FCFONT_ALIGN64(sizeof(FcFont_Atlas_t));
	mSize += FCFONT_ALIGN64(mGlyphCount * sizeof(FcFont_Atlas_Glyph_t));
	mSize += FCFONT_ALIGN64(sizeof(FcImage_FcFont_RGBA_t) + mWidth * mHeight * sizeof(uint8_t[4]));

	pData = (uint8_t*)malloc(mSize);

	if (!pData) {
		mError = FCFONT_ERROR_MALLOCOUTOFMEMORY;
		goto gError;
	}
	*ppAtlas = (FcFont_Atlas_t*)pData;

	(*ppAtlas)->mGlyphs = (FcFont_Atlas_Glyph_t*)(pData + FCFONT_ALIGN64(sizeof(FcFont_Atlas_t)));
	(*ppAtlas)->mImage = (FcImage_FcFont_RGBA_t*)FCFONT_ALIGN64((*ppAtlas)->mGlyphs + mGlyphCount);
	(*ppAtlas)->mGlyphCount = mGlyphCount;
	(*ppAtlas)->mConfig.mHeight = mHeight;
	(*ppAtlas)->mConfig.mWidth = mWidth;
	(*ppAtlas)->mConfig.mPixelSize = mHeightFont;
	(*ppAtlas)->mConfig.mSpread = SDF_Spread;
	(*ppAtlas)->mConfig.mIsSDF = (SDF_Spread > 0);

	(*ppAtlas)->mImage->mWidth = mWidth;
	(*ppAtlas)->mImage->mHeight = mHeight;



	for (mPenX = mPenY = i = 0; i < mGlyphCount; i++) {
		(*ppAtlas)->mGlyphs[i].mAdvanceWidth = FcFont_getAdvanceWidth(pFont, mHeightFont, lengthUnicode ? pUnicode[i] : 0, lengthUnicode ? 0 : i);
		(*ppAtlas)->mGlyphs[i].mGlyphID = i;
		(*ppAtlas)->mGlyphs[i].mUnicode = lengthUnicode ? pUnicode[i] : 0;
		(*ppAtlas)->mGlyphs[i].mX = 0;
		(*ppAtlas)->mGlyphs[i].mY = 0;
		(*ppAtlas)->mGlyphs[i].mWidth = 0;
		(*ppAtlas)->mGlyphs[i].mHeight = 0;
		(*ppAtlas)->mGlyphs[i].mOffsetX = 0;
		(*ppAtlas)->mGlyphs[i].mOffsetY = 0;

		if (!FcFont_GetGlyphBox(pFont, mHeightFont, lengthUnicode ? pUnicode[i] : 0, lengthUnicode ? 0 : i, &x0, &y0, &x1, &y1)) {
			continue;
		}

		mX0 = (int32_t)floorf(x0);
		mY0 = (int32_t)floorf(y0);
		mX1 = (int32_t)ceilf(x1);
		mY1 = (int32_t)ceilf(y1);

		_mY0 = mY0;
		_mY1 = mY1;

		mX0 = (mX1 - mX0);
		mY0 = (mY1 - mY0);

		if (mX0 == 0 || mY1 == 0) {
			continue;
		}

		mPackW = (uint32_t)mX0 + 2u * SDF_Spread;
		mPackH = (uint32_t)mY0 + 2u * SDF_Spread;

		if (mPenX + mPackW > mWidth) {
			mPenX = 0;
			mPenY += mBBoxHeight;
		}


		(*ppAtlas)->mGlyphs[i].mX = mPenX;
		(*ppAtlas)->mGlyphs[i].mY = mPenY;
		(*ppAtlas)->mGlyphs[i].mWidth = mPackW;
		(*ppAtlas)->mGlyphs[i].mHeight = mHeightFont + 2u * SDF_Spread;
		(*ppAtlas)->mGlyphs[i].mOffsetX = mPenX;
		(*ppAtlas)->mGlyphs[i].mOffsetY = mHeightFont - _mY1 - baseline;

		mPenX += mPackW + 1u;
	}


	for (i = 0; i < mGlyphCount; i++) {
		mGlyphID = FcFont_TrueType_CMAP_find(pTT_Font, lengthUnicode ? pUnicode[i] : 0);
		mGlyphID = lengthUnicode ? mGlyphID : i;

		if ((*ppAtlas)->mGlyphs[i].mWidth == 0 || (*ppAtlas)->mGlyphs[i].mHeight == 0) {
			continue;
		}


		mError = FcFont_Atlas_RasterGlyph(
			*ppAtlas,
			pTT_Font,
			&(*ppAtlas)->mGlyphs[i],
			mGlyphID,
			mHeightFont,
			SDF_Spread);

		if (mError != FCFONT_ERROR_NOERROR) {
			goto gError;
		}
	}
gError:
	return mError;
}



FCFONTDEF void FcFont_Atlas_Free(FcFont_Atlas_t** ppAtlas)
{
	if (!ppAtlas) {
		return;
	}

	free(*ppAtlas);
	*ppAtlas = NULL;
}


FCFONTDEF const FcFont_Atlas_Glyph_t* FcFont_Atlas_FindGlyphByID(const FcFont_Atlas_t* pAtlas, uint32_t glyphID) {
	uint32_t i;
	if (!pAtlas) return NULL;
	for (i = 0; i < pAtlas->mGlyphCount; i++) {
		if (pAtlas->mGlyphs[i].mGlyphID == glyphID) {
			return &pAtlas->mGlyphs[i];
		}
	}
	return NULL;
}

FCFONTDEF const FcFont_Atlas_Glyph_t* FcFont_Atlas_FindGlyphByUnicode(const FcFont_Atlas_t* pAtlas, uint32_t unicode) {
	uint32_t i;
	if (!pAtlas) return NULL;
	for (i = 0; i < pAtlas->mGlyphCount; i++) {
		if (pAtlas->mGlyphs[i].mUnicode == unicode) {
			return &pAtlas->mGlyphs[i];
		}
	}
	return NULL;
}

FCFONTDEF FcError_t FcFont_Atlas_SaveBMP(const FcImage_FcFont_RGBA_t* pImage, const _TCHAR* pFileName) {
	FILE* hFile = NULL;
	uint8_t bmpHeader[54];
	uint32_t fileSize;
	uint32_t width;
	uint32_t height;
	uint32_t rowSize;

	if (!pImage || !pImage->mData || pImage->mWidth == 0 || pImage->mHeight == 0 || !pFileName) {
		return FCFONT_ERROR_FUNCTIONPARAMETER;
	}

	width = (uint32_t)pImage->mWidth;
	height = (uint32_t)pImage->mHeight;

	rowSize = width * 4u;
	fileSize = 54u + (rowSize * height);

#if defined(_MSC_VER) && _MSC_VER >= 1400
	if (_tfopen_s(&hFile, pFileName, _T("wb")) != 0 || !hFile) {
		return FCFONT_ERROR_FCFILE;
	}
#else
	hFile = _tfopen(pFileName, _T("wb"));
	if (!hFile) {
		return FCFONT_ERROR_FCFILE;
	}
#endif

	memset(bmpHeader, 0, sizeof(bmpHeader));

	bmpHeader[0] = 'B'; bmpHeader[1] = 'M';
	bmpHeader[2] = (uint8_t)(fileSize >> 0);
	bmpHeader[3] = (uint8_t)(fileSize >> 8);
	bmpHeader[4] = (uint8_t)(fileSize >> 16);
	bmpHeader[5] = (uint8_t)(fileSize >> 24);
	bmpHeader[10] = 54;

	bmpHeader[14] = 40;
	bmpHeader[18] = (uint8_t)(width >> 0);
	bmpHeader[19] = (uint8_t)(width >> 8);
	bmpHeader[20] = (uint8_t)(width >> 16);
	bmpHeader[21] = (uint8_t)(width >> 24);
	bmpHeader[22] = (uint8_t)(height >> 0);
	bmpHeader[23] = (uint8_t)(height >> 8);
	bmpHeader[24] = (uint8_t)(height >> 16);
	bmpHeader[25] = (uint8_t)(height >> 24);
	bmpHeader[26] = 1;
	bmpHeader[28] = 32;
	bmpHeader[30] = 0;

	if (fwrite(bmpHeader, 1, 54, hFile) != 54) {
		fclose(hFile);
		return FCFONT_ERROR_FCFILE;
	}

#define FCFONT_MAX_BMP_ROW_BUFFER 16384 * 4
	uint8_t rowBuffer[FCFONT_MAX_BMP_ROW_BUFFER];

	if (rowSize > FCFONT_MAX_BMP_ROW_BUFFER) {
		fclose(hFile);
		return FCFONT_ERROR_TABLEOUTOFMEMORY;
	}

	for (int32_t y = (int32_t)height - 1; y >= 0; y--) {
		size_t srcRowOffset = ((size_t)y * width);

		for (uint32_t x = 0; x < width; x++) {
			size_t srcPixel = srcRowOffset + (x);
			size_t dstPixel = x * 4u;
			rowBuffer[dstPixel + 0u] = pImage->mData[srcPixel][2u];
			rowBuffer[dstPixel + 1u] = pImage->mData[srcPixel][1u];
			rowBuffer[dstPixel + 2u] = pImage->mData[srcPixel][0u];
			rowBuffer[dstPixel + 3u] = pImage->mData[srcPixel][3u];
		}

		if (fwrite(rowBuffer, 1, rowSize, hFile) != rowSize) {
			fclose(hFile);
			return FCFONT_ERROR_FCFILE;
		}
	}

	fclose(hFile);
	return FCFONT_ERROR_NOERROR;
}

FCFONTDEF FcError_t FcFont_Atlas_test() {
	FcFont_t myFont;
	FcError_t err = FCFONT_ERROR_NOERROR;
	TCHAR mText[4] = { 'a', 'b', 'c', 'd' };
	FcFont_Atlas_t* atlas = NULL;
	FcFont_TrueType_systemFonts_t* mFonts;
	const FcFont_Atlas_Glyph_t* glyph;
	FcImage_FcFont_RGBA_t* image;
	_TCHAR _mText[128];
	err= FcFont_GetSystemFonts_malloc(&mFonts);
	if (err != FCFONT_ERROR_NOERROR || !mFonts)
		return err;
	for (size_t i = 0, j; i < mFonts->mNumberFonts; i++) {

		err = FcFont(&myFont, mFonts->mFont[i].data);
		if (err == FCFONT_ERROR_NOTTRUETYPE)
			continue;
		if (err != FCFONT_ERROR_NOERROR)
			return err;

		err = FcFont_Atlas_getFontAtlas(&atlas, &myFont, 64, 4, mText, 4);
		if (err != FCFONT_ERROR_NOERROR || !atlas) {
			printf("Failed to create test atlas: %zu\n", err);
			FcFont_free(&myFont);
			return err;
		}

		printf("Created atlas with %u glyphs\n", atlas->mGlyphCount);
		printf("Atlas size: %ux%u\n", atlas->mConfig.mWidth, atlas->mConfig.mHeight);

		glyph = FcFont_Atlas_FindGlyphByUnicode(atlas, 36); 
		if (glyph) {
			printf("Glyph ID 36 at (%u, %u), size %ux%u\n",	glyph->mX, glyph->mY, glyph->mWidth, glyph->mHeight);
		}

		image = FcFont_Atlas_getImage(atlas);
		
		for (j = 0; mFonts->mFont[i].name[j]; j++)
			_mText[j] = mFonts->mFont[i].name[j];
		_mText[j++] = _T('.');
		_mText[j++] = _T('b');
		_mText[j++] = _T('m');
		_mText[j++] = _T('p');
		_mText[j++] = 0;
		err = FcFont_Atlas_SaveBMP(atlas->mImage, _mText);

		FcFont_Atlas_Free(&atlas);

		FcFont_free(&myFont);
	}

	FcFont_GetSystemFonts_free(&mFonts);
	return err;
}

#ifdef _WIN32

static LPCTSTR fontRegistryPath = TEXT("Software\\Microsoft\\Windows NT\\CurrentVersion\\Fonts");
static const TCHAR fontPathPrefix[] = TEXT("C:\\Windows\\Fonts\\");

FCFONTDEF FcError_t FcFont_GetSystemFonts_malloc(FcFont_TrueType_systemFonts_t** resultFontFiles) {
	if (!resultFontFiles) {
		return FCFONT_ERROR_FUNCTIONPARAMETER;
	}
	*resultFontFiles = NULL;

	HKEY hKey;
	LONG regResult;
	DWORD totalValues = 0;
	DWORD maxValueNameChars = 0, maxValueDataBytes = 0;

	regResult = RegOpenKeyEx(HKEY_LOCAL_MACHINE, fontRegistryPath, 0, KEY_READ, &hKey);
	if (regResult != ERROR_SUCCESS) {
		return FCFONT_ERROR_WINAPI;
	}

	regResult = RegQueryInfoKey(hKey, NULL, NULL, NULL, NULL, NULL, NULL,
		&totalValues, &maxValueNameChars, &maxValueDataBytes, NULL, NULL);
	if (regResult != ERROR_SUCCESS || totalValues == 0) {
		RegCloseKey(hKey);
		return FCFONT_ERROR_WINAPI;
	}

	DWORD nameBufChars = maxValueNameChars + 1;
	LPTSTR valueName = (LPTSTR)malloc(nameBufChars * sizeof(TCHAR));
	LPBYTE valueData = (LPBYTE)malloc(maxValueDataBytes);

	if (!valueName || !valueData) {
		free(valueName); free(valueData);
		RegCloseKey(hKey);
		return FCFONT_ERROR_MALLOCOUTOFMEMORY;
	}

	DWORD validFontCount = 0;
	size_t totalNameChars = 0;
	size_t totalDataChars = 0;
	size_t prefixLen = _tcslen(fontPathPrefix);

	for (DWORD i = 0; i < totalValues; i++) {
		DWORD nameLenChars = nameBufChars;
		DWORD dataLenBytes = maxValueDataBytes;
		DWORD valueType = 0;

		regResult = RegEnumValue(hKey, i, valueName, &nameLenChars, NULL, &valueType, valueData, &dataLenBytes);
		if (regResult != ERROR_SUCCESS || valueType != REG_SZ) {
			continue;
		}

		validFontCount++;
		totalNameChars += (size_t)nameLenChars + 1u;

		size_t dataChars = (size_t)(dataLenBytes / sizeof(TCHAR));
		size_t actualDataLen = _tcslen((TCHAR*)valueData);

		if (_tcschr((TCHAR*)valueData, TEXT(':')) != NULL) {
			totalDataChars += actualDataLen + 1u; 
		}
		else {
			totalDataChars += prefixLen + actualDataLen + 1u; 
		}
	}

	if (validFontCount == 0) {
		free(valueName); free(valueData);
		RegCloseKey(hKey);
		return FCFONT_ERROR_TABLENOTFOUND;
	}

	size_t ptrSize = sizeof(FcFont_TrueType_systemFonts_t) + (validFontCount - 1u) * sizeof((*resultFontFiles)->mFont[0]);

	size_t totalArenaBytes = ptrSize + (totalNameChars + totalDataChars) * sizeof(TCHAR);

	FcFont_TrueType_systemFonts_t* mArrayFonts = (FcFont_TrueType_systemFonts_t*)malloc(totalArenaBytes);
	if (!mArrayFonts) {
		free(valueName); free(valueData);
		RegCloseKey(hKey);
		return FCFONT_ERROR_MALLOCOUTOFMEMORY;
	}

	mArrayFonts->mNumberFonts = validFontCount;

	TCHAR* pFreeNamePool = (TCHAR*)((uint8_t*)mArrayFonts + ptrSize);
	TCHAR* pFreeDataPool = pFreeNamePool + totalNameChars;

	DWORD writeIdx = 0;
	for (DWORD i = 0; i < totalValues; i++) {
		DWORD nameLenChars = nameBufChars;
		DWORD dataLenBytes = maxValueDataBytes;
		DWORD valueType = 0;

		regResult = RegEnumValue(hKey, i, valueName, &nameLenChars, NULL, &valueType, valueData, &dataLenBytes);
		if (regResult != ERROR_SUCCESS || valueType != REG_SZ) {
			continue; 
		}

		mArrayFonts->mFont[writeIdx].name = pFreeNamePool;
		mArrayFonts->mFont[writeIdx].data = pFreeDataPool;

		_tcscpy_s(pFreeNamePool, nameLenChars + 1u, valueName);
		pFreeNamePool += nameLenChars + 1u;

		LPTSTR srcDataStr = (LPTSTR)valueData;
		size_t actualDataLen = _tcslen(srcDataStr);

		if (_tcschr(srcDataStr, TEXT(':')) != NULL) {
			_tcscpy_s(pFreeDataPool, actualDataLen + 1u, srcDataStr);
			pFreeDataPool += actualDataLen + 1u;
		}
		else {
			size_t targetBufMax = prefixLen + actualDataLen + 1u;
			_tcscpy_s(pFreeDataPool, targetBufMax, fontPathPrefix);
			_tcscat_s(pFreeDataPool, targetBufMax, srcDataStr);
			pFreeDataPool += targetBufMax;
		}

		writeIdx++;
		if (writeIdx >= validFontCount) break;
	}

	free(valueName);
	free(valueData);
	RegCloseKey(hKey);

	*resultFontFiles = mArrayFonts;
	return FCFONT_ERROR_NOERROR;
}


FCFONTDEF FcError_t FcFont_GetSystemFontFile_malloc(const _TCHAR* fontName, _TCHAR** resultFontFile) {
	if (!fontName || !resultFontFile) {
		return FCFONT_ERROR_FUNCTIONPARAMETER;
	}
	*resultFontFile = NULL;

	HKEY hKey;
	LONG regResult;
	DWORD totalValues = 0;
	DWORD maxValueNameChars = 0, maxValueDataBytes = 0;

	regResult = RegOpenKeyEx(HKEY_LOCAL_MACHINE, fontRegistryPath, 0, KEY_READ, &hKey);
	if (regResult != ERROR_SUCCESS) {
		return FCFONT_ERROR_WINAPI;
	}

	regResult = RegQueryInfoKey(hKey, NULL, NULL, NULL, NULL, NULL, NULL,
		&totalValues, &maxValueNameChars, &maxValueDataBytes, NULL, NULL);
	if (regResult != ERROR_SUCCESS || totalValues == 0) {
		RegCloseKey(hKey);
		return FCFONT_ERROR_WINAPI;
	}

	DWORD nameBufChars = maxValueNameChars + 1;
	LPTSTR valueName = (LPTSTR)malloc(nameBufChars * sizeof(TCHAR));
	LPBYTE valueData = (LPBYTE)malloc(maxValueDataBytes);

	if (!valueName || !valueData) {
		free(valueName); free(valueData);
		RegCloseKey(hKey);
		return FCFONT_ERROR_MALLOCOUTOFMEMORY;
	}

	TCHAR fullTargetName[256];
	_stprintf_s(fullTargetName, 256, TEXT("%s (TrueType)"), fontName);

	DWORD valueIndex = 0;
	BOOL fontFound = FALSE;

	while (valueIndex < totalValues) {
		DWORD nameLenChars = nameBufChars;
		DWORD dataLenBytes = maxValueDataBytes;
		DWORD valueType = 0;

		regResult = RegEnumValue(hKey, valueIndex, valueName, &nameLenChars, NULL, &valueType, valueData, &dataLenBytes);
		valueIndex++;

		if (regResult == ERROR_NO_MORE_ITEMS) {
			break;
		}

		if (regResult != ERROR_SUCCESS || valueType != REG_SZ) {
			continue;
		}

		if (_tcsicmp(fullTargetName, valueName) == 0) {
			fontFound = TRUE;
			break;
		}

		if (_tcsicmp(fontName, valueName) == 0) {
			fontFound = TRUE;
			break;
		}
	}

	if (!fontFound) {
		free(valueName); free(valueData);
		RegCloseKey(hKey);
		return FCFONT_ERROR_TABLENOTFOUND;
	}

	TCHAR winDir[MAX_PATH];
	DWORD dirLength = GetWindowsDirectory(winDir, MAX_PATH);
	if (dirLength == 0) {
		free(valueName); free(valueData);
		RegCloseKey(hKey);
		return FCFONT_ERROR_WINAPI;
	}

	LPTSTR fontFileName = (LPTSTR)valueData;
	size_t fileNameLen = _tcslen(fontFileName);
	size_t finalPathMaxChars = 0;
	_TCHAR* ptrResultFontFile = NULL;

	if (_tcschr(fontFileName, TEXT(':')) != NULL) {
		finalPathMaxChars = fileNameLen + 1u;
		ptrResultFontFile = (_TCHAR*)calloc(finalPathMaxChars, sizeof(_TCHAR));
		if (ptrResultFontFile) {
			_tcscpy_s(ptrResultFontFile, finalPathMaxChars, fontFileName);
		}
	}
	else {
		size_t prefixLen = _tcslen(TEXT("\\Fonts\\"));
		finalPathMaxChars = (size_t)dirLength + prefixLen + fileNameLen + 1u;

		ptrResultFontFile = (_TCHAR*)calloc(finalPathMaxChars, sizeof(_TCHAR));
		if (ptrResultFontFile) {
			_tcscpy_s(ptrResultFontFile, finalPathMaxChars, winDir);
			_tcscat_s(ptrResultFontFile, finalPathMaxChars, TEXT("\\Fonts\\"));
			_tcscat_s(ptrResultFontFile, finalPathMaxChars, fontFileName);
		}
	}

	free(valueName);
	free(valueData);
	RegCloseKey(hKey);

	if (!ptrResultFontFile) {
		return FCFONT_ERROR_MALLOCOUTOFMEMORY;
	}

	*resultFontFile = ptrResultFontFile;
	return FCFONT_ERROR_NOERROR;
}

#endif

#if defined(linux) || defined(__linux)

#include <sys/types.h>  
#include <sys/stat.h>   
#include <fcntl.h>      
#include <dirent.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <stddef.h>
#include <errno.h>
#include <stdio.h>
#include <stdint.h>

static const char* fontDirectory[] = { "/usr/share/fonts", "/usr/local/share/fonts", "~/.fonts", "/system/fonts" };
static const char* fontConfigs[] = { "/etc/fonts/fonts.conf", "/etc/fonts/local.conf." };

FCFONTDEF FcError_t FcFont_GetSystemFonts_findfiles(size_t* numberFiles, size_t** namesOffsets, char** pFiles) {
	FcError_t mError;
	size_t m_numberDirs;
	size_t m_sizeNames;
	size_t m_sizeDirNames;
	size_t m_numberNames;
	size_t m_numberPath;
	size_t i, j0, j1, j2, j3, j4, m_nextOffset;
	size_t m_length;
	DIR* m_dir;

	char* m_names;
	size_t* m_namesOffsets;
	char* m_nameDirs;
	size_t* m_offsetDirs;

	char* temp;
	size_t* temp_offsets;
	size_t* temp_noffsets;
	struct dirent* entry;

	const char* homeDir;
	char* resolvedPath;
	const char* currentPathSource;

	char* statPathBuffer;
	struct stat statBuffer;
	int isDirectory;
	int isRegularFile;

	mError = FCFONT_ERROR_NOERROR;
	m_sizeNames = 256;
	m_sizeDirNames = 256;
	m_numberNames = 0;
	m_numberPath = sizeof(fontDirectory) / sizeof(fontDirectory[0]);
	m_nextOffset = 0;
	m_dir = NULL;
	statPathBuffer = NULL;

	m_names = (char*)calloc(1, m_sizeNames * sizeof(char));
	m_namesOffsets = NULL;
	m_nameDirs = (char*)calloc(1, m_sizeDirNames);
	m_offsetDirs = (size_t*)malloc(1 * sizeof(size_t));

	*numberFiles = 0;
	*namesOffsets = NULL;
	*pFiles = NULL;

	if (!m_names || !m_nameDirs || !m_offsetDirs) {
		mError = FCFONT_ERROR_MALLOCOUTOFMEMORY;
		goto gFindError;
	}

	for (j4 = 0; j4 < m_numberPath; j4++) {
		m_numberDirs = 1;

		temp_offsets = (size_t*)realloc(m_offsetDirs, 1 * sizeof(size_t));
		if (!temp_offsets) {
			mError = FCFONT_ERROR_MALLOCOUTOFMEMORY;
			goto gFindError;
		}
		m_offsetDirs = temp_offsets;
		m_offsetDirs[0] = 0;

		currentPathSource = fontDirectory[j4];
		resolvedPath = NULL;

		if (currentPathSource[0] == '~' && currentPathSource[1] == '/') {
			homeDir = getenv("HOME");
			if (homeDir) {
				size_t homeLen = strlen(homeDir);
				size_t subLen = strlen(currentPathSource + 1);
				resolvedPath = (char*)malloc(homeLen + subLen + 1);
				if (!resolvedPath) {
					mError = FCFONT_ERROR_MALLOCOUTOFMEMORY;
					goto gFindError;
				}
				strcpy(resolvedPath, homeDir);
				strcat(resolvedPath, currentPathSource + 1);
				currentPathSource = resolvedPath;
			}
		}

		m_length = strlen(currentPathSource);
		j0 = 0;

		do {
			if (j0 >= m_sizeDirNames) {
				m_sizeDirNames += m_length + 2;
				temp = (char*)realloc(m_nameDirs, m_sizeDirNames);
				if (!temp) {
					free(resolvedPath);
					mError = FCFONT_ERROR_MALLOCOUTOFMEMORY;
					goto gFindError;
				}
				m_nameDirs = temp;
			}
			for (j1 = 0; j0 < m_sizeDirNames && currentPathSource[j1]; j1++, j0++)
				m_nameDirs[j0] = currentPathSource[j1];
			if (j0 < m_sizeDirNames && currentPathSource[j1] == 0)
				m_nameDirs[j0] = 0;
		} while (j0 >= m_sizeDirNames);

		free(resolvedPath);
		resolvedPath = NULL;

		for (i = 0; i < m_numberDirs; i++) {
			j3 = m_offsetDirs[i];

			if ((m_dir = opendir(m_nameDirs + j3)) != NULL) {
				while ((entry = readdir(m_dir)) != NULL) {
					if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
						continue;

					m_length = strlen(entry->d_name);
					isDirectory = 0;
					isRegularFile = 0;

					if (entry->d_type == DT_DIR) {
						isDirectory = 1;
					}
					else if (entry->d_type == DT_REG) {
						isRegularFile = 1;
					}
					else if (entry->d_type == DT_UNKNOWN) {
						size_t parentLen = strlen(m_nameDirs + j3);
						statPathBuffer = (char*)malloc(parentLen + 1 + m_length + 1);
						if (!statPathBuffer) {
							closedir(m_dir);
							mError = FCFONT_ERROR_MALLOCOUTOFMEMORY;
							goto gFindError;
						}
						sprintf(statPathBuffer, "%s/%s", m_nameDirs + j3, entry->d_name);

						if (stat(statPathBuffer, &statBuffer) == 0) {
							if (S_ISDIR(statBuffer.st_mode)) {
								isDirectory = 1;
							}
							else if (S_ISREG(statBuffer.st_mode)) {
								isRegularFile = 1;
							}
						}
						free(statPathBuffer);
						statPathBuffer = NULL;
					}

					if (isDirectory) {
						if (m_numberDirs > 1) {
							j0 = m_offsetDirs[m_numberDirs - 1] + strlen(m_nameDirs + m_offsetDirs[m_numberDirs - 1]) + 1;
						}
						else {
							j0 = strlen(m_nameDirs) + 1;
						}

						j2 = j3;
						j1 = 0;
						do {
							if (j0 >= m_sizeDirNames) {
								m_sizeDirNames += m_length + 2;
								temp = (char*)realloc(m_nameDirs, m_sizeDirNames);
								if (!temp) {
									closedir(m_dir);
									mError = FCFONT_ERROR_MALLOCOUTOFMEMORY;
									goto gFindError;
								}
								m_nameDirs = temp;
							}
							for (; j0 < m_sizeDirNames && m_nameDirs[j2]; j0++, j2++)
								m_nameDirs[j0] = m_nameDirs[j2];
							if (j0 < m_sizeDirNames && m_nameDirs[j2] == 0 && j1 == 0)
								m_nameDirs[j0++] = '/';
							for (; j0 < m_sizeDirNames && entry->d_name[j1]; j1++, j0++)
								m_nameDirs[j0] = entry->d_name[j1];
						} while (j0 >= m_sizeDirNames);

						m_nameDirs[j0] = 0;
						m_numberDirs++;

						temp_offsets = (size_t*)realloc(m_offsetDirs, m_numberDirs * sizeof(size_t));
						if (!temp_offsets) { closedir(m_dir); mError = FCFONT_ERROR_MALLOCOUTOFMEMORY; goto gFindError; }
						m_offsetDirs = temp_offsets;

						m_offsetDirs[m_numberDirs - 1] = j0 - (strlen(m_nameDirs + j3) + 1 + m_length);
					}
					else if (isRegularFile) {
						if (m_length < 4)
							continue;
						if (entry->d_name[m_length - 1] != 'f' ||
							entry->d_name[m_length - 2] != 't' ||
							entry->d_name[m_length - 3] != 't' ||
							entry->d_name[m_length - 4] != '.')
							continue;

						j0 = m_nextOffset;
						j2 = j3;
						j1 = 0;
						do {
							if (j0 >= m_sizeNames) {
								m_sizeNames += m_length + 2;
								temp = (char*)realloc(m_names, m_sizeNames);
								if (!temp) {
									closedir(m_dir);
									mError = FCFONT_ERROR_MALLOCOUTOFMEMORY;
									goto gFindError;
								}
								m_names = temp;
							}
							for (; j0 < m_sizeNames && m_nameDirs[j2]; j0++, j2++)
								m_names[j0] = m_nameDirs[j2];
							if (j0 < m_sizeNames && m_nameDirs[j2] == 0 && j1 == 0)
								m_names[j0++] = '/';
							for (; j0 < m_sizeNames && entry->d_name[j1]; j1++, j0++)
								m_names[j0] = entry->d_name[j1];
						} while (j0 >= m_sizeNames);

						m_names[j0] = 0;
						m_numberNames++;

						temp_noffsets = (size_t*)realloc(m_namesOffsets, m_numberNames * sizeof(size_t));
						if (!temp_noffsets) {
							closedir(m_dir);
							mError = FCFONT_ERROR_MALLOCOUTOFMEMORY;
							goto gFindError;
						}

						m_namesOffsets = temp_noffsets;
						m_namesOffsets[m_numberNames - 1] = m_nextOffset;
						m_nextOffset = j0 + 1;
					}
				}
				closedir(m_dir);
			}
		}
	}
	free(m_nameDirs);
	free(m_offsetDirs);
	*numberFiles = m_numberNames;
	*namesOffsets = m_namesOffsets;
	*pFiles = m_names;
	return mError;
gFindError:
	free(statPathBuffer);
	free(m_nameDirs);
	free(m_offsetDirs);
	free(m_namesOffsets);
	free(m_names);
	*numberFiles = 0;
	*namesOffsets = NULL;
	*pFiles = NULL;
	return mError;
}


FCFONTDEF FcError_t FcFont_GetSystemFonts_malloc(FcFont_TrueType_systemFonts_t** resultFontFiles) {
	FcError_t mError;
	char* mNames;
	FcFont_TrueType_systemFonts_t* m_font;
	uint32_t i, j;
	size_t* m_namesOffset;
	size_t m_numberFiles;
	size_t last_file_offset;
	size_t total_strings_size;
	size_t base_struct_size;
	size_t extra_elements_size;
	size_t total_malloc_size;
	char* string_arena_start;

	m_font = NULL;
	m_namesOffset = NULL;
	mNames = NULL;
	m_numberFiles = 0;
	mError = FCFONT_ERROR_NOERROR;

	mError = FcFont_GetSystemFonts_findfiles(&m_numberFiles, &m_namesOffset, &mNames);
	if (mError != FCFONT_ERROR_NOERROR) {
		mError = FCFONT_ERROR_FcFont_GetSystemFonts_malloc;
		goto gMallocError;
	}

	if (!mNames || m_numberFiles == 0) {
		free(m_namesOffset);
		free(mNames);
		*resultFontFiles = NULL;
		return FCFONT_ERROR_NOERROR;
	}

	last_file_offset = m_namesOffset[m_numberFiles - 1];
	total_strings_size = last_file_offset + strlen(mNames + last_file_offset) + 1;

	base_struct_size = sizeof(FcFont_TrueType_systemFonts_t);
	extra_elements_size = (m_numberFiles - 1) * sizeof(m_font->mFont[0]);
	total_malloc_size = base_struct_size + extra_elements_size + total_strings_size;

	m_font = (FcFont_TrueType_systemFonts_t*)malloc(total_malloc_size);
	if (!m_font) {
		mError = FCFONT_ERROR_FcFont_GetSystemFonts_malloc;
		goto gMallocError;
	}

	m_font->mNumberFonts = m_numberFiles;

	string_arena_start = (char*)m_font + base_struct_size + extra_elements_size;

	memcpy(string_arena_start, mNames, total_strings_size);

	for (i = 0; i < m_numberFiles; i++) {
		m_font->mFont[i].data = (_TCHAR*)(string_arena_start + m_namesOffset[i]);
	}

	for (i = 1; i < m_numberFiles; i++) {
		j = (uint32_t)(m_namesOffset[i] - 1);
		while (j > m_namesOffset[i - 1] && string_arena_start[j] != '/') {
			j--;
		}
		if (string_arena_start[j] == '/') {
			m_font->mFont[i - 1].name = (_TCHAR*)(string_arena_start + j + 1);
		}
		else {
			m_font->mFont[i - 1].name = (_TCHAR*)(string_arena_start + j);
		}
	}

	if (total_strings_size > 0) {
		j = (uint32_t)(total_strings_size - 1);
		while (j > m_namesOffset[m_numberFiles - 1] && string_arena_start[j] != '/') {
			j--;
		}
		if (string_arena_start[j] == '/') {
			m_font->mFont[m_numberFiles - 1].name = (_TCHAR*)(string_arena_start + j + 1);
		}
		else {
			m_font->mFont[m_numberFiles - 1].name = (_TCHAR*)(string_arena_start + j);
		}
	}

gMallocError:
	free(m_namesOffset);
	free(mNames);

	*resultFontFiles = m_font;

	return mError;
}
#endif




#endif