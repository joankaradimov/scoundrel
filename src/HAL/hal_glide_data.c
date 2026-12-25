/* hal_glide.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

float hal_glide_one = 1.0f;
float hal_glide_maxalpha = 255.0f;
float hal_glide_snapbias = 786432.0f;
float hal_glide_posscale = 0.00390625f;
byte hal_glide_clipbits[6] = {32, 2, 4, 8, 16, 1};
hal_glide_resolution hal_glide_resolutions[17] = {
    {.width = 320, .height = 200},
    {.res = 1, .width = 320, .height = 240},
    {.res = 2, .width = 400, .height = 256},
    {.res = 3, .width = 512, .height = 384},
    {.res = 4, .width = 640, .height = 200},
    {.res = 5, .width = 640, .height = 350},
    {.res = 6, .width = 640, .height = 400},
    {.res = 7, .width = 640, .height = 480},
    {.res = 8, .width = 800, .height = 600},
    {.res = 9, .width = 960, .height = 720},
    {.res = 10, .width = 856, .height = 480},
    {.res = 11, .width = 512, .height = 256},
    {.res = 12, .width = 1024, .height = 768},
    {.res = 13, .width = 1280, .height = 1024},
    {.res = 14, .width = 1600, .height = 1200},
    {.res = 15, .width = 400, .height = 300}
};
float *hal_glide_projmatrix;
short hal_glide_sorttri_cur;
short hal_glide_sorttri_prev;
short hal_glide_sorttri_num;
short hal_glide_sorttri_head;
float hal_glide_matrix[16];
byte hal_glide_sortorder;
int hal_glide_cliplist_a[10];
int hal_glide_cliplist_b[10];
hal_glide_sorttri hal_glide_sorttris[128];
byte hal_glide_lockmode;
boot_display_mode hal_glide_modes[4][2];
undefined DAT_006d132a;
HMODULE hal_glide_dll;
PFN_ConvertAndDownloadRle ConvertAndDownloadRle;
PFN_grAADrawLine grAADrawLine;
PFN_grAADrawPoint grAADrawPoint;
PFN_grAADrawPolygon grAADrawPolygon;
PFN_grAADrawPolygonVertexList grAADrawPolygonVertexList;
PFN_grAADrawTriangle grAADrawTriangle;
PFN_grAlphaBlendFunction grAlphaBlendFunction;
PFN_grAlphaCombine grAlphaCombine;
PFN_grAlphaControlsITRGBLighting grAlphaControlsITRGBLighting;
PFN_grAlphaTestFunction grAlphaTestFunction;
PFN_grAlphaTestReferenceValue grAlphaTestReferenceValue;
PFN_grBufferClear grBufferClear;
PFN_grBufferNumPending grBufferNumPending;
PFN_grBufferSwap grBufferSwap;
PFN_grCheckForRoom grCheckForRoom;
PFN_grChromakeyMode grChromakeyMode;
PFN_grChromakeyValue grChromakeyValue;
PFN_grClipWindow grClipWindow;
PFN_grColorCombine grColorCombine;
PFN_grColorMask grColorMask;
PFN_grConstantColorValue grConstantColorValue;
PFN_grConstantColorValue4 grConstantColorValue4;
PFN_grCullMode grCullMode;
PFN_grDepthBiasLevel grDepthBiasLevel;
PFN_grDepthBufferFunction grDepthBufferFunction;
PFN_grDepthBufferMode grDepthBufferMode;
PFN_grDepthMask grDepthMask;
PFN_grDisableAllEffects grDisableAllEffects;
PFN_grDitherMode grDitherMode;
PFN_grDrawLine grDrawLine;
PFN_grDrawPlanarPolygon grDrawPlanarPolygon;
PFN_grDrawPlanarPolygonVertexList grDrawPlanarPolygonVertexList;
PFN_grDrawPoint grDrawPoint;
PFN_grDrawPolygon grDrawPolygon;
PFN_grDrawPolygonVertexList grDrawPolygonVertexList;
PFN_grDrawTriangle grDrawTriangle;
PFN_grErrorSetCallback grErrorSetCallback;
PFN_grFogColorValue grFogColorValue;
PFN_grFogMode grFogMode;
PFN_grFogTable grFogTable;
PFN_grGammaCorrectionValue grGammaCorrectionValue;
PFN_grGlideGetState grGlideGetState;
PFN_grGlideGetVersion grGlideGetVersion;
PFN_grGlideInit grGlideInit;
PFN_grGlideSetState grGlideSetState;
PFN_grGlideShamelessPlug grGlideShamelessPlug;
PFN_grGlideShutdown grGlideShutdown;
PFN_grHints grHints;
PFN_grLfbConstantAlpha grLfbConstantAlpha;
PFN_grLfbConstantDepth grLfbConstantDepth;
PFN_grLfbLock grLfbLock;
PFN_grLfbReadRegion grLfbReadRegion;
PFN_grLfbUnlock grLfbUnlock;
PFN_grLfbWriteColorFormat grLfbWriteColorFormat;
PFN_grLfbWriteColorSwizzle grLfbWriteColorSwizzle;
PFN_grLfbWriteRegion grLfbWriteRegion;
PFN_grRenderBuffer grRenderBuffer;
PFN_grResetTriStats grResetTriStats;
PFN_grSplash grSplash;
PFN_grSstControl grSstControl;
PFN_grSstIdle grSstIdle;
PFN_grSstIsBusy grSstIsBusy;
PFN_grSstOrigin grSstOrigin;
PFN_grSstPerfStats grSstPerfStats;
PFN_grSstQueryBoards grSstQueryBoards;
PFN_grSstQueryHardware grSstQueryHardware;
PFN_grSstResetPerfStats grSstResetPerfStats;
PFN_grSstScreenHeight grSstScreenHeight;
PFN_grSstScreenWidth grSstScreenWidth;
PFN_grSstSelect grSstSelect;
PFN_grSstStatus grSstStatus;
PFN_grSstVRetraceOn grSstVRetraceOn;
PFN_grSstVideoLine grSstVideoLine;
PFN_grSstWinClose grSstWinClose;
PFN_grSstWinOpen grSstWinOpen;
PFN_grTexCalcMemRequired grTexCalcMemRequired;
PFN_grTexClampMode grTexClampMode;
PFN_grTexCombine grTexCombine;
PFN_grTexCombineFunction grTexCombineFunction;
PFN_grTexDetailControl grTexDetailControl;
PFN_grTexDownloadMipMap grTexDownloadMipMap;
PFN_grTexDownloadMipMapLevel grTexDownloadMipMapLevel;
PFN_grTexDownloadMipMapLevelPartial grTexDownloadMipMapLevelPartial;
PFN_grTexDownloadTable grTexDownloadTable;
PFN_grTexDownloadTablePartial grTexDownloadTablePartial;
PFN_grTexFilterMode grTexFilterMode;
PFN_grTexLodBiasValue grTexLodBiasValue;
PFN_grTexMaxAddress grTexMaxAddress;
PFN_grTexMinAddress grTexMinAddress;
PFN_grTexMipMapMode grTexMipMapMode;
PFN_grTexMultibase grTexMultibase;
PFN_grTexMultibaseAddress grTexMultibaseAddress;
PFN_grTexNCCTable grTexNCCTable;
PFN_grTexSource grTexSource;
PFN_grTexTextureMemRequired grTexTextureMemRequired;
PFN_grTriStats grTriStats;
PFN_gu3dfGetInfo gu3dfGetInfo;
PFN_gu3dfLoad gu3dfLoad;
PFN_guAADrawTriangleWithClip guAADrawTriangleWithClip;
PFN_guAlphaSource guAlphaSource;
PFN_guColorCombineFunction guColorCombineFunction;
PFN_guDrawPolygonVertexListWithClip guDrawPolygonVertexListWithClip;
PFN_guDrawTriangleWithClip guDrawTriangleWithClip;
PFN_guEncodeRLE16 guEncodeRLE16;
PFN_guEndianSwapBytes guEndianSwapBytes;
PFN_guEndianSwapWords guEndianSwapWords;
PFN_guFogGenerateExp guFogGenerateExp;
PFN_guFogGenerateExp2 guFogGenerateExp2;
PFN_guFogGenerateLinear guFogGenerateLinear;
PFN_guFogTableIndexToW guFogTableIndexToW;
PFN_guTexAllocateMemory guTexAllocateMemory;
PFN_guTexChangeAttributes guTexChangeAttributes;
PFN_guTexCombineFunction guTexCombineFunction;
PFN_guTexCreateColorMipMap guTexCreateColorMipMap;
PFN_guTexDownloadMipMap guTexDownloadMipMap;
PFN_guTexDownloadMipMapLevel guTexDownloadMipMapLevel;
PFN_guTexGetCurrentMipMap guTexGetCurrentMipMap;
PFN_guTexGetMipMapInfo guTexGetMipMapInfo;
PFN_guTexMemQueryAvail guTexMemQueryAvail;
PFN_guTexMemReset guTexMemReset;
PFN_guTexSource guTexSource;
bool hal_glide_loaded;
hal_glide_stateflags hal_glide_state;
short hal_glide_bordertop;
short hal_glide_borderbottom;
GrScreenResolution_t hal_glide_curres;
byte hal_glide_board;
float hal_glide_fixedoow;
float hal_glide_nearclip;
float hal_glide_farclip;
float hal_glide_wscale;
float hal_glide_oowscale;
float hal_glide_fogstart;
float hal_glide_fogend;
float hal_glide_fogstartdepth;
float hal_glide_fogenddepth;
float hal_glide_fogscale;
int hal_glide_vtx_num;
float hal_glide_centerx;
float hal_glide_centery;
float hal_glide_roundcenterx;
float hal_glide_roundcentery;
float hal_glide_scalex;
float hal_glide_scaley;
hal_xvertex *hal_glide_xverts;
GrVertex *hal_glide_verts;
hal_glide_texture *hal_glide_curtexture;
byte hal_glide_tmu;
hal_material_desc *hal_glide_curmaterial;
byte hal_glide_lighting;
char hal_glide_splashenv[1024];
