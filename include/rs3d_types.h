/* The program's types, with the offset of each member and the size of each record. */
#pragma once
#include "rs3d_base.h"

/* records, declared */
typedef struct _winnt_h__RTL_CRITICAL_SECTION _winnt_h__RTL_CRITICAL_SECTION;
typedef struct ACRAFT_GUN_TYPE ACRAFT_GUN_TYPE;
typedef struct ACRAFT_OBJECT_VARS ACRAFT_OBJECT_VARS;
typedef struct ACRAFT_SHADOW_TYPE ACRAFT_SHADOW_TYPE;
typedef struct ACRAFT_SHOT_TYPE ACRAFT_SHOT_TYPE;
typedef struct ADSR_INFO ADSR_INFO;
typedef struct AI_CHASE AI_CHASE;
typedef struct AI_CONE_QUERY AI_CONE_QUERY;
typedef struct AI_EVENT_DAMAGE AI_EVENT_DAMAGE;
typedef union AI_EVENT_KIND AI_EVENT_KIND;
typedef struct AI_EVENT_MSG AI_EVENT_MSG;
typedef struct AI_EVENT_PART AI_EVENT_PART;
typedef struct AI_EVENT_SET_SPEED AI_EVENT_SET_SPEED;
typedef struct AI_EVENT_SPEED AI_EVENT_SPEED;
typedef struct AI_EVENT_TOW AI_EVENT_TOW;
typedef struct AI_EVENT_USER AI_EVENT_USER;
typedef struct AI_EVENT_WAIT AI_EVENT_WAIT;
typedef struct AI_EVENT_WEAPON AI_EVENT_WEAPON;
typedef struct AI_GUN AI_GUN;
typedef union AI_HEALTH AI_HEALTH;
typedef union AI_MOVE AI_MOVE;
typedef struct AI_PROBE AI_PROBE;
typedef struct AI_PROBE_GROUP AI_PROBE_GROUP;
typedef struct AI_RAY_QUERY AI_RAY_QUERY;
typedef struct AI_SPLINE AI_SPLINE;
typedef struct AI_TARGET AI_TARGET;
typedef struct AI_VARS AI_VARS;
typedef struct AI_WANDER AI_WANDER;
typedef union AI_WANDER_AREA AI_WANDER_AREA;
typedef struct ATAT_OBJECT_VARS ATAT_OBJECT_VARS;
typedef struct ATPT_OBJECT_VARS ATPT_OBJECT_VARS;
typedef struct ATST_OBJECT_VARS ATST_OBJECT_VARS;
typedef struct AWING_VARS AWING_VARS;
typedef struct BLOB_NEW_MSG BLOB_NEW_MSG;
typedef struct BLOB_VARS BLOB_VARS;
typedef struct BOMB_VARS BOMB_VARS;
typedef struct CALLSTACK CALLSTACK;
typedef struct COCKPIT_LAMP COCKPIT_LAMP;
typedef struct COCKPIT_LOOK_LIMIT COCKPIT_LOOK_LIMIT;
typedef struct COCKPIT_VARS COCKPIT_VARS;
typedef struct COLLISION_MSG COLLISION_MSG;
typedef struct CONVOY_AI_VARS CONVOY_AI_VARS;
typedef struct CONVOY_GUNS CONVOY_GUNS;
typedef struct CONVOY_OBJECT_VARS CONVOY_OBJECT_VARS;
typedef struct CONVOY_SHADOW_TYPE CONVOY_SHADOW_TYPE;
typedef struct CONVOY_SHOT_TYPE CONVOY_SHOT_TYPE;
typedef struct CRAFT_FX_VARS CRAFT_FX_VARS;
typedef struct CTRL_DEST CTRL_DEST;
typedef struct CTRL_SOURCE CTRL_SOURCE;
typedef struct D3DSTATS D3DSTATS;
typedef struct DAMAGE_MSG DAMAGE_MSG;
typedef struct DAMAGE_REQUEST_MSG DAMAGE_REQUEST_MSG;
typedef struct DATA_TAB DATA_TAB;
typedef struct DDGAMMARAMP DDGAMMARAMP;
typedef struct DEBRIS_NEW_MSG DEBRIS_NEW_MSG;
typedef struct DEBRIS_VARS DEBRIS_VARS;
typedef struct DICONDITION DICONDITION;
typedef struct DIDEVCAPS DIDEVCAPS;
typedef struct DIDEVICEINSTANCEA DIDEVICEINSTANCEA;
typedef struct DIDEVICEINSTANCE_DX3A DIDEVICEINSTANCE_DX3A;
typedef struct DIDEVICEOBJECTDATA DIDEVICEOBJECTDATA;
typedef struct DIDEVICEOBJECTINSTANCEA DIDEVICEOBJECTINSTANCEA;
typedef struct DIEFFECT DIEFFECT;
typedef struct DIEFFECTINFOA DIEFFECTINFOA;
typedef struct DIEFFECT_DX5 DIEFFECT_DX5;
typedef struct DIEFFESCAPE DIEFFESCAPE;
typedef struct DIENVELOPE DIENVELOPE;
typedef struct DIJOYSTATE DIJOYSTATE;
typedef struct DIMOUSESTATE DIMOUSESTATE;
typedef struct DIPERIODIC DIPERIODIC;
typedef struct DIPROPDWORD DIPROPDWORD;
typedef struct DIPROPHEADER DIPROPHEADER;
typedef struct DIPROPRANGE DIPROPRANGE;
typedef struct DLIGHT_MSG DLIGHT_MSG;
typedef struct DLIGHT_VARS DLIGHT_VARS;
typedef struct DRAW_MSG DRAW_MSG;
typedef struct DROID_OBJECT_VARS DROID_OBJECT_VARS;
typedef struct ENGINE_SOUND_TYPE ENGINE_SOUND_TYPE;
typedef struct ENGINE_SOUND_VARS ENGINE_SOUND_VARS;
typedef struct EXPLOSION_NEW_MSG EXPLOSION_NEW_MSG;
typedef struct EXPLOSION_VARS EXPLOSION_VARS;
typedef struct ExplanationLine ExplanationLine;
typedef struct FALCON_VARS FALCON_VARS;
typedef struct FLASH_NEW_MSG FLASH_NEW_MSG;
typedef struct FLASH_VARS FLASH_VARS;
typedef struct FX_DATA FX_DATA;
typedef struct FX_TAB FX_TAB;
typedef struct GENERIC_OBJECT_VARS GENERIC_OBJECT_VARS;
typedef struct GENV_OBJECT_VARS GENV_OBJECT_VARS;
typedef struct GENV_SHADOW_TYPE GENV_SHADOW_TYPE;
typedef struct GEN_OBJECT_VARS GEN_OBJECT_VARS;
typedef union GROUP_BODY GROUP_BODY;
typedef struct GROUP_DATA GROUP_DATA;
typedef struct GROUP_FX GROUP_FX;
typedef struct GROUP_SONG GROUP_SONG;
typedef struct GTURRET_OBJECT_VARS GTURRET_OBJECT_VARS;
typedef struct GrAT3DConfig_St GrAT3DConfig_St;
typedef struct GrHwConfiguration GrHwConfiguration;
typedef struct GrLfbInfo_t GrLfbInfo_t;
typedef struct GrMipMapInfo GrMipMapInfo;
typedef struct GrSst96Config_St GrSst96Config_St;
typedef struct GrSstPerfStats_s GrSstPerfStats_s;
typedef struct GrTMUConfig_St GrTMUConfig_St;
typedef struct GrTexInfo GrTexInfo;
typedef struct GrTmuVertex GrTmuVertex;
typedef struct GrVertex GrVertex;
typedef struct GrVoodooConfig_St GrVoodooConfig_St;
typedef struct Gu3dfHeader Gu3dfHeader;
typedef struct Gu3dfInfo Gu3dfInfo;
typedef struct GuNccTable GuNccTable;
typedef struct GuTexPalette GuTexPalette;
typedef union GuTexTable GuTexTable;
typedef struct HBRUSH__ HBRUSH__;
typedef struct HDC__ HDC__;
typedef struct HICON__ HICON__;
typedef struct HINSTANCE__ HINSTANCE__;
typedef struct HKEY__ HKEY__;
typedef struct HMENU__ HMENU__;
typedef struct HMONITOR__ HMONITOR__;
typedef struct HWND__ HWND__;
typedef struct IDirect3D IDirect3D;
typedef struct IDirect3D2 IDirect3D2;
typedef struct IDirect3D2Vtbl IDirect3D2Vtbl;
typedef struct IDirect3D3 IDirect3D3;
typedef struct IDirect3D3Vtbl IDirect3D3Vtbl;
typedef struct IDirect3DDevice IDirect3DDevice;
typedef struct IDirect3DDevice2 IDirect3DDevice2;
typedef struct IDirect3DDevice2Vtbl IDirect3DDevice2Vtbl;
typedef struct IDirect3DDevice3 IDirect3DDevice3;
typedef struct IDirect3DDevice3Vtbl IDirect3DDevice3Vtbl;
typedef struct IDirect3DDeviceVtbl IDirect3DDeviceVtbl;
typedef struct IDirect3DExecuteBuffer IDirect3DExecuteBuffer;
typedef struct IDirect3DExecuteBufferVtbl IDirect3DExecuteBufferVtbl;
typedef struct IDirect3DLight IDirect3DLight;
typedef struct IDirect3DLightVtbl IDirect3DLightVtbl;
typedef struct IDirect3DMaterial IDirect3DMaterial;
typedef struct IDirect3DMaterial2 IDirect3DMaterial2;
typedef struct IDirect3DMaterial2Vtbl IDirect3DMaterial2Vtbl;
typedef struct IDirect3DMaterial3 IDirect3DMaterial3;
typedef struct IDirect3DMaterial3Vtbl IDirect3DMaterial3Vtbl;
typedef struct IDirect3DMaterialVtbl IDirect3DMaterialVtbl;
typedef struct IDirect3DTexture IDirect3DTexture;
typedef struct IDirect3DTexture2 IDirect3DTexture2;
typedef struct IDirect3DTexture2Vtbl IDirect3DTexture2Vtbl;
typedef struct IDirect3DTextureVtbl IDirect3DTextureVtbl;
typedef struct IDirect3DVertexBuffer IDirect3DVertexBuffer;
typedef struct IDirect3DVertexBufferVtbl IDirect3DVertexBufferVtbl;
typedef struct IDirect3DViewport IDirect3DViewport;
typedef struct IDirect3DViewport2 IDirect3DViewport2;
typedef struct IDirect3DViewport2Vtbl IDirect3DViewport2Vtbl;
typedef struct IDirect3DViewport3 IDirect3DViewport3;
typedef struct IDirect3DViewport3Vtbl IDirect3DViewport3Vtbl;
typedef struct IDirect3DViewportVtbl IDirect3DViewportVtbl;
typedef struct IDirect3DVtbl IDirect3DVtbl;
typedef struct IDirectDraw IDirectDraw;
typedef struct IDirectDraw4 IDirectDraw4;
typedef struct IDirectDraw4Vtbl IDirectDraw4Vtbl;
typedef struct IDirectDrawClipper IDirectDrawClipper;
typedef struct IDirectDrawClipperVtbl IDirectDrawClipperVtbl;
typedef struct IDirectDrawGammaControl IDirectDrawGammaControl;
typedef struct IDirectDrawGammaControlVtbl IDirectDrawGammaControlVtbl;
typedef struct IDirectDrawPalette IDirectDrawPalette;
typedef struct IDirectDrawPaletteVtbl IDirectDrawPaletteVtbl;
typedef struct IDirectDrawSurface IDirectDrawSurface;
typedef struct IDirectDrawSurface4 IDirectDrawSurface4;
typedef struct IDirectDrawSurface4Vtbl IDirectDrawSurface4Vtbl;
typedef struct IDirectDrawSurfaceVtbl IDirectDrawSurfaceVtbl;
typedef struct IDirectDrawVtbl IDirectDrawVtbl;
typedef struct IDirectInputA IDirectInputA;
typedef struct IDirectInputAVtbl IDirectInputAVtbl;
typedef struct IDirectInputDevice2A IDirectInputDevice2A;
typedef struct IDirectInputDevice2AVtbl IDirectInputDevice2AVtbl;
typedef struct IDirectInputDeviceA IDirectInputDeviceA;
typedef struct IDirectInputDeviceAVtbl IDirectInputDeviceAVtbl;
typedef struct IDirectInputEffect IDirectInputEffect;
typedef struct IDirectInputEffectVtbl IDirectInputEffectVtbl;
typedef struct INTERCEPTOR_VARS INTERCEPTOR_VARS;
typedef struct ITEM_OBJECT_VARS ITEM_OBJECT_VARS;
typedef struct IUnknown IUnknown;
typedef struct IUnknownVtbl IUnknownVtbl;
typedef struct JHUFF_TBL JHUFF_TBL;
typedef struct JQUANT_TBL JQUANT_TBL;
typedef struct KEYMAP KEYMAP;
typedef struct LASER_VARS LASER_VARS;
typedef struct LAYER LAYER;
typedef struct LAYER_TAB LAYER_TAB;
typedef struct LecShare_Entry LecShare_Entry;
typedef struct LecShare_Library LecShare_Library;
typedef struct LecShare_ModuleEntry LecShare_ModuleEntry;
typedef struct LecShare_ModuleInterface LecShare_ModuleInterface;
typedef struct LecShare_Registry LecShare_Registry;
typedef struct LecShare_ServiceTable LecShare_ServiceTable;
typedef struct LecShare_Subscription LecShare_Subscription;
typedef struct MAC_MAINTAB MAC_MAINTAB;
typedef struct MAC_SUBTAB MAC_SUBTAB;
typedef union MEM_BODY MEM_BODY;
typedef struct MEM_DATA MEM_DATA;
typedef struct MEM_LAYER MEM_LAYER;
typedef struct MIDISETUP MIDISETUP;
typedef struct MIDI_CHANNEL_SETUP MIDI_CHANNEL_SETUP;
typedef struct MISSILE_MSG MISSILE_MSG;
typedef struct MISSILE_VARS MISSILE_VARS;
typedef struct MSTEP MSTEP;
typedef struct NABOO_VARS NABOO_VARS;
typedef struct OBJECT_TYPE_MSG OBJECT_TYPE_MSG;
typedef struct OBJGEN_NEW_MSG OBJGEN_NEW_MSG;
typedef struct OBSTACLE_OBJECT_VARS OBSTACLE_OBJECT_VARS;
typedef struct PGEN_OBJECT_VARS PGEN_OBJECT_VARS;
typedef struct POOL_DATA POOL_DATA;
typedef struct PlayerProfile PlayerProfile;
typedef struct PlayerSettings PlayerSettings;
typedef struct RDISH_OBJECT_VARS RDISH_OBJECT_VARS;
typedef struct RUN_LIST RUN_LIST;
typedef struct ResModeInfo ResModeInfo;
typedef struct SAL_MIX0_VOICE SAL_MIX0_VOICE;
typedef union SAL_MIX1_DPOP SAL_MIX1_DPOP;
typedef struct SAL_MIX1_DPOP_FLOAT SAL_MIX1_DPOP_FLOAT;
typedef struct SAL_MIX1_DPOP_INT SAL_MIX1_DPOP_INT;
typedef union SAL_MIX1_DPOP_SUM SAL_MIX1_DPOP_SUM;
typedef struct SAL_MIX1_PARA SAL_MIX1_PARA;
typedef union SAL_MIX1_RAMP SAL_MIX1_RAMP;
typedef struct SAL_MIX1_RAMP_FLOAT SAL_MIX1_RAMP_FLOAT;
typedef struct SAL_MIX1_RAMP_INT SAL_MIX1_RAMP_INT;
typedef struct SAL_MIX1_VOICE SAL_MIX1_VOICE;
typedef struct SAL_REVERB SAL_REVERB;
typedef struct SAMPLE_HEADER SAMPLE_HEADER;
typedef struct SAMPLE_INFO SAMPLE_INFO;
typedef struct SAMPLE_TAB SAMPLE_TAB;
typedef struct SDIR_DATA SDIR_DATA;
typedef struct SEQ_ARR SEQ_ARR;
typedef struct SEQ_ARRTRACK SEQ_ARRTRACK;
typedef struct SEQ_INSTANCE SEQ_INSTANCE;
typedef struct SEQ_MTRACK_DATA SEQ_MTRACK_DATA;
typedef struct SEQ_NOTE SEQ_NOTE;
typedef struct SEQ_NOTE_DATA SEQ_NOTE_DATA;
typedef struct SEQ_PAGE SEQ_PAGE;
typedef struct SEQ_PATTERN SEQ_PATTERN;
typedef struct SEQ_TENTRY SEQ_TENTRY;
typedef struct SEQ_TENTRY_ADD SEQ_TENTRY_ADD;
typedef union SEQ_TENTRY_ARG SEQ_TENTRY_ARG;
typedef struct SEQ_TRACK SEQ_TRACK;
typedef struct SFX_DETACH_END_MSG SFX_DETACH_END_MSG;
typedef struct SFX_DETACH_NEW_MSG SFX_DETACH_NEW_MSG;
typedef struct SFX_DETACH_VARS SFX_DETACH_VARS;
typedef struct SFX_ION_SPARK_NEW_MSG SFX_ION_SPARK_NEW_MSG;
typedef struct SFX_ION_SPARK_VARS SFX_ION_SPARK_VARS;
typedef struct SFX_MODEL_FLAGS SFX_MODEL_FLAGS;
typedef struct SHIELD_NEW_MSG SHIELD_NEW_MSG;
typedef struct SHIELD_OBJECT_VARS SHIELD_OBJECT_VARS;
typedef struct SHOCK_NEW_MSG SHOCK_NEW_MSG;
typedef struct SHOCK_VARS SHOCK_VARS;
typedef struct SHUTTLE_OBJECT_VARS SHUTTLE_OBJECT_VARS;
typedef struct SMOKE_NEW_MSG SMOKE_NEW_MSG;
typedef struct SND_CROSSFADE SND_CROSSFADE;
typedef struct SND_EMITTER SND_EMITTER;
typedef struct SND_LISTENER SND_LISTENER;
typedef struct SND_PLAYBACKINFO SND_PLAYBACKINFO;
typedef struct SND_PLAYPARA SND_PLAYPARA;
typedef struct SND_REVERB SND_REVERB;
typedef struct SND_SEQVOLDEF SND_SEQVOLDEF;
typedef struct SOUNDBOX_OBJECT_VARS SOUNDBOX_OBJECT_VARS;
typedef struct SPEEDER_VARS SPEEDER_VARS;
typedef struct START_GROUP START_GROUP;
typedef struct START_LIST START_LIST;
typedef struct STREAM_INFO STREAM_INFO;
typedef struct SYNTHMasterFader SYNTHMasterFader;
typedef struct SYNTH_LFO SYNTH_LFO;
typedef struct SYNTH_VOICE SYNTH_VOICE;
typedef struct SYNTH_VOICE_SETUP SYNTH_VOICE_SETUP;
typedef union SstBoard_u SstBoard_u;
typedef struct T16_VARS T16_VARS;
typedef struct TDROID_OBJECT_VARS TDROID_OBJECT_VARS;
typedef struct TIE_OBJECT_VARS TIE_OBJECT_VARS;
typedef struct TRAIL_NEW_MSG TRAIL_NEW_MSG;
typedef struct TRAIL_VARS TRAIL_VARS;
typedef struct TRAIN_AI_VARS TRAIN_AI_VARS;
typedef struct TRAIN_GUN_TYPE TRAIN_GUN_TYPE;
typedef struct TRAIN_OBJECT_VARS TRAIN_OBJECT_VARS;
typedef struct TRAIN_SHADOW_TYPE TRAIN_SHADOW_TYPE;
typedef struct TRAIN_SHOT_TYPE TRAIN_SHOT_TYPE;
typedef struct TROOPER_OBJECT_VARS TROOPER_OBJECT_VARS;
typedef struct VID_LIST VID_LIST;
typedef struct VWING_VARS VWING_VARS;
typedef struct WAKE_NEW_MSG WAKE_NEW_MSG;
typedef struct WAKE_VARS WAKE_VARS;
typedef struct WATER_COLUMN_STATE WATER_COLUMN_STATE;
typedef union WATER_FLAG WATER_FLAG;
typedef union WATER_INST WATER_INST;
typedef struct WATER_NEW_MSG WATER_NEW_MSG;
typedef struct WATER_SPRAY_STATE WATER_SPRAY_STATE;
typedef union WATER_STATE WATER_STATE;
typedef struct WATER_VARS WATER_VARS;
typedef struct WDEV_DEBRIS_OBJECT_VARS WDEV_DEBRIS_OBJECT_VARS;
typedef struct WDEV_GUN_NEW_MSG WDEV_GUN_NEW_MSG;
typedef struct WDEV_GUN_OBJECT_VARS WDEV_GUN_OBJECT_VARS;
typedef struct WDEV_GUN_TYPE WDEV_GUN_TYPE;
typedef struct WDEV_OBJECT_VARS WDEV_OBJECT_VARS;
typedef struct WDEV_SHLD_GEN_NEW_MSG WDEV_SHLD_GEN_NEW_MSG;
typedef struct WDEV_SHLD_GEN_OBJECT_VARS WDEV_SHLD_GEN_OBJECT_VARS;
typedef struct WDEV_VORTEX_NEW_MSG WDEV_VORTEX_NEW_MSG;
typedef struct WDEV_VORTEX_OBJECT_VARS WDEV_VORTEX_OBJECT_VARS;
typedef struct WEAPONS2_VARS WEAPONS2_VARS;
typedef struct WEAPON_NEW_MSG WEAPON_NEW_MSG;
typedef struct WINGMAN_OBJECT_VARS WINGMAN_OBJECT_VARS;
typedef struct WINGMAN_SPEECH WINGMAN_SPEECH;
typedef struct XWING_VARS XWING_VARS;
typedef struct YACHT_OBJECT_VARS YACHT_OBJECT_VARS;
typedef struct YWING_VARS YWING_VARS;
typedef struct _D3DCLIPSTATUS _D3DCLIPSTATUS;
typedef struct _D3DCOLORVALUE _D3DCOLORVALUE;
typedef struct _D3DDP_PTRSTRIDE _D3DDP_PTRSTRIDE;
typedef struct _D3DDRAWPRIMITIVESTRIDEDDATA _D3DDRAWPRIMITIVESTRIDEDDATA;
typedef struct _D3DDeviceDesc _D3DDeviceDesc;
typedef struct _D3DEXECUTEDATA _D3DEXECUTEDATA;
typedef struct _D3DExecuteBufferDesc _D3DExecuteBufferDesc;
typedef struct _D3DFINDDEVICERESULT _D3DFINDDEVICERESULT;
typedef struct _D3DFINDDEVICESEARCH _D3DFINDDEVICESEARCH;
typedef struct _D3DHVERTEX _D3DHVERTEX;
typedef struct _D3DLIGHT _D3DLIGHT;
typedef struct _D3DLIGHTDATA _D3DLIGHTDATA;
typedef struct _D3DLIGHTINGCAPS _D3DLIGHTINGCAPS;
typedef struct _D3DLIGHTINGELEMENT _D3DLIGHTINGELEMENT;
typedef struct _D3DMATERIAL _D3DMATERIAL;
typedef struct _D3DMATRIX _D3DMATRIX;
typedef struct _D3DPICKRECORD _D3DPICKRECORD;
typedef struct _D3DRECT _D3DRECT;
typedef struct _D3DSTATUS _D3DSTATUS;
typedef struct _D3DTLVERTEX _D3DTLVERTEX;
typedef struct _D3DTRANSFORMCAPS _D3DTRANSFORMCAPS;
typedef struct _D3DTRANSFORMDATA _D3DTRANSFORMDATA;
typedef struct _D3DVECTOR _D3DVECTOR;
typedef struct _D3DVERTEXBUFFERDESC _D3DVERTEXBUFFERDESC;
typedef struct _D3DVIEWPORT _D3DVIEWPORT;
typedef struct _D3DVIEWPORT2 _D3DVIEWPORT2;
typedef struct _D3dPrimCaps _D3dPrimCaps;
typedef struct _DDBLTBATCH _DDBLTBATCH;
typedef struct _DDBLTFX _DDBLTFX;
typedef struct _DDCAPS_DX7 _DDCAPS_DX7;
typedef struct _DDCOLORKEY _DDCOLORKEY;
typedef struct _DDOVERLAYFX _DDOVERLAYFX;
typedef struct _DDPIXELFORMAT _DDPIXELFORMAT;
typedef struct _DDSCAPS _DDSCAPS;
typedef struct _DDSCAPS2 _DDSCAPS2;
typedef struct _DDSURFACEDESC _DDSURFACEDESC;
typedef struct _DDSURFACEDESC2 _DDSURFACEDESC2;
typedef struct _DIDATAFORMAT _DIDATAFORMAT;
typedef struct _DIOBJECTDATAFORMAT _DIOBJECTDATAFORMAT;
typedef struct _FILETIME _FILETIME;
typedef struct _GUID _GUID;
typedef struct _GrState_s _GrState_s;
typedef struct _JMP_BUF _JMP_BUF;
typedef union _LARGE_INTEGER _LARGE_INTEGER;
typedef struct _LIST_ENTRY _LIST_ENTRY;
typedef struct _MEMORYSTATUS _MEMORYSTATUS;
typedef struct _OSVERSIONINFOA _OSVERSIONINFOA;
typedef struct _OVERLAPPED _OVERLAPPED;
typedef struct _RGNDATA _RGNDATA;
typedef struct _RGNDATAHEADER _RGNDATAHEADER;
typedef struct _RTL_CRITICAL_SECTION _RTL_CRITICAL_SECTION;
typedef struct _RTL_CRITICAL_SECTION_DEBUG _RTL_CRITICAL_SECTION_DEBUG;
typedef struct _SECURITY_ATTRIBUTES _SECURITY_ATTRIBUTES;
typedef struct _SYSTEMTIME _SYSTEMTIME;
typedef struct _SYSTEM_INFO _SYSTEM_INFO;
typedef struct _WIN32_FIND_DATAA _WIN32_FIND_DATAA;
typedef struct _iobuf _iobuf;
typedef struct _struct_19 _struct_19;
typedef struct _struct_2_conflict1 _struct_2_conflict1;
typedef struct _struct_20 _struct_20;
typedef struct _struct_5 _struct_5;
typedef struct _struct_519 _struct_519;
typedef struct _struct_531 _struct_531;
typedef union _union_2_conflict _union_2_conflict;
typedef union _union_2_conflict10 _union_2_conflict10;
typedef union _union_2_conflict11 _union_2_conflict11;
typedef union _union_2_conflict12 _union_2_conflict12;
typedef union _union_2_conflict13 _union_2_conflict13;
typedef union _union_2_conflict14 _union_2_conflict14;
typedef union _union_2_conflict15 _union_2_conflict15;
typedef union _union_2_conflict4 _union_2_conflict4;
typedef union _union_2_conflict5 _union_2_conflict5;
typedef union _union_2_conflict6 _union_2_conflict6;
typedef union _union_2_conflict7 _union_2_conflict7;
typedef union _union_2_conflict8 _union_2_conflict8;
typedef union _union_2_conflict9 _union_2_conflict9;
typedef union _union_3 _union_3;
typedef union _union_3_conflict _union_3_conflict;
typedef union _union_3_conflict1 _union_3_conflict1;
typedef union _union_3_conflict10 _union_3_conflict10;
typedef union _union_3_conflict2 _union_3_conflict2;
typedef union _union_3_conflict3 _union_3_conflict3;
typedef union _union_3_conflict4 _union_3_conflict4;
typedef union _union_3_conflict5 _union_3_conflict5;
typedef union _union_3_conflict6 _union_3_conflict6;
typedef union _union_3_conflict7 _union_3_conflict7;
typedef union _union_3_conflict8 _union_3_conflict8;
typedef union _union_3_conflict9 _union_3_conflict9;
typedef union _union_4_conflict _union_4_conflict;
typedef union _union_4_conflict1 _union_4_conflict1;
typedef union _union_4_conflict2 _union_4_conflict2;
typedef union _union_4_conflict3 _union_4_conflict3;
typedef union _union_4_conflict4 _union_4_conflict4;
typedef union _union_4_conflict5 _union_4_conflict5;
typedef union _union_4_conflict6 _union_4_conflict6;
typedef union _union_4_conflict7 _union_4_conflict7;
typedef union _union_4_conflict8 _union_4_conflict8;
typedef union _union_5 _union_5;
typedef union _union_5_conflict _union_5_conflict;
typedef union _union_5_conflict1 _union_5_conflict1;
typedef union _union_5_conflict2 _union_5_conflict2;
typedef union _union_5_conflict3 _union_5_conflict3;
typedef union _union_5_conflict6 _union_5_conflict6;
typedef union _union_518 _union_518;
typedef union _union_530 _union_530;
typedef union _union_6 _union_6;
typedef union _union_6_conflict _union_6_conflict;
typedef union _union_6_conflict1 _union_6_conflict1;
typedef union _union_6_conflict2 _union_6_conflict2;
typedef union _union_6_conflict5 _union_6_conflict5;
typedef union _union_7 _union_7;
typedef union _union_7_conflict _union_7_conflict;
typedef union _union_8 _union_8;
typedef union _union_9 _union_9;
typedef struct ai_destroy_event ai_destroy_event;
typedef struct ai_sys_block ai_sys_block;
typedef struct anim_handle anim_handle;
typedef struct animframe_palette_block animframe_palette_block;
typedef struct animframe_services animframe_services;
typedef struct animplay_player animplay_player;
typedef struct animplay_services animplay_services;
typedef struct animres_services animres_services;
typedef struct audio_song audio_song;
typedef struct audio_song_name audio_song_name;
typedef struct backdrop backdrop;
typedef struct backdrop_image backdrop_image;
typedef struct backdrop_reader backdrop_reader;
typedef struct backdrop_shadow backdrop_shadow;
typedef struct backing_store_struct backing_store_struct;
typedef struct bitmap bitmap;
typedef struct bitmap_clip_rect bitmap_clip_rect;
typedef struct bitmap_color_box bitmap_color_box;
typedef struct bitmap_color_box_entry bitmap_color_box_entry;
typedef union bitmap_format_desc bitmap_format_desc;
typedef struct bitmap_palette_format bitmap_palette_format;
typedef struct bitmap_rgb_format bitmap_rgb_format;
typedef struct bitmap_rgba_format bitmap_rgba_format;
typedef struct bitmap_services bitmap_services;
typedef struct blocky16_frame_header blocky16_frame_header;
typedef struct blocky16_glyph4 blocky16_glyph4;
typedef struct blocky16_glyph8 blocky16_glyph8;
typedef struct blocky16_motion_delta blocky16_motion_delta;
typedef struct blocky16_setup_chunk blocky16_setup_chunk;
typedef struct boot_config boot_config;
typedef struct boot_device_list boot_device_list;
typedef struct boot_display_config boot_display_config;
typedef struct boot_display_mode boot_display_mode;
typedef struct boot_hal_config boot_hal_config;
typedef struct boot_sound_config boot_sound_config;
typedef struct bound_sphere bound_sphere;
typedef struct box box;
typedef struct bundle_dir_entry bundle_dir_entry;
typedef struct bundle_dir_header bundle_dir_header;
typedef struct bundle_handle bundle_handle;
typedef struct bundle_node bundle_node;
typedef struct cache_entry cache_entry;
typedef struct cache_handle cache_handle;
typedef struct camera camera;
typedef struct camera_desc camera_desc;
typedef struct camera_viewport camera_viewport;
typedef struct cifr_effect cifr_effect;
typedef struct cifr_project cifr_project;
typedef struct clami_code clami_code;
typedef struct clami_constant clami_constant;
typedef struct clami_context clami_context;
typedef struct clami_eval_frame clami_eval_frame;
typedef struct clami_keyword clami_keyword;
typedef struct clami_native clami_native;
typedef struct clami_native_context clami_native_context;
typedef struct clami_nest clami_nest;
typedef union clami_nest_data clami_nest_data;
typedef struct clami_operand clami_operand;
typedef struct clami_script_services clami_script_services;
typedef struct clami_string clami_string;
typedef struct clami_symtable clami_symtable;
typedef struct clami_symtable_services clami_symtable_services;
typedef struct clami_thread clami_thread;
typedef struct clami_variable clami_variable;
typedef struct collide_hit collide_hit;
typedef struct config_s config_s;
typedef struct craft_ff_effect craft_ff_effect;
typedef struct ct_data_s ct_data_s;
typedef struct cutscene_camera cutscene_camera;
typedef struct cutscene_data cutscene_data;
typedef struct cutscene_effect cutscene_effect;
typedef struct cutscene_event cutscene_event;
typedef struct cutscene_key cutscene_key;
typedef struct cutscene_obj cutscene_obj;
typedef struct cutscene_obj_def cutscene_obj_def;
typedef struct cutscene_shadow_desc cutscene_shadow_desc;
typedef struct cutscene_song cutscene_song;
typedef struct cutscene_type cutscene_type;
typedef union cutscene_value cutscene_value;
typedef struct cutscene_wing_rot cutscene_wing_rot;
typedef struct dbs_database dbs_database;
typedef struct debug_services debug_services;
typedef struct demo_frame demo_frame;
typedef struct dialog_services dialog_services;
typedef struct directory_services directory_services;
typedef union dlight_color dlight_color;
typedef struct file_services file_services;
typedef struct filio_services filio_services;
typedef struct fle_flic_chunk_header fle_flic_chunk_header;
typedef struct fle_flic_frame_header fle_flic_frame_header;
typedef struct fle_flic_handle fle_flic_handle;
typedef struct fle_flic_header fle_flic_header;
typedef struct flobdec_services flobdec_services;
typedef struct fly_obj fly_obj;
typedef struct fonts_block fonts_block;
typedef struct fonts_fade fonts_fade;
typedef struct fonts_font fonts_font;
typedef struct fonts_glow fonts_glow;
typedef struct game_event game_event;
typedef struct game_event_cond game_event_cond;
typedef union game_event_trigger game_event_trigger;
typedef struct game_loop_request game_loop_request;
typedef struct game_progress game_progress;
typedef struct game_services game_services;
typedef struct game_state game_state;
typedef struct gsys_cache_block gsys_cache_block;
typedef struct gsys_cpuinfo gsys_cpuinfo;
typedef struct gsys_ffeffectinfo gsys_ffeffectinfo;
typedef struct gsys_ffentry gsys_ffentry;
typedef struct gsys_ffplay gsys_ffplay;
typedef struct gsys_ffslot gsys_ffslot;
typedef struct gsys_file gsys_file;
typedef struct gsys_inputinfo gsys_inputinfo;
typedef struct gsys_joyff gsys_joyff;
typedef struct gsys_joyinfo gsys_joyinfo;
typedef struct gsys_joystate gsys_joystate;
typedef struct gsys_joystick gsys_joystick;
typedef struct gsys_keyevent gsys_keyevent;
typedef struct gsys_keyinfo gsys_keyinfo;
typedef struct gsys_keystate gsys_keystate;
typedef struct gsys_keystroke gsys_keystroke;
typedef struct gsys_mem_desc gsys_mem_desc;
typedef struct gsys_mem_header gsys_mem_header;
typedef struct gsys_mem_table gsys_mem_table;
typedef struct gsys_mouseinfo gsys_mouseinfo;
typedef struct gsys_mousestate gsys_mousestate;
typedef struct gsys_msg gsys_msg;
typedef struct gsys_msgqueue gsys_msgqueue;
typedef struct gsys_reply gsys_reply;
typedef union gsys_resargs gsys_resargs;
typedef struct gsys_resdirent gsys_resdirent;
typedef struct gsys_resfile gsys_resfile;
typedef struct gsys_resget gsys_resget;
typedef struct gsys_reshandle gsys_reshandle;
typedef struct gsys_resheader gsys_resheader;
typedef struct gsys_resjob gsys_resjob;
typedef struct gsys_resload gsys_resload;
typedef struct gsys_resmap gsys_resmap;
typedef struct gsys_resmsg gsys_resmsg;
typedef struct gsys_thread gsys_thread;
typedef struct gui_bar gui_bar;
typedef struct gui_box gui_box;
typedef struct gui_button gui_button;
typedef struct gui_choice gui_choice;
typedef struct gui_custom gui_custom;
typedef struct gui_edit gui_edit;
typedef struct gui_file_filter gui_file_filter;
typedef struct gui_file_list gui_file_list;
typedef struct gui_form_desc gui_form_desc;
typedef struct gui_form_item gui_form_item;
typedef struct gui_get_list_dialog gui_get_list_dialog;
typedef struct gui_get_values_row gui_get_values_row;
typedef struct gui_label gui_label;
typedef struct gui_menu gui_menu;
typedef struct gui_palette_grid gui_palette_grid;
typedef struct gui_scroll gui_scroll;
typedef struct gui_services gui_services;
typedef struct gui_string gui_string;
typedef struct gui_window gui_window;
typedef struct gz_stream gz_stream;
typedef struct hal_alpha_src hal_alpha_src;
typedef struct hal_anim_desc hal_anim_desc;
typedef struct hal_anim_key hal_anim_key;
typedef struct hal_anim_slot hal_anim_slot;
typedef struct hal_anim_state hal_anim_state;
typedef struct hal_anim_track hal_anim_track;
typedef struct hal_animset hal_animset;
typedef struct hal_color hal_color;
typedef struct hal_d3d_card_mode hal_d3d_card_mode;
typedef struct hal_d3d_palette hal_d3d_palette;
typedef struct hal_d3d_sorttri hal_d3d_sorttri;
typedef struct hal_d3d_texformat hal_d3d_texformat;
typedef struct hal_d3d_texture hal_d3d_texture;
typedef struct hal_d3d_vars hal_d3d_vars;
typedef struct hal_dbg_char hal_dbg_char;
typedef struct hal_dbg_font hal_dbg_font;
typedef struct hal_dl_chunk hal_dl_chunk;
typedef struct hal_dl_flatquad hal_dl_flatquad;
typedef struct hal_dl_flattexquad hal_dl_flattexquad;
typedef struct hal_dl_flattexrect hal_dl_flattexrect;
typedef struct hal_dl_flattextri hal_dl_flattextri;
typedef struct hal_dl_flattri hal_dl_flattri;
typedef struct hal_dl_hmtile hal_dl_hmtile;
typedef struct hal_dl_light hal_dl_light;
typedef struct hal_dl_projection hal_dl_projection;
typedef struct hal_dl_quad hal_dl_quad;
typedef struct hal_dl_renderstate hal_dl_renderstate;
typedef struct hal_dl_texquad hal_dl_texquad;
typedef struct hal_dl_textri hal_dl_textri;
typedef struct hal_dl_tri hal_dl_tri;
typedef struct hal_dl_vertices hal_dl_vertices;
typedef struct hal_dl_viewbox hal_dl_viewbox;
typedef struct hal_dl_viewport hal_dl_viewport;
typedef struct hal_frame_stats hal_frame_stats;
typedef struct hal_glide_palette hal_glide_palette;
typedef struct hal_glide_resolution hal_glide_resolution;
typedef struct hal_glide_sorttri hal_glide_sorttri;
typedef struct hal_glide_texture hal_glide_texture;
typedef struct hal_glide_tmublock hal_glide_tmublock;
typedef struct hal_helper_image hal_helper_image;
typedef struct hal_hmtile hal_hmtile;
typedef struct hal_layernode hal_layernode;
typedef struct hal_light hal_light;
typedef struct hal_light_cache_entry hal_light_cache_entry;
typedef struct hal_lock_info hal_lock_info;
typedef struct hal_material_desc hal_material_desc;
typedef struct hal_matrix hal_matrix;
typedef struct hal_matrix_pair hal_matrix_pair;
typedef struct hal_mesh hal_mesh;
typedef union hal_mesh_items hal_mesh_items;
typedef struct hal_node hal_node;
typedef struct hal_prim_group hal_prim_group;
typedef struct hal_quad hal_quad;
typedef struct hal_quad_flat hal_quad_flat;
typedef struct hal_quad_gouraud hal_quad_gouraud;
typedef struct hal_quat hal_quat;
typedef struct hal_rect hal_rect;
typedef struct hal_rect_list hal_rect_list;
typedef struct hal_rgb hal_rgb;
typedef struct hal_rgba hal_rgba;
typedef struct hal_solidlist hal_solidlist;
typedef struct hal_sortnode hal_sortnode;
typedef struct hal_spline hal_spline;
typedef struct hal_tex_info hal_tex_info;
typedef struct hal_texanim_info hal_texanim_info;
typedef struct hal_texform hal_texform;
typedef struct hal_translist hal_translist;
typedef struct hal_tri hal_tri;
typedef struct hal_vec3 hal_vec3;
typedef struct hal_vec3s hal_vec3s;
typedef struct hal_view hal_view;
typedef struct hal_viewbuckets hal_viewbuckets;
typedef struct hal_viewlist hal_viewlist;
typedef struct hal_xvertex hal_xvertex;
typedef struct hangar_camroute hangar_camroute;
typedef struct hangar_obj hangar_obj;
typedef struct hangar_shadow hangar_shadow;
typedef struct high_score high_score;
typedef struct hmp_file hmp_file;
typedef struct hmp_light hmp_light;
typedef struct hmp_lights hmp_lights;
typedef struct hmp_tile hmp_tile;
typedef struct hmt_file hmt_file;
typedef struct hmt_textures hmt_textures;
typedef struct hob_collide_shape hob_collide_shape;
typedef struct hob_file hob_file;
typedef struct hob_mesh_list hob_mesh_list;
typedef struct hob_object hob_object;
typedef struct hob_part_name hob_part_name;
typedef struct hob_part_ref hob_part_ref;
typedef struct hob_part_table hob_part_table;
typedef struct hob_point hob_point;
typedef struct hob_point_group hob_point_group;
typedef struct hob_snode hob_snode;
typedef struct hob_tnode hob_tnode;
typedef struct imagebank imagebank;
typedef struct imagebank_entry imagebank_entry;
typedef struct imagebank_services imagebank_services;
typedef struct imagebank_slot imagebank_slot;
typedef struct img_readauto_handle img_readauto_handle;
typedef struct img_readbm_handle img_readbm_handle;
typedef struct img_readbm_header img_readbm_header;
typedef struct img_readbm_image img_readbm_image;
typedef struct img_readgif_handle img_readgif_handle;
typedef struct img_readgif_image img_readgif_image;
typedef struct img_readgif_interlace_pass img_readgif_interlace_pass;
typedef struct img_readgif_screen img_readgif_screen;
typedef struct img_readilbm_bmhd img_readilbm_bmhd;
typedef struct img_readilbm_chunk img_readilbm_chunk;
typedef struct img_readilbm_handle img_readilbm_handle;
typedef struct img_readjpeg_handle img_readjpeg_handle;
typedef struct img_readpcx_handle img_readpcx_handle;
typedef struct img_readpcx_header img_readpcx_header;
typedef struct img_readtga_handle img_readtga_handle;
typedef struct img_tga_header img_tga_header;
typedef struct img_writeauto_chain img_writeauto_chain;
typedef struct img_writetga_handle img_writetga_handle;
typedef struct index_entry index_entry;
typedef struct internal_state internal_state;
typedef struct internal_state__deflate internal_state__deflate;
typedef struct joystick_services joystick_services;
typedef struct jpeg_color_deconverter jpeg_color_deconverter;
typedef struct jpeg_color_quantizer jpeg_color_quantizer;
typedef struct jpeg_common_struct jpeg_common_struct;
typedef struct jpeg_component_info jpeg_component_info;
typedef struct jpeg_d_coef_controller jpeg_d_coef_controller;
typedef struct jpeg_d_main_controller jpeg_d_main_controller;
typedef struct jpeg_d_post_controller jpeg_d_post_controller;
typedef struct jpeg_dec_comp jpeg_dec_comp;
typedef struct jpeg_dec_huff jpeg_dec_huff;
typedef struct jpeg_dec_params jpeg_dec_params;
typedef struct jpeg_decoder jpeg_decoder;
typedef struct jpeg_decomp_master jpeg_decomp_master;
typedef struct jpeg_decompress_struct jpeg_decompress_struct;
typedef struct jpeg_entropy_decoder jpeg_entropy_decoder;
typedef struct jpeg_error_mgr jpeg_error_mgr;
typedef struct jpeg_input_controller jpeg_input_controller;
typedef struct jpeg_inverse_dct jpeg_inverse_dct;
typedef struct jpeg_marker_reader jpeg_marker_reader;
typedef struct jpeg_marker_struct jpeg_marker_struct;
typedef struct jpeg_memory_mgr jpeg_memory_mgr;
typedef struct jpeg_progress_mgr jpeg_progress_mgr;
typedef struct jpeg_source_mgr jpeg_source_mgr;
typedef struct jpeg_upsampler jpeg_upsampler;
typedef struct jvirt_barray_control jvirt_barray_control;
typedef struct jvirt_sarray_control jvirt_sarray_control;
typedef struct keyboard_services keyboard_services;
typedef struct l3d_acraft l3d_acraft;
typedef struct l3d_atat l3d_atat;
typedef struct l3d_atpt l3d_atpt;
typedef struct l3d_atst l3d_atst;
typedef struct l3d_camera l3d_camera;
typedef struct l3d_command l3d_command;
typedef struct l3d_convoy l3d_convoy;
typedef struct l3d_dat l3d_dat;
typedef struct l3d_finish l3d_finish;
typedef struct l3d_gend l3d_gend;
typedef struct l3d_genv l3d_genv;
typedef struct l3d_gturret l3d_gturret;
typedef struct l3d_gturret_lasers_or_missiles l3d_gturret_lasers_or_missiles;
typedef struct l3d_gturret_missiles l3d_gturret_missiles;
typedef struct l3d_hash_entry l3d_hash_entry;
typedef struct l3d_link l3d_link;
typedef struct l3d_list l3d_list;
typedef struct l3d_lnk l3d_lnk;
typedef struct l3d_modify l3d_modify;
typedef struct l3d_mshuttle l3d_mshuttle;
typedef struct l3d_nupf l3d_nupf;
typedef struct l3d_object l3d_object;
typedef struct l3d_objgen l3d_objgen;
typedef struct l3d_obstacle l3d_obstacle;
typedef struct l3d_pgen l3d_pgen;
typedef struct l3d_pl_param l3d_pl_param;
typedef struct l3d_probedroid l3d_probedroid;
typedef struct l3d_r_tr_cargo l3d_r_tr_cargo;
typedef struct l3d_r_tr_engine l3d_r_tr_engine;
typedef struct l3d_radar_marker l3d_radar_marker;
typedef struct l3d_rdish l3d_rdish;
typedef struct l3d_shield l3d_shield;
typedef struct l3d_shuttle l3d_shuttle;
typedef struct l3d_soundbox l3d_soundbox;
typedef struct l3d_speed l3d_speed;
typedef struct l3d_sphere l3d_sphere;
typedef union l3d_sphere_data l3d_sphere_data;
typedef struct l3d_spline l3d_spline;
typedef struct l3d_spline_choice l3d_spline_choice;
typedef struct l3d_spline_event l3d_spline_event;
typedef struct l3d_state l3d_state;
typedef struct l3d_static_vars l3d_static_vars;
typedef struct l3d_target l3d_target;
typedef struct l3d_tdroid l3d_tdroid;
typedef struct l3d_techitem l3d_techitem;
typedef struct l3d_tie l3d_tie;
typedef struct l3d_tr_container l3d_tr_container;
typedef struct l3d_tr_defense l3d_tr_defense;
typedef struct l3d_tr_engine l3d_tr_engine;
typedef struct l3d_trigger l3d_trigger;
typedef struct l3d_trooper l3d_trooper;
typedef struct l3d_variance l3d_variance;
typedef struct l3d_wait l3d_wait;
typedef struct l3d_wdev l3d_wdev;
typedef struct l3d_wdev_gun l3d_wdev_gun;
typedef struct l3d_wingman l3d_wingman;
typedef struct l3d_yacht l3d_yacht;
typedef struct layer layer;
typedef struct layer_pool layer_pool;
typedef struct layer_pool_item layer_pool_item;
typedef struct layer_pos layer_pos;
typedef struct level_obj level_obj;
typedef struct level_param level_param;
typedef struct level_script level_script;
typedef struct level_stats level_stats;
typedef struct link link;
typedef struct list_header list_header;
typedef struct list_node list_node;
typedef struct main_frontend_screen_config main_frontend_screen_config;
typedef struct medal_raw_requirements medal_raw_requirements;
typedef struct medal_requirements medal_requirements;
typedef struct memory_request memory_request;
typedef struct memory_services memory_services;
typedef struct message_attach_new_msg message_attach_new_msg;
typedef struct message_attach_vars message_attach_vars;
typedef struct message_iter message_iter;
typedef struct message_node message_node;
typedef struct message_obj message_obj;
typedef struct message_omem message_omem;
typedef struct mouse_services mouse_services;
typedef struct obj_common obj_common;
typedef struct obj_object_type obj_object_type;
typedef struct object_inst object_inst;
struct object_odir;   /* spelled by its tag: a global or a function has its name */
typedef struct object_point_iter object_point_iter;
typedef struct object_simple_inst object_simple_inst;
typedef struct pageres_page pageres_page;
typedef struct pageres_pres pageres_pres;
typedef struct particle particle;
typedef struct particle_anim particle_anim;
typedef struct particle_desc particle_desc;
typedef struct particle_emitter particle_emitter;
typedef struct particle_force particle_force;
typedef struct particle_msg particle_msg;
typedef struct particle_object particle_object;
typedef union particle_vars particle_vars;
typedef struct player_craft player_craft;
typedef struct player_info player_info;
typedef struct polyglot_context polyglot_context;
typedef struct polyglot_services polyglot_services;
typedef struct radar_blip radar_blip;
typedef struct radar_vars radar_vars;
typedef struct ray_hit ray_hit;
typedef struct readanim_services readanim_services;
typedef struct registry_services registry_services;
typedef struct resource_services resource_services;
typedef struct rogue_keyboard_event rogue_keyboard_event;
typedef struct rogue_keyboard_key rogue_keyboard_key;
typedef struct rsFoovars rsFoovars;
typedef struct save_data save_data;
typedef struct saved_game saved_game;
typedef struct score_gauge score_gauge;
typedef struct score_menu_item score_menu_item;
typedef struct score_vars score_vars;
typedef struct scrobject_services scrobject_services;
typedef struct scroller_letter scroller_letter;
typedef struct scroller_obj scroller_obj;
typedef struct scroller_row scroller_row;
typedef struct select_level_beam select_level_beam;
typedef struct sfx_glow sfx_glow;
typedef union sfx_glow_vars sfx_glow_vars;
typedef struct sfx_sprite sfx_sprite;
typedef struct sfx_trail_model sfx_trail_model;
typedef struct shadow shadow;
typedef struct shadow_fading_mark_new_msg shadow_fading_mark_new_msg;
typedef struct shadow_fading_mark_vars shadow_fading_mark_vars;
typedef struct shadow_image shadow_image;
typedef struct shadow_mark_new_msg shadow_mark_new_msg;
typedef struct shadow_mark_vars shadow_mark_vars;
typedef struct shell_window shell_window;
typedef struct shield_fx shield_fx;
typedef struct shield_ripple shield_ripple;
typedef struct sky_cloud_layer sky_cloud_layer;
typedef struct sky_clouds sky_clouds;
typedef struct sky_horizon_face sky_horizon_face;
typedef struct sky_vars sky_vars;
typedef struct songmgr_box_info songmgr_box_info;
typedef struct songmgr_box_request songmgr_box_request;
typedef struct songmgr_paused songmgr_paused;
typedef struct songmgr_push songmgr_push;
typedef struct songmgr_song songmgr_song;
typedef struct songmgr_song_info songmgr_song_info;
typedef struct songmgr_stack_entry songmgr_stack_entry;
typedef struct sou_sound sou_sound;
typedef struct sound_services sound_services;
typedef struct speech_queue speech_queue;
typedef struct speech_queue_entry speech_queue_entry;
typedef struct sprite_services sprite_services;
typedef struct static_tree_desc_s static_tree_desc_s;
typedef struct stream_decoder stream_decoder;
typedef struct stream_slot stream_slot;
typedef struct streamer_services streamer_services;
typedef struct streamer_state streamer_state;
typedef struct subtitle subtitle;
typedef struct swe_anim swe_anim;
typedef struct swe_arrow swe_arrow;
typedef struct swe_graphic swe_graphic;
typedef struct swe_graphic_cache_entry swe_graphic_cache_entry;
typedef struct swe_mapnode_map swe_mapnode_map;
typedef struct swe_mapnode_node swe_mapnode_node;
typedef struct swe_object swe_object;
typedef struct swe_radio swe_radio;
typedef struct swe_scroll swe_scroll;
typedef struct swe_string swe_string;
typedef struct swe_text swe_text;
typedef struct tWAVEFORMATEX tWAVEFORMATEX;
typedef struct tagDDDEVICEIDENTIFIER tagDDDEVICEIDENTIFIER;
typedef struct tagMSG tagMSG;
typedef struct tagPAINTSTRUCT tagPAINTSTRUCT;
typedef struct tagPALETTEENTRY tagPALETTEENTRY;
typedef struct tagPOINT tagPOINT;
typedef struct tagRECT tagRECT;
typedef struct tagSCROLLINFO tagSCROLLINFO;
typedef struct tagTEXTMETRICA tagTEXTMETRICA;
typedef struct tagWNDCLASSA tagWNDCLASSA;
typedef struct tc_cable tc_cable;
typedef struct tc_segment tc_segment;
typedef struct tex_anim tex_anim;
typedef struct tex_anim_palette_cycle tex_anim_palette_cycle;
typedef struct text_bitmap_font text_bitmap_font;
typedef struct text_font text_font;
typedef struct text_services text_services;
typedef struct textres_header textres_header;
typedef struct tile_cache_tile tile_cache_tile;
typedef struct timer_entry timer_entry;
typedef struct timer_services timer_services;
typedef struct title_bio title_bio;
typedef struct title_craft_show title_craft_show;
typedef struct title_credits title_credits;
typedef struct title_hiscores title_hiscores;
typedef struct title_letter_quad title_letter_quad;
typedef struct title_letters title_letters;
typedef struct title_menu title_menu;
typedef struct title_option title_option;
typedef struct title_show_craft title_show_craft;
typedef struct title_slider title_slider;
typedef struct title_slot title_slot;
typedef struct title_song title_song;
typedef struct title_song_group title_song_group;
typedef struct title_swap title_swap;
typedef struct title_swap_tiles title_swap_tiles;
typedef struct trail_desc trail_desc;
typedef struct trail_info trail_info;
typedef struct trail_length_desc trail_length_desc;
typedef struct trail_loc trail_loc;
typedef struct tree_desc_s tree_desc_s;
typedef struct video_services video_services;
typedef struct video_sprite video_sprite;
typedef struct video_tile video_tile;
typedef struct virtherc_services virtherc_services;
typedef struct water_tex_anim water_tex_anim;
typedef struct winobj winobj;
typedef struct wor_script_env wor_script_env;
typedef struct wor_state wor_state;
struct world_hmap;   /* spelled by its tag: a global or a function has its name */
typedef struct world_map_node world_map_node;
typedef struct world_pc_text world_pc_text;
typedef struct world_sorted_tile world_sorted_tile;
typedef struct world_vars world_vars;
typedef struct writeanim_services writeanim_services;
typedef struct z_stream_s z_stream_s;
typedef struct zfilio_handle zfilio_handle;

typedef void *HANDLE;

typedef long LONG;

typedef _RTL_CRITICAL_SECTION_DEBUG *PRTL_CRITICAL_SECTION_DEBUG;

typedef ulong ULONG_PTR;

struct _winnt_h__RTL_CRITICAL_SECTION {   /* the database's `/winnt.h/_RTL_CRITICAL_SECTION` */
    PRTL_CRITICAL_SECTION_DEBUG DebugInfo;   /* 0x0 */
    LONG LockCount;   /* 0x4 */
    LONG RecursionCount;   /* 0x8 */
    HANDLE OwningThread;   /* 0xc */
    HANDLE LockSemaphore;   /* 0x10 */
    ULONG_PTR SpinCount;   /* 0x14 */
};
RS3D_CHECK_SIZE(_winnt_h__RTL_CRITICAL_SECTION, 0x18);
RS3D_CHECK_OFFSET(_winnt_h__RTL_CRITICAL_SECTION, DebugInfo, 0x0);
RS3D_CHECK_OFFSET(_winnt_h__RTL_CRITICAL_SECTION, LockCount, 0x4);
RS3D_CHECK_OFFSET(_winnt_h__RTL_CRITICAL_SECTION, RecursionCount, 0x8);
RS3D_CHECK_OFFSET(_winnt_h__RTL_CRITICAL_SECTION, OwningThread, 0xc);
RS3D_CHECK_OFFSET(_winnt_h__RTL_CRITICAL_SECTION, LockSemaphore, 0x10);
RS3D_CHECK_OFFSET(_winnt_h__RTL_CRITICAL_SECTION, SpinCount, 0x14);

typedef ulong DWORD;

typedef DWORD ACCESS_MASK;

struct ACRAFT_GUN_TYPE {
    char *TopName[2];   /* 0x0 */
    char *BarrelName[2];   /* 0x8 */
    char *RohrName[2];   /* 0x10 */
    float GunOffset[2][3];   /* 0x18 */
    float BaseAngle[2];   /* 0x30 */
    float MaxYaw[2];   /* 0x38 */
    float MinYaw[2];   /* 0x40 */
    float MaxPitch[2];   /* 0x48 */
    float MinPitch[2];   /* 0x50 */
    float Recoil[2];   /* 0x58 */
};
RS3D_CHECK_SIZE(ACRAFT_GUN_TYPE, 0x60);
RS3D_CHECK_OFFSET(ACRAFT_GUN_TYPE, TopName, 0x0);
RS3D_CHECK_OFFSET(ACRAFT_GUN_TYPE, BarrelName, 0x8);
RS3D_CHECK_OFFSET(ACRAFT_GUN_TYPE, RohrName, 0x10);
RS3D_CHECK_OFFSET(ACRAFT_GUN_TYPE, GunOffset, 0x18);
RS3D_CHECK_OFFSET(ACRAFT_GUN_TYPE, BaseAngle, 0x30);
RS3D_CHECK_OFFSET(ACRAFT_GUN_TYPE, MaxYaw, 0x38);
RS3D_CHECK_OFFSET(ACRAFT_GUN_TYPE, MinYaw, 0x40);
RS3D_CHECK_OFFSET(ACRAFT_GUN_TYPE, MaxPitch, 0x48);
RS3D_CHECK_OFFSET(ACRAFT_GUN_TYPE, MinPitch, 0x50);
RS3D_CHECK_OFFSET(ACRAFT_GUN_TYPE, Recoil, 0x58);

struct SND_EMITTER {
    SND_EMITTER *next;   /* 0x0 */
    SND_EMITTER *prev;   /* 0x4 */
    uint flags;   /* 0x8 */
    float pos[3];   /* 0xc */
    float dir[3];   /* 0x18 */
    float max_dis;   /* 0x24 */
    float maxvol;   /* 0x28 */
    float minvol;   /* 0x2c */
    float volpush;   /* 0x30 */
    uint vid;   /* 0x34 */
    uint group;   /* 0x38 */
    ushort fxid;   /* 0x3c */
    ushort vollevel_cnt;   /* 0x3e */
    float fade;   /* 0x40 */
};
RS3D_CHECK_SIZE(SND_EMITTER, 0x44);
RS3D_CHECK_OFFSET(SND_EMITTER, next, 0x0);
RS3D_CHECK_OFFSET(SND_EMITTER, prev, 0x4);
RS3D_CHECK_OFFSET(SND_EMITTER, flags, 0x8);
RS3D_CHECK_OFFSET(SND_EMITTER, pos, 0xc);
RS3D_CHECK_OFFSET(SND_EMITTER, dir, 0x18);
RS3D_CHECK_OFFSET(SND_EMITTER, max_dis, 0x24);
RS3D_CHECK_OFFSET(SND_EMITTER, maxvol, 0x28);
RS3D_CHECK_OFFSET(SND_EMITTER, minvol, 0x2c);
RS3D_CHECK_OFFSET(SND_EMITTER, volpush, 0x30);
RS3D_CHECK_OFFSET(SND_EMITTER, vid, 0x34);
RS3D_CHECK_OFFSET(SND_EMITTER, group, 0x38);
RS3D_CHECK_OFFSET(SND_EMITTER, fxid, 0x3c);
RS3D_CHECK_OFFSET(SND_EMITTER, vollevel_cnt, 0x3e);
RS3D_CHECK_OFFSET(SND_EMITTER, fade, 0x40);

struct hal_vec3 {
    float x;   /* 0x0 */
    float y;   /* 0x4 */
    float z;   /* 0x8 */
};
RS3D_CHECK_SIZE(hal_vec3, 0xc);
RS3D_CHECK_OFFSET(hal_vec3, x, 0x0);
RS3D_CHECK_OFFSET(hal_vec3, y, 0x4);
RS3D_CHECK_OFFSET(hal_vec3, z, 0x8);

struct obj_common {
    hal_vec3 pos;   /* 0x0 */
    hal_vec3 dir;   /* 0xc */
    hal_vec3 down;   /* 0x18 */
    hal_vec3 vel;   /* 0x24 */
};
RS3D_CHECK_SIZE(obj_common, 0x30);
RS3D_CHECK_OFFSET(obj_common, pos, 0x0);
RS3D_CHECK_OFFSET(obj_common, dir, 0xc);
RS3D_CHECK_OFFSET(obj_common, down, 0x18);
RS3D_CHECK_OFFSET(obj_common, vel, 0x24);

struct hal_rgba {
    uchar r;   /* 0x0 */
    uchar g;   /* 0x1 */
    uchar b;   /* 0x2 */
    uchar a;   /* 0x3 */
};
RS3D_CHECK_SIZE(hal_rgba, 0x4);
RS3D_CHECK_OFFSET(hal_rgba, r, 0x0);
RS3D_CHECK_OFFSET(hal_rgba, g, 0x1);
RS3D_CHECK_OFFSET(hal_rgba, b, 0x2);
RS3D_CHECK_OFFSET(hal_rgba, a, 0x3);

struct sfx_sprite {
    sfx_sprite *next;   /* 0x0 */
    sfx_sprite *prev;   /* 0x4 */
    short pos[3];   /* 0x8 */
    unsigned char _gap_0xe[2];
    ushort flags;   /* 0x10 */
    ushort material;   /* 0x12 */
    short axis[3];   /* 0x14 */
    unsigned char _gap_0x1a[2];
    float angle;   /* 0x1c */
    float width;   /* 0x20 */
    float height;   /* 0x24 */
    ushort pivot_x;   /* 0x28 */
    ushort pivot_y;   /* 0x2a */
    hal_rgba rgba;   /* 0x2c */
};
RS3D_CHECK_SIZE(sfx_sprite, 0x30);
RS3D_CHECK_OFFSET(sfx_sprite, next, 0x0);
RS3D_CHECK_OFFSET(sfx_sprite, prev, 0x4);
RS3D_CHECK_OFFSET(sfx_sprite, pos, 0x8);
RS3D_CHECK_OFFSET(sfx_sprite, flags, 0x10);
RS3D_CHECK_OFFSET(sfx_sprite, material, 0x12);
RS3D_CHECK_OFFSET(sfx_sprite, axis, 0x14);
RS3D_CHECK_OFFSET(sfx_sprite, angle, 0x1c);
RS3D_CHECK_OFFSET(sfx_sprite, width, 0x20);
RS3D_CHECK_OFFSET(sfx_sprite, height, 0x24);
RS3D_CHECK_OFFSET(sfx_sprite, pivot_x, 0x28);
RS3D_CHECK_OFFSET(sfx_sprite, pivot_y, 0x2a);
RS3D_CHECK_OFFSET(sfx_sprite, rgba, 0x2c);

union sfx_glow_vars {
    sfx_glow *more;
    sfx_sprite sprite;
};
RS3D_CHECK_SIZE(sfx_glow_vars, 0x30);

struct sfx_glow {
    uchar kind;   /* 0x0 */
    uchar fade;   /* 0x1 */
    short phase;   /* 0x2 */
    uchar node;   /* 0x4 */
    uchar sub;   /* 0x5 */
    uchar slot;   /* 0x6 */
    uchar pad_0x7[1];   /* 0x7 */
    sfx_glow_vars vars;   /* 0x8 */
};
RS3D_CHECK_SIZE(sfx_glow, 0x38);
RS3D_CHECK_OFFSET(sfx_glow, kind, 0x0);
RS3D_CHECK_OFFSET(sfx_glow, fade, 0x1);
RS3D_CHECK_OFFSET(sfx_glow, phase, 0x2);
RS3D_CHECK_OFFSET(sfx_glow, node, 0x4);
RS3D_CHECK_OFFSET(sfx_glow, sub, 0x5);
RS3D_CHECK_OFFSET(sfx_glow, slot, 0x6);
RS3D_CHECK_OFFSET(sfx_glow, pad_0x7, 0x7);
RS3D_CHECK_OFFSET(sfx_glow, vars, 0x8);

struct ACRAFT_OBJECT_VARS {
    obj_common common;   /* 0x0 */
    object_inst *inst;   /* 0x30 */
    l3d_acraft *l3dParam;   /* 0x34 */
    AI_VARS *ai;   /* 0x38 */
    hal_node *turret_tn[2];   /* 0x3c */
    hal_node *barrel_tn[2];   /* 0x44 */
    hal_node *gun_tn[2];   /* 0x4c */
    hob_tnode *turret_node[2];   /* 0x54 */
    hob_tnode *barrel_node[2];   /* 0x5c */
    hob_tnode *gun_node[2];   /* 0x64 */
    float radius;   /* 0x6c */
    float scale;   /* 0x70 */
    float GunYaw[2];   /* 0x74 */
    float GunPitch[2];   /* 0x7c */
    float BobPhase;   /* 0x84 */
    float BobSpeed;   /* 0x88 */
    shadow *shadow;   /* 0x8c */
    ushort HitGroupNode;   /* 0x90 */
    ushort RadarGroupNode;   /* 0x92 */
    ushort SideGroupNode;   /* 0x94 */
    ushort Class5GroupNode;   /* 0x96 */
    char OutOfRangeCount;   /* 0x98 */
    uchar boat_type;   /* 0x99 */
    uchar State;   /* 0x9a */
    uchar field_0x9b;   /* 0x9b */
    float TrackingSpeed;   /* 0x9c */
    float MoveSpeed;   /* 0xa0 */
    float RecoilTime[2];   /* 0xa4 */
    float RecoilAmount[2];   /* 0xac */
    SND_EMITTER loop_snd;   /* 0xb4 */
    uchar snd_on;   /* 0xf8 */
    uchar snd_vol;   /* 0xf9 */
    uchar pad_0xfa[2];   /* 0xfa */
    float WakeTimer;   /* 0xfc */
    sfx_glow glow;   /* 0x100 */
};
RS3D_CHECK_SIZE(ACRAFT_OBJECT_VARS, 0x138);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, common, 0x0);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, inst, 0x30);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, l3dParam, 0x34);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, ai, 0x38);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, turret_tn, 0x3c);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, barrel_tn, 0x44);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, gun_tn, 0x4c);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, turret_node, 0x54);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, barrel_node, 0x5c);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, gun_node, 0x64);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, radius, 0x6c);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, scale, 0x70);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, GunYaw, 0x74);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, GunPitch, 0x7c);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, BobPhase, 0x84);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, BobSpeed, 0x88);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, shadow, 0x8c);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, HitGroupNode, 0x90);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, RadarGroupNode, 0x92);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, SideGroupNode, 0x94);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, Class5GroupNode, 0x96);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, OutOfRangeCount, 0x98);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, boat_type, 0x99);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, State, 0x9a);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, field_0x9b, 0x9b);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, TrackingSpeed, 0x9c);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, MoveSpeed, 0xa0);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, RecoilTime, 0xa4);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, RecoilAmount, 0xac);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, loop_snd, 0xb4);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, snd_on, 0xf8);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, snd_vol, 0xf9);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, pad_0xfa, 0xfa);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, WakeTimer, 0xfc);
RS3D_CHECK_OFFSET(ACRAFT_OBJECT_VARS, glow, 0x100);

struct ACRAFT_SHADOW_TYPE {
    float fade_dist;   /* 0x0 */
    float light_shift;   /* 0x4 */
    float size_z;   /* 0x8 */
    float size_x;   /* 0xc */
    float dir_offset;   /* 0x10 */
    float opacity;   /* 0x14 */
    ushort type;   /* 0x18 */
    unsigned char _gap_0x1a[2];
};
RS3D_CHECK_SIZE(ACRAFT_SHADOW_TYPE, 0x1c);
RS3D_CHECK_OFFSET(ACRAFT_SHADOW_TYPE, fade_dist, 0x0);
RS3D_CHECK_OFFSET(ACRAFT_SHADOW_TYPE, light_shift, 0x4);
RS3D_CHECK_OFFSET(ACRAFT_SHADOW_TYPE, size_z, 0x8);
RS3D_CHECK_OFFSET(ACRAFT_SHADOW_TYPE, size_x, 0xc);
RS3D_CHECK_OFFSET(ACRAFT_SHADOW_TYPE, dir_offset, 0x10);
RS3D_CHECK_OFFSET(ACRAFT_SHADOW_TYPE, opacity, 0x14);
RS3D_CHECK_OFFSET(ACRAFT_SHADOW_TYPE, type, 0x18);

struct ACRAFT_SHOT_TYPE {
    hal_vec3 ShotScale[2];   /* 0x0 */
    float ShotSpeed[2];   /* 0x18 */
};
RS3D_CHECK_SIZE(ACRAFT_SHOT_TYPE, 0x20);
RS3D_CHECK_OFFSET(ACRAFT_SHOT_TYPE, ShotScale, 0x0);
RS3D_CHECK_OFFSET(ACRAFT_SHOT_TYPE, ShotSpeed, 0x18);

struct ADSR_INFO {
    ushort atime;   /* 0x0 */
    ushort dtime;   /* 0x2 */
    ushort slevel;   /* 0x4 */
    ushort rtime;   /* 0x6 */
};
RS3D_CHECK_SIZE(ADSR_INFO, 0x8);
RS3D_CHECK_OFFSET(ADSR_INFO, atime, 0x0);
RS3D_CHECK_OFFSET(ADSR_INFO, dtime, 0x2);
RS3D_CHECK_OFFSET(ADSR_INFO, slevel, 0x4);
RS3D_CHECK_OFFSET(ADSR_INFO, rtime, 0x6);

struct AI_PROBE {
    float Yaw;   /* 0x0 */
    float Pitch;   /* 0x4 */
    float Length;   /* 0x8 */
    float ClearDist;   /* 0xc */
    byte Grid[7][3];   /* 0x10 */
    unsigned char _gap_0x25[3];
};
RS3D_CHECK_SIZE(AI_PROBE, 0x28);
RS3D_CHECK_OFFSET(AI_PROBE, Yaw, 0x0);
RS3D_CHECK_OFFSET(AI_PROBE, Pitch, 0x4);
RS3D_CHECK_OFFSET(AI_PROBE, Length, 0x8);
RS3D_CHECK_OFFSET(AI_PROBE, ClearDist, 0xc);
RS3D_CHECK_OFFSET(AI_PROBE, Grid, 0x10);

struct AI_CHASE {
    hal_vec3 Target;   /* 0x0 */
    hal_vec3 Steer;   /* 0xc */
    float Speed;   /* 0x18 */
    float TurnRate;   /* 0x1c */
    float CurSpeed;   /* 0x20 */
    float CurTurnRate;   /* 0x24 */
    float TargetDist;   /* 0x28 */
    float AvoidSpeed;   /* 0x2c */
    float FollowSpeed;   /* 0x30 */
    float Caution;   /* 0x34 */
    float TurnFactor;   /* 0x38 */
    float SpeedGoal;   /* 0x3c */
    float EaseTime;   /* 0x40 */
    float EaseRate;   /* 0x44 */
    AI_PROBE Probe;   /* 0x48 */
    hal_vec3 AvoidPoint;   /* 0x70 */
    float AvoidTime;   /* 0x7c */
    float AvoidPitch;   /* 0x80 */
    float AvoidYaw;   /* 0x84 */
    float AvoidClear;   /* 0x88 */
    float RecheckTime;   /* 0x8c */
    short SameCount;   /* 0x90 */
    short OtherCount;   /* 0x92 */
    sbyte Sector;   /* 0x94 */
    sbyte LastSector;   /* 0x95 */
    uchar Avoiding;   /* 0x96 */
    unsigned char _gap_0x97[1];
    obj_common Home;   /* 0x98 */
    hal_vec3 AreaPos;   /* 0xc8 */
    hal_vec3 AreaCenter;   /* 0xd4 */
    hal_vec3 AreaSize;   /* 0xe0 */
    short AreaKind;   /* 0xec */
    unsigned char _gap_0xee[2];
    ushort HitID;   /* 0xf0 */
    short Outside;   /* 0xf2 */
    float StraightTime;   /* 0xf4 */
    float LastDist;   /* 0xf8 */
    float AvoidLeft;   /* 0xfc */
    float FollowTime;   /* 0x100 */
};
RS3D_CHECK_SIZE(AI_CHASE, 0x104);
RS3D_CHECK_OFFSET(AI_CHASE, Target, 0x0);
RS3D_CHECK_OFFSET(AI_CHASE, Steer, 0xc);
RS3D_CHECK_OFFSET(AI_CHASE, Speed, 0x18);
RS3D_CHECK_OFFSET(AI_CHASE, TurnRate, 0x1c);
RS3D_CHECK_OFFSET(AI_CHASE, CurSpeed, 0x20);
RS3D_CHECK_OFFSET(AI_CHASE, CurTurnRate, 0x24);
RS3D_CHECK_OFFSET(AI_CHASE, TargetDist, 0x28);
RS3D_CHECK_OFFSET(AI_CHASE, AvoidSpeed, 0x2c);
RS3D_CHECK_OFFSET(AI_CHASE, FollowSpeed, 0x30);
RS3D_CHECK_OFFSET(AI_CHASE, Caution, 0x34);
RS3D_CHECK_OFFSET(AI_CHASE, TurnFactor, 0x38);
RS3D_CHECK_OFFSET(AI_CHASE, SpeedGoal, 0x3c);
RS3D_CHECK_OFFSET(AI_CHASE, EaseTime, 0x40);
RS3D_CHECK_OFFSET(AI_CHASE, EaseRate, 0x44);
RS3D_CHECK_OFFSET(AI_CHASE, Probe, 0x48);
RS3D_CHECK_OFFSET(AI_CHASE, AvoidPoint, 0x70);
RS3D_CHECK_OFFSET(AI_CHASE, AvoidTime, 0x7c);
RS3D_CHECK_OFFSET(AI_CHASE, AvoidPitch, 0x80);
RS3D_CHECK_OFFSET(AI_CHASE, AvoidYaw, 0x84);
RS3D_CHECK_OFFSET(AI_CHASE, AvoidClear, 0x88);
RS3D_CHECK_OFFSET(AI_CHASE, RecheckTime, 0x8c);
RS3D_CHECK_OFFSET(AI_CHASE, SameCount, 0x90);
RS3D_CHECK_OFFSET(AI_CHASE, OtherCount, 0x92);
RS3D_CHECK_OFFSET(AI_CHASE, Sector, 0x94);
RS3D_CHECK_OFFSET(AI_CHASE, LastSector, 0x95);
RS3D_CHECK_OFFSET(AI_CHASE, Avoiding, 0x96);
RS3D_CHECK_OFFSET(AI_CHASE, Home, 0x98);
RS3D_CHECK_OFFSET(AI_CHASE, AreaPos, 0xc8);
RS3D_CHECK_OFFSET(AI_CHASE, AreaCenter, 0xd4);
RS3D_CHECK_OFFSET(AI_CHASE, AreaSize, 0xe0);
RS3D_CHECK_OFFSET(AI_CHASE, AreaKind, 0xec);
RS3D_CHECK_OFFSET(AI_CHASE, HitID, 0xf0);
RS3D_CHECK_OFFSET(AI_CHASE, Outside, 0xf2);
RS3D_CHECK_OFFSET(AI_CHASE, StraightTime, 0xf4);
RS3D_CHECK_OFFSET(AI_CHASE, LastDist, 0xf8);
RS3D_CHECK_OFFSET(AI_CHASE, AvoidLeft, 0xfc);
RS3D_CHECK_OFFSET(AI_CHASE, FollowTime, 0x100);

struct AI_CONE_QUERY {
    hal_vec3 Pos;   /* 0x0 */
    hal_vec3 Dir;   /* 0xc */
    float Angle;   /* 0x18 */
    float MaxRange;   /* 0x1c */
    float MinRange;   /* 0x20 */
    uchar *Groups;   /* 0x24 */
    ushort IgnoreID;   /* 0x28 */
    uchar SkipFlagged;   /* 0x2a */
    unsigned char _gap_0x2b[1];
    ushort IDs[32];   /* 0x2c */
};
RS3D_CHECK_SIZE(AI_CONE_QUERY, 0x6c);
RS3D_CHECK_OFFSET(AI_CONE_QUERY, Pos, 0x0);
RS3D_CHECK_OFFSET(AI_CONE_QUERY, Dir, 0xc);
RS3D_CHECK_OFFSET(AI_CONE_QUERY, Angle, 0x18);
RS3D_CHECK_OFFSET(AI_CONE_QUERY, MaxRange, 0x1c);
RS3D_CHECK_OFFSET(AI_CONE_QUERY, MinRange, 0x20);
RS3D_CHECK_OFFSET(AI_CONE_QUERY, Groups, 0x24);
RS3D_CHECK_OFFSET(AI_CONE_QUERY, IgnoreID, 0x28);
RS3D_CHECK_OFFSET(AI_CONE_QUERY, SkipFlagged, 0x2a);
RS3D_CHECK_OFFSET(AI_CONE_QUERY, IDs, 0x2c);

struct AI_EVENT_DAMAGE {
    ushort ShotID;   /* 0x0 */
    ushort Damage;   /* 0x2 */
};
RS3D_CHECK_SIZE(AI_EVENT_DAMAGE, 0x4);
RS3D_CHECK_OFFSET(AI_EVENT_DAMAGE, ShotID, 0x0);
RS3D_CHECK_OFFSET(AI_EVENT_DAMAGE, Damage, 0x2);

struct AI_EVENT_PART {
    ushort ID;   /* 0x0 */
    short Kind;   /* 0x2 */
};
RS3D_CHECK_SIZE(AI_EVENT_PART, 0x4);
RS3D_CHECK_OFFSET(AI_EVENT_PART, ID, 0x0);
RS3D_CHECK_OFFSET(AI_EVENT_PART, Kind, 0x2);

struct AI_EVENT_SET_SPEED {
    unsigned char _gap_0x0[4];
    float Speed;   /* 0x4 */
    float MinSpeed;   /* 0x8 */
    float Time;   /* 0xc */
    bool Relative;   /* 0x10 */
    unsigned char _gap_0x11[3];
};
RS3D_CHECK_SIZE(AI_EVENT_SET_SPEED, 0x14);
RS3D_CHECK_OFFSET(AI_EVENT_SET_SPEED, Speed, 0x4);
RS3D_CHECK_OFFSET(AI_EVENT_SET_SPEED, MinSpeed, 0x8);
RS3D_CHECK_OFFSET(AI_EVENT_SET_SPEED, Time, 0xc);
RS3D_CHECK_OFFSET(AI_EVENT_SET_SPEED, Relative, 0x10);

struct AI_EVENT_SPEED {
    float Now;   /* 0x0 */
};
RS3D_CHECK_SIZE(AI_EVENT_SPEED, 0x4);
RS3D_CHECK_OFFSET(AI_EVENT_SPEED, Now, 0x0);

struct AI_EVENT_TOW {
    ushort ObjectID;   /* 0x0 */
    unsigned char _gap_0x2[2];
    int CableID;   /* 0x4 */
};
RS3D_CHECK_SIZE(AI_EVENT_TOW, 0x8);
RS3D_CHECK_OFFSET(AI_EVENT_TOW, ObjectID, 0x0);
RS3D_CHECK_OFFSET(AI_EVENT_TOW, CableID, 0x4);

struct AI_EVENT_USER {
    int Event;   /* 0x0 */
    float Param1;   /* 0x4 */
    float Param2;   /* 0x8 */
    float Param3;   /* 0xc */
    float Param4;   /* 0x10 */
    float Param5;   /* 0x14 */
};
RS3D_CHECK_SIZE(AI_EVENT_USER, 0x18);
RS3D_CHECK_OFFSET(AI_EVENT_USER, Event, 0x0);
RS3D_CHECK_OFFSET(AI_EVENT_USER, Param1, 0x4);
RS3D_CHECK_OFFSET(AI_EVENT_USER, Param2, 0x8);
RS3D_CHECK_OFFSET(AI_EVENT_USER, Param3, 0xc);
RS3D_CHECK_OFFSET(AI_EVENT_USER, Param4, 0x10);
RS3D_CHECK_OFFSET(AI_EVENT_USER, Param5, 0x14);

struct AI_EVENT_WAIT {
    float Time;   /* 0x0 */
    int Count;   /* 0x4 */
    uchar Counter;   /* 0x8 */
    uchar Flag;   /* 0x9 */
    uchar FlagValue;   /* 0xa */
    unsigned char _gap_0xb[1];
};
RS3D_CHECK_SIZE(AI_EVENT_WAIT, 0xc);
RS3D_CHECK_OFFSET(AI_EVENT_WAIT, Time, 0x0);
RS3D_CHECK_OFFSET(AI_EVENT_WAIT, Count, 0x4);
RS3D_CHECK_OFFSET(AI_EVENT_WAIT, Counter, 0x8);
RS3D_CHECK_OFFSET(AI_EVENT_WAIT, Flag, 0x9);
RS3D_CHECK_OFFSET(AI_EVENT_WAIT, FlagValue, 0xa);

struct AI_EVENT_WEAPON {
    int Weapon;   /* 0x0 */
    float Power;   /* 0x4 */
};
RS3D_CHECK_SIZE(AI_EVENT_WEAPON, 0x8);
RS3D_CHECK_OFFSET(AI_EVENT_WEAPON, Weapon, 0x0);
RS3D_CHECK_OFFSET(AI_EVENT_WEAPON, Power, 0x4);

union AI_EVENT_KIND {
    int Data[6];
    AI_EVENT_SPEED Speed;
    AI_EVENT_USER User;
    AI_EVENT_WAIT Wait;
    AI_EVENT_DAMAGE Damage;
    AI_EVENT_WEAPON Weapon;
    char *Command;
    AI_EVENT_TOW Tow;
    AI_EVENT_SET_SPEED SetSpeed;
    AI_EVENT_PART Part;
};
RS3D_CHECK_SIZE(AI_EVENT_KIND, 0x18);

struct AI_EVENT_MSG {
    AI_EVENT_KIND Kind;   /* 0x0 */
    sbyte Type;   /* 0x18 */
    unsigned char _gap_0x19[3];
};
RS3D_CHECK_SIZE(AI_EVENT_MSG, 0x1c);
RS3D_CHECK_OFFSET(AI_EVENT_MSG, Kind, 0x0);
RS3D_CHECK_OFFSET(AI_EVENT_MSG, Type, 0x18);

typedef int __cdecl ai_fire_fn(message_obj *obj, int shot);

struct AI_GUN {
    float BurstTime;   /* 0x0 */
    float PauseTime;   /* 0x4 */
    float Jitter;   /* 0x8 */
    float Timer;   /* 0xc */
    float ShotDelay;   /* 0x10 */
    float Power;   /* 0x14 */
    ai_fire_fn *FireFn;   /* 0x18 */
    short Shots;   /* 0x1c */
    short ShotCount;   /* 0x1e */
    float BlockDist;   /* 0x20 */
    short Range;   /* 0x24 */
    short ShotSpeed;   /* 0x26 */
    char SubShot;   /* 0x28 */
    uchar Blocked;   /* 0x29 */
    char Spread;   /* 0x2a */
    uchar Bursting;   /* 0x2b */
};
RS3D_CHECK_SIZE(AI_GUN, 0x2c);
RS3D_CHECK_OFFSET(AI_GUN, BurstTime, 0x0);
RS3D_CHECK_OFFSET(AI_GUN, PauseTime, 0x4);
RS3D_CHECK_OFFSET(AI_GUN, Jitter, 0x8);
RS3D_CHECK_OFFSET(AI_GUN, Timer, 0xc);
RS3D_CHECK_OFFSET(AI_GUN, ShotDelay, 0x10);
RS3D_CHECK_OFFSET(AI_GUN, Power, 0x14);
RS3D_CHECK_OFFSET(AI_GUN, FireFn, 0x18);
RS3D_CHECK_OFFSET(AI_GUN, Shots, 0x1c);
RS3D_CHECK_OFFSET(AI_GUN, ShotCount, 0x1e);
RS3D_CHECK_OFFSET(AI_GUN, BlockDist, 0x20);
RS3D_CHECK_OFFSET(AI_GUN, Range, 0x24);
RS3D_CHECK_OFFSET(AI_GUN, ShotSpeed, 0x26);
RS3D_CHECK_OFFSET(AI_GUN, SubShot, 0x28);
RS3D_CHECK_OFFSET(AI_GUN, Blocked, 0x29);
RS3D_CHECK_OFFSET(AI_GUN, Spread, 0x2a);
RS3D_CHECK_OFFSET(AI_GUN, Bursting, 0x2b);

union AI_HEALTH {
    int *Table;
    int Value;
};
RS3D_CHECK_SIZE(AI_HEALTH, 0x4);

struct hal_quat {
    float w;   /* 0x0 */
    float x;   /* 0x4 */
    float y;   /* 0x8 */
    float z;   /* 0xc */
};
RS3D_CHECK_SIZE(hal_quat, 0x10);
RS3D_CHECK_OFFSET(hal_quat, w, 0x0);
RS3D_CHECK_OFFSET(hal_quat, x, 0x4);
RS3D_CHECK_OFFSET(hal_quat, y, 0x8);
RS3D_CHECK_OFFSET(hal_quat, z, 0xc);

struct hal_spline {
    int NumPoints;   /* 0x0 */
    hal_vec3 *Points;   /* 0x4 */
    float *Times;   /* 0x8 */
};
RS3D_CHECK_SIZE(hal_spline, 0xc);
RS3D_CHECK_OFFSET(hal_spline, NumPoints, 0x0);
RS3D_CHECK_OFFSET(hal_spline, Points, 0x4);
RS3D_CHECK_OFFSET(hal_spline, Times, 0x8);

struct AI_SPLINE {
    hal_spline Curve;   /* 0x0 */
    hal_vec3 Rot;   /* 0xc */
    hal_vec3 Down;   /* 0x18 */
    l3d_spline *Current;   /* 0x24 */
    l3d_spline *Next;   /* 0x28 */
    float Rate;   /* 0x2c */
    float T;   /* 0x30 */
    int Laps;   /* 0x34 */
    float Height;   /* 0x38 */
    int EventIdx;   /* 0x3c */
    float EventPos;   /* 0x40 */
    float Bank;   /* 0x44 */
    float Speed;   /* 0x48 */
    float SpeedFrom;   /* 0x4c */
    float SpeedTo;   /* 0x50 */
    float SpeedDelta;   /* 0x54 */
    float SpeedBlend;   /* 0x58 */
    float SpeedBlendRate;   /* 0x5c */
    float MaxVariance;   /* 0x60 */
    float VarianceOverride;   /* 0x64 */
    float Variance;   /* 0x68 */
    float VarianceRate;   /* 0x6c */
    float VarianceTime;   /* 0x70 */
    float SwayBlendRate;   /* 0x74 */
    float SwayAngleBlendRate;   /* 0x78 */
    float BankScale;   /* 0x7c */
    float Sway;   /* 0x80 */
    float SwayTo;   /* 0x84 */
    float SwayTimer;   /* 0x88 */
    float SwayBlend;   /* 0x8c */
    float SwayDelta;   /* 0x90 */
    float SwayFrom;   /* 0x94 */
    float SwayAngle;   /* 0x98 */
    float SwayAngleTo;   /* 0x9c */
    float SwayAngleTimer;   /* 0xa0 */
    float SwayAngleBlend;   /* 0xa4 */
    float SwayAngleDelta;   /* 0xa8 */
    float SwayAngleFrom;   /* 0xac */
    hal_vec3 LastMotion;   /* 0xb0 */
    hal_quat Turn;   /* 0xbc */
    float TurnLimit;   /* 0xcc */
    hal_vec3 Pos;   /* 0xd0 */
    float Offset;   /* 0xdc */
    float OffsetAngle;   /* 0xe0 */
    float PushAngle;   /* 0xe4 */
    float Push;   /* 0xe8 */
    float PushT;   /* 0xec */
    float PushRate;   /* 0xf0 */
    float NoseUpRate;   /* 0xf4 */
    float NoseUp;   /* 0xf8 */
    uchar WaitFlag;   /* 0xfc */
    uchar WaitFlagValue;   /* 0xfd */
    uchar WaitCounter;   /* 0xfe */
    unsigned char _gap_0xff[1];
    int WaitCount;   /* 0x100 */
    float WaitTime;   /* 0x104 */
};
RS3D_CHECK_SIZE(AI_SPLINE, 0x108);
RS3D_CHECK_OFFSET(AI_SPLINE, Curve, 0x0);
RS3D_CHECK_OFFSET(AI_SPLINE, Rot, 0xc);
RS3D_CHECK_OFFSET(AI_SPLINE, Down, 0x18);
RS3D_CHECK_OFFSET(AI_SPLINE, Current, 0x24);
RS3D_CHECK_OFFSET(AI_SPLINE, Next, 0x28);
RS3D_CHECK_OFFSET(AI_SPLINE, Rate, 0x2c);
RS3D_CHECK_OFFSET(AI_SPLINE, T, 0x30);
RS3D_CHECK_OFFSET(AI_SPLINE, Laps, 0x34);
RS3D_CHECK_OFFSET(AI_SPLINE, Height, 0x38);
RS3D_CHECK_OFFSET(AI_SPLINE, EventIdx, 0x3c);
RS3D_CHECK_OFFSET(AI_SPLINE, EventPos, 0x40);
RS3D_CHECK_OFFSET(AI_SPLINE, Bank, 0x44);
RS3D_CHECK_OFFSET(AI_SPLINE, Speed, 0x48);
RS3D_CHECK_OFFSET(AI_SPLINE, SpeedFrom, 0x4c);
RS3D_CHECK_OFFSET(AI_SPLINE, SpeedTo, 0x50);
RS3D_CHECK_OFFSET(AI_SPLINE, SpeedDelta, 0x54);
RS3D_CHECK_OFFSET(AI_SPLINE, SpeedBlend, 0x58);
RS3D_CHECK_OFFSET(AI_SPLINE, SpeedBlendRate, 0x5c);
RS3D_CHECK_OFFSET(AI_SPLINE, MaxVariance, 0x60);
RS3D_CHECK_OFFSET(AI_SPLINE, VarianceOverride, 0x64);
RS3D_CHECK_OFFSET(AI_SPLINE, Variance, 0x68);
RS3D_CHECK_OFFSET(AI_SPLINE, VarianceRate, 0x6c);
RS3D_CHECK_OFFSET(AI_SPLINE, VarianceTime, 0x70);
RS3D_CHECK_OFFSET(AI_SPLINE, SwayBlendRate, 0x74);
RS3D_CHECK_OFFSET(AI_SPLINE, SwayAngleBlendRate, 0x78);
RS3D_CHECK_OFFSET(AI_SPLINE, BankScale, 0x7c);
RS3D_CHECK_OFFSET(AI_SPLINE, Sway, 0x80);
RS3D_CHECK_OFFSET(AI_SPLINE, SwayTo, 0x84);
RS3D_CHECK_OFFSET(AI_SPLINE, SwayTimer, 0x88);
RS3D_CHECK_OFFSET(AI_SPLINE, SwayBlend, 0x8c);
RS3D_CHECK_OFFSET(AI_SPLINE, SwayDelta, 0x90);
RS3D_CHECK_OFFSET(AI_SPLINE, SwayFrom, 0x94);
RS3D_CHECK_OFFSET(AI_SPLINE, SwayAngle, 0x98);
RS3D_CHECK_OFFSET(AI_SPLINE, SwayAngleTo, 0x9c);
RS3D_CHECK_OFFSET(AI_SPLINE, SwayAngleTimer, 0xa0);
RS3D_CHECK_OFFSET(AI_SPLINE, SwayAngleBlend, 0xa4);
RS3D_CHECK_OFFSET(AI_SPLINE, SwayAngleDelta, 0xa8);
RS3D_CHECK_OFFSET(AI_SPLINE, SwayAngleFrom, 0xac);
RS3D_CHECK_OFFSET(AI_SPLINE, LastMotion, 0xb0);
RS3D_CHECK_OFFSET(AI_SPLINE, Turn, 0xbc);
RS3D_CHECK_OFFSET(AI_SPLINE, TurnLimit, 0xcc);
RS3D_CHECK_OFFSET(AI_SPLINE, Pos, 0xd0);
RS3D_CHECK_OFFSET(AI_SPLINE, Offset, 0xdc);
RS3D_CHECK_OFFSET(AI_SPLINE, OffsetAngle, 0xe0);
RS3D_CHECK_OFFSET(AI_SPLINE, PushAngle, 0xe4);
RS3D_CHECK_OFFSET(AI_SPLINE, Push, 0xe8);
RS3D_CHECK_OFFSET(AI_SPLINE, PushT, 0xec);
RS3D_CHECK_OFFSET(AI_SPLINE, PushRate, 0xf0);
RS3D_CHECK_OFFSET(AI_SPLINE, NoseUpRate, 0xf4);
RS3D_CHECK_OFFSET(AI_SPLINE, NoseUp, 0xf8);
RS3D_CHECK_OFFSET(AI_SPLINE, WaitFlag, 0xfc);
RS3D_CHECK_OFFSET(AI_SPLINE, WaitFlagValue, 0xfd);
RS3D_CHECK_OFFSET(AI_SPLINE, WaitCounter, 0xfe);
RS3D_CHECK_OFFSET(AI_SPLINE, WaitCount, 0x100);
RS3D_CHECK_OFFSET(AI_SPLINE, WaitTime, 0x104);

union AI_WANDER_AREA {
    l3d_sphere *Sphere;
    l3d_object *Box;
};
RS3D_CHECK_SIZE(AI_WANDER_AREA, 0x4);

struct AI_WANDER {
    hal_vec3 WantDir;   /* 0x0 */
    float TurnRate;   /* 0xc */
    float CurTurnRate;   /* 0x10 */
    float Speed;   /* 0x14 */
    float Timer;   /* 0x18 */
    float Angle;   /* 0x1c */
    float AngleVariance;   /* 0x20 */
    float Time;   /* 0x24 */
    float TimeVariance;   /* 0x28 */
    float RandomTurnRate;   /* 0x2c */
    AI_WANDER_AREA Area;   /* 0x30 */
    uchar Turning;   /* 0x34 */
    uchar Reached;   /* 0x35 */
    unsigned char _gap_0x36[2];
};
RS3D_CHECK_SIZE(AI_WANDER, 0x38);
RS3D_CHECK_OFFSET(AI_WANDER, WantDir, 0x0);
RS3D_CHECK_OFFSET(AI_WANDER, TurnRate, 0xc);
RS3D_CHECK_OFFSET(AI_WANDER, CurTurnRate, 0x10);
RS3D_CHECK_OFFSET(AI_WANDER, Speed, 0x14);
RS3D_CHECK_OFFSET(AI_WANDER, Timer, 0x18);
RS3D_CHECK_OFFSET(AI_WANDER, Angle, 0x1c);
RS3D_CHECK_OFFSET(AI_WANDER, AngleVariance, 0x20);
RS3D_CHECK_OFFSET(AI_WANDER, Time, 0x24);
RS3D_CHECK_OFFSET(AI_WANDER, TimeVariance, 0x28);
RS3D_CHECK_OFFSET(AI_WANDER, RandomTurnRate, 0x2c);
RS3D_CHECK_OFFSET(AI_WANDER, Area, 0x30);
RS3D_CHECK_OFFSET(AI_WANDER, Turning, 0x34);
RS3D_CHECK_OFFSET(AI_WANDER, Reached, 0x35);

union AI_MOVE {
    AI_SPLINE Spline;
    AI_WANDER Wander;
    AI_CHASE Chase;
};
RS3D_CHECK_SIZE(AI_MOVE, 0x108);

struct AI_PROBE_GROUP {
    uchar Group;   /* 0x0 */
    uchar SphereOnly;   /* 0x1 */
};
RS3D_CHECK_SIZE(AI_PROBE_GROUP, 0x2);
RS3D_CHECK_OFFSET(AI_PROBE_GROUP, Group, 0x0);
RS3D_CHECK_OFFSET(AI_PROBE_GROUP, SphereOnly, 0x1);

struct message_iter {
    ushort node;   /* 0x0 */
    ushort next;   /* 0x2 */
    ushort next2;   /* 0x4 */
};
RS3D_CHECK_SIZE(message_iter, 0x6);
RS3D_CHECK_OFFSET(message_iter, node, 0x0);
RS3D_CHECK_OFFSET(message_iter, next, 0x2);
RS3D_CHECK_OFFSET(message_iter, next2, 0x4);

struct AI_RAY_QUERY {
    short NumHits;   /* 0x0 */
    ushort HitIDs[8];   /* 0x2 */
    unsigned char _gap_0x12[2];
    float Length;   /* 0x14 */
    short Done;   /* 0x18 */
    unsigned char _gap_0x1a[2];
    float HitT;   /* 0x1c */
    float HitTs[8];   /* 0x20 */
    message_iter Iter;   /* 0x40 */
    unsigned char _gap_0x46[2];
    hal_vec3 Ray;   /* 0x48 */
    hal_vec3 Origin;   /* 0x54 */
};
RS3D_CHECK_SIZE(AI_RAY_QUERY, 0x60);
RS3D_CHECK_OFFSET(AI_RAY_QUERY, NumHits, 0x0);
RS3D_CHECK_OFFSET(AI_RAY_QUERY, HitIDs, 0x2);
RS3D_CHECK_OFFSET(AI_RAY_QUERY, Length, 0x14);
RS3D_CHECK_OFFSET(AI_RAY_QUERY, Done, 0x18);
RS3D_CHECK_OFFSET(AI_RAY_QUERY, HitT, 0x1c);
RS3D_CHECK_OFFSET(AI_RAY_QUERY, HitTs, 0x20);
RS3D_CHECK_OFFSET(AI_RAY_QUERY, Iter, 0x40);
RS3D_CHECK_OFFSET(AI_RAY_QUERY, Ray, 0x48);
RS3D_CHECK_OFFSET(AI_RAY_QUERY, Origin, 0x54);

struct AI_TARGET {
    float ViewCos;   /* 0x0 */
    float ViewRange;   /* 0x4 */
    float FireCos;   /* 0x8 */
    float FireRange;   /* 0xc */
    float SearchTimer;   /* 0x10 */
    char *Name;   /* 0x14 */
    char Class;   /* 0x18 */
    char Class2;   /* 0x19 */
    ushort ID;   /* 0x1a */
    ushort Group;   /* 0x1c */
    ushort Node;   /* 0x1e */
    uchar Linked;   /* 0x20 */
    uchar Enabled;   /* 0x21 */
    uchar Side0Only;   /* 0x22 */
    uchar PlayerHold;   /* 0x23 */
};
RS3D_CHECK_SIZE(AI_TARGET, 0x24);
RS3D_CHECK_OFFSET(AI_TARGET, ViewCos, 0x0);
RS3D_CHECK_OFFSET(AI_TARGET, ViewRange, 0x4);
RS3D_CHECK_OFFSET(AI_TARGET, FireCos, 0x8);
RS3D_CHECK_OFFSET(AI_TARGET, FireRange, 0xc);
RS3D_CHECK_OFFSET(AI_TARGET, SearchTimer, 0x10);
RS3D_CHECK_OFFSET(AI_TARGET, Name, 0x14);
RS3D_CHECK_OFFSET(AI_TARGET, Class, 0x18);
RS3D_CHECK_OFFSET(AI_TARGET, Class2, 0x19);
RS3D_CHECK_OFFSET(AI_TARGET, ID, 0x1a);
RS3D_CHECK_OFFSET(AI_TARGET, Group, 0x1c);
RS3D_CHECK_OFFSET(AI_TARGET, Node, 0x1e);
RS3D_CHECK_OFFSET(AI_TARGET, Linked, 0x20);
RS3D_CHECK_OFFSET(AI_TARGET, Enabled, 0x21);
RS3D_CHECK_OFFSET(AI_TARGET, Side0Only, 0x22);
RS3D_CHECK_OFFSET(AI_TARGET, PlayerHold, 0x23);

struct AI_VARS {
    ai_sys_block *block;   /* 0x0 */
    uchar num_units;   /* 0x4 */
    uchar first_unit;   /* 0x5 */
    byte pad_0x6[2];   /* 0x6 */
    AI_MOVE Move;   /* 0x8 */
    ushort MoveFlags;   /* 0x110 */
    uchar MoveMode;   /* 0x112 */
    byte pad_0x113;   /* 0x113 */
    AI_TARGET Common_Target;   /* 0x114 */
    AI_GUN Common_Gun0;   /* 0x138 */
    AI_GUN Common_Gun1;   /* 0x164 */
    AI_HEALTH Health;   /* 0x190 */
    int MaxHealth;   /* 0x194 */
    ushort Common_MyID;   /* 0x198 */
    short Side;   /* 0x19a */
    int *GenAlive;   /* 0x19c */
    int *GenKilled;   /* 0x1a0 */
    uchar Remove;   /* 0x1a4 */
    uchar DestroyEvent;   /* 0x1a5 */
    uchar Finished;   /* 0x1a6 */
    uchar FromGenerator;   /* 0x1a7 */
    void *type_vars;   /* 0x1a8 */
};
RS3D_CHECK_SIZE(AI_VARS, 0x1ac);
RS3D_CHECK_OFFSET(AI_VARS, block, 0x0);
RS3D_CHECK_OFFSET(AI_VARS, num_units, 0x4);
RS3D_CHECK_OFFSET(AI_VARS, first_unit, 0x5);
RS3D_CHECK_OFFSET(AI_VARS, pad_0x6, 0x6);
RS3D_CHECK_OFFSET(AI_VARS, Move, 0x8);
RS3D_CHECK_OFFSET(AI_VARS, MoveFlags, 0x110);
RS3D_CHECK_OFFSET(AI_VARS, MoveMode, 0x112);
RS3D_CHECK_OFFSET(AI_VARS, pad_0x113, 0x113);
RS3D_CHECK_OFFSET(AI_VARS, Common_Target, 0x114);
RS3D_CHECK_OFFSET(AI_VARS, Common_Gun0, 0x138);
RS3D_CHECK_OFFSET(AI_VARS, Common_Gun1, 0x164);
RS3D_CHECK_OFFSET(AI_VARS, Health, 0x190);
RS3D_CHECK_OFFSET(AI_VARS, MaxHealth, 0x194);
RS3D_CHECK_OFFSET(AI_VARS, Common_MyID, 0x198);
RS3D_CHECK_OFFSET(AI_VARS, Side, 0x19a);
RS3D_CHECK_OFFSET(AI_VARS, GenAlive, 0x19c);
RS3D_CHECK_OFFSET(AI_VARS, GenKilled, 0x1a0);
RS3D_CHECK_OFFSET(AI_VARS, Remove, 0x1a4);
RS3D_CHECK_OFFSET(AI_VARS, DestroyEvent, 0x1a5);
RS3D_CHECK_OFFSET(AI_VARS, Finished, 0x1a6);
RS3D_CHECK_OFFSET(AI_VARS, FromGenerator, 0x1a7);
RS3D_CHECK_OFFSET(AI_VARS, type_vars, 0x1a8);

struct ATAT_OBJECT_VARS {
    obj_common common;   /* 0x0 */
    object_inst *inst;   /* 0x30 */
    l3d_atat *l3dParam;   /* 0x34 */
    AI_VARS *ai;   /* 0x38 */
    hal_node *tnode_Neck;   /* 0x3c */
    hal_node *tnode_Head;   /* 0x40 */
    hob_tnode *neck_node;   /* 0x44 */
    hob_tnode *head_node;   /* 0x48 */
    shadow *shadow;   /* 0x4c */
    float radius;   /* 0x50 */
    float scale;   /* 0x54 */
    float HeadYaw;   /* 0x58 */
    float HeadPitch;   /* 0x5c */
    ushort hit_node;   /* 0x60 */
    ushort radar_node;   /* 0x62 */
    unsigned char _gap_0x64[2];
    ushort side_node;   /* 0x66 */
    ushort class5_node;   /* 0x68 */
    ushort tow_node;   /* 0x6a */
    bool tripped;   /* 0x6c */
    sbyte fall_stage;   /* 0x6d */
    uchar next_foot;   /* 0x6e */
    uchar AnimationIndex;   /* 0x6f */
    hal_animset *AnimationData[2];   /* 0x70 */
    int AnimationObjectHandle;   /* 0x78 */
    uint AnimationHandle;   /* 0x7c */
    float AnimationPhase;   /* 0x80 */
    float AnimationDuration;   /* 0x84 */
    float AnimationRate;   /* 0x88 */
    unsigned char _gap_0x8c[4];
    sbyte fall_pending;   /* 0x90 */
    bool toppled;   /* 0x91 */
    bool killed;   /* 0x92 */
    bool snd_on;   /* 0x93 */
    SND_EMITTER loop_snd;   /* 0x94 */
    uint field_0xd8;   /* 0xd8 */
    float saved_speed;   /* 0xdc */
    ushort anode_Body;   /* 0xe0 */
    ushort anode_Head;   /* 0xe2 */
    short updates_out_of_range;   /* 0xe4 */
    uchar State;   /* 0xe6 */
    sbyte step_index;   /* 0xe7 */
    ushort tower_id;   /* 0xe8 */
    unsigned char _gap_0xea[2];
    int cable_id;   /* 0xec */
    float step_phase;   /* 0xf0 */
    float next_step_phase;   /* 0xf4 */
    float TrackingSpeed;   /* 0xf8 */
    float lod_timer;   /* 0xfc */
};
RS3D_CHECK_SIZE(ATAT_OBJECT_VARS, 0x100);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, common, 0x0);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, inst, 0x30);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, l3dParam, 0x34);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, ai, 0x38);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, tnode_Neck, 0x3c);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, tnode_Head, 0x40);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, neck_node, 0x44);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, head_node, 0x48);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, shadow, 0x4c);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, radius, 0x50);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, scale, 0x54);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, HeadYaw, 0x58);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, HeadPitch, 0x5c);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, hit_node, 0x60);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, radar_node, 0x62);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, side_node, 0x66);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, class5_node, 0x68);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, tow_node, 0x6a);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, tripped, 0x6c);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, fall_stage, 0x6d);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, next_foot, 0x6e);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, AnimationIndex, 0x6f);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, AnimationData, 0x70);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, AnimationObjectHandle, 0x78);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, AnimationHandle, 0x7c);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, AnimationPhase, 0x80);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, AnimationDuration, 0x84);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, AnimationRate, 0x88);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, fall_pending, 0x90);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, toppled, 0x91);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, killed, 0x92);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, snd_on, 0x93);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, loop_snd, 0x94);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, field_0xd8, 0xd8);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, saved_speed, 0xdc);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, anode_Body, 0xe0);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, anode_Head, 0xe2);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, updates_out_of_range, 0xe4);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, State, 0xe6);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, step_index, 0xe7);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, tower_id, 0xe8);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, cable_id, 0xec);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, step_phase, 0xf0);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, next_step_phase, 0xf4);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, TrackingSpeed, 0xf8);
RS3D_CHECK_OFFSET(ATAT_OBJECT_VARS, lod_timer, 0xfc);

typedef ushort WORD;

typedef WORD ATOM;

struct ATPT_OBJECT_VARS {
    obj_common common;   /* 0x0 */
    object_inst *inst;   /* 0x30 */
    l3d_atpt *l3dParam;   /* 0x34 */
    AI_VARS *ai;   /* 0x38 */
    hal_node *tnode_Guns;   /* 0x3c */
    hal_node *tnode_Barrels;   /* 0x40 */
    hob_tnode *node_Guns;   /* 0x44 */
    hob_tnode *node_Barrels;   /* 0x48 */
    shadow *shadow;   /* 0x4c */
    float Radius;   /* 0x50 */
    float Scale;   /* 0x54 */
    float TrackingSpeed;   /* 0x58 */
    float RecoilTime;   /* 0x5c */
    float RecoilAmount;   /* 0x60 */
    float GunYaw;   /* 0x64 */
    float GunPitch;   /* 0x68 */
    short State;   /* 0x6c */
    short field_0x6e;   /* 0x6e */
    float StepPhase;   /* 0x70 */
    float NextStepTime;   /* 0x74 */
    short StepIndex;   /* 0x78 */
    ushort HitGroupNode;   /* 0x7a */
    ushort RadarGroupNode;   /* 0x7c */
    unsigned char _gap_0x7e[2];
    ushort SideGroupNode;   /* 0x80 */
    ushort Class5GroupNode;   /* 0x82 */
    short AnimationIndex;   /* 0x84 */
    unsigned char _gap_0x86[2];
    hal_animset *AnimationData[3];   /* 0x88 */
    int AnimationObjectHandle;   /* 0x94 */
    uint AnimationHandle;   /* 0x98 */
    float AnimationPhase;   /* 0x9c */
    float AnimationDuration;   /* 0xa0 */
    float AnimationRate;   /* 0xa4 */
    float WaitTime;   /* 0xa8 */
    int WaitCount;   /* 0xac */
    uchar WaitCounter;   /* 0xb0 */
    uchar WaitFlag;   /* 0xb1 */
    uchar WaitFlagValue;   /* 0xb2 */
    char AnimationRequest;   /* 0xb3 */
    int OutOfRangeCount;   /* 0xb4 */
};
RS3D_CHECK_SIZE(ATPT_OBJECT_VARS, 0xb8);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, common, 0x0);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, inst, 0x30);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, l3dParam, 0x34);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, ai, 0x38);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, tnode_Guns, 0x3c);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, tnode_Barrels, 0x40);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, node_Guns, 0x44);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, node_Barrels, 0x48);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, shadow, 0x4c);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, Radius, 0x50);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, Scale, 0x54);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, TrackingSpeed, 0x58);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, RecoilTime, 0x5c);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, RecoilAmount, 0x60);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, GunYaw, 0x64);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, GunPitch, 0x68);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, State, 0x6c);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, field_0x6e, 0x6e);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, StepPhase, 0x70);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, NextStepTime, 0x74);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, StepIndex, 0x78);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, HitGroupNode, 0x7a);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, RadarGroupNode, 0x7c);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, SideGroupNode, 0x80);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, Class5GroupNode, 0x82);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, AnimationIndex, 0x84);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, AnimationData, 0x88);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, AnimationObjectHandle, 0x94);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, AnimationHandle, 0x98);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, AnimationPhase, 0x9c);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, AnimationDuration, 0xa0);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, AnimationRate, 0xa4);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, WaitTime, 0xa8);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, WaitCount, 0xac);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, WaitCounter, 0xb0);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, WaitFlag, 0xb1);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, WaitFlagValue, 0xb2);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, AnimationRequest, 0xb3);
RS3D_CHECK_OFFSET(ATPT_OBJECT_VARS, OutOfRangeCount, 0xb4);

struct ATST_OBJECT_VARS {
    obj_common common;   /* 0x0 */
    object_inst *inst;   /* 0x30 */
    l3d_atst *l3dParam;   /* 0x34 */
    AI_VARS *ai;   /* 0x38 */
    hal_node *tnode_Body;   /* 0x3c */
    hal_node *tnode_Guns;   /* 0x40 */
    hob_tnode *body_node;   /* 0x44 */
    hob_tnode *guns_node;   /* 0x48 */
    shadow *shadow;   /* 0x4c */
    float radius;   /* 0x50 */
    float scale;   /* 0x54 */
    float BodyYaw;   /* 0x58 */
    float BodyPitch;   /* 0x5c */
    float TrackingSpeed;   /* 0x60 */
    float RecoilTime;   /* 0x64 */
    float RecoilAmount;   /* 0x68 */
    float muzzle_y;   /* 0x6c */
    ushort hit_node;   /* 0x70 */
    ushort radar_node;   /* 0x72 */
    unsigned char _gap_0x74[2];
    ushort side_node;   /* 0x76 */
    ushort class5_node;   /* 0x78 */
    ushort attached_id;   /* 0x7a */
    uchar field_0x7c;   /* 0x7c */
    unsigned char _gap_0x7d[1];
    short AnimationIndex;   /* 0x7e */
    hal_animset *AnimationData[3];   /* 0x80 */
    int AnimationObjectHandle;   /* 0x8c */
    uint AnimationHandle;   /* 0x90 */
    float AnimationPhase;   /* 0x94 */
    float AnimationDuration;   /* 0x98 */
    float AnimationRate;   /* 0x9c */
    float wait_time;   /* 0xa0 */
    int wait_count;   /* 0xa4 */
    uchar wait_counter;   /* 0xa8 */
    uchar wait_flag;   /* 0xa9 */
    uchar wait_flag_value;   /* 0xaa */
    sbyte AnimationRequest;   /* 0xab */
    float step_phase;   /* 0xac */
    float next_step_phase;   /* 0xb0 */
    SND_EMITTER loop_snd;   /* 0xb4 */
    uchar snd_on;   /* 0xf8 */
    uchar updates_out_of_range;   /* 0xf9 */
    sbyte State;   /* 0xfa */
    sbyte step_index;   /* 0xfb */
};
RS3D_CHECK_SIZE(ATST_OBJECT_VARS, 0xfc);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, common, 0x0);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, inst, 0x30);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, l3dParam, 0x34);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, ai, 0x38);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, tnode_Body, 0x3c);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, tnode_Guns, 0x40);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, body_node, 0x44);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, guns_node, 0x48);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, shadow, 0x4c);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, radius, 0x50);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, scale, 0x54);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, BodyYaw, 0x58);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, BodyPitch, 0x5c);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, TrackingSpeed, 0x60);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, RecoilTime, 0x64);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, RecoilAmount, 0x68);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, muzzle_y, 0x6c);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, hit_node, 0x70);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, radar_node, 0x72);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, side_node, 0x76);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, class5_node, 0x78);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, attached_id, 0x7a);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, field_0x7c, 0x7c);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, AnimationIndex, 0x7e);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, AnimationData, 0x80);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, AnimationObjectHandle, 0x8c);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, AnimationHandle, 0x90);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, AnimationPhase, 0x94);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, AnimationDuration, 0x98);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, AnimationRate, 0x9c);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, wait_time, 0xa0);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, wait_count, 0xa4);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, wait_counter, 0xa8);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, wait_flag, 0xa9);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, wait_flag_value, 0xaa);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, AnimationRequest, 0xab);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, step_phase, 0xac);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, next_step_phase, 0xb0);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, loop_snd, 0xb4);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, snd_on, 0xf8);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, updates_out_of_range, 0xf9);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, State, 0xfa);
RS3D_CHECK_OFFSET(ATST_OBJECT_VARS, step_index, 0xfb);

struct AWING_VARS {
    int player;   /* 0x0 */
    hob_tnode *flap_l_node;   /* 0x4 */
    hob_tnode *flap_r_node;   /* 0x8 */
    hal_node *flap_l_tn;   /* 0xc */
    hal_node *flap_r_tn;   /* 0x10 */
    hob_tnode *eng_l_node;   /* 0x14 */
    hob_tnode *eng_r_node;   /* 0x18 */
    hal_node *eng_l_tn;   /* 0x1c */
    hal_node *eng_r_tn;   /* 0x20 */
    hob_tnode *gun_l_node;   /* 0x24 */
    hob_tnode *gun_r_node;   /* 0x28 */
    hal_node *gun_l_tn;   /* 0x2c */
    hal_node *gun_r_tn;   /* 0x30 */
    ushort target;   /* 0x34 */
    uchar pad_0x36[2];   /* 0x36 */
    float gun_angle;   /* 0x38 */
    float gun_angle_target;   /* 0x3c */
    float gun_l_yaw;   /* 0x40 */
    float gun_r_yaw;   /* 0x44 */
    uchar fire_side;   /* 0x48 */
    uchar pad_0x49[3];   /* 0x49 */
};
RS3D_CHECK_SIZE(AWING_VARS, 0x4c);
RS3D_CHECK_OFFSET(AWING_VARS, player, 0x0);
RS3D_CHECK_OFFSET(AWING_VARS, flap_l_node, 0x4);
RS3D_CHECK_OFFSET(AWING_VARS, flap_r_node, 0x8);
RS3D_CHECK_OFFSET(AWING_VARS, flap_l_tn, 0xc);
RS3D_CHECK_OFFSET(AWING_VARS, flap_r_tn, 0x10);
RS3D_CHECK_OFFSET(AWING_VARS, eng_l_node, 0x14);
RS3D_CHECK_OFFSET(AWING_VARS, eng_r_node, 0x18);
RS3D_CHECK_OFFSET(AWING_VARS, eng_l_tn, 0x1c);
RS3D_CHECK_OFFSET(AWING_VARS, eng_r_tn, 0x20);
RS3D_CHECK_OFFSET(AWING_VARS, gun_l_node, 0x24);
RS3D_CHECK_OFFSET(AWING_VARS, gun_r_node, 0x28);
RS3D_CHECK_OFFSET(AWING_VARS, gun_l_tn, 0x2c);
RS3D_CHECK_OFFSET(AWING_VARS, gun_r_tn, 0x30);
RS3D_CHECK_OFFSET(AWING_VARS, target, 0x34);
RS3D_CHECK_OFFSET(AWING_VARS, pad_0x36, 0x36);
RS3D_CHECK_OFFSET(AWING_VARS, gun_angle, 0x38);
RS3D_CHECK_OFFSET(AWING_VARS, gun_angle_target, 0x3c);
RS3D_CHECK_OFFSET(AWING_VARS, gun_l_yaw, 0x40);
RS3D_CHECK_OFFSET(AWING_VARS, gun_r_yaw, 0x44);
RS3D_CHECK_OFFSET(AWING_VARS, fire_side, 0x48);
RS3D_CHECK_OFFSET(AWING_VARS, pad_0x49, 0x49);

struct BLOB_NEW_MSG {
    hal_vec3 *pos;   /* 0x0 */
    hal_rgba *rgba;   /* 0x4 */
    hal_rgba *splash_rgba;   /* 0x8 */
    float size;   /* 0xc */
    ushort field_0x10;   /* 0x10 */
    unsigned char _gap_0x12[2];
};
RS3D_CHECK_SIZE(BLOB_NEW_MSG, 0x14);
RS3D_CHECK_OFFSET(BLOB_NEW_MSG, pos, 0x0);
RS3D_CHECK_OFFSET(BLOB_NEW_MSG, rgba, 0x4);
RS3D_CHECK_OFFSET(BLOB_NEW_MSG, splash_rgba, 0x8);
RS3D_CHECK_OFFSET(BLOB_NEW_MSG, size, 0xc);
RS3D_CHECK_OFFSET(BLOB_NEW_MSG, field_0x10, 0x10);

struct BLOB_VARS {
    obj_common common;   /* 0x0 */
    sfx_sprite sprite;   /* 0x30 */
    hal_rgba splash_rgba;   /* 0x60 */
    float field_0x64;   /* 0x64 */
    float frame;   /* 0x68 */
};
RS3D_CHECK_SIZE(BLOB_VARS, 0x6c);
RS3D_CHECK_OFFSET(BLOB_VARS, common, 0x0);
RS3D_CHECK_OFFSET(BLOB_VARS, sprite, 0x30);
RS3D_CHECK_OFFSET(BLOB_VARS, splash_rgba, 0x60);
RS3D_CHECK_OFFSET(BLOB_VARS, field_0x64, 0x64);
RS3D_CHECK_OFFSET(BLOB_VARS, frame, 0x68);

struct BOMB_VARS {
    sfx_sprite sprite[3];   /* 0x0 */
    hal_vec3 pos;   /* 0x90 */
    hal_vec3 trail_pos[2];   /* 0x9c */
    hal_vec3 vel;   /* 0xb4 */
    float scale;   /* 0xc0 */
    float trail_scale[2];   /* 0xc4 */
    float age;   /* 0xcc */
    float blast_radius;   /* 0xd0 */
    ushort owner;   /* 0xd4 */
    ushort power;   /* 0xd6 */
    uchar type;   /* 0xd8 */
    uchar exploded;   /* 0xd9 */
    uchar pad_0xda[2];   /* 0xda */
};
RS3D_CHECK_SIZE(BOMB_VARS, 0xdc);
RS3D_CHECK_OFFSET(BOMB_VARS, sprite, 0x0);
RS3D_CHECK_OFFSET(BOMB_VARS, pos, 0x90);
RS3D_CHECK_OFFSET(BOMB_VARS, trail_pos, 0x9c);
RS3D_CHECK_OFFSET(BOMB_VARS, vel, 0xb4);
RS3D_CHECK_OFFSET(BOMB_VARS, scale, 0xc0);
RS3D_CHECK_OFFSET(BOMB_VARS, trail_scale, 0xc4);
RS3D_CHECK_OFFSET(BOMB_VARS, age, 0xcc);
RS3D_CHECK_OFFSET(BOMB_VARS, blast_radius, 0xd0);
RS3D_CHECK_OFFSET(BOMB_VARS, owner, 0xd4);
RS3D_CHECK_OFFSET(BOMB_VARS, power, 0xd6);
RS3D_CHECK_OFFSET(BOMB_VARS, type, 0xd8);
RS3D_CHECK_OFFSET(BOMB_VARS, exploded, 0xd9);
RS3D_CHECK_OFFSET(BOMB_VARS, pad_0xda, 0xda);

typedef int BOOL;

typedef uchar BYTE;

typedef uchar Byte;

typedef Byte Bytef;

struct CALLSTACK {
    MSTEP *addr;   /* 0x0 */
    MSTEP *curAddr;   /* 0x4 */
};
RS3D_CHECK_SIZE(CALLSTACK, 0x8);
RS3D_CHECK_OFFSET(CALLSTACK, addr, 0x0);
RS3D_CHECK_OFFSET(CALLSTACK, curAddr, 0x4);

typedef char CHAR;

struct COCKPIT_LAMP {
    char *name;   /* 0x0 */
    uchar blink;   /* 0x4 */
    unsigned char _gap_0x5[3];
};
RS3D_CHECK_SIZE(COCKPIT_LAMP, 0x8);
RS3D_CHECK_OFFSET(COCKPIT_LAMP, name, 0x0);
RS3D_CHECK_OFFSET(COCKPIT_LAMP, blink, 0x4);

struct COCKPIT_LOOK_LIMIT {
    float max_pan;   /* 0x0 */
    float min_tilt;   /* 0x4 */
    float max_tilt;   /* 0x8 */
};
RS3D_CHECK_SIZE(COCKPIT_LOOK_LIMIT, 0xc);
RS3D_CHECK_OFFSET(COCKPIT_LOOK_LIMIT, max_pan, 0x0);
RS3D_CHECK_OFFSET(COCKPIT_LOOK_LIMIT, min_tilt, 0x4);
RS3D_CHECK_OFFSET(COCKPIT_LOOK_LIMIT, max_tilt, 0x8);

struct hal_quad {
    uint flags;   /* 0x0 */
    uint mode;   /* 0x4 */
    uint material;   /* 0x8 */
    ushort verts[4];   /* 0xc */
    short uv[8];   /* 0x14 */
    hal_rgba color;   /* 0x24 */
};
RS3D_CHECK_SIZE(hal_quad, 0x28);
RS3D_CHECK_OFFSET(hal_quad, flags, 0x0);
RS3D_CHECK_OFFSET(hal_quad, mode, 0x4);
RS3D_CHECK_OFFSET(hal_quad, material, 0x8);
RS3D_CHECK_OFFSET(hal_quad, verts, 0xc);
RS3D_CHECK_OFFSET(hal_quad, uv, 0x14);
RS3D_CHECK_OFFSET(hal_quad, color, 0x24);

struct score_gauge {
    uchar field_0x0[32];   /* 0x0 */
    hal_quad face;   /* 0x20 */
};
RS3D_CHECK_SIZE(score_gauge, 0x48);
RS3D_CHECK_OFFSET(score_gauge, field_0x0, 0x0);
RS3D_CHECK_OFFSET(score_gauge, face, 0x20);

struct COCKPIT_VARS {
    object_inst *cockpit_inst;   /* 0x0 */
    int player;   /* 0x4 */
    float sway[3];   /* 0x8 */
    float tilt_time;   /* 0x14 */
    score_gauge lamp[6];   /* 0x18 */
    float lamp_timer[6];   /* 0x1c8 */
    uchar num_lamps;   /* 0x1e0 */
    uchar lamp_phase[6];   /* 0x1e1 */
    uchar pad_0x1e7[1];   /* 0x1e7 */
};
RS3D_CHECK_SIZE(COCKPIT_VARS, 0x1e8);
RS3D_CHECK_OFFSET(COCKPIT_VARS, cockpit_inst, 0x0);
RS3D_CHECK_OFFSET(COCKPIT_VARS, player, 0x4);
RS3D_CHECK_OFFSET(COCKPIT_VARS, sway, 0x8);
RS3D_CHECK_OFFSET(COCKPIT_VARS, tilt_time, 0x14);
RS3D_CHECK_OFFSET(COCKPIT_VARS, lamp, 0x18);
RS3D_CHECK_OFFSET(COCKPIT_VARS, lamp_timer, 0x1c8);
RS3D_CHECK_OFFSET(COCKPIT_VARS, num_lamps, 0x1e0);
RS3D_CHECK_OFFSET(COCKPIT_VARS, lamp_phase, 0x1e1);
RS3D_CHECK_OFFSET(COCKPIT_VARS, pad_0x1e7, 0x1e7);

struct COLLISION_MSG {
    ushort ObjectID;   /* 0x0 */
    uchar Handled;   /* 0x2 */
    unsigned char _gap_0x3[1];
};
RS3D_CHECK_SIZE(COLLISION_MSG, 0x4);
RS3D_CHECK_OFFSET(COLLISION_MSG, ObjectID, 0x0);
RS3D_CHECK_OFFSET(COLLISION_MSG, Handled, 0x2);

struct CONVOY_AI_VARS {
    SND_EMITTER loop_snd;   /* 0x0 */
    ushort snd_pitch;   /* 0x44 */
    uchar snd_on;   /* 0x46 */
    uchar pad_0x47;   /* 0x47 */
    sfx_glow glow;   /* 0x48 */
};
RS3D_CHECK_SIZE(CONVOY_AI_VARS, 0x80);
RS3D_CHECK_OFFSET(CONVOY_AI_VARS, loop_snd, 0x0);
RS3D_CHECK_OFFSET(CONVOY_AI_VARS, snd_pitch, 0x44);
RS3D_CHECK_OFFSET(CONVOY_AI_VARS, snd_on, 0x46);
RS3D_CHECK_OFFSET(CONVOY_AI_VARS, pad_0x47, 0x47);
RS3D_CHECK_OFFSET(CONVOY_AI_VARS, glow, 0x48);

struct CONVOY_GUNS {
    char *TopName[2];   /* 0x0 */
    char *RohrName[2];   /* 0x8 */
    float GunOffset[2][3];   /* 0x10 */
    float MaxYaw[2];   /* 0x28 */
    float MinYaw[2];   /* 0x30 */
    float MaxPitch[2];   /* 0x38 */
    float MinPitch[2];   /* 0x40 */
    float Recoil[2];   /* 0x48 */
};
RS3D_CHECK_SIZE(CONVOY_GUNS, 0x50);
RS3D_CHECK_OFFSET(CONVOY_GUNS, TopName, 0x0);
RS3D_CHECK_OFFSET(CONVOY_GUNS, RohrName, 0x8);
RS3D_CHECK_OFFSET(CONVOY_GUNS, GunOffset, 0x10);
RS3D_CHECK_OFFSET(CONVOY_GUNS, MaxYaw, 0x28);
RS3D_CHECK_OFFSET(CONVOY_GUNS, MinYaw, 0x30);
RS3D_CHECK_OFFSET(CONVOY_GUNS, MaxPitch, 0x38);
RS3D_CHECK_OFFSET(CONVOY_GUNS, MinPitch, 0x40);
RS3D_CHECK_OFFSET(CONVOY_GUNS, Recoil, 0x48);

struct CONVOY_OBJECT_VARS {
    obj_common common;   /* 0x0 */
    object_inst *inst;   /* 0x30 */
    l3d_convoy *l3dParam;   /* 0x34 */
    AI_VARS *ai;   /* 0x38 */
    hal_node *turret_tn[2];   /* 0x3c */
    hal_node *barrel_tn[2];   /* 0x44 */
    hob_tnode *turret_node[2];   /* 0x4c */
    hob_tnode *barrel_node[2];   /* 0x54 */
    float radius;   /* 0x5c */
    float scale;   /* 0x60 */
    float GunYaw[2];   /* 0x64 */
    float GunPitch[2];   /* 0x6c */
    ushort HitGroupNode;   /* 0x74 */
    ushort RadarGroupNode;   /* 0x76 */
    ushort SideGroupNode;   /* 0x78 */
    ushort Class5GroupNode;   /* 0x7a */
    shadow *shadow;   /* 0x7c */
    float BobPhase;   /* 0x80 */
    float BobSpeed;   /* 0x84 */
    SND_EMITTER loop_snd;   /* 0x88 */
    ushort snd_pitch;   /* 0xcc */
    uchar snd_on;   /* 0xce */
    uchar Type;   /* 0xcf */
    char OutOfRangeCount;   /* 0xd0 */
    uchar State;   /* 0xd1 */
    short field_0xd2;   /* 0xd2 */
    float TrackingSpeed;   /* 0xd4 */
    float MoveSpeed;   /* 0xd8 */
    float RecoilTime[2];   /* 0xdc */
    float RecoilAmount[2];   /* 0xe4 */
};
RS3D_CHECK_SIZE(CONVOY_OBJECT_VARS, 0xec);
RS3D_CHECK_OFFSET(CONVOY_OBJECT_VARS, common, 0x0);
RS3D_CHECK_OFFSET(CONVOY_OBJECT_VARS, inst, 0x30);
RS3D_CHECK_OFFSET(CONVOY_OBJECT_VARS, l3dParam, 0x34);
RS3D_CHECK_OFFSET(CONVOY_OBJECT_VARS, ai, 0x38);
RS3D_CHECK_OFFSET(CONVOY_OBJECT_VARS, turret_tn, 0x3c);
RS3D_CHECK_OFFSET(CONVOY_OBJECT_VARS, barrel_tn, 0x44);
RS3D_CHECK_OFFSET(CONVOY_OBJECT_VARS, turret_node, 0x4c);
RS3D_CHECK_OFFSET(CONVOY_OBJECT_VARS, barrel_node, 0x54);
RS3D_CHECK_OFFSET(CONVOY_OBJECT_VARS, radius, 0x5c);
RS3D_CHECK_OFFSET(CONVOY_OBJECT_VARS, scale, 0x60);
RS3D_CHECK_OFFSET(CONVOY_OBJECT_VARS, GunYaw, 0x64);
RS3D_CHECK_OFFSET(CONVOY_OBJECT_VARS, GunPitch, 0x6c);
RS3D_CHECK_OFFSET(CONVOY_OBJECT_VARS, HitGroupNode, 0x74);
RS3D_CHECK_OFFSET(CONVOY_OBJECT_VARS, RadarGroupNode, 0x76);
RS3D_CHECK_OFFSET(CONVOY_OBJECT_VARS, SideGroupNode, 0x78);
RS3D_CHECK_OFFSET(CONVOY_OBJECT_VARS, Class5GroupNode, 0x7a);
RS3D_CHECK_OFFSET(CONVOY_OBJECT_VARS, shadow, 0x7c);
RS3D_CHECK_OFFSET(CONVOY_OBJECT_VARS, BobPhase, 0x80);
RS3D_CHECK_OFFSET(CONVOY_OBJECT_VARS, BobSpeed, 0x84);
RS3D_CHECK_OFFSET(CONVOY_OBJECT_VARS, loop_snd, 0x88);
RS3D_CHECK_OFFSET(CONVOY_OBJECT_VARS, snd_pitch, 0xcc);
RS3D_CHECK_OFFSET(CONVOY_OBJECT_VARS, snd_on, 0xce);
RS3D_CHECK_OFFSET(CONVOY_OBJECT_VARS, Type, 0xcf);
RS3D_CHECK_OFFSET(CONVOY_OBJECT_VARS, OutOfRangeCount, 0xd0);
RS3D_CHECK_OFFSET(CONVOY_OBJECT_VARS, State, 0xd1);
RS3D_CHECK_OFFSET(CONVOY_OBJECT_VARS, field_0xd2, 0xd2);
RS3D_CHECK_OFFSET(CONVOY_OBJECT_VARS, TrackingSpeed, 0xd4);
RS3D_CHECK_OFFSET(CONVOY_OBJECT_VARS, MoveSpeed, 0xd8);
RS3D_CHECK_OFFSET(CONVOY_OBJECT_VARS, RecoilTime, 0xdc);
RS3D_CHECK_OFFSET(CONVOY_OBJECT_VARS, RecoilAmount, 0xe4);

struct CONVOY_SHADOW_TYPE {
    float fade_dist;   /* 0x0 */
    float light_shift;   /* 0x4 */
    float size_z;   /* 0x8 */
    float size_x;   /* 0xc */
    float dir_offset;   /* 0x10 */
    float opacity;   /* 0x14 */
    ushort type;   /* 0x18 */
    unsigned char _gap_0x1a[2];
};
RS3D_CHECK_SIZE(CONVOY_SHADOW_TYPE, 0x1c);
RS3D_CHECK_OFFSET(CONVOY_SHADOW_TYPE, fade_dist, 0x0);
RS3D_CHECK_OFFSET(CONVOY_SHADOW_TYPE, light_shift, 0x4);
RS3D_CHECK_OFFSET(CONVOY_SHADOW_TYPE, size_z, 0x8);
RS3D_CHECK_OFFSET(CONVOY_SHADOW_TYPE, size_x, 0xc);
RS3D_CHECK_OFFSET(CONVOY_SHADOW_TYPE, dir_offset, 0x10);
RS3D_CHECK_OFFSET(CONVOY_SHADOW_TYPE, opacity, 0x14);
RS3D_CHECK_OFFSET(CONVOY_SHADOW_TYPE, type, 0x18);

struct CONVOY_SHOT_TYPE {
    hal_vec3 ShotScale;   /* 0x0 */
    float ShotSpeed;   /* 0xc */
};
RS3D_CHECK_SIZE(CONVOY_SHOT_TYPE, 0x10);
RS3D_CHECK_OFFSET(CONVOY_SHOT_TYPE, ShotScale, 0x0);
RS3D_CHECK_OFFSET(CONVOY_SHOT_TYPE, ShotSpeed, 0xc);

struct CRAFT_FX_VARS {
    ushort owner;   /* 0x0 */
    short craft_type;   /* 0x2 */
    object_inst *inst;   /* 0x4 */
    hob_snode *wnd_a;   /* 0x8 */
    hob_snode *crm_a;   /* 0xc */
    hob_snode *crm_b;   /* 0x10 */
    hob_snode *eng[2];   /* 0x14 */
    hal_vec3s *eng_vert[2];   /* 0x1c */
    short field_0x24[2];   /* 0x24 */
    int field_0x28;   /* 0x28 */
    float speed_min;   /* 0x2c */
    float speed_max;   /* 0x30 */
};
RS3D_CHECK_SIZE(CRAFT_FX_VARS, 0x34);
RS3D_CHECK_OFFSET(CRAFT_FX_VARS, owner, 0x0);
RS3D_CHECK_OFFSET(CRAFT_FX_VARS, craft_type, 0x2);
RS3D_CHECK_OFFSET(CRAFT_FX_VARS, inst, 0x4);
RS3D_CHECK_OFFSET(CRAFT_FX_VARS, wnd_a, 0x8);
RS3D_CHECK_OFFSET(CRAFT_FX_VARS, crm_a, 0xc);
RS3D_CHECK_OFFSET(CRAFT_FX_VARS, crm_b, 0x10);
RS3D_CHECK_OFFSET(CRAFT_FX_VARS, eng, 0x14);
RS3D_CHECK_OFFSET(CRAFT_FX_VARS, eng_vert, 0x1c);
RS3D_CHECK_OFFSET(CRAFT_FX_VARS, field_0x24, 0x24);
RS3D_CHECK_OFFSET(CRAFT_FX_VARS, field_0x28, 0x28);
RS3D_CHECK_OFFSET(CRAFT_FX_VARS, speed_min, 0x2c);
RS3D_CHECK_OFFSET(CRAFT_FX_VARS, speed_max, 0x30);

typedef _RTL_CRITICAL_SECTION RTL_CRITICAL_SECTION;

typedef RTL_CRITICAL_SECTION CRITICAL_SECTION;

struct CTRL_SOURCE {
    byte midiCtrl;   /* 0x0 */
    byte combine;   /* 0x1 */
    short scale;   /* 0x2 */
};
RS3D_CHECK_SIZE(CTRL_SOURCE, 0x4);
RS3D_CHECK_OFFSET(CTRL_SOURCE, midiCtrl, 0x0);
RS3D_CHECK_OFFSET(CTRL_SOURCE, combine, 0x1);
RS3D_CHECK_OFFSET(CTRL_SOURCE, scale, 0x2);

struct CTRL_DEST {
    CTRL_SOURCE source[4];   /* 0x0 */
    byte numSource;   /* 0x10 */
    unsigned char _gap_0x11[1];
};
RS3D_CHECK_SIZE(CTRL_DEST, 0x12);
RS3D_CHECK_OFFSET(CTRL_DEST, source, 0x0);
RS3D_CHECK_OFFSET(CTRL_DEST, numSource, 0x10);

typedef _D3DCLIPSTATUS D3DCLIPSTATUS;

typedef DWORD D3DCOLOR;

typedef DWORD D3DCOLORMODEL;

typedef _D3DCOLORVALUE D3DCOLORVALUE;

typedef _D3DDeviceDesc D3DDEVICEDESC;

typedef _D3DDP_PTRSTRIDE D3DDP_PTRSTRIDE;

typedef _D3DDRAWPRIMITIVESTRIDEDDATA D3DDRAWPRIMITIVESTRIDEDDATA;

typedef _D3DExecuteBufferDesc D3DEXECUTEBUFFERDESC;

typedef _D3DEXECUTEDATA D3DEXECUTEDATA;

typedef _D3DFINDDEVICERESULT D3DFINDDEVICERESULT;

typedef _D3DFINDDEVICESEARCH D3DFINDDEVICESEARCH;

typedef _D3DHVERTEX D3DHVERTEX;

typedef _D3DLIGHT D3DLIGHT;

typedef _D3DLIGHTDATA D3DLIGHTDATA;

typedef _D3DLIGHTINGCAPS D3DLIGHTINGCAPS;

typedef _D3DLIGHTINGELEMENT D3DLIGHTINGELEMENT;

typedef int enum_1_conflict19;   /* enum, 4 bytes; the database's `enum_1.conflict19` */
enum {
    D3DLIGHTSTATE_MATERIAL = 1,
    D3DLIGHTSTATE_AMBIENT = 2,
    D3DLIGHTSTATE_COLORMODEL = 3,
    D3DLIGHTSTATE_FOGMODE = 4,
    D3DLIGHTSTATE_FOGSTART = 5,
    D3DLIGHTSTATE_FOGEND = 6,
    D3DLIGHTSTATE_FOGDENSITY = 7,
    D3DLIGHTSTATE_COLORVERTEX = 8,
    D3DLIGHTSTATE_FORCE_DWORD = 2147483647
};

typedef enum_1_conflict19 D3DLIGHTSTATETYPE;

typedef int enum_1_conflict9;   /* enum, 4 bytes; the database's `enum_1.conflict9` */
enum {
    D3DLIGHT_POINT = 1,
    D3DLIGHT_SPOT = 2,
    D3DLIGHT_DIRECTIONAL = 3,
    D3DLIGHT_PARALLELPOINT = 4,
    D3DLIGHT_GLSPOT = 5,
    D3DLIGHT_FORCE_DWORD = 2147483647
};

typedef enum_1_conflict9 D3DLIGHTTYPE;

typedef _D3DMATERIAL D3DMATERIAL;

typedef DWORD D3DMATERIALHANDLE;

typedef _D3DMATRIX D3DMATRIX;

typedef DWORD D3DMATRIXHANDLE;

typedef _D3DPICKRECORD D3DPICKRECORD;

typedef _D3dPrimCaps D3DPRIMCAPS;

typedef int enum_1_conflict18;   /* enum, 4 bytes; the database's `enum_1.conflict18` */
enum {
    D3DPT_POINTLIST = 1,
    D3DPT_LINELIST = 2,
    D3DPT_LINESTRIP = 3,
    D3DPT_TRIANGLELIST = 4,
    D3DPT_TRIANGLESTRIP = 5,
    D3DPT_TRIANGLEFAN = 6,
    D3DPT_FORCE_DWORD = 2147483647
};

typedef enum_1_conflict18 D3DPRIMITIVETYPE;

typedef _D3DRECT D3DRECT;

typedef int enum_1_conflict20;   /* enum, 4 bytes; the database's `enum_1.conflict20` */
enum {
    D3DRENDERSTATE_TEXTUREHANDLE = 1,
    D3DRENDERSTATE_ANTIALIAS = 2,
    D3DRENDERSTATE_TEXTUREADDRESS = 3,
    D3DRENDERSTATE_TEXTUREPERSPECTIVE = 4,
    D3DRENDERSTATE_WRAPU = 5,
    D3DRENDERSTATE_WRAPV = 6,
    D3DRENDERSTATE_ZENABLE = 7,
    D3DRENDERSTATE_FILLMODE = 8,
    D3DRENDERSTATE_SHADEMODE = 9,
    D3DRENDERSTATE_LINEPATTERN = 10,
    D3DRENDERSTATE_MONOENABLE = 11,
    D3DRENDERSTATE_ROP2 = 12,
    D3DRENDERSTATE_PLANEMASK = 13,
    D3DRENDERSTATE_ZWRITEENABLE = 14,
    D3DRENDERSTATE_ALPHATESTENABLE = 15,
    D3DRENDERSTATE_LASTPIXEL = 16,
    D3DRENDERSTATE_TEXTUREMAG = 17,
    D3DRENDERSTATE_TEXTUREMIN = 18,
    D3DRENDERSTATE_SRCBLEND = 19,
    D3DRENDERSTATE_DESTBLEND = 20,
    D3DRENDERSTATE_TEXTUREMAPBLEND = 21,
    D3DRENDERSTATE_CULLMODE = 22,
    D3DRENDERSTATE_ZFUNC = 23,
    D3DRENDERSTATE_ALPHAREF = 24,
    D3DRENDERSTATE_ALPHAFUNC = 25,
    D3DRENDERSTATE_DITHERENABLE = 26,
    D3DRENDERSTATE_ALPHABLENDENABLE = 27,
    D3DRENDERSTATE_FOGENABLE = 28,
    D3DRENDERSTATE_SPECULARENABLE = 29,
    D3DRENDERSTATE_ZVISIBLE = 30,
    D3DRENDERSTATE_SUBPIXEL = 31,
    D3DRENDERSTATE_SUBPIXELX = 32,
    D3DRENDERSTATE_STIPPLEDALPHA = 33,
    D3DRENDERSTATE_FOGCOLOR = 34,
    D3DRENDERSTATE_FOGTABLEMODE = 35,
    D3DRENDERSTATE_FOGSTART = 36,
    D3DRENDERSTATE_FOGTABLESTART = 36,
    D3DRENDERSTATE_FOGEND = 37,
    D3DRENDERSTATE_FOGTABLEEND = 37,
    D3DRENDERSTATE_FOGDENSITY = 38,
    D3DRENDERSTATE_FOGTABLEDENSITY = 38,
    D3DRENDERSTATE_STIPPLEENABLE = 39,
    D3DRENDERSTATE_EDGEANTIALIAS = 40,
    D3DRENDERSTATE_COLORKEYENABLE = 41,
    D3DRENDERSTATE_BORDERCOLOR = 43,
    D3DRENDERSTATE_TEXTUREADDRESSU = 44,
    D3DRENDERSTATE_TEXTUREADDRESSV = 45,
    D3DRENDERSTATE_MIPMAPLODBIAS = 46,
    D3DRENDERSTATE_ZBIAS = 47,
    D3DRENDERSTATE_RANGEFOGENABLE = 48,
    D3DRENDERSTATE_ANISOTROPY = 49,
    D3DRENDERSTATE_FLUSHBATCH = 50,
    D3DRENDERSTATE_TRANSLUCENTSORTINDEPENDENT = 51,
    D3DRENDERSTATE_STENCILENABLE = 52,
    D3DRENDERSTATE_STENCILFAIL = 53,
    D3DRENDERSTATE_STENCILZFAIL = 54,
    D3DRENDERSTATE_STENCILPASS = 55,
    D3DRENDERSTATE_STENCILFUNC = 56,
    D3DRENDERSTATE_STENCILREF = 57,
    D3DRENDERSTATE_STENCILMASK = 58,
    D3DRENDERSTATE_STENCILWRITEMASK = 59,
    D3DRENDERSTATE_TEXTUREFACTOR = 60,
    D3DRENDERSTATE_STIPPLEPATTERN00 = 64,
    D3DRENDERSTATE_STIPPLEPATTERN01 = 65,
    D3DRENDERSTATE_STIPPLEPATTERN02 = 66,
    D3DRENDERSTATE_STIPPLEPATTERN03 = 67,
    D3DRENDERSTATE_STIPPLEPATTERN04 = 68,
    D3DRENDERSTATE_STIPPLEPATTERN05 = 69,
    D3DRENDERSTATE_STIPPLEPATTERN06 = 70,
    D3DRENDERSTATE_STIPPLEPATTERN07 = 71,
    D3DRENDERSTATE_STIPPLEPATTERN08 = 72,
    D3DRENDERSTATE_STIPPLEPATTERN09 = 73,
    D3DRENDERSTATE_STIPPLEPATTERN10 = 74,
    D3DRENDERSTATE_STIPPLEPATTERN11 = 75,
    D3DRENDERSTATE_STIPPLEPATTERN12 = 76,
    D3DRENDERSTATE_STIPPLEPATTERN13 = 77,
    D3DRENDERSTATE_STIPPLEPATTERN14 = 78,
    D3DRENDERSTATE_STIPPLEPATTERN15 = 79,
    D3DRENDERSTATE_STIPPLEPATTERN16 = 80,
    D3DRENDERSTATE_STIPPLEPATTERN17 = 81,
    D3DRENDERSTATE_STIPPLEPATTERN18 = 82,
    D3DRENDERSTATE_STIPPLEPATTERN19 = 83,
    D3DRENDERSTATE_STIPPLEPATTERN20 = 84,
    D3DRENDERSTATE_STIPPLEPATTERN21 = 85,
    D3DRENDERSTATE_STIPPLEPATTERN22 = 86,
    D3DRENDERSTATE_STIPPLEPATTERN23 = 87,
    D3DRENDERSTATE_STIPPLEPATTERN24 = 88,
    D3DRENDERSTATE_STIPPLEPATTERN25 = 89,
    D3DRENDERSTATE_STIPPLEPATTERN26 = 90,
    D3DRENDERSTATE_STIPPLEPATTERN27 = 91,
    D3DRENDERSTATE_STIPPLEPATTERN28 = 92,
    D3DRENDERSTATE_STIPPLEPATTERN29 = 93,
    D3DRENDERSTATE_STIPPLEPATTERN30 = 94,
    D3DRENDERSTATE_STIPPLEPATTERN31 = 95,
    D3DRENDERSTATE_WRAP0 = 128,
    D3DRENDERSTATE_WRAP1 = 129,
    D3DRENDERSTATE_WRAP2 = 130,
    D3DRENDERSTATE_WRAP3 = 131,
    D3DRENDERSTATE_WRAP4 = 132,
    D3DRENDERSTATE_WRAP5 = 133,
    D3DRENDERSTATE_WRAP6 = 134,
    D3DRENDERSTATE_WRAP7 = 135,
    D3DRENDERSTATE_CLIPPING = 136,
    D3DRENDERSTATE_LIGHTING = 137,
    D3DRENDERSTATE_EXTENTS = 138,
    D3DRENDERSTATE_AMBIENT = 139,
    D3DRENDERSTATE_FOGVERTEXMODE = 140,
    D3DRENDERSTATE_COLORVERTEX = 141,
    D3DRENDERSTATE_LOCALVIEWER = 142,
    D3DRENDERSTATE_NORMALIZENORMALS = 143,
    D3DRENDERSTATE_COLORKEYBLENDENABLE = 144,
    D3DRENDERSTATE_DIFFUSEMATERIALSOURCE = 145,
    D3DRENDERSTATE_SPECULARMATERIALSOURCE = 146,
    D3DRENDERSTATE_AMBIENTMATERIALSOURCE = 147,
    D3DRENDERSTATE_EMISSIVEMATERIALSOURCE = 148,
    D3DRENDERSTATE_VERTEXBLEND = 151,
    D3DRENDERSTATE_CLIPPLANEENABLE = 152,
    D3DRENDERSTATE_FORCE_DWORD = 2147483647
};

typedef enum_1_conflict20 D3DRENDERSTATETYPE;

struct D3DSTATS {
    DWORD dwSize;   /* 0x0 */
    DWORD dwTrianglesDrawn;   /* 0x4 */
    DWORD dwLinesDrawn;   /* 0x8 */
    DWORD dwPointsDrawn;   /* 0xc */
    DWORD dwSpansDrawn;   /* 0x10 */
    DWORD dwVerticesProcessed;   /* 0x14 */
};
RS3D_CHECK_SIZE(D3DSTATS, 0x18);
RS3D_CHECK_OFFSET(D3DSTATS, dwSize, 0x0);
RS3D_CHECK_OFFSET(D3DSTATS, dwTrianglesDrawn, 0x4);
RS3D_CHECK_OFFSET(D3DSTATS, dwLinesDrawn, 0x8);
RS3D_CHECK_OFFSET(D3DSTATS, dwPointsDrawn, 0xc);
RS3D_CHECK_OFFSET(D3DSTATS, dwSpansDrawn, 0x10);
RS3D_CHECK_OFFSET(D3DSTATS, dwVerticesProcessed, 0x14);

typedef _D3DSTATUS D3DSTATUS;

typedef DWORD D3DTEXTUREHANDLE;

typedef int _D3DTEXTURESTAGESTATETYPE;   /* enum, 4 bytes */
enum {
    D3DTSS_COLOROP = 1,
    D3DTSS_COLORARG1 = 2,
    D3DTSS_COLORARG2 = 3,
    D3DTSS_ALPHAOP = 4,
    D3DTSS_ALPHAARG1 = 5,
    D3DTSS_ALPHAARG2 = 6,
    D3DTSS_BUMPENVMAT00 = 7,
    D3DTSS_BUMPENVMAT01 = 8,
    D3DTSS_BUMPENVMAT10 = 9,
    D3DTSS_BUMPENVMAT11 = 10,
    D3DTSS_TEXCOORDINDEX = 11,
    D3DTSS_ADDRESS = 12,
    D3DTSS_ADDRESSU = 13,
    D3DTSS_ADDRESSV = 14,
    D3DTSS_BORDERCOLOR = 15,
    D3DTSS_MAGFILTER = 16,
    D3DTSS_MINFILTER = 17,
    D3DTSS_MIPFILTER = 18,
    D3DTSS_MIPMAPLODBIAS = 19,
    D3DTSS_MAXMIPLEVEL = 20,
    D3DTSS_MAXANISOTROPY = 21,
    D3DTSS_BUMPENVLSCALE = 22,
    D3DTSS_BUMPENVLOFFSET = 23,
    D3DTSS_TEXTURETRANSFORMFLAGS = 24,
    D3DTSS_FORCE_DWORD = 2147483647
};

typedef _D3DTEXTURESTAGESTATETYPE D3DTEXTURESTAGESTATETYPE;

typedef _D3DTLVERTEX D3DTLVERTEX;

typedef _D3DTRANSFORMCAPS D3DTRANSFORMCAPS;

typedef _D3DTRANSFORMDATA D3DTRANSFORMDATA;

typedef int _D3DTRANSFORMSTATETYPE;   /* enum, 4 bytes */
enum {
    D3DTRANSFORMSTATE_WORLD = 1,
    D3DTRANSFORMSTATE_VIEW = 2,
    D3DTRANSFORMSTATE_PROJECTION = 3,
    D3DTRANSFORMSTATE_WORLD1 = 4,
    D3DTRANSFORMSTATE_WORLD2 = 5,
    D3DTRANSFORMSTATE_WORLD3 = 6,
    D3DTRANSFORMSTATE_TEXTURE0 = 16,
    D3DTRANSFORMSTATE_TEXTURE1 = 17,
    D3DTRANSFORMSTATE_TEXTURE2 = 18,
    D3DTRANSFORMSTATE_TEXTURE3 = 19,
    D3DTRANSFORMSTATE_TEXTURE4 = 20,
    D3DTRANSFORMSTATE_TEXTURE5 = 21,
    D3DTRANSFORMSTATE_TEXTURE6 = 22,
    D3DTRANSFORMSTATE_TEXTURE7 = 23,
    D3DTRANSFORMSTATE_FORCE_DWORD = 2147483647
};

typedef _D3DTRANSFORMSTATETYPE D3DTRANSFORMSTATETYPE;

typedef float D3DVALUE;

typedef _D3DVECTOR D3DVECTOR;

typedef _D3DVERTEXBUFFERDESC D3DVERTEXBUFFERDESC;

typedef int enum_1_conflict17;   /* enum, 4 bytes; the database's `enum_1.conflict17` */
enum {
    D3DVT_VERTEX = 1,
    D3DVT_LVERTEX = 2,
    D3DVT_TLVERTEX = 3,
    D3DVT_FORCE_DWORD = 2147483647
};

typedef enum_1_conflict17 D3DVERTEXTYPE;

typedef _D3DVIEWPORT D3DVIEWPORT;

typedef _D3DVIEWPORT2 D3DVIEWPORT2;

struct DAMAGE_MSG {
    ushort ShotID;   /* 0x0 */
    ushort ShooterID;   /* 0x2 */
    ushort Weapon;   /* 0x4 */
    ushort Damage;   /* 0x6 */
    ray_hit *Hit;   /* 0x8 */
};
RS3D_CHECK_SIZE(DAMAGE_MSG, 0xc);
RS3D_CHECK_OFFSET(DAMAGE_MSG, ShotID, 0x0);
RS3D_CHECK_OFFSET(DAMAGE_MSG, ShooterID, 0x2);
RS3D_CHECK_OFFSET(DAMAGE_MSG, Weapon, 0x4);
RS3D_CHECK_OFFSET(DAMAGE_MSG, Damage, 0x6);
RS3D_CHECK_OFFSET(DAMAGE_MSG, Hit, 0x8);

struct DAMAGE_REQUEST_MSG {
    unsigned char _gap_0x0[2];
    ushort TargetID;   /* 0x2 */
    int Kind;   /* 0x4 */
    void *Param;   /* 0x8 */
};
RS3D_CHECK_SIZE(DAMAGE_REQUEST_MSG, 0xc);
RS3D_CHECK_OFFSET(DAMAGE_REQUEST_MSG, TargetID, 0x2);
RS3D_CHECK_OFFSET(DAMAGE_REQUEST_MSG, Kind, 0x4);
RS3D_CHECK_OFFSET(DAMAGE_REQUEST_MSG, Param, 0x8);

struct DATA_TAB {
    void *data;   /* 0x0 */
    ushort id;   /* 0x4 */
    ushort reserved;   /* 0x6 */
};
RS3D_CHECK_SIZE(DATA_TAB, 0x8);
RS3D_CHECK_OFFSET(DATA_TAB, data, 0x0);
RS3D_CHECK_OFFSET(DATA_TAB, id, 0x4);
RS3D_CHECK_OFFSET(DATA_TAB, reserved, 0x6);

typedef _DDBLTBATCH DDBLTBATCH;

typedef _DDBLTFX DDBLTFX;

typedef _DDCAPS_DX7 DDCAPS_DX7;

typedef DDCAPS_DX7 DDCAPS;

typedef _DDCOLORKEY DDCOLORKEY;

typedef tagDDDEVICEIDENTIFIER DDDEVICEIDENTIFIER;

struct DDGAMMARAMP {
    WORD red[256];   /* 0x0 */
    WORD green[256];   /* 0x200 */
    WORD blue[256];   /* 0x400 */
};
RS3D_CHECK_SIZE(DDGAMMARAMP, 0x600);
RS3D_CHECK_OFFSET(DDGAMMARAMP, red, 0x0);
RS3D_CHECK_OFFSET(DDGAMMARAMP, green, 0x200);
RS3D_CHECK_OFFSET(DDGAMMARAMP, blue, 0x400);

typedef _DDOVERLAYFX DDOVERLAYFX;

typedef _DDPIXELFORMAT DDPIXELFORMAT;

typedef _DDSCAPS DDSCAPS;

typedef _DDSCAPS2 DDSCAPS2;

typedef _DDSURFACEDESC DDSURFACEDESC;

typedef _DDSURFACEDESC2 DDSURFACEDESC2;

struct DEBRIS_NEW_MSG {
    hal_vec3 *pos;   /* 0x0 */
    hal_vec3 *vel;   /* 0x4 */
    float life;   /* 0x8 */
    float rate;   /* 0xc */
    float size;   /* 0x10 */
};
RS3D_CHECK_SIZE(DEBRIS_NEW_MSG, 0x14);
RS3D_CHECK_OFFSET(DEBRIS_NEW_MSG, pos, 0x0);
RS3D_CHECK_OFFSET(DEBRIS_NEW_MSG, vel, 0x4);
RS3D_CHECK_OFFSET(DEBRIS_NEW_MSG, life, 0x8);
RS3D_CHECK_OFFSET(DEBRIS_NEW_MSG, rate, 0xc);
RS3D_CHECK_OFFSET(DEBRIS_NEW_MSG, size, 0x10);

struct DEBRIS_VARS {
    obj_common common;   /* 0x0 */
    object_inst *inst;   /* 0x30 */
    hal_vec3 spin_axis;   /* 0x34 */
    float spin_rate;   /* 0x40 */
    float bounce_time;   /* 0x44 */
    float bounce;   /* 0x48 */
    float gravity;   /* 0x4c */
    float drag;   /* 0x50 */
    float life;   /* 0x54 */
    float scale;   /* 0x58 */
    ushort trail;   /* 0x5c */
    unsigned char _gap_0x5e[2];
};
RS3D_CHECK_SIZE(DEBRIS_VARS, 0x60);
RS3D_CHECK_OFFSET(DEBRIS_VARS, common, 0x0);
RS3D_CHECK_OFFSET(DEBRIS_VARS, inst, 0x30);
RS3D_CHECK_OFFSET(DEBRIS_VARS, spin_axis, 0x34);
RS3D_CHECK_OFFSET(DEBRIS_VARS, spin_rate, 0x40);
RS3D_CHECK_OFFSET(DEBRIS_VARS, bounce_time, 0x44);
RS3D_CHECK_OFFSET(DEBRIS_VARS, bounce, 0x48);
RS3D_CHECK_OFFSET(DEBRIS_VARS, gravity, 0x4c);
RS3D_CHECK_OFFSET(DEBRIS_VARS, drag, 0x50);
RS3D_CHECK_OFFSET(DEBRIS_VARS, life, 0x54);
RS3D_CHECK_OFFSET(DEBRIS_VARS, scale, 0x58);
RS3D_CHECK_OFFSET(DEBRIS_VARS, trail, 0x5c);

struct DICONDITION {
    LONG lOffset;   /* 0x0 */
    LONG lPositiveCoefficient;   /* 0x4 */
    LONG lNegativeCoefficient;   /* 0x8 */
    DWORD dwPositiveSaturation;   /* 0xc */
    DWORD dwNegativeSaturation;   /* 0x10 */
    LONG lDeadBand;   /* 0x14 */
};
RS3D_CHECK_SIZE(DICONDITION, 0x18);
RS3D_CHECK_OFFSET(DICONDITION, lOffset, 0x0);
RS3D_CHECK_OFFSET(DICONDITION, lPositiveCoefficient, 0x4);
RS3D_CHECK_OFFSET(DICONDITION, lNegativeCoefficient, 0x8);
RS3D_CHECK_OFFSET(DICONDITION, dwPositiveSaturation, 0xc);
RS3D_CHECK_OFFSET(DICONDITION, dwNegativeSaturation, 0x10);
RS3D_CHECK_OFFSET(DICONDITION, lDeadBand, 0x14);

typedef _DIDATAFORMAT DIDATAFORMAT;

struct DIDEVCAPS {
    DWORD dwSize;   /* 0x0 */
    DWORD dwFlags;   /* 0x4 */
    DWORD dwDevType;   /* 0x8 */
    DWORD dwAxes;   /* 0xc */
    DWORD dwButtons;   /* 0x10 */
    DWORD dwPOVs;   /* 0x14 */
    DWORD dwFFSamplePeriod;   /* 0x18 */
    DWORD dwFFMinTimeResolution;   /* 0x1c */
    DWORD dwFirmwareRevision;   /* 0x20 */
    DWORD dwHardwareRevision;   /* 0x24 */
    DWORD dwFFDriverVersion;   /* 0x28 */
};
RS3D_CHECK_SIZE(DIDEVCAPS, 0x2c);
RS3D_CHECK_OFFSET(DIDEVCAPS, dwSize, 0x0);
RS3D_CHECK_OFFSET(DIDEVCAPS, dwFlags, 0x4);
RS3D_CHECK_OFFSET(DIDEVCAPS, dwDevType, 0x8);
RS3D_CHECK_OFFSET(DIDEVCAPS, dwAxes, 0xc);
RS3D_CHECK_OFFSET(DIDEVCAPS, dwButtons, 0x10);
RS3D_CHECK_OFFSET(DIDEVCAPS, dwPOVs, 0x14);
RS3D_CHECK_OFFSET(DIDEVCAPS, dwFFSamplePeriod, 0x18);
RS3D_CHECK_OFFSET(DIDEVCAPS, dwFFMinTimeResolution, 0x1c);
RS3D_CHECK_OFFSET(DIDEVCAPS, dwFirmwareRevision, 0x20);
RS3D_CHECK_OFFSET(DIDEVCAPS, dwHardwareRevision, 0x24);
RS3D_CHECK_OFFSET(DIDEVCAPS, dwFFDriverVersion, 0x28);

typedef _GUID GUID;

struct _GUID {
    ulong Data1;   /* 0x0 */
    ushort Data2;   /* 0x4 */
    ushort Data3;   /* 0x6 */
    uchar Data4[8];   /* 0x8 */
};
RS3D_CHECK_SIZE(_GUID, 0x10);
RS3D_CHECK_OFFSET(_GUID, Data1, 0x0);
RS3D_CHECK_OFFSET(_GUID, Data2, 0x4);
RS3D_CHECK_OFFSET(_GUID, Data3, 0x6);
RS3D_CHECK_OFFSET(_GUID, Data4, 0x8);

struct DIDEVICEINSTANCEA {
    DWORD dwSize;   /* 0x0 */
    GUID guidInstance;   /* 0x4 */
    GUID guidProduct;   /* 0x14 */
    DWORD dwDevType;   /* 0x24 */
    CHAR tszInstanceName[260];   /* 0x28 */
    CHAR tszProductName[260];   /* 0x12c */
    GUID guidFFDriver;   /* 0x230 */
    WORD wUsagePage;   /* 0x240 */
    WORD wUsage;   /* 0x242 */
};
RS3D_CHECK_SIZE(DIDEVICEINSTANCEA, 0x244);
RS3D_CHECK_OFFSET(DIDEVICEINSTANCEA, dwSize, 0x0);
RS3D_CHECK_OFFSET(DIDEVICEINSTANCEA, guidInstance, 0x4);
RS3D_CHECK_OFFSET(DIDEVICEINSTANCEA, guidProduct, 0x14);
RS3D_CHECK_OFFSET(DIDEVICEINSTANCEA, dwDevType, 0x24);
RS3D_CHECK_OFFSET(DIDEVICEINSTANCEA, tszInstanceName, 0x28);
RS3D_CHECK_OFFSET(DIDEVICEINSTANCEA, tszProductName, 0x12c);
RS3D_CHECK_OFFSET(DIDEVICEINSTANCEA, guidFFDriver, 0x230);
RS3D_CHECK_OFFSET(DIDEVICEINSTANCEA, wUsagePage, 0x240);
RS3D_CHECK_OFFSET(DIDEVICEINSTANCEA, wUsage, 0x242);

struct DIDEVICEINSTANCE_DX3A {
    DWORD dwSize;   /* 0x0 */
    GUID guidInstance;   /* 0x4 */
    GUID guidProduct;   /* 0x14 */
    DWORD dwDevType;   /* 0x24 */
    CHAR tszInstanceName[260];   /* 0x28 */
    CHAR tszProductName[260];   /* 0x12c */
};
RS3D_CHECK_SIZE(DIDEVICEINSTANCE_DX3A, 0x230);
RS3D_CHECK_OFFSET(DIDEVICEINSTANCE_DX3A, dwSize, 0x0);
RS3D_CHECK_OFFSET(DIDEVICEINSTANCE_DX3A, guidInstance, 0x4);
RS3D_CHECK_OFFSET(DIDEVICEINSTANCE_DX3A, guidProduct, 0x14);
RS3D_CHECK_OFFSET(DIDEVICEINSTANCE_DX3A, dwDevType, 0x24);
RS3D_CHECK_OFFSET(DIDEVICEINSTANCE_DX3A, tszInstanceName, 0x28);
RS3D_CHECK_OFFSET(DIDEVICEINSTANCE_DX3A, tszProductName, 0x12c);

struct DIDEVICEOBJECTDATA {
    DWORD dwOfs;   /* 0x0 */
    DWORD dwData;   /* 0x4 */
    DWORD dwTimeStamp;   /* 0x8 */
    DWORD dwSequence;   /* 0xc */
};
RS3D_CHECK_SIZE(DIDEVICEOBJECTDATA, 0x10);
RS3D_CHECK_OFFSET(DIDEVICEOBJECTDATA, dwOfs, 0x0);
RS3D_CHECK_OFFSET(DIDEVICEOBJECTDATA, dwData, 0x4);
RS3D_CHECK_OFFSET(DIDEVICEOBJECTDATA, dwTimeStamp, 0x8);
RS3D_CHECK_OFFSET(DIDEVICEOBJECTDATA, dwSequence, 0xc);

struct DIDEVICEOBJECTINSTANCEA {
    DWORD dwSize;   /* 0x0 */
    GUID guidType;   /* 0x4 */
    DWORD dwOfs;   /* 0x14 */
    DWORD dwType;   /* 0x18 */
    DWORD dwFlags;   /* 0x1c */
    CHAR tszName[260];   /* 0x20 */
    DWORD dwFFMaxForce;   /* 0x124 */
    DWORD dwFFForceResolution;   /* 0x128 */
    WORD wCollectionNumber;   /* 0x12c */
    WORD wDesignatorIndex;   /* 0x12e */
    WORD wUsagePage;   /* 0x130 */
    WORD wUsage;   /* 0x132 */
    DWORD dwDimension;   /* 0x134 */
    WORD wExponent;   /* 0x138 */
    WORD wReportId;   /* 0x13a */
};
RS3D_CHECK_SIZE(DIDEVICEOBJECTINSTANCEA, 0x13c);
RS3D_CHECK_OFFSET(DIDEVICEOBJECTINSTANCEA, dwSize, 0x0);
RS3D_CHECK_OFFSET(DIDEVICEOBJECTINSTANCEA, guidType, 0x4);
RS3D_CHECK_OFFSET(DIDEVICEOBJECTINSTANCEA, dwOfs, 0x14);
RS3D_CHECK_OFFSET(DIDEVICEOBJECTINSTANCEA, dwType, 0x18);
RS3D_CHECK_OFFSET(DIDEVICEOBJECTINSTANCEA, dwFlags, 0x1c);
RS3D_CHECK_OFFSET(DIDEVICEOBJECTINSTANCEA, tszName, 0x20);
RS3D_CHECK_OFFSET(DIDEVICEOBJECTINSTANCEA, dwFFMaxForce, 0x124);
RS3D_CHECK_OFFSET(DIDEVICEOBJECTINSTANCEA, dwFFForceResolution, 0x128);
RS3D_CHECK_OFFSET(DIDEVICEOBJECTINSTANCEA, wCollectionNumber, 0x12c);
RS3D_CHECK_OFFSET(DIDEVICEOBJECTINSTANCEA, wDesignatorIndex, 0x12e);
RS3D_CHECK_OFFSET(DIDEVICEOBJECTINSTANCEA, wUsagePage, 0x130);
RS3D_CHECK_OFFSET(DIDEVICEOBJECTINSTANCEA, wUsage, 0x132);
RS3D_CHECK_OFFSET(DIDEVICEOBJECTINSTANCEA, dwDimension, 0x134);
RS3D_CHECK_OFFSET(DIDEVICEOBJECTINSTANCEA, wExponent, 0x138);
RS3D_CHECK_OFFSET(DIDEVICEOBJECTINSTANCEA, wReportId, 0x13a);

typedef DIENVELOPE *LPDIENVELOPE;

typedef DWORD *LPDWORD;

typedef long *LPLONG;

typedef void *LPVOID;

struct DIEFFECT {
    DWORD dwSize;   /* 0x0 */
    DWORD dwFlags;   /* 0x4 */
    DWORD dwDuration;   /* 0x8 */
    DWORD dwSamplePeriod;   /* 0xc */
    DWORD dwGain;   /* 0x10 */
    DWORD dwTriggerButton;   /* 0x14 */
    DWORD dwTriggerRepeatInterval;   /* 0x18 */
    DWORD cAxes;   /* 0x1c */
    LPDWORD rgdwAxes;   /* 0x20 */
    LPLONG rglDirection;   /* 0x24 */
    LPDIENVELOPE lpEnvelope;   /* 0x28 */
    DWORD cbTypeSpecificParams;   /* 0x2c */
    LPVOID lpvTypeSpecificParams;   /* 0x30 */
    DWORD dwStartDelay;   /* 0x34 */
};
RS3D_CHECK_SIZE(DIEFFECT, 0x38);
RS3D_CHECK_OFFSET(DIEFFECT, dwSize, 0x0);
RS3D_CHECK_OFFSET(DIEFFECT, dwFlags, 0x4);
RS3D_CHECK_OFFSET(DIEFFECT, dwDuration, 0x8);
RS3D_CHECK_OFFSET(DIEFFECT, dwSamplePeriod, 0xc);
RS3D_CHECK_OFFSET(DIEFFECT, dwGain, 0x10);
RS3D_CHECK_OFFSET(DIEFFECT, dwTriggerButton, 0x14);
RS3D_CHECK_OFFSET(DIEFFECT, dwTriggerRepeatInterval, 0x18);
RS3D_CHECK_OFFSET(DIEFFECT, cAxes, 0x1c);
RS3D_CHECK_OFFSET(DIEFFECT, rgdwAxes, 0x20);
RS3D_CHECK_OFFSET(DIEFFECT, rglDirection, 0x24);
RS3D_CHECK_OFFSET(DIEFFECT, lpEnvelope, 0x28);
RS3D_CHECK_OFFSET(DIEFFECT, cbTypeSpecificParams, 0x2c);
RS3D_CHECK_OFFSET(DIEFFECT, lpvTypeSpecificParams, 0x30);
RS3D_CHECK_OFFSET(DIEFFECT, dwStartDelay, 0x34);

struct DIEFFECTINFOA {
    DWORD dwSize;   /* 0x0 */
    GUID guid;   /* 0x4 */
    DWORD dwEffType;   /* 0x14 */
    DWORD dwStaticParams;   /* 0x18 */
    DWORD dwDynamicParams;   /* 0x1c */
    CHAR tszName[260];   /* 0x20 */
};
RS3D_CHECK_SIZE(DIEFFECTINFOA, 0x124);
RS3D_CHECK_OFFSET(DIEFFECTINFOA, dwSize, 0x0);
RS3D_CHECK_OFFSET(DIEFFECTINFOA, guid, 0x4);
RS3D_CHECK_OFFSET(DIEFFECTINFOA, dwEffType, 0x14);
RS3D_CHECK_OFFSET(DIEFFECTINFOA, dwStaticParams, 0x18);
RS3D_CHECK_OFFSET(DIEFFECTINFOA, dwDynamicParams, 0x1c);
RS3D_CHECK_OFFSET(DIEFFECTINFOA, tszName, 0x20);

struct DIEFFECT_DX5 {
    DWORD dwSize;   /* 0x0 */
    DWORD dwFlags;   /* 0x4 */
    DWORD dwDuration;   /* 0x8 */
    DWORD dwSamplePeriod;   /* 0xc */
    DWORD dwGain;   /* 0x10 */
    DWORD dwTriggerButton;   /* 0x14 */
    DWORD dwTriggerRepeatInterval;   /* 0x18 */
    DWORD cAxes;   /* 0x1c */
    LPDWORD rgdwAxes;   /* 0x20 */
    LPLONG rglDirection;   /* 0x24 */
    LPDIENVELOPE lpEnvelope;   /* 0x28 */
    DWORD cbTypeSpecificParams;   /* 0x2c */
    LPVOID lpvTypeSpecificParams;   /* 0x30 */
};
RS3D_CHECK_SIZE(DIEFFECT_DX5, 0x34);
RS3D_CHECK_OFFSET(DIEFFECT_DX5, dwSize, 0x0);
RS3D_CHECK_OFFSET(DIEFFECT_DX5, dwFlags, 0x4);
RS3D_CHECK_OFFSET(DIEFFECT_DX5, dwDuration, 0x8);
RS3D_CHECK_OFFSET(DIEFFECT_DX5, dwSamplePeriod, 0xc);
RS3D_CHECK_OFFSET(DIEFFECT_DX5, dwGain, 0x10);
RS3D_CHECK_OFFSET(DIEFFECT_DX5, dwTriggerButton, 0x14);
RS3D_CHECK_OFFSET(DIEFFECT_DX5, dwTriggerRepeatInterval, 0x18);
RS3D_CHECK_OFFSET(DIEFFECT_DX5, cAxes, 0x1c);
RS3D_CHECK_OFFSET(DIEFFECT_DX5, rgdwAxes, 0x20);
RS3D_CHECK_OFFSET(DIEFFECT_DX5, rglDirection, 0x24);
RS3D_CHECK_OFFSET(DIEFFECT_DX5, lpEnvelope, 0x28);
RS3D_CHECK_OFFSET(DIEFFECT_DX5, cbTypeSpecificParams, 0x2c);
RS3D_CHECK_OFFSET(DIEFFECT_DX5, lpvTypeSpecificParams, 0x30);

struct DIEFFESCAPE {
    DWORD dwSize;   /* 0x0 */
    DWORD dwCommand;   /* 0x4 */
    LPVOID lpvInBuffer;   /* 0x8 */
    DWORD cbInBuffer;   /* 0xc */
    LPVOID lpvOutBuffer;   /* 0x10 */
    DWORD cbOutBuffer;   /* 0x14 */
};
RS3D_CHECK_SIZE(DIEFFESCAPE, 0x18);
RS3D_CHECK_OFFSET(DIEFFESCAPE, dwSize, 0x0);
RS3D_CHECK_OFFSET(DIEFFESCAPE, dwCommand, 0x4);
RS3D_CHECK_OFFSET(DIEFFESCAPE, lpvInBuffer, 0x8);
RS3D_CHECK_OFFSET(DIEFFESCAPE, cbInBuffer, 0xc);
RS3D_CHECK_OFFSET(DIEFFESCAPE, lpvOutBuffer, 0x10);
RS3D_CHECK_OFFSET(DIEFFESCAPE, cbOutBuffer, 0x14);

struct DIENVELOPE {
    DWORD dwSize;   /* 0x0 */
    DWORD dwAttackLevel;   /* 0x4 */
    DWORD dwAttackTime;   /* 0x8 */
    DWORD dwFadeLevel;   /* 0xc */
    DWORD dwFadeTime;   /* 0x10 */
};
RS3D_CHECK_SIZE(DIENVELOPE, 0x14);
RS3D_CHECK_OFFSET(DIENVELOPE, dwSize, 0x0);
RS3D_CHECK_OFFSET(DIENVELOPE, dwAttackLevel, 0x4);
RS3D_CHECK_OFFSET(DIENVELOPE, dwAttackTime, 0x8);
RS3D_CHECK_OFFSET(DIENVELOPE, dwFadeLevel, 0xc);
RS3D_CHECK_OFFSET(DIENVELOPE, dwFadeTime, 0x10);

struct DIJOYSTATE {
    LONG lX;   /* 0x0 */
    LONG lY;   /* 0x4 */
    LONG lZ;   /* 0x8 */
    LONG lRx;   /* 0xc */
    LONG lRy;   /* 0x10 */
    LONG lRz;   /* 0x14 */
    LONG rglSlider[2];   /* 0x18 */
    DWORD rgdwPOV[4];   /* 0x20 */
    BYTE rgbButtons[32];   /* 0x30 */
};
RS3D_CHECK_SIZE(DIJOYSTATE, 0x50);
RS3D_CHECK_OFFSET(DIJOYSTATE, lX, 0x0);
RS3D_CHECK_OFFSET(DIJOYSTATE, lY, 0x4);
RS3D_CHECK_OFFSET(DIJOYSTATE, lZ, 0x8);
RS3D_CHECK_OFFSET(DIJOYSTATE, lRx, 0xc);
RS3D_CHECK_OFFSET(DIJOYSTATE, lRy, 0x10);
RS3D_CHECK_OFFSET(DIJOYSTATE, lRz, 0x14);
RS3D_CHECK_OFFSET(DIJOYSTATE, rglSlider, 0x18);
RS3D_CHECK_OFFSET(DIJOYSTATE, rgdwPOV, 0x20);
RS3D_CHECK_OFFSET(DIJOYSTATE, rgbButtons, 0x30);

struct DIMOUSESTATE {
    LONG lX;   /* 0x0 */
    LONG lY;   /* 0x4 */
    LONG lZ;   /* 0x8 */
    BYTE rgbButtons[4];   /* 0xc */
};
RS3D_CHECK_SIZE(DIMOUSESTATE, 0x10);
RS3D_CHECK_OFFSET(DIMOUSESTATE, lX, 0x0);
RS3D_CHECK_OFFSET(DIMOUSESTATE, lY, 0x4);
RS3D_CHECK_OFFSET(DIMOUSESTATE, lZ, 0x8);
RS3D_CHECK_OFFSET(DIMOUSESTATE, rgbButtons, 0xc);

typedef _DIOBJECTDATAFORMAT DIOBJECTDATAFORMAT;

struct DIPERIODIC {
    DWORD dwMagnitude;   /* 0x0 */
    LONG lOffset;   /* 0x4 */
    DWORD dwPhase;   /* 0x8 */
    DWORD dwPeriod;   /* 0xc */
};
RS3D_CHECK_SIZE(DIPERIODIC, 0x10);
RS3D_CHECK_OFFSET(DIPERIODIC, dwMagnitude, 0x0);
RS3D_CHECK_OFFSET(DIPERIODIC, lOffset, 0x4);
RS3D_CHECK_OFFSET(DIPERIODIC, dwPhase, 0x8);
RS3D_CHECK_OFFSET(DIPERIODIC, dwPeriod, 0xc);

struct DIPROPHEADER {
    DWORD dwSize;   /* 0x0 */
    DWORD dwHeaderSize;   /* 0x4 */
    DWORD dwObj;   /* 0x8 */
    DWORD dwHow;   /* 0xc */
};
RS3D_CHECK_SIZE(DIPROPHEADER, 0x10);
RS3D_CHECK_OFFSET(DIPROPHEADER, dwSize, 0x0);
RS3D_CHECK_OFFSET(DIPROPHEADER, dwHeaderSize, 0x4);
RS3D_CHECK_OFFSET(DIPROPHEADER, dwObj, 0x8);
RS3D_CHECK_OFFSET(DIPROPHEADER, dwHow, 0xc);

struct DIPROPDWORD {
    DIPROPHEADER diph;   /* 0x0 */
    DWORD dwData;   /* 0x10 */
};
RS3D_CHECK_SIZE(DIPROPDWORD, 0x14);
RS3D_CHECK_OFFSET(DIPROPDWORD, diph, 0x0);
RS3D_CHECK_OFFSET(DIPROPDWORD, dwData, 0x10);

struct DIPROPRANGE {
    DIPROPHEADER diph;   /* 0x0 */
    LONG lMin;   /* 0x10 */
    LONG lMax;   /* 0x14 */
};
RS3D_CHECK_SIZE(DIPROPRANGE, 0x18);
RS3D_CHECK_OFFSET(DIPROPRANGE, diph, 0x0);
RS3D_CHECK_OFFSET(DIPROPRANGE, lMin, 0x10);
RS3D_CHECK_OFFSET(DIPROPRANGE, lMax, 0x14);

union dlight_color {
    hal_rgba rgba;
    hal_rgba *ramp;
};
RS3D_CHECK_SIZE(dlight_color, 0x4);

struct DLIGHT_MSG {
    float Pos[3];   /* 0x0 */
    float Radius;   /* 0xc */
    ushort Flags;   /* 0x10 */
    unsigned char _gap_0x12[2];
    dlight_color Color;   /* 0x14 */
    uchar RampStart;   /* 0x18 */
    uchar RampEnd;   /* 0x19 */
    unsigned char _gap_0x1a[2];
    float RampRate;   /* 0x1c */
};
RS3D_CHECK_SIZE(DLIGHT_MSG, 0x20);
RS3D_CHECK_OFFSET(DLIGHT_MSG, Pos, 0x0);
RS3D_CHECK_OFFSET(DLIGHT_MSG, Radius, 0xc);
RS3D_CHECK_OFFSET(DLIGHT_MSG, Flags, 0x10);
RS3D_CHECK_OFFSET(DLIGHT_MSG, Color, 0x14);
RS3D_CHECK_OFFSET(DLIGHT_MSG, RampStart, 0x18);
RS3D_CHECK_OFFSET(DLIGHT_MSG, RampEnd, 0x19);
RS3D_CHECK_OFFSET(DLIGHT_MSG, RampRate, 0x1c);

struct DLIGHT_VARS {
    float Color[3];   /* 0x0 */
    uchar Type;   /* 0xc */
    unsigned char _gap_0xd[1];
    uchar Square;   /* 0xe */
    unsigned char _gap_0xf[1];
    float Pos[3];   /* 0x10 */
    float Radius;   /* 0x1c */
    ushort Nodes[64];   /* 0x20 */
    uint Flags;   /* 0xa0 */
    hal_rgba *Ramp;   /* 0xa4 */
    uchar RampStart;   /* 0xa8 */
    uchar RampEnd;   /* 0xa9 */
    unsigned char _gap_0xaa[2];
    float RampRate;   /* 0xac */
    float RampPos;   /* 0xb0 */
};
RS3D_CHECK_SIZE(DLIGHT_VARS, 0xb4);
RS3D_CHECK_OFFSET(DLIGHT_VARS, Color, 0x0);
RS3D_CHECK_OFFSET(DLIGHT_VARS, Type, 0xc);
RS3D_CHECK_OFFSET(DLIGHT_VARS, Square, 0xe);
RS3D_CHECK_OFFSET(DLIGHT_VARS, Pos, 0x10);
RS3D_CHECK_OFFSET(DLIGHT_VARS, Radius, 0x1c);
RS3D_CHECK_OFFSET(DLIGHT_VARS, Nodes, 0x20);
RS3D_CHECK_OFFSET(DLIGHT_VARS, Flags, 0xa0);
RS3D_CHECK_OFFSET(DLIGHT_VARS, Ramp, 0xa4);
RS3D_CHECK_OFFSET(DLIGHT_VARS, RampStart, 0xa8);
RS3D_CHECK_OFFSET(DLIGHT_VARS, RampEnd, 0xa9);
RS3D_CHECK_OFFSET(DLIGHT_VARS, RampRate, 0xac);
RS3D_CHECK_OFFSET(DLIGHT_VARS, RampPos, 0xb0);

struct DRAW_MSG {
    hal_view *view;   /* 0x0 */
    hal_node **lists[4];   /* 0x4 */
    hal_rect_list *clear_rects;   /* 0x14 */
    obj_common camera;   /* 0x18 */
    hal_mesh *sprites;   /* 0x48 */
};
RS3D_CHECK_SIZE(DRAW_MSG, 0x4c);
RS3D_CHECK_OFFSET(DRAW_MSG, view, 0x0);
RS3D_CHECK_OFFSET(DRAW_MSG, lists, 0x4);
RS3D_CHECK_OFFSET(DRAW_MSG, clear_rects, 0x14);
RS3D_CHECK_OFFSET(DRAW_MSG, camera, 0x18);
RS3D_CHECK_OFFSET(DRAW_MSG, sprites, 0x48);

struct DROID_OBJECT_VARS {
    obj_common common;   /* 0x0 */
    object_inst *inst;   /* 0x30 */
    l3d_probedroid *l3dParam;   /* 0x34 */
    AI_VARS *ai;   /* 0x38 */
    shadow *shadow;   /* 0x3c */
    float scale;   /* 0x40 */
    float radius;   /* 0x44 */
    float Hover;   /* 0x48 */
    float HoverRise;   /* 0x4c */
    float HoverRate;   /* 0x50 */
    float IdleTime;   /* 0x54 */
    float StateTime;   /* 0x58 */
    hal_vec3 home;   /* 0x5c */
    float WanderRadius;   /* 0x68 */
    hal_vec3 Dest;   /* 0x6c */
    float SpeedScale;   /* 0x78 */
    hal_vec3 SpinAxis;   /* 0x7c */
    float SpinSpeed;   /* 0x88 */
    ushort hit_node;   /* 0x8c */
    ushort side_node;   /* 0x8e */
    ushort class5_node;   /* 0x90 */
    ushort radar_node;   /* 0x92 */
    int updates_out_of_range;   /* 0x94 */
    SND_EMITTER loop_snd;   /* 0x98 */
    float SoundTimer;   /* 0xdc */
    uchar snd_on;   /* 0xe0 */
    uchar Debris;   /* 0xe1 */
    short State;   /* 0xe2 */
    sfx_glow glow;   /* 0xe4 */
};
RS3D_CHECK_SIZE(DROID_OBJECT_VARS, 0x11c);
RS3D_CHECK_OFFSET(DROID_OBJECT_VARS, common, 0x0);
RS3D_CHECK_OFFSET(DROID_OBJECT_VARS, inst, 0x30);
RS3D_CHECK_OFFSET(DROID_OBJECT_VARS, l3dParam, 0x34);
RS3D_CHECK_OFFSET(DROID_OBJECT_VARS, ai, 0x38);
RS3D_CHECK_OFFSET(DROID_OBJECT_VARS, shadow, 0x3c);
RS3D_CHECK_OFFSET(DROID_OBJECT_VARS, scale, 0x40);
RS3D_CHECK_OFFSET(DROID_OBJECT_VARS, radius, 0x44);
RS3D_CHECK_OFFSET(DROID_OBJECT_VARS, Hover, 0x48);
RS3D_CHECK_OFFSET(DROID_OBJECT_VARS, HoverRise, 0x4c);
RS3D_CHECK_OFFSET(DROID_OBJECT_VARS, HoverRate, 0x50);
RS3D_CHECK_OFFSET(DROID_OBJECT_VARS, IdleTime, 0x54);
RS3D_CHECK_OFFSET(DROID_OBJECT_VARS, StateTime, 0x58);
RS3D_CHECK_OFFSET(DROID_OBJECT_VARS, home, 0x5c);
RS3D_CHECK_OFFSET(DROID_OBJECT_VARS, WanderRadius, 0x68);
RS3D_CHECK_OFFSET(DROID_OBJECT_VARS, Dest, 0x6c);
RS3D_CHECK_OFFSET(DROID_OBJECT_VARS, SpeedScale, 0x78);
RS3D_CHECK_OFFSET(DROID_OBJECT_VARS, SpinAxis, 0x7c);
RS3D_CHECK_OFFSET(DROID_OBJECT_VARS, SpinSpeed, 0x88);
RS3D_CHECK_OFFSET(DROID_OBJECT_VARS, hit_node, 0x8c);
RS3D_CHECK_OFFSET(DROID_OBJECT_VARS, side_node, 0x8e);
RS3D_CHECK_OFFSET(DROID_OBJECT_VARS, class5_node, 0x90);
RS3D_CHECK_OFFSET(DROID_OBJECT_VARS, radar_node, 0x92);
RS3D_CHECK_OFFSET(DROID_OBJECT_VARS, updates_out_of_range, 0x94);
RS3D_CHECK_OFFSET(DROID_OBJECT_VARS, loop_snd, 0x98);
RS3D_CHECK_OFFSET(DROID_OBJECT_VARS, SoundTimer, 0xdc);
RS3D_CHECK_OFFSET(DROID_OBJECT_VARS, snd_on, 0xe0);
RS3D_CHECK_OFFSET(DROID_OBJECT_VARS, Debris, 0xe1);
RS3D_CHECK_OFFSET(DROID_OBJECT_VARS, State, 0xe2);
RS3D_CHECK_OFFSET(DROID_OBJECT_VARS, glow, 0xe4);

typedef ULONG_PTR DWORD_PTR;

struct ENGINE_SOUND_TYPE {
    ushort fxid;   /* 0x0 */
    uchar minvol;   /* 0x2 */
    uchar maxvol;   /* 0x3 */
    float comp;   /* 0x4 */
    float max_dis;   /* 0x8 */
    float min_speed;   /* 0xc */
    float max_speed;   /* 0x10 */
    ushort speed_pitch;   /* 0x14 */
    ushort climb_pitch;   /* 0x16 */
};
RS3D_CHECK_SIZE(ENGINE_SOUND_TYPE, 0x18);
RS3D_CHECK_OFFSET(ENGINE_SOUND_TYPE, fxid, 0x0);
RS3D_CHECK_OFFSET(ENGINE_SOUND_TYPE, minvol, 0x2);
RS3D_CHECK_OFFSET(ENGINE_SOUND_TYPE, maxvol, 0x3);
RS3D_CHECK_OFFSET(ENGINE_SOUND_TYPE, comp, 0x4);
RS3D_CHECK_OFFSET(ENGINE_SOUND_TYPE, max_dis, 0x8);
RS3D_CHECK_OFFSET(ENGINE_SOUND_TYPE, min_speed, 0xc);
RS3D_CHECK_OFFSET(ENGINE_SOUND_TYPE, max_speed, 0x10);
RS3D_CHECK_OFFSET(ENGINE_SOUND_TYPE, speed_pitch, 0x14);
RS3D_CHECK_OFFSET(ENGINE_SOUND_TYPE, climb_pitch, 0x16);

struct ENGINE_SOUND_VARS {
    ushort craft_id;   /* 0x0 */
    ushort watch_group;   /* 0x2 */
    ushort type;   /* 0x4 */
    uchar field_0x6;   /* 0x6 */
    unsigned char _gap_0x7[1];
    SND_EMITTER emitter;   /* 0x8 */
    ENGINE_SOUND_TYPE *info;   /* 0x4c */
};
RS3D_CHECK_SIZE(ENGINE_SOUND_VARS, 0x50);
RS3D_CHECK_OFFSET(ENGINE_SOUND_VARS, craft_id, 0x0);
RS3D_CHECK_OFFSET(ENGINE_SOUND_VARS, watch_group, 0x2);
RS3D_CHECK_OFFSET(ENGINE_SOUND_VARS, type, 0x4);
RS3D_CHECK_OFFSET(ENGINE_SOUND_VARS, field_0x6, 0x6);
RS3D_CHECK_OFFSET(ENGINE_SOUND_VARS, emitter, 0x8);
RS3D_CHECK_OFFSET(ENGINE_SOUND_VARS, info, 0x4c);

struct EXPLOSION_NEW_MSG {
    hal_vec3 *pos;   /* 0x0 */
    uchar *color;   /* 0x4 */
    float size;   /* 0x8 */
    float end_size;   /* 0xc */
    uchar mode;   /* 0x10 */
    unsigned char _gap_0x11[3];
};
RS3D_CHECK_SIZE(EXPLOSION_NEW_MSG, 0x14);
RS3D_CHECK_OFFSET(EXPLOSION_NEW_MSG, pos, 0x0);
RS3D_CHECK_OFFSET(EXPLOSION_NEW_MSG, color, 0x4);
RS3D_CHECK_OFFSET(EXPLOSION_NEW_MSG, size, 0x8);
RS3D_CHECK_OFFSET(EXPLOSION_NEW_MSG, end_size, 0xc);
RS3D_CHECK_OFFSET(EXPLOSION_NEW_MSG, mode, 0x10);

struct EXPLOSION_VARS {
    sfx_sprite sprite;   /* 0x0 */
    hal_vec3 pos;   /* 0x30 */
    float frame;   /* 0x3c */
    float age;   /* 0x40 */
    float alpha;   /* 0x44 */
    float size;   /* 0x48 */
    float size_range;   /* 0x4c */
    uchar mode;   /* 0x50 */
    unsigned char _gap_0x51[3];
};
RS3D_CHECK_SIZE(EXPLOSION_VARS, 0x54);
RS3D_CHECK_OFFSET(EXPLOSION_VARS, sprite, 0x0);
RS3D_CHECK_OFFSET(EXPLOSION_VARS, pos, 0x30);
RS3D_CHECK_OFFSET(EXPLOSION_VARS, frame, 0x3c);
RS3D_CHECK_OFFSET(EXPLOSION_VARS, age, 0x40);
RS3D_CHECK_OFFSET(EXPLOSION_VARS, alpha, 0x44);
RS3D_CHECK_OFFSET(EXPLOSION_VARS, size, 0x48);
RS3D_CHECK_OFFSET(EXPLOSION_VARS, size_range, 0x4c);
RS3D_CHECK_OFFSET(EXPLOSION_VARS, mode, 0x50);

struct ExplanationLine {
    char *object_name;   /* 0x0 */
    char *text;   /* 0x4 */
};
RS3D_CHECK_SIZE(ExplanationLine, 0x8);
RS3D_CHECK_OFFSET(ExplanationLine, object_name, 0x0);
RS3D_CHECK_OFFSET(ExplanationLine, text, 0x4);

struct hal_matrix {
    float rot[9];   /* 0x0 */
    float pos[3];   /* 0x24 */
};
RS3D_CHECK_SIZE(hal_matrix, 0x30);
RS3D_CHECK_OFFSET(hal_matrix, rot, 0x0);
RS3D_CHECK_OFFSET(hal_matrix, pos, 0x24);

struct FALCON_VARS {
    int player;   /* 0x0 */
    float speed_scale;   /* 0x4 */
    hob_tnode *gun_t1_node;   /* 0x8 */
    hob_tnode *gun_t2_node;   /* 0xc */
    hob_tnode *gun_b1_node;   /* 0x10 */
    hob_tnode *gun_b2_node;   /* 0x14 */
    hal_node *gun_t1_tn;   /* 0x18 */
    hal_node *gun_t2_tn;   /* 0x1c */
    hal_node *gun_b1_tn;   /* 0x20 */
    hal_node *gun_b2_tn;   /* 0x24 */
    ushort target[2];   /* 0x28 */
    hal_matrix turret_base[2];   /* 0x2c */
    hal_vec3 turret_pivot[2];   /* 0x8c */
    float yaw_target[2];   /* 0xa4 */
    float yaw[2];   /* 0xac */
    float pitch_target[2];   /* 0xb4 */
    float pitch[2];   /* 0xbc */
};
RS3D_CHECK_SIZE(FALCON_VARS, 0xc4);
RS3D_CHECK_OFFSET(FALCON_VARS, player, 0x0);
RS3D_CHECK_OFFSET(FALCON_VARS, speed_scale, 0x4);
RS3D_CHECK_OFFSET(FALCON_VARS, gun_t1_node, 0x8);
RS3D_CHECK_OFFSET(FALCON_VARS, gun_t2_node, 0xc);
RS3D_CHECK_OFFSET(FALCON_VARS, gun_b1_node, 0x10);
RS3D_CHECK_OFFSET(FALCON_VARS, gun_b2_node, 0x14);
RS3D_CHECK_OFFSET(FALCON_VARS, gun_t1_tn, 0x18);
RS3D_CHECK_OFFSET(FALCON_VARS, gun_t2_tn, 0x1c);
RS3D_CHECK_OFFSET(FALCON_VARS, gun_b1_tn, 0x20);
RS3D_CHECK_OFFSET(FALCON_VARS, gun_b2_tn, 0x24);
RS3D_CHECK_OFFSET(FALCON_VARS, target, 0x28);
RS3D_CHECK_OFFSET(FALCON_VARS, turret_base, 0x2c);
RS3D_CHECK_OFFSET(FALCON_VARS, turret_pivot, 0x8c);
RS3D_CHECK_OFFSET(FALCON_VARS, yaw_target, 0xa4);
RS3D_CHECK_OFFSET(FALCON_VARS, yaw, 0xac);
RS3D_CHECK_OFFSET(FALCON_VARS, pitch_target, 0xb4);
RS3D_CHECK_OFFSET(FALCON_VARS, pitch, 0xbc);

typedef int __stdcall FARPROC_func(void);   /* the database's `FARPROC` */

typedef FARPROC_func *FARPROC;

typedef _iobuf FILE;

typedef _FILETIME FILETIME;

struct FLASH_NEW_MSG {
    hal_vec3 *pos;   /* 0x0 */
    float start_size;   /* 0x4 */
    float end_size;   /* 0x8 */
    float rate;   /* 0xc */
    float scale;   /* 0x10 */
    float x_scale;   /* 0x14 */
    float y_scale;   /* 0x18 */
    float approach;   /* 0x1c */
    float fade;   /* 0x20 */
    ushort parent;   /* 0x24 */
    unsigned char _gap_0x26[2];
};
RS3D_CHECK_SIZE(FLASH_NEW_MSG, 0x28);
RS3D_CHECK_OFFSET(FLASH_NEW_MSG, pos, 0x0);
RS3D_CHECK_OFFSET(FLASH_NEW_MSG, start_size, 0x4);
RS3D_CHECK_OFFSET(FLASH_NEW_MSG, end_size, 0x8);
RS3D_CHECK_OFFSET(FLASH_NEW_MSG, rate, 0xc);
RS3D_CHECK_OFFSET(FLASH_NEW_MSG, scale, 0x10);
RS3D_CHECK_OFFSET(FLASH_NEW_MSG, x_scale, 0x14);
RS3D_CHECK_OFFSET(FLASH_NEW_MSG, y_scale, 0x18);
RS3D_CHECK_OFFSET(FLASH_NEW_MSG, approach, 0x1c);
RS3D_CHECK_OFFSET(FLASH_NEW_MSG, fade, 0x20);
RS3D_CHECK_OFFSET(FLASH_NEW_MSG, parent, 0x24);

struct FLASH_VARS {
    sfx_sprite sprite;   /* 0x0 */
    hal_vec3 pos;   /* 0x30 */
    float start_size;   /* 0x3c */
    float rate;   /* 0x40 */
    float scale;   /* 0x44 */
    float x_scale;   /* 0x48 */
    float y_scale;   /* 0x4c */
    float approach;   /* 0x50 */
    float grow;   /* 0x54 */
    float width;   /* 0x58 */
    float height;   /* 0x5c */
    float age;   /* 0x60 */
    float fade;   /* 0x64 */
};
RS3D_CHECK_SIZE(FLASH_VARS, 0x68);
RS3D_CHECK_OFFSET(FLASH_VARS, sprite, 0x0);
RS3D_CHECK_OFFSET(FLASH_VARS, pos, 0x30);
RS3D_CHECK_OFFSET(FLASH_VARS, start_size, 0x3c);
RS3D_CHECK_OFFSET(FLASH_VARS, rate, 0x40);
RS3D_CHECK_OFFSET(FLASH_VARS, scale, 0x44);
RS3D_CHECK_OFFSET(FLASH_VARS, x_scale, 0x48);
RS3D_CHECK_OFFSET(FLASH_VARS, y_scale, 0x4c);
RS3D_CHECK_OFFSET(FLASH_VARS, approach, 0x50);
RS3D_CHECK_OFFSET(FLASH_VARS, grow, 0x54);
RS3D_CHECK_OFFSET(FLASH_VARS, width, 0x58);
RS3D_CHECK_OFFSET(FLASH_VARS, height, 0x5c);
RS3D_CHECK_OFFSET(FLASH_VARS, age, 0x60);
RS3D_CHECK_OFFSET(FLASH_VARS, fade, 0x64);

struct FX_TAB {
    ushort fid;   /* 0x0 */
    ushort sfxid;   /* 0x2 */
    byte maxVoices;   /* 0x4 */
    byte prio;   /* 0x5 */
    byte vol;   /* 0x6 */
    byte pan;   /* 0x7 */
    byte attr;   /* 0x8 */
    byte vGroup;   /* 0x9 */
    unsigned char _gap_0xa[2];
};
RS3D_CHECK_SIZE(FX_TAB, 0xc);
RS3D_CHECK_OFFSET(FX_TAB, fid, 0x0);
RS3D_CHECK_OFFSET(FX_TAB, sfxid, 0x2);
RS3D_CHECK_OFFSET(FX_TAB, maxVoices, 0x4);
RS3D_CHECK_OFFSET(FX_TAB, prio, 0x5);
RS3D_CHECK_OFFSET(FX_TAB, vol, 0x6);
RS3D_CHECK_OFFSET(FX_TAB, pan, 0x7);
RS3D_CHECK_OFFSET(FX_TAB, attr, 0x8);
RS3D_CHECK_OFFSET(FX_TAB, vGroup, 0x9);

struct FX_DATA {
    ushort fxNum;   /* 0x0 */
    unsigned char _gap_0x2[2];
    FX_TAB fx[1];   /* 0x4 */
};
RS3D_CHECK_SIZE(FX_DATA, 0x10);
RS3D_CHECK_OFFSET(FX_DATA, fxNum, 0x0);
RS3D_CHECK_OFFSET(FX_DATA, fx, 0x4);

typedef int FxBool;

typedef short FxI16;

typedef long FxI32;

typedef ushort FxU16;

typedef ulong FxU32;

typedef uchar FxU8;

struct GENERIC_OBJECT_VARS {
    obj_common common;   /* 0x0 */
    object_inst *inst;   /* 0x30 */
    l3d_gend *l3dParam;   /* 0x34 */
    float radius;   /* 0x38 */
    ushort hit_node;   /* 0x3c */
    ushort radar_node;   /* 0x3e */
    ushort side_node;   /* 0x40 */
    ushort class5_node;   /* 0x42 */
    uchar OutOfRangeCount;   /* 0x44 */
    uchar Gone;   /* 0x45 */
    uchar Visible;   /* 0x46 */
    unsigned char _gap_0x47[1];
    sfx_glow glow;   /* 0x48 */
};
RS3D_CHECK_SIZE(GENERIC_OBJECT_VARS, 0x80);
RS3D_CHECK_OFFSET(GENERIC_OBJECT_VARS, common, 0x0);
RS3D_CHECK_OFFSET(GENERIC_OBJECT_VARS, inst, 0x30);
RS3D_CHECK_OFFSET(GENERIC_OBJECT_VARS, l3dParam, 0x34);
RS3D_CHECK_OFFSET(GENERIC_OBJECT_VARS, radius, 0x38);
RS3D_CHECK_OFFSET(GENERIC_OBJECT_VARS, hit_node, 0x3c);
RS3D_CHECK_OFFSET(GENERIC_OBJECT_VARS, radar_node, 0x3e);
RS3D_CHECK_OFFSET(GENERIC_OBJECT_VARS, side_node, 0x40);
RS3D_CHECK_OFFSET(GENERIC_OBJECT_VARS, class5_node, 0x42);
RS3D_CHECK_OFFSET(GENERIC_OBJECT_VARS, OutOfRangeCount, 0x44);
RS3D_CHECK_OFFSET(GENERIC_OBJECT_VARS, Gone, 0x45);
RS3D_CHECK_OFFSET(GENERIC_OBJECT_VARS, Visible, 0x46);
RS3D_CHECK_OFFSET(GENERIC_OBJECT_VARS, glow, 0x48);

struct GENV_OBJECT_VARS {
    obj_common common;   /* 0x0 */
    object_inst *inst;   /* 0x30 */
    l3d_genv *l3dParam;   /* 0x34 */
    AI_VARS *ai;   /* 0x38 */
    short Type;   /* 0x3c */
    short State;   /* 0x3e */
    float radius;   /* 0x40 */
    float scale;   /* 0x44 */
    float BobPhase;   /* 0x48 */
    float BobSpeed;   /* 0x4c */
    float MoveSpeed;   /* 0x50 */
    shadow *shadow;   /* 0x54 */
    ushort hit_node;   /* 0x58 */
    ushort radar_node;   /* 0x5a */
    ushort side_node;   /* 0x5c */
    ushort class5_node;   /* 0x5e */
    SND_EMITTER loop_snd;   /* 0x60 */
    uchar snd_on;   /* 0xa4 */
    uchar snd_vol;   /* 0xa5 */
    short updates_out_of_range;   /* 0xa6 */
};
RS3D_CHECK_SIZE(GENV_OBJECT_VARS, 0xa8);
RS3D_CHECK_OFFSET(GENV_OBJECT_VARS, common, 0x0);
RS3D_CHECK_OFFSET(GENV_OBJECT_VARS, inst, 0x30);
RS3D_CHECK_OFFSET(GENV_OBJECT_VARS, l3dParam, 0x34);
RS3D_CHECK_OFFSET(GENV_OBJECT_VARS, ai, 0x38);
RS3D_CHECK_OFFSET(GENV_OBJECT_VARS, Type, 0x3c);
RS3D_CHECK_OFFSET(GENV_OBJECT_VARS, State, 0x3e);
RS3D_CHECK_OFFSET(GENV_OBJECT_VARS, radius, 0x40);
RS3D_CHECK_OFFSET(GENV_OBJECT_VARS, scale, 0x44);
RS3D_CHECK_OFFSET(GENV_OBJECT_VARS, BobPhase, 0x48);
RS3D_CHECK_OFFSET(GENV_OBJECT_VARS, BobSpeed, 0x4c);
RS3D_CHECK_OFFSET(GENV_OBJECT_VARS, MoveSpeed, 0x50);
RS3D_CHECK_OFFSET(GENV_OBJECT_VARS, shadow, 0x54);
RS3D_CHECK_OFFSET(GENV_OBJECT_VARS, hit_node, 0x58);
RS3D_CHECK_OFFSET(GENV_OBJECT_VARS, radar_node, 0x5a);
RS3D_CHECK_OFFSET(GENV_OBJECT_VARS, side_node, 0x5c);
RS3D_CHECK_OFFSET(GENV_OBJECT_VARS, class5_node, 0x5e);
RS3D_CHECK_OFFSET(GENV_OBJECT_VARS, loop_snd, 0x60);
RS3D_CHECK_OFFSET(GENV_OBJECT_VARS, snd_on, 0xa4);
RS3D_CHECK_OFFSET(GENV_OBJECT_VARS, snd_vol, 0xa5);
RS3D_CHECK_OFFSET(GENV_OBJECT_VARS, updates_out_of_range, 0xa6);

struct GENV_SHADOW_TYPE {
    float fade_dist;   /* 0x0 */
    float light_shift;   /* 0x4 */
    float size_z;   /* 0x8 */
    float size_x;   /* 0xc */
    float dir_offset;   /* 0x10 */
    float opacity;   /* 0x14 */
    ushort type;   /* 0x18 */
    unsigned char _gap_0x1a[2];
};
RS3D_CHECK_SIZE(GENV_SHADOW_TYPE, 0x1c);
RS3D_CHECK_OFFSET(GENV_SHADOW_TYPE, fade_dist, 0x0);
RS3D_CHECK_OFFSET(GENV_SHADOW_TYPE, light_shift, 0x4);
RS3D_CHECK_OFFSET(GENV_SHADOW_TYPE, size_z, 0x8);
RS3D_CHECK_OFFSET(GENV_SHADOW_TYPE, size_x, 0xc);
RS3D_CHECK_OFFSET(GENV_SHADOW_TYPE, dir_offset, 0x10);
RS3D_CHECK_OFFSET(GENV_SHADOW_TYPE, opacity, 0x14);
RS3D_CHECK_OFFSET(GENV_SHADOW_TYPE, type, 0x18);

struct GEN_OBJECT_VARS {
    l3d_objgen *l3dParam;   /* 0x0 */
    obj_common common;   /* 0x4 */
    float AppearTimer;   /* 0x34 */
    int OutOfRangeCount;   /* 0x38 */
};
RS3D_CHECK_SIZE(GEN_OBJECT_VARS, 0x3c);
RS3D_CHECK_OFFSET(GEN_OBJECT_VARS, l3dParam, 0x0);
RS3D_CHECK_OFFSET(GEN_OBJECT_VARS, common, 0x4);
RS3D_CHECK_OFFSET(GEN_OBJECT_VARS, AppearTimer, 0x34);
RS3D_CHECK_OFFSET(GEN_OBJECT_VARS, OutOfRangeCount, 0x38);

struct GROUP_FX {
    uint tableOff;   /* 0x0 */
};
RS3D_CHECK_SIZE(GROUP_FX, 0x4);
RS3D_CHECK_OFFSET(GROUP_FX, tableOff, 0x0);

struct GROUP_SONG {
    uint normpageOff;   /* 0x0 */
    uint drumpageOff;   /* 0x4 */
    uint midiSetupOff;   /* 0x8 */
};
RS3D_CHECK_SIZE(GROUP_SONG, 0xc);
RS3D_CHECK_OFFSET(GROUP_SONG, normpageOff, 0x0);
RS3D_CHECK_OFFSET(GROUP_SONG, drumpageOff, 0x4);
RS3D_CHECK_OFFSET(GROUP_SONG, midiSetupOff, 0x8);

union GROUP_BODY {
    GROUP_FX fx;
    GROUP_SONG song;
};
RS3D_CHECK_SIZE(GROUP_BODY, 0xc);

struct GROUP_DATA {
    uint nextOff;   /* 0x0 */
    ushort id;   /* 0x4 */
    ushort type;   /* 0x6 */
    uint macroOff;   /* 0x8 */
    uint sampleOff;   /* 0xc */
    uint curveOff;   /* 0x10 */
    uint keymapOff;   /* 0x14 */
    uint layerOff;   /* 0x18 */
    GROUP_BODY data;   /* 0x1c */
};
RS3D_CHECK_SIZE(GROUP_DATA, 0x28);
RS3D_CHECK_OFFSET(GROUP_DATA, nextOff, 0x0);
RS3D_CHECK_OFFSET(GROUP_DATA, id, 0x4);
RS3D_CHECK_OFFSET(GROUP_DATA, type, 0x6);
RS3D_CHECK_OFFSET(GROUP_DATA, macroOff, 0x8);
RS3D_CHECK_OFFSET(GROUP_DATA, sampleOff, 0xc);
RS3D_CHECK_OFFSET(GROUP_DATA, curveOff, 0x10);
RS3D_CHECK_OFFSET(GROUP_DATA, keymapOff, 0x14);
RS3D_CHECK_OFFSET(GROUP_DATA, layerOff, 0x18);
RS3D_CHECK_OFFSET(GROUP_DATA, data, 0x1c);

struct GTURRET_OBJECT_VARS {
    obj_common common;   /* 0x0 */
    object_inst *inst;   /* 0x30 */
    l3d_gturret *l3dParam;   /* 0x34 */
    AI_VARS *ai;   /* 0x38 */
    hal_node *tnode_Body;   /* 0x3c */
    hal_node *tnode_Guns;   /* 0x40 */
    hal_node *tnode_Barrels;   /* 0x44 */
    hob_tnode *body_node;   /* 0x48 */
    hob_tnode *guns_node;   /* 0x4c */
    hob_tnode *barrels_node;   /* 0x50 */
    float scale;   /* 0x54 */
    float radius;   /* 0x58 */
    float Yaw;   /* 0x5c */
    float Pitch;   /* 0x60 */
    ushort hit_node;   /* 0x64 */
    ushort radar_node;   /* 0x66 */
    ushort side_node;   /* 0x68 */
    ushort class5_node;   /* 0x6a */
    int updates_out_of_range;   /* 0x6c */
    short Type;   /* 0x70 */
    short State;   /* 0x72 */
    short ShotPoint;   /* 0x74 */
    unsigned char _gap_0x76[2];
    float TrackingSpeed;   /* 0x78 */
    float RecoilTime;   /* 0x7c */
    float RecoilAmount;   /* 0x80 */
    float ExplosionTimer;   /* 0x84 */
    int Explosions;   /* 0x88 */
    SND_EMITTER loop_snd;   /* 0x8c */
    ushort snd_pitch;   /* 0xd0 */
    uchar snd_on;   /* 0xd2 */
    unsigned char _gap_0xd3[1];
};
RS3D_CHECK_SIZE(GTURRET_OBJECT_VARS, 0xd4);
RS3D_CHECK_OFFSET(GTURRET_OBJECT_VARS, common, 0x0);
RS3D_CHECK_OFFSET(GTURRET_OBJECT_VARS, inst, 0x30);
RS3D_CHECK_OFFSET(GTURRET_OBJECT_VARS, l3dParam, 0x34);
RS3D_CHECK_OFFSET(GTURRET_OBJECT_VARS, ai, 0x38);
RS3D_CHECK_OFFSET(GTURRET_OBJECT_VARS, tnode_Body, 0x3c);
RS3D_CHECK_OFFSET(GTURRET_OBJECT_VARS, tnode_Guns, 0x40);
RS3D_CHECK_OFFSET(GTURRET_OBJECT_VARS, tnode_Barrels, 0x44);
RS3D_CHECK_OFFSET(GTURRET_OBJECT_VARS, body_node, 0x48);
RS3D_CHECK_OFFSET(GTURRET_OBJECT_VARS, guns_node, 0x4c);
RS3D_CHECK_OFFSET(GTURRET_OBJECT_VARS, barrels_node, 0x50);
RS3D_CHECK_OFFSET(GTURRET_OBJECT_VARS, scale, 0x54);
RS3D_CHECK_OFFSET(GTURRET_OBJECT_VARS, radius, 0x58);
RS3D_CHECK_OFFSET(GTURRET_OBJECT_VARS, Yaw, 0x5c);
RS3D_CHECK_OFFSET(GTURRET_OBJECT_VARS, Pitch, 0x60);
RS3D_CHECK_OFFSET(GTURRET_OBJECT_VARS, hit_node, 0x64);
RS3D_CHECK_OFFSET(GTURRET_OBJECT_VARS, radar_node, 0x66);
RS3D_CHECK_OFFSET(GTURRET_OBJECT_VARS, side_node, 0x68);
RS3D_CHECK_OFFSET(GTURRET_OBJECT_VARS, class5_node, 0x6a);
RS3D_CHECK_OFFSET(GTURRET_OBJECT_VARS, updates_out_of_range, 0x6c);
RS3D_CHECK_OFFSET(GTURRET_OBJECT_VARS, Type, 0x70);
RS3D_CHECK_OFFSET(GTURRET_OBJECT_VARS, State, 0x72);
RS3D_CHECK_OFFSET(GTURRET_OBJECT_VARS, ShotPoint, 0x74);
RS3D_CHECK_OFFSET(GTURRET_OBJECT_VARS, TrackingSpeed, 0x78);
RS3D_CHECK_OFFSET(GTURRET_OBJECT_VARS, RecoilTime, 0x7c);
RS3D_CHECK_OFFSET(GTURRET_OBJECT_VARS, RecoilAmount, 0x80);
RS3D_CHECK_OFFSET(GTURRET_OBJECT_VARS, ExplosionTimer, 0x84);
RS3D_CHECK_OFFSET(GTURRET_OBJECT_VARS, Explosions, 0x88);
RS3D_CHECK_OFFSET(GTURRET_OBJECT_VARS, loop_snd, 0x8c);
RS3D_CHECK_OFFSET(GTURRET_OBJECT_VARS, snd_pitch, 0xd0);
RS3D_CHECK_OFFSET(GTURRET_OBJECT_VARS, snd_on, 0xd2);

struct GrAT3DConfig_St {
    int rev;   /* 0x0 */
};
RS3D_CHECK_SIZE(GrAT3DConfig_St, 0x4);
RS3D_CHECK_OFFSET(GrAT3DConfig_St, rev, 0x0);

typedef GrAT3DConfig_St GrAT3DConfig_t;

typedef FxI32 GrAlphaBlendFnc_t;

typedef FxI32 GrAlphaSource_t;

typedef FxU8 GrAlpha_t;

typedef FxI32 GrAspectRatio_t;

typedef FxI32 GrBuffer_t;

typedef FxI32 GrChipID_t;

typedef FxI32 GrChromakeyMode_t;

typedef FxI32 GrCmpFnc_t;

typedef FxI32 GrColorCombineFnc_t;

typedef FxI32 GrColorFormat_t;

typedef FxU32 GrColor_t;

typedef FxI32 GrCombineFactor_t;

typedef FxI32 GrCombineFunction_t;

typedef FxI32 GrCombineLocal_t;

typedef FxI32 GrCombineOther_t;

typedef FxI32 GrCullMode_t;

typedef FxI32 GrDepthBufferMode_t;

typedef FxI32 GrDitherMode_t;

typedef void GrErrorCallbackFnc_t_func(char *, FxBool fatal);   /* no convention in the database: a call through it is built with the default one; the database's `GrErrorCallbackFnc_t` */

typedef GrErrorCallbackFnc_t_func *GrErrorCallbackFnc_t;

typedef FxI32 GrFogMode_t;

typedef FxU8 GrFog_t;

typedef FxU32 GrHint_t;

typedef int GrSstType;

struct GrTMUConfig_St {
    int tmuRev;   /* 0x0 */
    int tmuRam;   /* 0x4 */
};
RS3D_CHECK_SIZE(GrTMUConfig_St, 0x8);
RS3D_CHECK_OFFSET(GrTMUConfig_St, tmuRev, 0x0);
RS3D_CHECK_OFFSET(GrTMUConfig_St, tmuRam, 0x4);

typedef GrTMUConfig_St GrTMUConfig_t;

struct GrSst96Config_St {
    int fbRam;   /* 0x0 */
    int nTexelfx;   /* 0x4 */
    GrTMUConfig_t tmuConfig;   /* 0x8 */
};
RS3D_CHECK_SIZE(GrSst96Config_St, 0x10);
RS3D_CHECK_OFFSET(GrSst96Config_St, fbRam, 0x0);
RS3D_CHECK_OFFSET(GrSst96Config_St, nTexelfx, 0x4);
RS3D_CHECK_OFFSET(GrSst96Config_St, tmuConfig, 0x8);

typedef GrSst96Config_St GrSst96Config_t;

typedef GrVoodooConfig_St GrVoodooConfig_t;

typedef GrVoodooConfig_t GrVoodoo2Config_t;

struct GrVoodooConfig_St {
    int fbRam;   /* 0x0 */
    int fbiRev;   /* 0x4 */
    int nTexelfx;   /* 0x8 */
    FxBool sliDetect;   /* 0xc */
    GrTMUConfig_t tmuConfig[2];   /* 0x10 */
};
RS3D_CHECK_SIZE(GrVoodooConfig_St, 0x20);
RS3D_CHECK_OFFSET(GrVoodooConfig_St, fbRam, 0x0);
RS3D_CHECK_OFFSET(GrVoodooConfig_St, fbiRev, 0x4);
RS3D_CHECK_OFFSET(GrVoodooConfig_St, nTexelfx, 0x8);
RS3D_CHECK_OFFSET(GrVoodooConfig_St, sliDetect, 0xc);
RS3D_CHECK_OFFSET(GrVoodooConfig_St, tmuConfig, 0x10);

union SstBoard_u {
    GrVoodooConfig_t VoodooConfig;
    GrSst96Config_t SST96Config;
    GrAT3DConfig_t AT3DConfig;
    GrVoodoo2Config_t Voodoo2Config;
};
RS3D_CHECK_SIZE(SstBoard_u, 0x20);

struct _struct_2_conflict1 {   /* the database's `_struct_2.conflict1` */
    GrSstType type;   /* 0x0 */
    SstBoard_u sstBoard;   /* 0x4 */
};
RS3D_CHECK_SIZE(_struct_2_conflict1, 0x24);
RS3D_CHECK_OFFSET(_struct_2_conflict1, type, 0x0);
RS3D_CHECK_OFFSET(_struct_2_conflict1, sstBoard, 0x4);

struct GrHwConfiguration {
    int num_sst;   /* 0x0 */
    _struct_2_conflict1 SSTs[4];   /* 0x4 */
};
RS3D_CHECK_SIZE(GrHwConfiguration, 0x94);
RS3D_CHECK_OFFSET(GrHwConfiguration, num_sst, 0x0);
RS3D_CHECK_OFFSET(GrHwConfiguration, SSTs, 0x4);

typedef FxI32 GrLOD_t;

typedef FxI32 GrLfbWriteMode_t;

typedef FxI32 GrOriginLocation_t;

struct GrLfbInfo_t {
    int size;   /* 0x0 */
    void *lfbPtr;   /* 0x4 */
    FxU32 strideInBytes;   /* 0x8 */
    GrLfbWriteMode_t writeMode;   /* 0xc */
    GrOriginLocation_t origin;   /* 0x10 */
};
RS3D_CHECK_SIZE(GrLfbInfo_t, 0x14);
RS3D_CHECK_OFFSET(GrLfbInfo_t, size, 0x0);
RS3D_CHECK_OFFSET(GrLfbInfo_t, lfbPtr, 0x4);
RS3D_CHECK_OFFSET(GrLfbInfo_t, strideInBytes, 0x8);
RS3D_CHECK_OFFSET(GrLfbInfo_t, writeMode, 0xc);
RS3D_CHECK_OFFSET(GrLfbInfo_t, origin, 0x10);

typedef FxU32 GrLfbSrcFmt_t;

typedef FxU32 GrLock_t;

typedef FxU32 GrMipMapId_t;

typedef FxI32 GrMipMapMode_t;

typedef FxI32 GrTextureClampMode_t;

typedef FxI32 GrTextureFilterMode_t;

typedef FxI32 GrTextureFormat_t;

struct GuNccTable {
    FxU8 yRGB[16];   /* 0x0 */
    FxI16 iRGB[4][3];   /* 0x10 */
    FxI16 qRGB[4][3];   /* 0x28 */
    FxU32 packed_data[12];   /* 0x40 */
};
RS3D_CHECK_SIZE(GuNccTable, 0x70);
RS3D_CHECK_OFFSET(GuNccTable, yRGB, 0x0);
RS3D_CHECK_OFFSET(GuNccTable, iRGB, 0x10);
RS3D_CHECK_OFFSET(GuNccTable, qRGB, 0x28);
RS3D_CHECK_OFFSET(GuNccTable, packed_data, 0x40);

struct GrMipMapInfo {
    int sst;   /* 0x0 */
    FxBool valid;   /* 0x4 */
    int width;   /* 0x8 */
    int height;   /* 0xc */
    GrAspectRatio_t aspect_ratio;   /* 0x10 */
    void *data;   /* 0x14 */
    GrTextureFormat_t format;   /* 0x18 */
    GrMipMapMode_t mipmap_mode;   /* 0x1c */
    GrTextureFilterMode_t magfilter_mode;   /* 0x20 */
    GrTextureFilterMode_t minfilter_mode;   /* 0x24 */
    GrTextureClampMode_t s_clamp_mode;   /* 0x28 */
    GrTextureClampMode_t t_clamp_mode;   /* 0x2c */
    FxU32 tLOD;   /* 0x30 */
    FxU32 tTextureMode;   /* 0x34 */
    FxU32 lod_bias;   /* 0x38 */
    GrLOD_t lod_min;   /* 0x3c */
    GrLOD_t lod_max;   /* 0x40 */
    int tmu;   /* 0x44 */
    FxU32 odd_even_mask;   /* 0x48 */
    FxU32 tmu_base_address;   /* 0x4c */
    FxBool trilinear;   /* 0x50 */
    GuNccTable ncc_table;   /* 0x54 */
};
RS3D_CHECK_SIZE(GrMipMapInfo, 0xc4);
RS3D_CHECK_OFFSET(GrMipMapInfo, sst, 0x0);
RS3D_CHECK_OFFSET(GrMipMapInfo, valid, 0x4);
RS3D_CHECK_OFFSET(GrMipMapInfo, width, 0x8);
RS3D_CHECK_OFFSET(GrMipMapInfo, height, 0xc);
RS3D_CHECK_OFFSET(GrMipMapInfo, aspect_ratio, 0x10);
RS3D_CHECK_OFFSET(GrMipMapInfo, data, 0x14);
RS3D_CHECK_OFFSET(GrMipMapInfo, format, 0x18);
RS3D_CHECK_OFFSET(GrMipMapInfo, mipmap_mode, 0x1c);
RS3D_CHECK_OFFSET(GrMipMapInfo, magfilter_mode, 0x20);
RS3D_CHECK_OFFSET(GrMipMapInfo, minfilter_mode, 0x24);
RS3D_CHECK_OFFSET(GrMipMapInfo, s_clamp_mode, 0x28);
RS3D_CHECK_OFFSET(GrMipMapInfo, t_clamp_mode, 0x2c);
RS3D_CHECK_OFFSET(GrMipMapInfo, tLOD, 0x30);
RS3D_CHECK_OFFSET(GrMipMapInfo, tTextureMode, 0x34);
RS3D_CHECK_OFFSET(GrMipMapInfo, lod_bias, 0x38);
RS3D_CHECK_OFFSET(GrMipMapInfo, lod_min, 0x3c);
RS3D_CHECK_OFFSET(GrMipMapInfo, lod_max, 0x40);
RS3D_CHECK_OFFSET(GrMipMapInfo, tmu, 0x44);
RS3D_CHECK_OFFSET(GrMipMapInfo, odd_even_mask, 0x48);
RS3D_CHECK_OFFSET(GrMipMapInfo, tmu_base_address, 0x4c);
RS3D_CHECK_OFFSET(GrMipMapInfo, trilinear, 0x50);
RS3D_CHECK_OFFSET(GrMipMapInfo, ncc_table, 0x54);

typedef FxU32 GrNCCTable_t;

typedef FxI32 GrScreenRefresh_t;

typedef FxI32 GrScreenResolution_t;

struct GrSstPerfStats_s {
    FxU32 pixelsIn;   /* 0x0 */
    FxU32 chromaFail;   /* 0x4 */
    FxU32 zFuncFail;   /* 0x8 */
    FxU32 aFuncFail;   /* 0xc */
    FxU32 pixelsOut;   /* 0x10 */
};
RS3D_CHECK_SIZE(GrSstPerfStats_s, 0x14);
RS3D_CHECK_OFFSET(GrSstPerfStats_s, pixelsIn, 0x0);
RS3D_CHECK_OFFSET(GrSstPerfStats_s, chromaFail, 0x4);
RS3D_CHECK_OFFSET(GrSstPerfStats_s, zFuncFail, 0x8);
RS3D_CHECK_OFFSET(GrSstPerfStats_s, aFuncFail, 0xc);
RS3D_CHECK_OFFSET(GrSstPerfStats_s, pixelsOut, 0x10);

typedef GrSstPerfStats_s GrSstPerfStats_t;

typedef _GrState_s GrState;

typedef FxU32 GrTexBaseRange_t;

struct GrTexInfo {
    GrLOD_t smallLod;   /* 0x0 */
    GrLOD_t largeLod;   /* 0x4 */
    GrAspectRatio_t aspectRatio;   /* 0x8 */
    GrTextureFormat_t format;   /* 0xc */
    void *data;   /* 0x10 */
};
RS3D_CHECK_SIZE(GrTexInfo, 0x14);
RS3D_CHECK_OFFSET(GrTexInfo, smallLod, 0x0);
RS3D_CHECK_OFFSET(GrTexInfo, largeLod, 0x4);
RS3D_CHECK_OFFSET(GrTexInfo, aspectRatio, 0x8);
RS3D_CHECK_OFFSET(GrTexInfo, format, 0xc);
RS3D_CHECK_OFFSET(GrTexInfo, data, 0x10);

typedef FxU32 GrTexTable_t;

typedef FxI32 GrTextureCombineFnc_t;

struct GrTmuVertex {
    float sow;   /* 0x0 */
    float tow;   /* 0x4 */
    float oow;   /* 0x8 */
};
RS3D_CHECK_SIZE(GrTmuVertex, 0xc);
RS3D_CHECK_OFFSET(GrTmuVertex, sow, 0x0);
RS3D_CHECK_OFFSET(GrTmuVertex, tow, 0x4);
RS3D_CHECK_OFFSET(GrTmuVertex, oow, 0x8);

struct GrVertex {
    float x;   /* 0x0 */
    float y;   /* 0x4 */
    float z;   /* 0x8 */
    float r;   /* 0xc */
    float g;   /* 0x10 */
    float b;   /* 0x14 */
    float ooz;   /* 0x18 */
    float a;   /* 0x1c */
    float oow;   /* 0x20 */
    GrTmuVertex tmuvtx[2];   /* 0x24 */
};
RS3D_CHECK_SIZE(GrVertex, 0x3c);
RS3D_CHECK_OFFSET(GrVertex, x, 0x0);
RS3D_CHECK_OFFSET(GrVertex, y, 0x4);
RS3D_CHECK_OFFSET(GrVertex, z, 0x8);
RS3D_CHECK_OFFSET(GrVertex, r, 0xc);
RS3D_CHECK_OFFSET(GrVertex, g, 0x10);
RS3D_CHECK_OFFSET(GrVertex, b, 0x14);
RS3D_CHECK_OFFSET(GrVertex, ooz, 0x18);
RS3D_CHECK_OFFSET(GrVertex, a, 0x1c);
RS3D_CHECK_OFFSET(GrVertex, oow, 0x20);
RS3D_CHECK_OFFSET(GrVertex, tmuvtx, 0x24);

struct Gu3dfHeader {
    FxU32 width;   /* 0x0 */
    FxU32 height;   /* 0x4 */
    int small_lod;   /* 0x8 */
    int large_lod;   /* 0xc */
    GrAspectRatio_t aspect_ratio;   /* 0x10 */
    GrTextureFormat_t format;   /* 0x14 */
};
RS3D_CHECK_SIZE(Gu3dfHeader, 0x18);
RS3D_CHECK_OFFSET(Gu3dfHeader, width, 0x0);
RS3D_CHECK_OFFSET(Gu3dfHeader, height, 0x4);
RS3D_CHECK_OFFSET(Gu3dfHeader, small_lod, 0x8);
RS3D_CHECK_OFFSET(Gu3dfHeader, large_lod, 0xc);
RS3D_CHECK_OFFSET(Gu3dfHeader, aspect_ratio, 0x10);
RS3D_CHECK_OFFSET(Gu3dfHeader, format, 0x14);

struct GuTexPalette {
    FxU32 data[256];   /* 0x0 */
};
RS3D_CHECK_SIZE(GuTexPalette, 0x400);
RS3D_CHECK_OFFSET(GuTexPalette, data, 0x0);

union GuTexTable {
    GuNccTable nccTable;
    GuTexPalette palette;
};
RS3D_CHECK_SIZE(GuTexTable, 0x400);

struct Gu3dfInfo {
    Gu3dfHeader header;   /* 0x0 */
    GuTexTable table;   /* 0x18 */
    void *data;   /* 0x418 */
    FxU32 mem_required;   /* 0x41c */
};
RS3D_CHECK_SIZE(Gu3dfInfo, 0x420);
RS3D_CHECK_OFFSET(Gu3dfInfo, header, 0x0);
RS3D_CHECK_OFFSET(Gu3dfInfo, table, 0x18);
RS3D_CHECK_OFFSET(Gu3dfInfo, data, 0x418);
RS3D_CHECK_OFFSET(Gu3dfInfo, mem_required, 0x41c);

typedef HBRUSH__ *HBRUSH;

struct HBRUSH__ {
    int unused;   /* 0x0 */
};
RS3D_CHECK_SIZE(HBRUSH__, 0x4);
RS3D_CHECK_OFFSET(HBRUSH__, unused, 0x0);

typedef HICON__ *HICON;

typedef HICON HCURSOR;

typedef HDC__ *HDC;

struct HDC__ {
    int unused;   /* 0x0 */
};
RS3D_CHECK_SIZE(HDC__, 0x4);
RS3D_CHECK_OFFSET(HDC__, unused, 0x0);

typedef void *HGDIOBJ;

typedef HANDLE HGLOBAL;

struct HICON__ {
    int unused;   /* 0x0 */
};
RS3D_CHECK_SIZE(HICON__, 0x4);
RS3D_CHECK_OFFSET(HICON__, unused, 0x0);

typedef HINSTANCE__ *HINSTANCE;

struct HINSTANCE__ {
    int unused;   /* 0x0 */
};
RS3D_CHECK_SIZE(HINSTANCE__, 0x4);
RS3D_CHECK_OFFSET(HINSTANCE__, unused, 0x0);

typedef HKEY__ *HKEY;

struct HKEY__ {
    int unused;   /* 0x0 */
};
RS3D_CHECK_SIZE(HKEY__, 0x4);
RS3D_CHECK_OFFSET(HKEY__, unused, 0x0);

typedef HMENU__ *HMENU;

struct HMENU__ {
    int unused;   /* 0x0 */
};
RS3D_CHECK_SIZE(HMENU__, 0x4);
RS3D_CHECK_OFFSET(HMENU__, unused, 0x0);

typedef HINSTANCE HMODULE;

typedef HMONITOR__ *HMONITOR;

struct HMONITOR__ {
    int unused;   /* 0x0 */
};
RS3D_CHECK_SIZE(HMONITOR__, 0x4);
RS3D_CHECK_OFFSET(HMONITOR__, unused, 0x0);

typedef LONG HRESULT;

typedef HWND__ *HWND;

struct HWND__ {
    int unused;   /* 0x0 */
};
RS3D_CHECK_SIZE(HWND__, 0x4);
RS3D_CHECK_OFFSET(HWND__, unused, 0x0);

struct IDirect3D {
    IDirect3DVtbl *lpVtbl;   /* 0x0 */
};
RS3D_CHECK_SIZE(IDirect3D, 0x4);
RS3D_CHECK_OFFSET(IDirect3D, lpVtbl, 0x0);

struct IDirect3D2 {
    IDirect3D2Vtbl *lpVtbl;   /* 0x0 */
};
RS3D_CHECK_SIZE(IDirect3D2, 0x4);
RS3D_CHECK_OFFSET(IDirect3D2, lpVtbl, 0x0);

typedef GUID IID;

typedef HRESULT __stdcall _func_1_conflict26(IDirect3D2 *This, IID *riid, void **ppvObject);   /* the database's `_func_1.conflict26` */

typedef ulong ULONG;

typedef ULONG __stdcall _func_2_conflict35(IDirect3D2 *This);   /* the database's `_func_2.conflict35` */

typedef ULONG __stdcall _func_3_conflict21(IDirect3D2 *This);   /* the database's `_func_3.conflict21` */

typedef HRESULT __stdcall LPD3DENUMDEVICESCALLBACK_func(GUID *guid, char *description, char *name, D3DDEVICEDESC *hal_desc, D3DDEVICEDESC *hel_desc, void *ctx);   /* the database's `LPD3DENUMDEVICESCALLBACK` */

typedef LPD3DENUMDEVICESCALLBACK_func *LPD3DENUMDEVICESCALLBACK;

typedef HRESULT __stdcall _func_4_conflict20(IDirect3D2 *This, LPD3DENUMDEVICESCALLBACK cb, void *ctx);   /* the database's `_func_4.conflict20` */

typedef HRESULT __stdcall _func_5_conflict18(IDirect3D2 *This, IDirect3DLight **light, IUnknown *outer);   /* the database's `_func_5.conflict18` */

typedef HRESULT __stdcall _func_6_conflict14(IDirect3D2 *This, IDirect3DMaterial2 **material, IUnknown *outer);   /* the database's `_func_6.conflict14` */

typedef HRESULT __stdcall _func_7_conflict14(IDirect3D2 *This, IDirect3DViewport2 **viewport, IUnknown *outer);   /* the database's `_func_7.conflict14` */

typedef HRESULT __stdcall _func_8_conflict12(IDirect3D2 *This, D3DFINDDEVICESEARCH *search, D3DFINDDEVICERESULT *result);   /* the database's `_func_8.conflict12` */

typedef HRESULT __stdcall _func_9_conflict12(IDirect3D2 *This, IID *rclsid, IDirectDrawSurface *surface, IDirect3DDevice2 **device);   /* the database's `_func_9.conflict12` */

struct IDirect3D2Vtbl {
    _func_1_conflict26 *QueryInterface;   /* 0x0 */
    _func_2_conflict35 *AddRef;   /* 0x4 */
    _func_3_conflict21 *Release;   /* 0x8 */
    _func_4_conflict20 *EnumDevices;   /* 0xc */
    _func_5_conflict18 *CreateLight;   /* 0x10 */
    _func_6_conflict14 *CreateMaterial;   /* 0x14 */
    _func_7_conflict14 *CreateViewport;   /* 0x18 */
    _func_8_conflict12 *FindDevice;   /* 0x1c */
    _func_9_conflict12 *CreateDevice;   /* 0x20 */
};
RS3D_CHECK_SIZE(IDirect3D2Vtbl, 0x24);
RS3D_CHECK_OFFSET(IDirect3D2Vtbl, QueryInterface, 0x0);
RS3D_CHECK_OFFSET(IDirect3D2Vtbl, AddRef, 0x4);
RS3D_CHECK_OFFSET(IDirect3D2Vtbl, Release, 0x8);
RS3D_CHECK_OFFSET(IDirect3D2Vtbl, EnumDevices, 0xc);
RS3D_CHECK_OFFSET(IDirect3D2Vtbl, CreateLight, 0x10);
RS3D_CHECK_OFFSET(IDirect3D2Vtbl, CreateMaterial, 0x14);
RS3D_CHECK_OFFSET(IDirect3D2Vtbl, CreateViewport, 0x18);
RS3D_CHECK_OFFSET(IDirect3D2Vtbl, FindDevice, 0x1c);
RS3D_CHECK_OFFSET(IDirect3D2Vtbl, CreateDevice, 0x20);

struct IDirect3D3 {
    IDirect3D3Vtbl *lpVtbl;   /* 0x0 */
};
RS3D_CHECK_SIZE(IDirect3D3, 0x4);
RS3D_CHECK_OFFSET(IDirect3D3, lpVtbl, 0x0);

typedef HRESULT __stdcall _func_1_conflict27(IDirect3D3 *This, IID *riid, void **ppvObject);   /* the database's `_func_1.conflict27` */

typedef HRESULT __stdcall _func_10_conflict10(IDirect3D3 *This, D3DVERTEXBUFFERDESC *desc, IDirect3DVertexBuffer **buffer, DWORD flags, IUnknown *outer);   /* the database's `_func_10.conflict10` */

typedef HRESULT __stdcall LPD3DENUMPIXELFORMATSCALLBACK_func(DDPIXELFORMAT *format, void *ctx);   /* the database's `LPD3DENUMPIXELFORMATSCALLBACK` */

typedef LPD3DENUMPIXELFORMATSCALLBACK_func *LPD3DENUMPIXELFORMATSCALLBACK;

typedef HRESULT __stdcall _func_11_conflict10(IDirect3D3 *This, IID *device_iid, LPD3DENUMPIXELFORMATSCALLBACK cb, void *ctx);   /* the database's `_func_11.conflict10` */

typedef HRESULT __stdcall _func_12_conflict9(IDirect3D3 *This);   /* the database's `_func_12.conflict9` */

typedef ULONG __stdcall _func_2_conflict36(IDirect3D3 *This);   /* the database's `_func_2.conflict36` */

typedef ULONG __stdcall _func_3_conflict22(IDirect3D3 *This);   /* the database's `_func_3.conflict22` */

typedef HRESULT __stdcall _func_4_conflict21(IDirect3D3 *This, LPD3DENUMDEVICESCALLBACK cb, void *ctx);   /* the database's `_func_4.conflict21` */

typedef HRESULT __stdcall _func_5_conflict19(IDirect3D3 *This, IDirect3DLight **light, IUnknown *outer);   /* the database's `_func_5.conflict19` */

typedef HRESULT __stdcall _func_6_conflict15(IDirect3D3 *This, IDirect3DMaterial3 **material, IUnknown *outer);   /* the database's `_func_6.conflict15` */

typedef HRESULT __stdcall _func_7_conflict15(IDirect3D3 *This, IDirect3DViewport3 **viewport, IUnknown *outer);   /* the database's `_func_7.conflict15` */

typedef HRESULT __stdcall _func_8_conflict13(IDirect3D3 *This, D3DFINDDEVICESEARCH *search, D3DFINDDEVICERESULT *result);   /* the database's `_func_8.conflict13` */

typedef HRESULT __stdcall _func_9_conflict13(IDirect3D3 *This, IID *rclsid, IDirectDrawSurface4 *surface, IDirect3DDevice3 **device, IUnknown *outer);   /* the database's `_func_9.conflict13` */

struct IDirect3D3Vtbl {
    _func_1_conflict27 *QueryInterface;   /* 0x0 */
    _func_2_conflict36 *AddRef;   /* 0x4 */
    _func_3_conflict22 *Release;   /* 0x8 */
    _func_4_conflict21 *EnumDevices;   /* 0xc */
    _func_5_conflict19 *CreateLight;   /* 0x10 */
    _func_6_conflict15 *CreateMaterial;   /* 0x14 */
    _func_7_conflict15 *CreateViewport;   /* 0x18 */
    _func_8_conflict13 *FindDevice;   /* 0x1c */
    _func_9_conflict13 *CreateDevice;   /* 0x20 */
    _func_10_conflict10 *CreateVertexBuffer;   /* 0x24 */
    _func_11_conflict10 *EnumZBufferFormats;   /* 0x28 */
    _func_12_conflict9 *EvictManagedTextures;   /* 0x2c */
};
RS3D_CHECK_SIZE(IDirect3D3Vtbl, 0x30);
RS3D_CHECK_OFFSET(IDirect3D3Vtbl, QueryInterface, 0x0);
RS3D_CHECK_OFFSET(IDirect3D3Vtbl, AddRef, 0x4);
RS3D_CHECK_OFFSET(IDirect3D3Vtbl, Release, 0x8);
RS3D_CHECK_OFFSET(IDirect3D3Vtbl, EnumDevices, 0xc);
RS3D_CHECK_OFFSET(IDirect3D3Vtbl, CreateLight, 0x10);
RS3D_CHECK_OFFSET(IDirect3D3Vtbl, CreateMaterial, 0x14);
RS3D_CHECK_OFFSET(IDirect3D3Vtbl, CreateViewport, 0x18);
RS3D_CHECK_OFFSET(IDirect3D3Vtbl, FindDevice, 0x1c);
RS3D_CHECK_OFFSET(IDirect3D3Vtbl, CreateDevice, 0x20);
RS3D_CHECK_OFFSET(IDirect3D3Vtbl, CreateVertexBuffer, 0x24);
RS3D_CHECK_OFFSET(IDirect3D3Vtbl, EnumZBufferFormats, 0x28);
RS3D_CHECK_OFFSET(IDirect3D3Vtbl, EvictManagedTextures, 0x2c);

struct IDirect3DDevice {
    IDirect3DDeviceVtbl *lpVtbl;   /* 0x0 */
};
RS3D_CHECK_SIZE(IDirect3DDevice, 0x4);
RS3D_CHECK_OFFSET(IDirect3DDevice, lpVtbl, 0x0);

struct IDirect3DDevice2 {
    IDirect3DDevice2Vtbl *lpVtbl;   /* 0x0 */
};
RS3D_CHECK_SIZE(IDirect3DDevice2, 0x4);
RS3D_CHECK_OFFSET(IDirect3DDevice2, lpVtbl, 0x0);

typedef HRESULT __stdcall _func_1_conflict40(IDirect3DDevice2 *This, IID *riid, void **ppvObject);   /* the database's `_func_1.conflict40` */

typedef HRESULT __stdcall LPD3DENUMTEXTUREFORMATSCALLBACK_func(DDSURFACEDESC *surface_desc, void *ctx);   /* the database's `LPD3DENUMTEXTUREFORMATSCALLBACK` */

typedef LPD3DENUMTEXTUREFORMATSCALLBACK_func *LPD3DENUMTEXTUREFORMATSCALLBACK;

typedef HRESULT __stdcall _func_10_conflict16(IDirect3DDevice2 *This, LPD3DENUMTEXTUREFORMATSCALLBACK cb, void *ctx);   /* the database's `_func_10.conflict16` */

typedef HRESULT __stdcall _func_11_conflict15(IDirect3DDevice2 *This);   /* the database's `_func_11.conflict15` */

typedef HRESULT __stdcall _func_12_conflict14(IDirect3DDevice2 *This);   /* the database's `_func_12.conflict14` */

typedef HRESULT __stdcall _func_13_conflict13(IDirect3DDevice2 *This, IDirect3D2 **d3d);   /* the database's `_func_13.conflict13` */

typedef HRESULT __stdcall _func_14_conflict13(IDirect3DDevice2 *This, IDirect3DViewport2 *viewport);   /* the database's `_func_14.conflict13` */

typedef HRESULT __stdcall _func_15_conflict13(IDirect3DDevice2 *This, IDirect3DViewport2 **viewport);   /* the database's `_func_15.conflict13` */

typedef HRESULT __stdcall _func_16_conflict13(IDirect3DDevice2 *This, IDirectDrawSurface *surface, DWORD flags);   /* the database's `_func_16.conflict13` */

typedef HRESULT __stdcall _func_17_conflict12(IDirect3DDevice2 *This, IDirectDrawSurface **surface);   /* the database's `_func_17.conflict12` */

typedef HRESULT __stdcall _func_18_conflict12(IDirect3DDevice2 *This, D3DPRIMITIVETYPE d3dpt, D3DVERTEXTYPE dwVertexTypeDesc, DWORD dwFlags);   /* the database's `_func_18.conflict12` */

typedef HRESULT __stdcall _func_19_conflict11(IDirect3DDevice2 *This, D3DPRIMITIVETYPE primitive_type, D3DVERTEXTYPE vertex_type, void *vertices, DWORD vertex_count, DWORD flags);   /* the database's `_func_19.conflict11` */

typedef ULONG __stdcall _func_2_conflict49(IDirect3DDevice2 *This);   /* the database's `_func_2.conflict49` */

typedef HRESULT __stdcall _func_20_conflict11(IDirect3DDevice2 *This, void *vertex);   /* the database's `_func_20.conflict11` */

typedef HRESULT __stdcall _func_21_conflict11(IDirect3DDevice2 *This, WORD wVertexIndex);   /* the database's `_func_21.conflict11` */

typedef HRESULT __stdcall _func_22_conflict10(IDirect3DDevice2 *This, DWORD dwFlags);   /* the database's `_func_22.conflict10` */

typedef HRESULT __stdcall _func_23_conflict9(IDirect3DDevice2 *This, D3DRENDERSTATETYPE dwRenderStateType, LPDWORD lpdwRenderState);   /* the database's `_func_23.conflict9` */

typedef HRESULT __stdcall _func_24_conflict8(IDirect3DDevice2 *This, D3DRENDERSTATETYPE dwRenderStateType, DWORD dwRenderState);   /* the database's `_func_24.conflict8` */

typedef HRESULT __stdcall _func_25_conflict7(IDirect3DDevice2 *This, D3DLIGHTSTATETYPE dwLightStateType, LPDWORD lpdwLightState);   /* the database's `_func_25.conflict7` */

typedef HRESULT __stdcall _func_26_conflict6(IDirect3DDevice2 *This, D3DLIGHTSTATETYPE dwLightStateType, DWORD dwLightState);   /* the database's `_func_26.conflict6` */

typedef HRESULT __stdcall _func_27_conflict6(IDirect3DDevice2 *This, D3DTRANSFORMSTATETYPE state, D3DMATRIX *matrix);   /* the database's `_func_27.conflict6` */

typedef HRESULT __stdcall _func_28_conflict6(IDirect3DDevice2 *This, D3DTRANSFORMSTATETYPE state, D3DMATRIX *matrix);   /* the database's `_func_28.conflict6` */

typedef HRESULT __stdcall _func_29_conflict5(IDirect3DDevice2 *This, D3DTRANSFORMSTATETYPE state, D3DMATRIX *matrix);   /* the database's `_func_29.conflict5` */

typedef ULONG __stdcall _func_3_conflict35(IDirect3DDevice2 *This);   /* the database's `_func_3.conflict35` */

typedef HRESULT __stdcall _func_30_conflict5(IDirect3DDevice2 *This, D3DPRIMITIVETYPE primitive_type, D3DVERTEXTYPE vertex_type, void *vertices, DWORD vertex_count, DWORD flags);   /* the database's `_func_30.conflict5` */

typedef HRESULT __stdcall _func_31_conflict4(IDirect3DDevice2 *This, D3DPRIMITIVETYPE primitive_type, D3DVERTEXTYPE vertex_type, void *vertices, DWORD vertex_count, WORD *indices, DWORD index_count, DWORD flags);   /* the database's `_func_31.conflict4` */

typedef HRESULT __stdcall _func_32_conflict4(IDirect3DDevice2 *This, D3DCLIPSTATUS *clip_status);   /* the database's `_func_32.conflict4` */

typedef HRESULT __stdcall _func_33_conflict4(IDirect3DDevice2 *This, D3DCLIPSTATUS *clip_status);   /* the database's `_func_33.conflict4` */

typedef HRESULT __stdcall _func_4_conflict34(IDirect3DDevice2 *This, D3DDEVICEDESC *hal_desc, D3DDEVICEDESC *hel_desc);   /* the database's `_func_4.conflict34` */

typedef HRESULT __stdcall _func_5_conflict32(IDirect3DDevice2 *This, IDirect3DTexture2 *tex1, IDirect3DTexture2 *tex2);   /* the database's `_func_5.conflict32` */

typedef HRESULT __stdcall _func_6_conflict28(IDirect3DDevice2 *This, D3DSTATS *stats);   /* the database's `_func_6.conflict28` */

typedef HRESULT __stdcall _func_7_conflict24(IDirect3DDevice2 *This, IDirect3DViewport2 *viewport);   /* the database's `_func_7.conflict24` */

typedef HRESULT __stdcall _func_8_conflict22(IDirect3DDevice2 *This, IDirect3DViewport2 *viewport);   /* the database's `_func_8.conflict22` */

typedef HRESULT __stdcall _func_9_conflict20(IDirect3DDevice2 *This, IDirect3DViewport2 *ref, IDirect3DViewport2 **viewport, DWORD flags);   /* the database's `_func_9.conflict20` */

struct IDirect3DDevice2Vtbl {
    _func_1_conflict40 *QueryInterface;   /* 0x0 */
    _func_2_conflict49 *AddRef;   /* 0x4 */
    _func_3_conflict35 *Release;   /* 0x8 */
    _func_4_conflict34 *GetCaps;   /* 0xc */
    _func_5_conflict32 *SwapTextureHandles;   /* 0x10 */
    _func_6_conflict28 *GetStats;   /* 0x14 */
    _func_7_conflict24 *AddViewport;   /* 0x18 */
    _func_8_conflict22 *DeleteViewport;   /* 0x1c */
    _func_9_conflict20 *NextViewport;   /* 0x20 */
    _func_10_conflict16 *EnumTextureFormats;   /* 0x24 */
    _func_11_conflict15 *BeginScene;   /* 0x28 */
    _func_12_conflict14 *EndScene;   /* 0x2c */
    _func_13_conflict13 *GetDirect3D;   /* 0x30 */
    _func_14_conflict13 *SetCurrentViewport;   /* 0x34 */
    _func_15_conflict13 *GetCurrentViewport;   /* 0x38 */
    _func_16_conflict13 *SetRenderTarget;   /* 0x3c */
    _func_17_conflict12 *GetRenderTarget;   /* 0x40 */
    _func_18_conflict12 *Begin;   /* 0x44 */
    _func_19_conflict11 *BeginIndexed;   /* 0x48 */
    _func_20_conflict11 *Vertex;   /* 0x4c */
    _func_21_conflict11 *Index;   /* 0x50 */
    _func_22_conflict10 *End;   /* 0x54 */
    _func_23_conflict9 *GetRenderState;   /* 0x58 */
    _func_24_conflict8 *SetRenderState;   /* 0x5c */
    _func_25_conflict7 *GetLightState;   /* 0x60 */
    _func_26_conflict6 *SetLightState;   /* 0x64 */
    _func_27_conflict6 *SetTransform;   /* 0x68 */
    _func_28_conflict6 *GetTransform;   /* 0x6c */
    _func_29_conflict5 *MultiplyTransform;   /* 0x70 */
    _func_30_conflict5 *DrawPrimitive;   /* 0x74 */
    _func_31_conflict4 *DrawIndexedPrimitive;   /* 0x78 */
    _func_32_conflict4 *SetClipStatus;   /* 0x7c */
    _func_33_conflict4 *GetClipStatus;   /* 0x80 */
};
RS3D_CHECK_SIZE(IDirect3DDevice2Vtbl, 0x84);
RS3D_CHECK_OFFSET(IDirect3DDevice2Vtbl, QueryInterface, 0x0);
RS3D_CHECK_OFFSET(IDirect3DDevice2Vtbl, AddRef, 0x4);
RS3D_CHECK_OFFSET(IDirect3DDevice2Vtbl, Release, 0x8);
RS3D_CHECK_OFFSET(IDirect3DDevice2Vtbl, GetCaps, 0xc);
RS3D_CHECK_OFFSET(IDirect3DDevice2Vtbl, SwapTextureHandles, 0x10);
RS3D_CHECK_OFFSET(IDirect3DDevice2Vtbl, GetStats, 0x14);
RS3D_CHECK_OFFSET(IDirect3DDevice2Vtbl, AddViewport, 0x18);
RS3D_CHECK_OFFSET(IDirect3DDevice2Vtbl, DeleteViewport, 0x1c);
RS3D_CHECK_OFFSET(IDirect3DDevice2Vtbl, NextViewport, 0x20);
RS3D_CHECK_OFFSET(IDirect3DDevice2Vtbl, EnumTextureFormats, 0x24);
RS3D_CHECK_OFFSET(IDirect3DDevice2Vtbl, BeginScene, 0x28);
RS3D_CHECK_OFFSET(IDirect3DDevice2Vtbl, EndScene, 0x2c);
RS3D_CHECK_OFFSET(IDirect3DDevice2Vtbl, GetDirect3D, 0x30);
RS3D_CHECK_OFFSET(IDirect3DDevice2Vtbl, SetCurrentViewport, 0x34);
RS3D_CHECK_OFFSET(IDirect3DDevice2Vtbl, GetCurrentViewport, 0x38);
RS3D_CHECK_OFFSET(IDirect3DDevice2Vtbl, SetRenderTarget, 0x3c);
RS3D_CHECK_OFFSET(IDirect3DDevice2Vtbl, GetRenderTarget, 0x40);
RS3D_CHECK_OFFSET(IDirect3DDevice2Vtbl, Begin, 0x44);
RS3D_CHECK_OFFSET(IDirect3DDevice2Vtbl, BeginIndexed, 0x48);
RS3D_CHECK_OFFSET(IDirect3DDevice2Vtbl, Vertex, 0x4c);
RS3D_CHECK_OFFSET(IDirect3DDevice2Vtbl, Index, 0x50);
RS3D_CHECK_OFFSET(IDirect3DDevice2Vtbl, End, 0x54);
RS3D_CHECK_OFFSET(IDirect3DDevice2Vtbl, GetRenderState, 0x58);
RS3D_CHECK_OFFSET(IDirect3DDevice2Vtbl, SetRenderState, 0x5c);
RS3D_CHECK_OFFSET(IDirect3DDevice2Vtbl, GetLightState, 0x60);
RS3D_CHECK_OFFSET(IDirect3DDevice2Vtbl, SetLightState, 0x64);
RS3D_CHECK_OFFSET(IDirect3DDevice2Vtbl, SetTransform, 0x68);
RS3D_CHECK_OFFSET(IDirect3DDevice2Vtbl, GetTransform, 0x6c);
RS3D_CHECK_OFFSET(IDirect3DDevice2Vtbl, MultiplyTransform, 0x70);
RS3D_CHECK_OFFSET(IDirect3DDevice2Vtbl, DrawPrimitive, 0x74);
RS3D_CHECK_OFFSET(IDirect3DDevice2Vtbl, DrawIndexedPrimitive, 0x78);
RS3D_CHECK_OFFSET(IDirect3DDevice2Vtbl, SetClipStatus, 0x7c);
RS3D_CHECK_OFFSET(IDirect3DDevice2Vtbl, GetClipStatus, 0x80);

struct IDirect3DDevice3 {
    IDirect3DDevice3Vtbl *lpVtbl;   /* 0x0 */
};
RS3D_CHECK_SIZE(IDirect3DDevice3, 0x4);
RS3D_CHECK_OFFSET(IDirect3DDevice3, lpVtbl, 0x0);

typedef HRESULT __stdcall _func_1_conflict41(IDirect3DDevice3 *This, IID *riid, void **ppvObject);   /* the database's `_func_1.conflict41` */

typedef HRESULT __stdcall _func_10_conflict17(IDirect3DDevice3 *This);   /* the database's `_func_10.conflict17` */

typedef HRESULT __stdcall _func_11_conflict16(IDirect3DDevice3 *This);   /* the database's `_func_11.conflict16` */

typedef HRESULT __stdcall _func_12_conflict15(IDirect3DDevice3 *This, IDirect3D3 **d3d);   /* the database's `_func_12.conflict15` */

typedef HRESULT __stdcall _func_13_conflict14(IDirect3DDevice3 *This, IDirect3DViewport3 *viewport);   /* the database's `_func_13.conflict14` */

typedef HRESULT __stdcall _func_14_conflict14(IDirect3DDevice3 *This, IDirect3DViewport3 **viewport);   /* the database's `_func_14.conflict14` */

typedef HRESULT __stdcall _func_15_conflict14(IDirect3DDevice3 *This, IDirectDrawSurface4 *surface, DWORD flags);   /* the database's `_func_15.conflict14` */

typedef HRESULT __stdcall _func_16_conflict14(IDirect3DDevice3 *This, IDirectDrawSurface4 **surface);   /* the database's `_func_16.conflict14` */

typedef HRESULT __stdcall _func_17_conflict13(IDirect3DDevice3 *This, D3DPRIMITIVETYPE d3dptPrimitiveType, DWORD dwVertexTypeDesc, DWORD dwFlags);   /* the database's `_func_17.conflict13` */

typedef HRESULT __stdcall _func_18_conflict13(IDirect3DDevice3 *This, D3DPRIMITIVETYPE primitive_type, DWORD fvf, void *vertices, DWORD vertex_count, DWORD flags);   /* the database's `_func_18.conflict13` */

typedef HRESULT __stdcall _func_19_conflict12(IDirect3DDevice3 *This, void *vertex);   /* the database's `_func_19.conflict12` */

typedef ULONG __stdcall _func_2_conflict50(IDirect3DDevice3 *This);   /* the database's `_func_2.conflict50` */

typedef HRESULT __stdcall _func_20_conflict12(IDirect3DDevice3 *This, WORD wVertexIndex);   /* the database's `_func_20.conflict12` */

typedef HRESULT __stdcall _func_21_conflict12(IDirect3DDevice3 *This, DWORD dwFlags);   /* the database's `_func_21.conflict12` */

typedef HRESULT __stdcall _func_22_conflict11(IDirect3DDevice3 *This, D3DRENDERSTATETYPE dwRenderStateType, LPDWORD lpdwRenderState);   /* the database's `_func_22.conflict11` */

typedef HRESULT __stdcall _func_23_conflict10(IDirect3DDevice3 *This, D3DRENDERSTATETYPE dwRenderStateType, DWORD dwRenderState);   /* the database's `_func_23.conflict10` */

typedef HRESULT __stdcall _func_24_conflict9(IDirect3DDevice3 *This, D3DLIGHTSTATETYPE dwLightStateType, LPDWORD lpdwLightState);   /* the database's `_func_24.conflict9` */

typedef HRESULT __stdcall _func_25_conflict8(IDirect3DDevice3 *This, D3DLIGHTSTATETYPE dwLightStateType, DWORD dwLightState);   /* the database's `_func_25.conflict8` */

typedef HRESULT __stdcall _func_26_conflict7(IDirect3DDevice3 *This, D3DTRANSFORMSTATETYPE state, D3DMATRIX *matrix);   /* the database's `_func_26.conflict7` */

typedef HRESULT __stdcall _func_27_conflict7(IDirect3DDevice3 *This, D3DTRANSFORMSTATETYPE state, D3DMATRIX *matrix);   /* the database's `_func_27.conflict7` */

typedef HRESULT __stdcall _func_28_conflict7(IDirect3DDevice3 *This, D3DTRANSFORMSTATETYPE state, D3DMATRIX *matrix);   /* the database's `_func_28.conflict7` */

typedef HRESULT __stdcall _func_29_conflict6(IDirect3DDevice3 *This, D3DPRIMITIVETYPE primitive_type, DWORD vertex_type, void *vertices, DWORD vertex_count, DWORD flags);   /* the database's `_func_29.conflict6` */

typedef ULONG __stdcall _func_3_conflict36(IDirect3DDevice3 *This);   /* the database's `_func_3.conflict36` */

typedef HRESULT __stdcall _func_30_conflict6(IDirect3DDevice3 *This, D3DPRIMITIVETYPE primitive_type, DWORD fvf, void *vertices, DWORD vertex_count, WORD *indices, DWORD index_count, DWORD flags);   /* the database's `_func_30.conflict6` */

typedef HRESULT __stdcall _func_31_conflict5(IDirect3DDevice3 *This, D3DCLIPSTATUS *clip_status);   /* the database's `_func_31.conflict5` */

typedef HRESULT __stdcall _func_32_conflict5(IDirect3DDevice3 *This, D3DCLIPSTATUS *clip_status);   /* the database's `_func_32.conflict5` */

typedef HRESULT __stdcall _func_33_conflict5(IDirect3DDevice3 *This, D3DPRIMITIVETYPE primitive_type, DWORD fvf, D3DDRAWPRIMITIVESTRIDEDDATA *strided_data, DWORD vertex_count, DWORD flags);   /* the database's `_func_33.conflict5` */

typedef HRESULT __stdcall _func_34_conflict4(IDirect3DDevice3 *This, D3DPRIMITIVETYPE primitive_type, DWORD fvf, D3DDRAWPRIMITIVESTRIDEDDATA *strided_data, DWORD vertex_count, WORD *indices, DWORD index_count, DWORD flags);   /* the database's `_func_34.conflict4` */

typedef HRESULT __stdcall _func_35_conflict4(IDirect3DDevice3 *This, D3DPRIMITIVETYPE primitive_type, IDirect3DVertexBuffer *vb, DWORD start_vertex, DWORD vertex_count, DWORD flags);   /* the database's `_func_35.conflict4` */

typedef HRESULT __stdcall _func_36_conflict4(IDirect3DDevice3 *This, D3DPRIMITIVETYPE primitive_type, IDirect3DVertexBuffer *vb, WORD *indices, DWORD index_count, DWORD flags);   /* the database's `_func_36.conflict4` */

typedef HRESULT __stdcall _func_37_conflict3(IDirect3DDevice3 *This, D3DVECTOR *centers, D3DVALUE *radii, DWORD sphere_count, DWORD flags, DWORD *ret);   /* the database's `_func_37.conflict3` */

typedef HRESULT __stdcall _func_38_conflict3(IDirect3DDevice3 *This, DWORD stage, IDirect3DTexture2 **texture);   /* the database's `_func_38.conflict3` */

typedef HRESULT __stdcall _func_39_conflict3(IDirect3DDevice3 *This, DWORD stage, IDirect3DTexture2 *texture);   /* the database's `_func_39.conflict3` */

typedef HRESULT __stdcall _func_4_conflict35(IDirect3DDevice3 *This, D3DDEVICEDESC *hal_desc, D3DDEVICEDESC *hel_desc);   /* the database's `_func_4.conflict35` */

typedef HRESULT __stdcall _func_40_conflict2(IDirect3DDevice3 *This, DWORD dwStage, D3DTEXTURESTAGESTATETYPE d3dTexStageStateType, LPDWORD lpdwState);   /* the database's `_func_40.conflict2` */

typedef HRESULT __stdcall _func_41_conflict1(IDirect3DDevice3 *This, DWORD dwStage, D3DTEXTURESTAGESTATETYPE d3dTexStageStateType, DWORD dwState);   /* the database's `_func_41.conflict1` */

typedef HRESULT __stdcall _func_42_conflict1(IDirect3DDevice3 *This, LPDWORD lpdwPasses);   /* the database's `_func_42.conflict1` */

typedef HRESULT __stdcall _func_5_conflict33(IDirect3DDevice3 *This, D3DSTATS *stats);   /* the database's `_func_5.conflict33` */

typedef HRESULT __stdcall _func_6_conflict29(IDirect3DDevice3 *This, IDirect3DViewport3 *viewport);   /* the database's `_func_6.conflict29` */

typedef HRESULT __stdcall _func_7_conflict25(IDirect3DDevice3 *This, IDirect3DViewport3 *viewport);   /* the database's `_func_7.conflict25` */

typedef HRESULT __stdcall _func_8_conflict23(IDirect3DDevice3 *This, IDirect3DViewport3 *ref, IDirect3DViewport3 **viewport, DWORD flags);   /* the database's `_func_8.conflict23` */

typedef HRESULT __stdcall _func_9_conflict21(IDirect3DDevice3 *This, LPD3DENUMPIXELFORMATSCALLBACK cb, void *ctx);   /* the database's `_func_9.conflict21` */

struct IDirect3DDevice3Vtbl {
    _func_1_conflict41 *QueryInterface;   /* 0x0 */
    _func_2_conflict50 *AddRef;   /* 0x4 */
    _func_3_conflict36 *Release;   /* 0x8 */
    _func_4_conflict35 *GetCaps;   /* 0xc */
    _func_5_conflict33 *GetStats;   /* 0x10 */
    _func_6_conflict29 *AddViewport;   /* 0x14 */
    _func_7_conflict25 *DeleteViewport;   /* 0x18 */
    _func_8_conflict23 *NextViewport;   /* 0x1c */
    _func_9_conflict21 *EnumTextureFormats;   /* 0x20 */
    _func_10_conflict17 *BeginScene;   /* 0x24 */
    _func_11_conflict16 *EndScene;   /* 0x28 */
    _func_12_conflict15 *GetDirect3D;   /* 0x2c */
    _func_13_conflict14 *SetCurrentViewport;   /* 0x30 */
    _func_14_conflict14 *GetCurrentViewport;   /* 0x34 */
    _func_15_conflict14 *SetRenderTarget;   /* 0x38 */
    _func_16_conflict14 *GetRenderTarget;   /* 0x3c */
    _func_17_conflict13 *Begin;   /* 0x40 */
    _func_18_conflict13 *BeginIndexed;   /* 0x44 */
    _func_19_conflict12 *Vertex;   /* 0x48 */
    _func_20_conflict12 *Index;   /* 0x4c */
    _func_21_conflict12 *End;   /* 0x50 */
    _func_22_conflict11 *GetRenderState;   /* 0x54 */
    _func_23_conflict10 *SetRenderState;   /* 0x58 */
    _func_24_conflict9 *GetLightState;   /* 0x5c */
    _func_25_conflict8 *SetLightState;   /* 0x60 */
    _func_26_conflict7 *SetTransform;   /* 0x64 */
    _func_27_conflict7 *GetTransform;   /* 0x68 */
    _func_28_conflict7 *MultiplyTransform;   /* 0x6c */
    _func_29_conflict6 *DrawPrimitive;   /* 0x70 */
    _func_30_conflict6 *DrawIndexedPrimitive;   /* 0x74 */
    _func_31_conflict5 *SetClipStatus;   /* 0x78 */
    _func_32_conflict5 *GetClipStatus;   /* 0x7c */
    _func_33_conflict5 *DrawPrimitiveStrided;   /* 0x80 */
    _func_34_conflict4 *DrawIndexedPrimitiveStrided;   /* 0x84 */
    _func_35_conflict4 *DrawPrimitiveVB;   /* 0x88 */
    _func_36_conflict4 *DrawIndexedPrimitiveVB;   /* 0x8c */
    _func_37_conflict3 *ComputeSphereVisibility;   /* 0x90 */
    _func_38_conflict3 *GetTexture;   /* 0x94 */
    _func_39_conflict3 *SetTexture;   /* 0x98 */
    _func_40_conflict2 *GetTextureStageState;   /* 0x9c */
    _func_41_conflict1 *SetTextureStageState;   /* 0xa0 */
    _func_42_conflict1 *ValidateDevice;   /* 0xa4 */
};
RS3D_CHECK_SIZE(IDirect3DDevice3Vtbl, 0xa8);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, QueryInterface, 0x0);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, AddRef, 0x4);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, Release, 0x8);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, GetCaps, 0xc);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, GetStats, 0x10);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, AddViewport, 0x14);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, DeleteViewport, 0x18);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, NextViewport, 0x1c);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, EnumTextureFormats, 0x20);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, BeginScene, 0x24);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, EndScene, 0x28);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, GetDirect3D, 0x2c);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, SetCurrentViewport, 0x30);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, GetCurrentViewport, 0x34);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, SetRenderTarget, 0x38);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, GetRenderTarget, 0x3c);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, Begin, 0x40);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, BeginIndexed, 0x44);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, Vertex, 0x48);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, Index, 0x4c);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, End, 0x50);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, GetRenderState, 0x54);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, SetRenderState, 0x58);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, GetLightState, 0x5c);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, SetLightState, 0x60);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, SetTransform, 0x64);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, GetTransform, 0x68);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, MultiplyTransform, 0x6c);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, DrawPrimitive, 0x70);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, DrawIndexedPrimitive, 0x74);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, SetClipStatus, 0x78);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, GetClipStatus, 0x7c);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, DrawPrimitiveStrided, 0x80);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, DrawIndexedPrimitiveStrided, 0x84);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, DrawPrimitiveVB, 0x88);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, DrawIndexedPrimitiveVB, 0x8c);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, ComputeSphereVisibility, 0x90);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, GetTexture, 0x94);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, SetTexture, 0x98);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, GetTextureStageState, 0x9c);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, SetTextureStageState, 0xa0);
RS3D_CHECK_OFFSET(IDirect3DDevice3Vtbl, ValidateDevice, 0xa4);

typedef HRESULT __stdcall _func_1_conflict39(IDirect3DDevice *This, IID *riid, void **ppvObject);   /* the database's `_func_1.conflict39` */

typedef HRESULT __stdcall _func_10_conflict15(IDirect3DDevice *This, IDirect3DViewport *viewport);   /* the database's `_func_10.conflict15` */

typedef HRESULT __stdcall _func_11_conflict14(IDirect3DDevice *This, IDirect3DViewport *viewport);   /* the database's `_func_11.conflict14` */

typedef HRESULT __stdcall _func_12_conflict13(IDirect3DDevice *This, IDirect3DViewport *ref, IDirect3DViewport **viewport, DWORD flags);   /* the database's `_func_12.conflict13` */

typedef HRESULT __stdcall _func_13_conflict12(IDirect3DDevice *This, IDirect3DExecuteBuffer *buffer, IDirect3DViewport *viewport, DWORD flags, D3DRECT *rect);   /* the database's `_func_13.conflict12` */

typedef HRESULT __stdcall _func_14_conflict12(IDirect3DDevice *This, DWORD *count, D3DPICKRECORD *records);   /* the database's `_func_14.conflict12` */

typedef HRESULT __stdcall _func_15_conflict12(IDirect3DDevice *This, LPD3DENUMTEXTUREFORMATSCALLBACK cb, void *ctx);   /* the database's `_func_15.conflict12` */

typedef HRESULT __stdcall _func_16_conflict12(IDirect3DDevice *This, D3DMATRIXHANDLE *matrix);   /* the database's `_func_16.conflict12` */

typedef HRESULT __stdcall _func_17_conflict11(IDirect3DDevice *This, D3DMATRIXHANDLE handle, D3DMATRIX *matrix);   /* the database's `_func_17.conflict11` */

typedef HRESULT __stdcall _func_18_conflict11(IDirect3DDevice *This, D3DMATRIXHANDLE handle, D3DMATRIX *matrix);   /* the database's `_func_18.conflict11` */

typedef HRESULT __stdcall _func_19_conflict10(IDirect3DDevice *This, D3DMATRIXHANDLE D3DMatHandle);   /* the database's `_func_19.conflict10` */

typedef ULONG __stdcall _func_2_conflict48(IDirect3DDevice *This);   /* the database's `_func_2.conflict48` */

typedef HRESULT __stdcall _func_20_conflict10(IDirect3DDevice *This);   /* the database's `_func_20.conflict10` */

typedef HRESULT __stdcall _func_21_conflict10(IDirect3DDevice *This);   /* the database's `_func_21.conflict10` */

typedef HRESULT __stdcall _func_22_conflict9(IDirect3DDevice *This, IDirect3D **d3d);   /* the database's `_func_22.conflict9` */

typedef ULONG __stdcall _func_3_conflict34(IDirect3DDevice *This);   /* the database's `_func_3.conflict34` */

typedef HRESULT __stdcall _func_4_conflict33(IDirect3DDevice *This, IDirect3D *d3d, GUID *guid, D3DDEVICEDESC *desc);   /* the database's `_func_4.conflict33` */

typedef HRESULT __stdcall _func_5_conflict31(IDirect3DDevice *This, D3DDEVICEDESC *hal_desc, D3DDEVICEDESC *hel_desc);   /* the database's `_func_5.conflict31` */

typedef HRESULT __stdcall _func_6_conflict27(IDirect3DDevice *This, IDirect3DTexture *tex1, IDirect3DTexture *tex2);   /* the database's `_func_6.conflict27` */

typedef HRESULT __stdcall _func_7_conflict23(IDirect3DDevice *This, D3DEXECUTEBUFFERDESC *desc, IDirect3DExecuteBuffer **buffer, IUnknown *outer);   /* the database's `_func_7.conflict23` */

typedef HRESULT __stdcall _func_8_conflict21(IDirect3DDevice *This, D3DSTATS *stats);   /* the database's `_func_8.conflict21` */

typedef HRESULT __stdcall _func_9_conflict19(IDirect3DDevice *This, IDirect3DExecuteBuffer *buffer, IDirect3DViewport *viewport, DWORD flags);   /* the database's `_func_9.conflict19` */

struct IDirect3DDeviceVtbl {
    _func_1_conflict39 *QueryInterface;   /* 0x0 */
    _func_2_conflict48 *AddRef;   /* 0x4 */
    _func_3_conflict34 *Release;   /* 0x8 */
    _func_4_conflict33 *Initialize;   /* 0xc */
    _func_5_conflict31 *GetCaps;   /* 0x10 */
    _func_6_conflict27 *SwapTextureHandles;   /* 0x14 */
    _func_7_conflict23 *CreateExecuteBuffer;   /* 0x18 */
    _func_8_conflict21 *GetStats;   /* 0x1c */
    _func_9_conflict19 *Execute;   /* 0x20 */
    _func_10_conflict15 *AddViewport;   /* 0x24 */
    _func_11_conflict14 *DeleteViewport;   /* 0x28 */
    _func_12_conflict13 *NextViewport;   /* 0x2c */
    _func_13_conflict12 *Pick;   /* 0x30 */
    _func_14_conflict12 *GetPickRecords;   /* 0x34 */
    _func_15_conflict12 *EnumTextureFormats;   /* 0x38 */
    _func_16_conflict12 *CreateMatrix;   /* 0x3c */
    _func_17_conflict11 *SetMatrix;   /* 0x40 */
    _func_18_conflict11 *GetMatrix;   /* 0x44 */
    _func_19_conflict10 *DeleteMatrix;   /* 0x48 */
    _func_20_conflict10 *BeginScene;   /* 0x4c */
    _func_21_conflict10 *EndScene;   /* 0x50 */
    _func_22_conflict9 *GetDirect3D;   /* 0x54 */
};
RS3D_CHECK_SIZE(IDirect3DDeviceVtbl, 0x58);
RS3D_CHECK_OFFSET(IDirect3DDeviceVtbl, QueryInterface, 0x0);
RS3D_CHECK_OFFSET(IDirect3DDeviceVtbl, AddRef, 0x4);
RS3D_CHECK_OFFSET(IDirect3DDeviceVtbl, Release, 0x8);
RS3D_CHECK_OFFSET(IDirect3DDeviceVtbl, Initialize, 0xc);
RS3D_CHECK_OFFSET(IDirect3DDeviceVtbl, GetCaps, 0x10);
RS3D_CHECK_OFFSET(IDirect3DDeviceVtbl, SwapTextureHandles, 0x14);
RS3D_CHECK_OFFSET(IDirect3DDeviceVtbl, CreateExecuteBuffer, 0x18);
RS3D_CHECK_OFFSET(IDirect3DDeviceVtbl, GetStats, 0x1c);
RS3D_CHECK_OFFSET(IDirect3DDeviceVtbl, Execute, 0x20);
RS3D_CHECK_OFFSET(IDirect3DDeviceVtbl, AddViewport, 0x24);
RS3D_CHECK_OFFSET(IDirect3DDeviceVtbl, DeleteViewport, 0x28);
RS3D_CHECK_OFFSET(IDirect3DDeviceVtbl, NextViewport, 0x2c);
RS3D_CHECK_OFFSET(IDirect3DDeviceVtbl, Pick, 0x30);
RS3D_CHECK_OFFSET(IDirect3DDeviceVtbl, GetPickRecords, 0x34);
RS3D_CHECK_OFFSET(IDirect3DDeviceVtbl, EnumTextureFormats, 0x38);
RS3D_CHECK_OFFSET(IDirect3DDeviceVtbl, CreateMatrix, 0x3c);
RS3D_CHECK_OFFSET(IDirect3DDeviceVtbl, SetMatrix, 0x40);
RS3D_CHECK_OFFSET(IDirect3DDeviceVtbl, GetMatrix, 0x44);
RS3D_CHECK_OFFSET(IDirect3DDeviceVtbl, DeleteMatrix, 0x48);
RS3D_CHECK_OFFSET(IDirect3DDeviceVtbl, BeginScene, 0x4c);
RS3D_CHECK_OFFSET(IDirect3DDeviceVtbl, EndScene, 0x50);
RS3D_CHECK_OFFSET(IDirect3DDeviceVtbl, GetDirect3D, 0x54);

struct IDirect3DExecuteBuffer {
    IDirect3DExecuteBufferVtbl *lpVtbl;   /* 0x0 */
};
RS3D_CHECK_SIZE(IDirect3DExecuteBuffer, 0x4);
RS3D_CHECK_OFFSET(IDirect3DExecuteBuffer, lpVtbl, 0x0);

typedef HRESULT __stdcall _func_1_conflict38(IDirect3DExecuteBuffer *This, IID *riid, void **ppvObject);   /* the database's `_func_1.conflict38` */

typedef HRESULT __stdcall _func_10_conflict14(IDirect3DExecuteBuffer *This, DWORD dwDummy);   /* the database's `_func_10.conflict14` */

typedef ULONG __stdcall _func_2_conflict47(IDirect3DExecuteBuffer *This);   /* the database's `_func_2.conflict47` */

typedef ULONG __stdcall _func_3_conflict33(IDirect3DExecuteBuffer *This);   /* the database's `_func_3.conflict33` */

typedef HRESULT __stdcall _func_4_conflict32(IDirect3DExecuteBuffer *This, IDirect3DDevice *device, D3DEXECUTEBUFFERDESC *desc);   /* the database's `_func_4.conflict32` */

typedef HRESULT __stdcall _func_5_conflict30(IDirect3DExecuteBuffer *This, D3DEXECUTEBUFFERDESC *desc);   /* the database's `_func_5.conflict30` */

typedef HRESULT __stdcall _func_6_conflict26(IDirect3DExecuteBuffer *This);   /* the database's `_func_6.conflict26` */

typedef HRESULT __stdcall _func_7_conflict22(IDirect3DExecuteBuffer *This, D3DEXECUTEDATA *data);   /* the database's `_func_7.conflict22` */

typedef HRESULT __stdcall _func_8_conflict20(IDirect3DExecuteBuffer *This, D3DEXECUTEDATA *data);   /* the database's `_func_8.conflict20` */

typedef HRESULT __stdcall LPD3DVALIDATECALLBACK_func(void *ctx, DWORD offset);   /* the database's `LPD3DVALIDATECALLBACK` */

typedef LPD3DVALIDATECALLBACK_func *LPD3DVALIDATECALLBACK;

typedef HRESULT __stdcall _func_9_conflict18(IDirect3DExecuteBuffer *This, DWORD *offset, LPD3DVALIDATECALLBACK cb, void *ctx, DWORD reserved);   /* the database's `_func_9.conflict18` */

struct IDirect3DExecuteBufferVtbl {
    _func_1_conflict38 *QueryInterface;   /* 0x0 */
    _func_2_conflict47 *AddRef;   /* 0x4 */
    _func_3_conflict33 *Release;   /* 0x8 */
    _func_4_conflict32 *Initialize;   /* 0xc */
    _func_5_conflict30 *Lock;   /* 0x10 */
    _func_6_conflict26 *Unlock;   /* 0x14 */
    _func_7_conflict22 *SetExecuteData;   /* 0x18 */
    _func_8_conflict20 *GetExecuteData;   /* 0x1c */
    _func_9_conflict18 *Validate;   /* 0x20 */
    _func_10_conflict14 *Optimize;   /* 0x24 */
};
RS3D_CHECK_SIZE(IDirect3DExecuteBufferVtbl, 0x28);
RS3D_CHECK_OFFSET(IDirect3DExecuteBufferVtbl, QueryInterface, 0x0);
RS3D_CHECK_OFFSET(IDirect3DExecuteBufferVtbl, AddRef, 0x4);
RS3D_CHECK_OFFSET(IDirect3DExecuteBufferVtbl, Release, 0x8);
RS3D_CHECK_OFFSET(IDirect3DExecuteBufferVtbl, Initialize, 0xc);
RS3D_CHECK_OFFSET(IDirect3DExecuteBufferVtbl, Lock, 0x10);
RS3D_CHECK_OFFSET(IDirect3DExecuteBufferVtbl, Unlock, 0x14);
RS3D_CHECK_OFFSET(IDirect3DExecuteBufferVtbl, SetExecuteData, 0x18);
RS3D_CHECK_OFFSET(IDirect3DExecuteBufferVtbl, GetExecuteData, 0x1c);
RS3D_CHECK_OFFSET(IDirect3DExecuteBufferVtbl, Validate, 0x20);
RS3D_CHECK_OFFSET(IDirect3DExecuteBufferVtbl, Optimize, 0x24);

struct IDirect3DLight {
    IDirect3DLightVtbl *lpVtbl;   /* 0x0 */
};
RS3D_CHECK_SIZE(IDirect3DLight, 0x4);
RS3D_CHECK_OFFSET(IDirect3DLight, lpVtbl, 0x0);

typedef HRESULT __stdcall _func_1_conflict29(IDirect3DLight *This, IID *riid, void **ppvObject);   /* the database's `_func_1.conflict29` */

typedef ULONG __stdcall _func_2_conflict38(IDirect3DLight *This);   /* the database's `_func_2.conflict38` */

typedef ULONG __stdcall _func_3_conflict24(IDirect3DLight *This);   /* the database's `_func_3.conflict24` */

typedef HRESULT __stdcall _func_4_conflict23(IDirect3DLight *This, IDirect3D *d3d);   /* the database's `_func_4.conflict23` */

typedef HRESULT __stdcall _func_5_conflict21(IDirect3DLight *This, D3DLIGHT *data);   /* the database's `_func_5.conflict21` */

typedef HRESULT __stdcall _func_6_conflict17(IDirect3DLight *This, D3DLIGHT *data);   /* the database's `_func_6.conflict17` */

struct IDirect3DLightVtbl {
    _func_1_conflict29 *QueryInterface;   /* 0x0 */
    _func_2_conflict38 *AddRef;   /* 0x4 */
    _func_3_conflict24 *Release;   /* 0x8 */
    _func_4_conflict23 *Initialize;   /* 0xc */
    _func_5_conflict21 *SetLight;   /* 0x10 */
    _func_6_conflict17 *GetLight;   /* 0x14 */
};
RS3D_CHECK_SIZE(IDirect3DLightVtbl, 0x18);
RS3D_CHECK_OFFSET(IDirect3DLightVtbl, QueryInterface, 0x0);
RS3D_CHECK_OFFSET(IDirect3DLightVtbl, AddRef, 0x4);
RS3D_CHECK_OFFSET(IDirect3DLightVtbl, Release, 0x8);
RS3D_CHECK_OFFSET(IDirect3DLightVtbl, Initialize, 0xc);
RS3D_CHECK_OFFSET(IDirect3DLightVtbl, SetLight, 0x10);
RS3D_CHECK_OFFSET(IDirect3DLightVtbl, GetLight, 0x14);

struct IDirect3DMaterial {
    IDirect3DMaterialVtbl *lpVtbl;   /* 0x0 */
};
RS3D_CHECK_SIZE(IDirect3DMaterial, 0x4);
RS3D_CHECK_OFFSET(IDirect3DMaterial, lpVtbl, 0x0);

struct IDirect3DMaterial2 {
    IDirect3DMaterial2Vtbl *lpVtbl;   /* 0x0 */
};
RS3D_CHECK_SIZE(IDirect3DMaterial2, 0x4);
RS3D_CHECK_OFFSET(IDirect3DMaterial2, lpVtbl, 0x0);

typedef HRESULT __stdcall _func_1_conflict31(IDirect3DMaterial2 *This, IID *riid, void **ppvObject);   /* the database's `_func_1.conflict31` */

typedef ULONG __stdcall _func_2_conflict40(IDirect3DMaterial2 *This);   /* the database's `_func_2.conflict40` */

typedef ULONG __stdcall _func_3_conflict26(IDirect3DMaterial2 *This);   /* the database's `_func_3.conflict26` */

typedef HRESULT __stdcall _func_4_conflict25(IDirect3DMaterial2 *This, D3DMATERIAL *data);   /* the database's `_func_4.conflict25` */

typedef HRESULT __stdcall _func_5_conflict23(IDirect3DMaterial2 *This, D3DMATERIAL *data);   /* the database's `_func_5.conflict23` */

typedef HRESULT __stdcall _func_6_conflict19(IDirect3DMaterial2 *This, IDirect3DDevice2 *device, D3DMATERIALHANDLE *handle);   /* the database's `_func_6.conflict19` */

struct IDirect3DMaterial2Vtbl {
    _func_1_conflict31 *QueryInterface;   /* 0x0 */
    _func_2_conflict40 *AddRef;   /* 0x4 */
    _func_3_conflict26 *Release;   /* 0x8 */
    _func_4_conflict25 *SetMaterial;   /* 0xc */
    _func_5_conflict23 *GetMaterial;   /* 0x10 */
    _func_6_conflict19 *GetHandle;   /* 0x14 */
};
RS3D_CHECK_SIZE(IDirect3DMaterial2Vtbl, 0x18);
RS3D_CHECK_OFFSET(IDirect3DMaterial2Vtbl, QueryInterface, 0x0);
RS3D_CHECK_OFFSET(IDirect3DMaterial2Vtbl, AddRef, 0x4);
RS3D_CHECK_OFFSET(IDirect3DMaterial2Vtbl, Release, 0x8);
RS3D_CHECK_OFFSET(IDirect3DMaterial2Vtbl, SetMaterial, 0xc);
RS3D_CHECK_OFFSET(IDirect3DMaterial2Vtbl, GetMaterial, 0x10);
RS3D_CHECK_OFFSET(IDirect3DMaterial2Vtbl, GetHandle, 0x14);

struct IDirect3DMaterial3 {
    IDirect3DMaterial3Vtbl *lpVtbl;   /* 0x0 */
};
RS3D_CHECK_SIZE(IDirect3DMaterial3, 0x4);
RS3D_CHECK_OFFSET(IDirect3DMaterial3, lpVtbl, 0x0);

typedef HRESULT __stdcall _func_1_conflict32(IDirect3DMaterial3 *This, IID *riid, void **ppvObject);   /* the database's `_func_1.conflict32` */

typedef ULONG __stdcall _func_2_conflict41(IDirect3DMaterial3 *This);   /* the database's `_func_2.conflict41` */

typedef ULONG __stdcall _func_3_conflict27(IDirect3DMaterial3 *This);   /* the database's `_func_3.conflict27` */

typedef HRESULT __stdcall _func_4_conflict26(IDirect3DMaterial3 *This, D3DMATERIAL *data);   /* the database's `_func_4.conflict26` */

typedef HRESULT __stdcall _func_5_conflict24(IDirect3DMaterial3 *This, D3DMATERIAL *data);   /* the database's `_func_5.conflict24` */

typedef HRESULT __stdcall _func_6_conflict20(IDirect3DMaterial3 *This, IDirect3DDevice3 *device, D3DMATERIALHANDLE *handle);   /* the database's `_func_6.conflict20` */

struct IDirect3DMaterial3Vtbl {
    _func_1_conflict32 *QueryInterface;   /* 0x0 */
    _func_2_conflict41 *AddRef;   /* 0x4 */
    _func_3_conflict27 *Release;   /* 0x8 */
    _func_4_conflict26 *SetMaterial;   /* 0xc */
    _func_5_conflict24 *GetMaterial;   /* 0x10 */
    _func_6_conflict20 *GetHandle;   /* 0x14 */
};
RS3D_CHECK_SIZE(IDirect3DMaterial3Vtbl, 0x18);
RS3D_CHECK_OFFSET(IDirect3DMaterial3Vtbl, QueryInterface, 0x0);
RS3D_CHECK_OFFSET(IDirect3DMaterial3Vtbl, AddRef, 0x4);
RS3D_CHECK_OFFSET(IDirect3DMaterial3Vtbl, Release, 0x8);
RS3D_CHECK_OFFSET(IDirect3DMaterial3Vtbl, SetMaterial, 0xc);
RS3D_CHECK_OFFSET(IDirect3DMaterial3Vtbl, GetMaterial, 0x10);
RS3D_CHECK_OFFSET(IDirect3DMaterial3Vtbl, GetHandle, 0x14);

typedef HRESULT __stdcall _func_1_conflict30(IDirect3DMaterial *This, IID *riid, void **ppvObject);   /* the database's `_func_1.conflict30` */

typedef ULONG __stdcall _func_2_conflict39(IDirect3DMaterial *This);   /* the database's `_func_2.conflict39` */

typedef ULONG __stdcall _func_3_conflict25(IDirect3DMaterial *This);   /* the database's `_func_3.conflict25` */

typedef HRESULT __stdcall _func_4_conflict24(IDirect3DMaterial *This, IDirect3D *d3d);   /* the database's `_func_4.conflict24` */

typedef HRESULT __stdcall _func_5_conflict22(IDirect3DMaterial *This, D3DMATERIAL *data);   /* the database's `_func_5.conflict22` */

typedef HRESULT __stdcall _func_6_conflict18(IDirect3DMaterial *This, D3DMATERIAL *data);   /* the database's `_func_6.conflict18` */

typedef HRESULT __stdcall _func_7_conflict17(IDirect3DMaterial *This, IDirect3DDevice *device, D3DMATERIALHANDLE *handle);   /* the database's `_func_7.conflict17` */

typedef HRESULT __stdcall _func_8_conflict15(IDirect3DMaterial *This);   /* the database's `_func_8.conflict15` */

typedef HRESULT __stdcall _func_9_conflict14(IDirect3DMaterial *This);   /* the database's `_func_9.conflict14` */

struct IDirect3DMaterialVtbl {
    _func_1_conflict30 *QueryInterface;   /* 0x0 */
    _func_2_conflict39 *AddRef;   /* 0x4 */
    _func_3_conflict25 *Release;   /* 0x8 */
    _func_4_conflict24 *Initialize;   /* 0xc */
    _func_5_conflict22 *SetMaterial;   /* 0x10 */
    _func_6_conflict18 *GetMaterial;   /* 0x14 */
    _func_7_conflict17 *GetHandle;   /* 0x18 */
    _func_8_conflict15 *Reserve;   /* 0x1c */
    _func_9_conflict14 *Unreserve;   /* 0x20 */
};
RS3D_CHECK_SIZE(IDirect3DMaterialVtbl, 0x24);
RS3D_CHECK_OFFSET(IDirect3DMaterialVtbl, QueryInterface, 0x0);
RS3D_CHECK_OFFSET(IDirect3DMaterialVtbl, AddRef, 0x4);
RS3D_CHECK_OFFSET(IDirect3DMaterialVtbl, Release, 0x8);
RS3D_CHECK_OFFSET(IDirect3DMaterialVtbl, Initialize, 0xc);
RS3D_CHECK_OFFSET(IDirect3DMaterialVtbl, SetMaterial, 0x10);
RS3D_CHECK_OFFSET(IDirect3DMaterialVtbl, GetMaterial, 0x14);
RS3D_CHECK_OFFSET(IDirect3DMaterialVtbl, GetHandle, 0x18);
RS3D_CHECK_OFFSET(IDirect3DMaterialVtbl, Reserve, 0x1c);
RS3D_CHECK_OFFSET(IDirect3DMaterialVtbl, Unreserve, 0x20);

struct IDirect3DTexture {
    IDirect3DTextureVtbl *lpVtbl;   /* 0x0 */
};
RS3D_CHECK_SIZE(IDirect3DTexture, 0x4);
RS3D_CHECK_OFFSET(IDirect3DTexture, lpVtbl, 0x0);

struct IDirect3DTexture2 {
    IDirect3DTexture2Vtbl *lpVtbl;   /* 0x0 */
};
RS3D_CHECK_SIZE(IDirect3DTexture2, 0x4);
RS3D_CHECK_OFFSET(IDirect3DTexture2, lpVtbl, 0x0);

typedef HRESULT __stdcall _func_1_conflict34(IDirect3DTexture2 *This, IID *riid, void **ppvObject);   /* the database's `_func_1.conflict34` */

typedef ULONG __stdcall _func_2_conflict43(IDirect3DTexture2 *This);   /* the database's `_func_2.conflict43` */

typedef ULONG __stdcall _func_3_conflict29(IDirect3DTexture2 *This);   /* the database's `_func_3.conflict29` */

typedef HRESULT __stdcall _func_4_conflict28(IDirect3DTexture2 *This, IDirect3DDevice2 *device, D3DTEXTUREHANDLE *handle);   /* the database's `_func_4.conflict28` */

typedef HRESULT __stdcall _func_5_conflict26(IDirect3DTexture2 *This, DWORD dwStart, DWORD dwCount);   /* the database's `_func_5.conflict26` */

typedef HRESULT __stdcall _func_6_conflict22(IDirect3DTexture2 *This, IDirect3DTexture2 *texture);   /* the database's `_func_6.conflict22` */

struct IDirect3DTexture2Vtbl {
    _func_1_conflict34 *QueryInterface;   /* 0x0 */
    _func_2_conflict43 *AddRef;   /* 0x4 */
    _func_3_conflict29 *Release;   /* 0x8 */
    _func_4_conflict28 *GetHandle;   /* 0xc */
    _func_5_conflict26 *PaletteChanged;   /* 0x10 */
    _func_6_conflict22 *Load;   /* 0x14 */
};
RS3D_CHECK_SIZE(IDirect3DTexture2Vtbl, 0x18);
RS3D_CHECK_OFFSET(IDirect3DTexture2Vtbl, QueryInterface, 0x0);
RS3D_CHECK_OFFSET(IDirect3DTexture2Vtbl, AddRef, 0x4);
RS3D_CHECK_OFFSET(IDirect3DTexture2Vtbl, Release, 0x8);
RS3D_CHECK_OFFSET(IDirect3DTexture2Vtbl, GetHandle, 0xc);
RS3D_CHECK_OFFSET(IDirect3DTexture2Vtbl, PaletteChanged, 0x10);
RS3D_CHECK_OFFSET(IDirect3DTexture2Vtbl, Load, 0x14);

typedef HRESULT __stdcall _func_1_conflict33(IDirect3DTexture *This, IID *riid, void **ppvObject);   /* the database's `_func_1.conflict33` */

typedef ULONG __stdcall _func_2_conflict42(IDirect3DTexture *This);   /* the database's `_func_2.conflict42` */

typedef ULONG __stdcall _func_3_conflict28(IDirect3DTexture *This);   /* the database's `_func_3.conflict28` */

typedef HRESULT __stdcall _func_4_conflict27(IDirect3DTexture *This, IDirect3DDevice *device, IDirectDrawSurface *surface);   /* the database's `_func_4.conflict27` */

typedef HRESULT __stdcall _func_5_conflict25(IDirect3DTexture *This, IDirect3DDevice *device, D3DTEXTUREHANDLE *handle);   /* the database's `_func_5.conflict25` */

typedef HRESULT __stdcall _func_6_conflict21(IDirect3DTexture *This, DWORD dwStart, DWORD dwCount);   /* the database's `_func_6.conflict21` */

typedef HRESULT __stdcall _func_7_conflict18(IDirect3DTexture *This, IDirect3DTexture *texture);   /* the database's `_func_7.conflict18` */

typedef HRESULT __stdcall _func_8_conflict16(IDirect3DTexture *This);   /* the database's `_func_8.conflict16` */

struct IDirect3DTextureVtbl {
    _func_1_conflict33 *QueryInterface;   /* 0x0 */
    _func_2_conflict42 *AddRef;   /* 0x4 */
    _func_3_conflict28 *Release;   /* 0x8 */
    _func_4_conflict27 *Initialize;   /* 0xc */
    _func_5_conflict25 *GetHandle;   /* 0x10 */
    _func_6_conflict21 *PaletteChanged;   /* 0x14 */
    _func_7_conflict18 *Load;   /* 0x18 */
    _func_8_conflict16 *Unload;   /* 0x1c */
};
RS3D_CHECK_SIZE(IDirect3DTextureVtbl, 0x20);
RS3D_CHECK_OFFSET(IDirect3DTextureVtbl, QueryInterface, 0x0);
RS3D_CHECK_OFFSET(IDirect3DTextureVtbl, AddRef, 0x4);
RS3D_CHECK_OFFSET(IDirect3DTextureVtbl, Release, 0x8);
RS3D_CHECK_OFFSET(IDirect3DTextureVtbl, Initialize, 0xc);
RS3D_CHECK_OFFSET(IDirect3DTextureVtbl, GetHandle, 0x10);
RS3D_CHECK_OFFSET(IDirect3DTextureVtbl, PaletteChanged, 0x14);
RS3D_CHECK_OFFSET(IDirect3DTextureVtbl, Load, 0x18);
RS3D_CHECK_OFFSET(IDirect3DTextureVtbl, Unload, 0x1c);

struct IDirect3DVertexBuffer {
    IDirect3DVertexBufferVtbl *lpVtbl;   /* 0x0 */
};
RS3D_CHECK_SIZE(IDirect3DVertexBuffer, 0x4);
RS3D_CHECK_OFFSET(IDirect3DVertexBuffer, lpVtbl, 0x0);

typedef HRESULT __stdcall _func_1_conflict43(IDirect3DVertexBuffer *This, IID *riid, void **ppvObject);   /* the database's `_func_1.conflict43` */

typedef ULONG __stdcall _func_2_conflict52(IDirect3DVertexBuffer *This);   /* the database's `_func_2.conflict52` */

typedef ULONG __stdcall _func_3_conflict38(IDirect3DVertexBuffer *This);   /* the database's `_func_3.conflict38` */

typedef HRESULT __stdcall _func_4_conflict37(IDirect3DVertexBuffer *This, DWORD flags, void **data, DWORD *data_size);   /* the database's `_func_4.conflict37` */

typedef HRESULT __stdcall _func_5_conflict35(IDirect3DVertexBuffer *This);   /* the database's `_func_5.conflict35` */

typedef HRESULT __stdcall _func_6_conflict31(IDirect3DVertexBuffer *This, DWORD vertex_op, DWORD dst_idx, DWORD count, IDirect3DVertexBuffer *src_buffer, DWORD src_idx, IDirect3DDevice3 *device, DWORD flags);   /* the database's `_func_6.conflict31` */

typedef HRESULT __stdcall _func_7_conflict27(IDirect3DVertexBuffer *This, D3DVERTEXBUFFERDESC *desc);   /* the database's `_func_7.conflict27` */

typedef HRESULT __stdcall _func_8_conflict25(IDirect3DVertexBuffer *This, IDirect3DDevice3 *device, DWORD flags);   /* the database's `_func_8.conflict25` */

struct IDirect3DVertexBufferVtbl {
    _func_1_conflict43 *QueryInterface;   /* 0x0 */
    _func_2_conflict52 *AddRef;   /* 0x4 */
    _func_3_conflict38 *Release;   /* 0x8 */
    _func_4_conflict37 *Lock;   /* 0xc */
    _func_5_conflict35 *Unlock;   /* 0x10 */
    _func_6_conflict31 *ProcessVertices;   /* 0x14 */
    _func_7_conflict27 *GetVertexBufferDesc;   /* 0x18 */
    _func_8_conflict25 *Optimize;   /* 0x1c */
};
RS3D_CHECK_SIZE(IDirect3DVertexBufferVtbl, 0x20);
RS3D_CHECK_OFFSET(IDirect3DVertexBufferVtbl, QueryInterface, 0x0);
RS3D_CHECK_OFFSET(IDirect3DVertexBufferVtbl, AddRef, 0x4);
RS3D_CHECK_OFFSET(IDirect3DVertexBufferVtbl, Release, 0x8);
RS3D_CHECK_OFFSET(IDirect3DVertexBufferVtbl, Lock, 0xc);
RS3D_CHECK_OFFSET(IDirect3DVertexBufferVtbl, Unlock, 0x10);
RS3D_CHECK_OFFSET(IDirect3DVertexBufferVtbl, ProcessVertices, 0x14);
RS3D_CHECK_OFFSET(IDirect3DVertexBufferVtbl, GetVertexBufferDesc, 0x18);
RS3D_CHECK_OFFSET(IDirect3DVertexBufferVtbl, Optimize, 0x1c);

struct IDirect3DViewport {
    IDirect3DViewportVtbl *lpVtbl;   /* 0x0 */
};
RS3D_CHECK_SIZE(IDirect3DViewport, 0x4);
RS3D_CHECK_OFFSET(IDirect3DViewport, lpVtbl, 0x0);

struct IDirect3DViewport2 {
    IDirect3DViewport2Vtbl *lpVtbl;   /* 0x0 */
};
RS3D_CHECK_SIZE(IDirect3DViewport2, 0x4);
RS3D_CHECK_OFFSET(IDirect3DViewport2, lpVtbl, 0x0);

typedef HRESULT __stdcall _func_1_conflict36(IDirect3DViewport2 *This, IID *riid, void **ppvObject);   /* the database's `_func_1.conflict36` */

typedef int WINBOOL;

typedef HRESULT __stdcall _func_10_conflict12(IDirect3DViewport2 *This, D3DMATERIALHANDLE *material, WINBOOL *valid);   /* the database's `_func_10.conflict12` */

typedef HRESULT __stdcall _func_11_conflict12(IDirect3DViewport2 *This, IDirectDrawSurface *surface);   /* the database's `_func_11.conflict12` */

typedef HRESULT __stdcall _func_12_conflict11(IDirect3DViewport2 *This, IDirectDrawSurface **surface, WINBOOL *valid);   /* the database's `_func_12.conflict11` */

typedef HRESULT __stdcall _func_13_conflict10(IDirect3DViewport2 *This, DWORD count, D3DRECT *rects, DWORD flags);   /* the database's `_func_13.conflict10` */

typedef HRESULT __stdcall _func_14_conflict10(IDirect3DViewport2 *This, IDirect3DLight *light);   /* the database's `_func_14.conflict10` */

typedef HRESULT __stdcall _func_15_conflict10(IDirect3DViewport2 *This, IDirect3DLight *light);   /* the database's `_func_15.conflict10` */

typedef HRESULT __stdcall _func_16_conflict10(IDirect3DViewport2 *This, IDirect3DLight *ref, IDirect3DLight **light, DWORD flags);   /* the database's `_func_16.conflict10` */

typedef HRESULT __stdcall _func_17_conflict9(IDirect3DViewport2 *This, D3DVIEWPORT2 *data);   /* the database's `_func_17.conflict9` */

typedef HRESULT __stdcall _func_18_conflict9(IDirect3DViewport2 *This, D3DVIEWPORT2 *data);   /* the database's `_func_18.conflict9` */

typedef ULONG __stdcall _func_2_conflict45(IDirect3DViewport2 *This);   /* the database's `_func_2.conflict45` */

typedef ULONG __stdcall _func_3_conflict31(IDirect3DViewport2 *This);   /* the database's `_func_3.conflict31` */

typedef HRESULT __stdcall _func_4_conflict30(IDirect3DViewport2 *This, IDirect3D *d3d);   /* the database's `_func_4.conflict30` */

typedef HRESULT __stdcall _func_5_conflict28(IDirect3DViewport2 *This, D3DVIEWPORT *data);   /* the database's `_func_5.conflict28` */

typedef HRESULT __stdcall _func_6_conflict24(IDirect3DViewport2 *This, D3DVIEWPORT *data);   /* the database's `_func_6.conflict24` */

typedef HRESULT __stdcall _func_7_conflict20(IDirect3DViewport2 *This, DWORD vertex_count, D3DTRANSFORMDATA *data, DWORD flags, DWORD *offscreen);   /* the database's `_func_7.conflict20` */

typedef HRESULT __stdcall _func_8_conflict18(IDirect3DViewport2 *This, DWORD element_count, D3DLIGHTDATA *data);   /* the database's `_func_8.conflict18` */

typedef HRESULT __stdcall _func_9_conflict16(IDirect3DViewport2 *This, D3DMATERIALHANDLE hMat);   /* the database's `_func_9.conflict16` */

struct IDirect3DViewport2Vtbl {
    _func_1_conflict36 *QueryInterface;   /* 0x0 */
    _func_2_conflict45 *AddRef;   /* 0x4 */
    _func_3_conflict31 *Release;   /* 0x8 */
    _func_4_conflict30 *Initialize;   /* 0xc */
    _func_5_conflict28 *GetViewport;   /* 0x10 */
    _func_6_conflict24 *SetViewport;   /* 0x14 */
    _func_7_conflict20 *TransformVertices;   /* 0x18 */
    _func_8_conflict18 *LightElements;   /* 0x1c */
    _func_9_conflict16 *SetBackground;   /* 0x20 */
    _func_10_conflict12 *GetBackground;   /* 0x24 */
    _func_11_conflict12 *SetBackgroundDepth;   /* 0x28 */
    _func_12_conflict11 *GetBackgroundDepth;   /* 0x2c */
    _func_13_conflict10 *Clear;   /* 0x30 */
    _func_14_conflict10 *AddLight;   /* 0x34 */
    _func_15_conflict10 *DeleteLight;   /* 0x38 */
    _func_16_conflict10 *NextLight;   /* 0x3c */
    _func_17_conflict9 *GetViewport2;   /* 0x40 */
    _func_18_conflict9 *SetViewport2;   /* 0x44 */
};
RS3D_CHECK_SIZE(IDirect3DViewport2Vtbl, 0x48);
RS3D_CHECK_OFFSET(IDirect3DViewport2Vtbl, QueryInterface, 0x0);
RS3D_CHECK_OFFSET(IDirect3DViewport2Vtbl, AddRef, 0x4);
RS3D_CHECK_OFFSET(IDirect3DViewport2Vtbl, Release, 0x8);
RS3D_CHECK_OFFSET(IDirect3DViewport2Vtbl, Initialize, 0xc);
RS3D_CHECK_OFFSET(IDirect3DViewport2Vtbl, GetViewport, 0x10);
RS3D_CHECK_OFFSET(IDirect3DViewport2Vtbl, SetViewport, 0x14);
RS3D_CHECK_OFFSET(IDirect3DViewport2Vtbl, TransformVertices, 0x18);
RS3D_CHECK_OFFSET(IDirect3DViewport2Vtbl, LightElements, 0x1c);
RS3D_CHECK_OFFSET(IDirect3DViewport2Vtbl, SetBackground, 0x20);
RS3D_CHECK_OFFSET(IDirect3DViewport2Vtbl, GetBackground, 0x24);
RS3D_CHECK_OFFSET(IDirect3DViewport2Vtbl, SetBackgroundDepth, 0x28);
RS3D_CHECK_OFFSET(IDirect3DViewport2Vtbl, GetBackgroundDepth, 0x2c);
RS3D_CHECK_OFFSET(IDirect3DViewport2Vtbl, Clear, 0x30);
RS3D_CHECK_OFFSET(IDirect3DViewport2Vtbl, AddLight, 0x34);
RS3D_CHECK_OFFSET(IDirect3DViewport2Vtbl, DeleteLight, 0x38);
RS3D_CHECK_OFFSET(IDirect3DViewport2Vtbl, NextLight, 0x3c);
RS3D_CHECK_OFFSET(IDirect3DViewport2Vtbl, GetViewport2, 0x40);
RS3D_CHECK_OFFSET(IDirect3DViewport2Vtbl, SetViewport2, 0x44);

struct IDirect3DViewport3 {
    IDirect3DViewport3Vtbl *lpVtbl;   /* 0x0 */
};
RS3D_CHECK_SIZE(IDirect3DViewport3, 0x4);
RS3D_CHECK_OFFSET(IDirect3DViewport3, lpVtbl, 0x0);

typedef HRESULT __stdcall _func_1_conflict37(IDirect3DViewport3 *This, IID *riid, void **ppvObject);   /* the database's `_func_1.conflict37` */

typedef HRESULT __stdcall _func_10_conflict13(IDirect3DViewport3 *This, D3DMATERIALHANDLE *material, WINBOOL *valid);   /* the database's `_func_10.conflict13` */

typedef HRESULT __stdcall _func_11_conflict13(IDirect3DViewport3 *This, IDirectDrawSurface *surface);   /* the database's `_func_11.conflict13` */

typedef HRESULT __stdcall _func_12_conflict12(IDirect3DViewport3 *This, IDirectDrawSurface **surface, WINBOOL *valid);   /* the database's `_func_12.conflict12` */

typedef HRESULT __stdcall _func_13_conflict11(IDirect3DViewport3 *This, DWORD count, D3DRECT *rects, DWORD flags);   /* the database's `_func_13.conflict11` */

typedef HRESULT __stdcall _func_14_conflict11(IDirect3DViewport3 *This, IDirect3DLight *light);   /* the database's `_func_14.conflict11` */

typedef HRESULT __stdcall _func_15_conflict11(IDirect3DViewport3 *This, IDirect3DLight *light);   /* the database's `_func_15.conflict11` */

typedef HRESULT __stdcall _func_16_conflict11(IDirect3DViewport3 *This, IDirect3DLight *ref, IDirect3DLight **light, DWORD flags);   /* the database's `_func_16.conflict11` */

typedef HRESULT __stdcall _func_17_conflict10(IDirect3DViewport3 *This, D3DVIEWPORT2 *data);   /* the database's `_func_17.conflict10` */

typedef HRESULT __stdcall _func_18_conflict10(IDirect3DViewport3 *This, D3DVIEWPORT2 *data);   /* the database's `_func_18.conflict10` */

typedef HRESULT __stdcall _func_19_conflict9(IDirect3DViewport3 *This, IDirectDrawSurface4 *surface);   /* the database's `_func_19.conflict9` */

typedef ULONG __stdcall _func_2_conflict46(IDirect3DViewport3 *This);   /* the database's `_func_2.conflict46` */

typedef HRESULT __stdcall _func_20_conflict9(IDirect3DViewport3 *This, IDirectDrawSurface4 **surface, WINBOOL *valid);   /* the database's `_func_20.conflict9` */

typedef HRESULT __stdcall _func_21_conflict9(IDirect3DViewport3 *This, DWORD count, D3DRECT *rects, DWORD flags, DWORD color, D3DVALUE z, DWORD stencil);   /* the database's `_func_21.conflict9` */

typedef ULONG __stdcall _func_3_conflict32(IDirect3DViewport3 *This);   /* the database's `_func_3.conflict32` */

typedef HRESULT __stdcall _func_4_conflict31(IDirect3DViewport3 *This, IDirect3D *d3d);   /* the database's `_func_4.conflict31` */

typedef HRESULT __stdcall _func_5_conflict29(IDirect3DViewport3 *This, D3DVIEWPORT *data);   /* the database's `_func_5.conflict29` */

typedef HRESULT __stdcall _func_6_conflict25(IDirect3DViewport3 *This, D3DVIEWPORT *data);   /* the database's `_func_6.conflict25` */

typedef HRESULT __stdcall _func_7_conflict21(IDirect3DViewport3 *This, DWORD vertex_count, D3DTRANSFORMDATA *data, DWORD flags, DWORD *offscreen);   /* the database's `_func_7.conflict21` */

typedef HRESULT __stdcall _func_8_conflict19(IDirect3DViewport3 *This, DWORD element_count, D3DLIGHTDATA *data);   /* the database's `_func_8.conflict19` */

typedef HRESULT __stdcall _func_9_conflict17(IDirect3DViewport3 *This, D3DMATERIALHANDLE hMat);   /* the database's `_func_9.conflict17` */

struct IDirect3DViewport3Vtbl {
    _func_1_conflict37 *QueryInterface;   /* 0x0 */
    _func_2_conflict46 *AddRef;   /* 0x4 */
    _func_3_conflict32 *Release;   /* 0x8 */
    _func_4_conflict31 *Initialize;   /* 0xc */
    _func_5_conflict29 *GetViewport;   /* 0x10 */
    _func_6_conflict25 *SetViewport;   /* 0x14 */
    _func_7_conflict21 *TransformVertices;   /* 0x18 */
    _func_8_conflict19 *LightElements;   /* 0x1c */
    _func_9_conflict17 *SetBackground;   /* 0x20 */
    _func_10_conflict13 *GetBackground;   /* 0x24 */
    _func_11_conflict13 *SetBackgroundDepth;   /* 0x28 */
    _func_12_conflict12 *GetBackgroundDepth;   /* 0x2c */
    _func_13_conflict11 *Clear;   /* 0x30 */
    _func_14_conflict11 *AddLight;   /* 0x34 */
    _func_15_conflict11 *DeleteLight;   /* 0x38 */
    _func_16_conflict11 *NextLight;   /* 0x3c */
    _func_17_conflict10 *GetViewport2;   /* 0x40 */
    _func_18_conflict10 *SetViewport2;   /* 0x44 */
    _func_19_conflict9 *SetBackgroundDepth2;   /* 0x48 */
    _func_20_conflict9 *GetBackgroundDepth2;   /* 0x4c */
    _func_21_conflict9 *Clear2;   /* 0x50 */
};
RS3D_CHECK_SIZE(IDirect3DViewport3Vtbl, 0x54);
RS3D_CHECK_OFFSET(IDirect3DViewport3Vtbl, QueryInterface, 0x0);
RS3D_CHECK_OFFSET(IDirect3DViewport3Vtbl, AddRef, 0x4);
RS3D_CHECK_OFFSET(IDirect3DViewport3Vtbl, Release, 0x8);
RS3D_CHECK_OFFSET(IDirect3DViewport3Vtbl, Initialize, 0xc);
RS3D_CHECK_OFFSET(IDirect3DViewport3Vtbl, GetViewport, 0x10);
RS3D_CHECK_OFFSET(IDirect3DViewport3Vtbl, SetViewport, 0x14);
RS3D_CHECK_OFFSET(IDirect3DViewport3Vtbl, TransformVertices, 0x18);
RS3D_CHECK_OFFSET(IDirect3DViewport3Vtbl, LightElements, 0x1c);
RS3D_CHECK_OFFSET(IDirect3DViewport3Vtbl, SetBackground, 0x20);
RS3D_CHECK_OFFSET(IDirect3DViewport3Vtbl, GetBackground, 0x24);
RS3D_CHECK_OFFSET(IDirect3DViewport3Vtbl, SetBackgroundDepth, 0x28);
RS3D_CHECK_OFFSET(IDirect3DViewport3Vtbl, GetBackgroundDepth, 0x2c);
RS3D_CHECK_OFFSET(IDirect3DViewport3Vtbl, Clear, 0x30);
RS3D_CHECK_OFFSET(IDirect3DViewport3Vtbl, AddLight, 0x34);
RS3D_CHECK_OFFSET(IDirect3DViewport3Vtbl, DeleteLight, 0x38);
RS3D_CHECK_OFFSET(IDirect3DViewport3Vtbl, NextLight, 0x3c);
RS3D_CHECK_OFFSET(IDirect3DViewport3Vtbl, GetViewport2, 0x40);
RS3D_CHECK_OFFSET(IDirect3DViewport3Vtbl, SetViewport2, 0x44);
RS3D_CHECK_OFFSET(IDirect3DViewport3Vtbl, SetBackgroundDepth2, 0x48);
RS3D_CHECK_OFFSET(IDirect3DViewport3Vtbl, GetBackgroundDepth2, 0x4c);
RS3D_CHECK_OFFSET(IDirect3DViewport3Vtbl, Clear2, 0x50);

typedef HRESULT __stdcall _func_1_conflict35(IDirect3DViewport *This, IID *riid, void **ppvObject);   /* the database's `_func_1.conflict35` */

typedef HRESULT __stdcall _func_10_conflict11(IDirect3DViewport *This, D3DMATERIALHANDLE *material, WINBOOL *valid);   /* the database's `_func_10.conflict11` */

typedef HRESULT __stdcall _func_11_conflict11(IDirect3DViewport *This, IDirectDrawSurface *surface);   /* the database's `_func_11.conflict11` */

typedef HRESULT __stdcall _func_12_conflict10(IDirect3DViewport *This, IDirectDrawSurface **surface, WINBOOL *valid);   /* the database's `_func_12.conflict10` */

typedef HRESULT __stdcall _func_13_conflict9(IDirect3DViewport *This, DWORD count, D3DRECT *rects, DWORD flags);   /* the database's `_func_13.conflict9` */

typedef HRESULT __stdcall _func_14_conflict9(IDirect3DViewport *This, IDirect3DLight *light);   /* the database's `_func_14.conflict9` */

typedef HRESULT __stdcall _func_15_conflict9(IDirect3DViewport *This, IDirect3DLight *light);   /* the database's `_func_15.conflict9` */

typedef HRESULT __stdcall _func_16_conflict9(IDirect3DViewport *This, IDirect3DLight *ref, IDirect3DLight **light, DWORD flags);   /* the database's `_func_16.conflict9` */

typedef ULONG __stdcall _func_2_conflict44(IDirect3DViewport *This);   /* the database's `_func_2.conflict44` */

typedef ULONG __stdcall _func_3_conflict30(IDirect3DViewport *This);   /* the database's `_func_3.conflict30` */

typedef HRESULT __stdcall _func_4_conflict29(IDirect3DViewport *This, IDirect3D *d3d);   /* the database's `_func_4.conflict29` */

typedef HRESULT __stdcall _func_5_conflict27(IDirect3DViewport *This, D3DVIEWPORT *data);   /* the database's `_func_5.conflict27` */

typedef HRESULT __stdcall _func_6_conflict23(IDirect3DViewport *This, D3DVIEWPORT *data);   /* the database's `_func_6.conflict23` */

typedef HRESULT __stdcall _func_7_conflict19(IDirect3DViewport *This, DWORD vertex_count, D3DTRANSFORMDATA *data, DWORD flags, DWORD *offscreen);   /* the database's `_func_7.conflict19` */

typedef HRESULT __stdcall _func_8_conflict17(IDirect3DViewport *This, DWORD element_count, D3DLIGHTDATA *data);   /* the database's `_func_8.conflict17` */

typedef HRESULT __stdcall _func_9_conflict15(IDirect3DViewport *This, D3DMATERIALHANDLE hMat);   /* the database's `_func_9.conflict15` */

struct IDirect3DViewportVtbl {
    _func_1_conflict35 *QueryInterface;   /* 0x0 */
    _func_2_conflict44 *AddRef;   /* 0x4 */
    _func_3_conflict30 *Release;   /* 0x8 */
    _func_4_conflict29 *Initialize;   /* 0xc */
    _func_5_conflict27 *GetViewport;   /* 0x10 */
    _func_6_conflict23 *SetViewport;   /* 0x14 */
    _func_7_conflict19 *TransformVertices;   /* 0x18 */
    _func_8_conflict17 *LightElements;   /* 0x1c */
    _func_9_conflict15 *SetBackground;   /* 0x20 */
    _func_10_conflict11 *GetBackground;   /* 0x24 */
    _func_11_conflict11 *SetBackgroundDepth;   /* 0x28 */
    _func_12_conflict10 *GetBackgroundDepth;   /* 0x2c */
    _func_13_conflict9 *Clear;   /* 0x30 */
    _func_14_conflict9 *AddLight;   /* 0x34 */
    _func_15_conflict9 *DeleteLight;   /* 0x38 */
    _func_16_conflict9 *NextLight;   /* 0x3c */
};
RS3D_CHECK_SIZE(IDirect3DViewportVtbl, 0x40);
RS3D_CHECK_OFFSET(IDirect3DViewportVtbl, QueryInterface, 0x0);
RS3D_CHECK_OFFSET(IDirect3DViewportVtbl, AddRef, 0x4);
RS3D_CHECK_OFFSET(IDirect3DViewportVtbl, Release, 0x8);
RS3D_CHECK_OFFSET(IDirect3DViewportVtbl, Initialize, 0xc);
RS3D_CHECK_OFFSET(IDirect3DViewportVtbl, GetViewport, 0x10);
RS3D_CHECK_OFFSET(IDirect3DViewportVtbl, SetViewport, 0x14);
RS3D_CHECK_OFFSET(IDirect3DViewportVtbl, TransformVertices, 0x18);
RS3D_CHECK_OFFSET(IDirect3DViewportVtbl, LightElements, 0x1c);
RS3D_CHECK_OFFSET(IDirect3DViewportVtbl, SetBackground, 0x20);
RS3D_CHECK_OFFSET(IDirect3DViewportVtbl, GetBackground, 0x24);
RS3D_CHECK_OFFSET(IDirect3DViewportVtbl, SetBackgroundDepth, 0x28);
RS3D_CHECK_OFFSET(IDirect3DViewportVtbl, GetBackgroundDepth, 0x2c);
RS3D_CHECK_OFFSET(IDirect3DViewportVtbl, Clear, 0x30);
RS3D_CHECK_OFFSET(IDirect3DViewportVtbl, AddLight, 0x34);
RS3D_CHECK_OFFSET(IDirect3DViewportVtbl, DeleteLight, 0x38);
RS3D_CHECK_OFFSET(IDirect3DViewportVtbl, NextLight, 0x3c);

typedef HRESULT __stdcall _func_1_conflict25(IDirect3D *This, IID *riid, void **ppvObject);   /* the database's `_func_1.conflict25` */

typedef ULONG __stdcall _func_2_conflict34(IDirect3D *This);   /* the database's `_func_2.conflict34` */

typedef ULONG __stdcall _func_3_conflict20(IDirect3D *This);   /* the database's `_func_3.conflict20` */

typedef HRESULT __stdcall _func_4_conflict19(IDirect3D *This, IID *riid);   /* the database's `_func_4.conflict19` */

typedef HRESULT __stdcall _func_5_conflict17(IDirect3D *This, LPD3DENUMDEVICESCALLBACK cb, void *ctx);   /* the database's `_func_5.conflict17` */

typedef HRESULT __stdcall _func_6_conflict13(IDirect3D *This, IDirect3DLight **light, IUnknown *outer);   /* the database's `_func_6.conflict13` */

typedef HRESULT __stdcall _func_7_conflict13(IDirect3D *This, IDirect3DMaterial **material, IUnknown *outer);   /* the database's `_func_7.conflict13` */

typedef HRESULT __stdcall _func_8_conflict11(IDirect3D *This, IDirect3DViewport **viewport, IUnknown *outer);   /* the database's `_func_8.conflict11` */

typedef HRESULT __stdcall _func_9_conflict11(IDirect3D *This, D3DFINDDEVICESEARCH *search, D3DFINDDEVICERESULT *result);   /* the database's `_func_9.conflict11` */

struct IDirect3DVtbl {
    _func_1_conflict25 *QueryInterface;   /* 0x0 */
    _func_2_conflict34 *AddRef;   /* 0x4 */
    _func_3_conflict20 *Release;   /* 0x8 */
    _func_4_conflict19 *Initialize;   /* 0xc */
    _func_5_conflict17 *EnumDevices;   /* 0x10 */
    _func_6_conflict13 *CreateLight;   /* 0x14 */
    _func_7_conflict13 *CreateMaterial;   /* 0x18 */
    _func_8_conflict11 *CreateViewport;   /* 0x1c */
    _func_9_conflict11 *FindDevice;   /* 0x20 */
};
RS3D_CHECK_SIZE(IDirect3DVtbl, 0x24);
RS3D_CHECK_OFFSET(IDirect3DVtbl, QueryInterface, 0x0);
RS3D_CHECK_OFFSET(IDirect3DVtbl, AddRef, 0x4);
RS3D_CHECK_OFFSET(IDirect3DVtbl, Release, 0x8);
RS3D_CHECK_OFFSET(IDirect3DVtbl, Initialize, 0xc);
RS3D_CHECK_OFFSET(IDirect3DVtbl, EnumDevices, 0x10);
RS3D_CHECK_OFFSET(IDirect3DVtbl, CreateLight, 0x14);
RS3D_CHECK_OFFSET(IDirect3DVtbl, CreateMaterial, 0x18);
RS3D_CHECK_OFFSET(IDirect3DVtbl, CreateViewport, 0x1c);
RS3D_CHECK_OFFSET(IDirect3DVtbl, FindDevice, 0x20);

struct IDirectDraw {
    IDirectDrawVtbl *lpVtbl;   /* 0x0 */
};
RS3D_CHECK_SIZE(IDirectDraw, 0x4);
RS3D_CHECK_OFFSET(IDirectDraw, lpVtbl, 0x0);

struct IDirectDraw4 {
    IDirectDraw4Vtbl *lpVtbl;   /* 0x0 */
};
RS3D_CHECK_SIZE(IDirectDraw4, 0x4);
RS3D_CHECK_OFFSET(IDirectDraw4, lpVtbl, 0x0);

typedef HRESULT __stdcall _func_1_conflict16(IDirectDraw4 *This, IID *riid, void **ppvObject);   /* the database's `_func_1.conflict16` */

typedef DDSURFACEDESC2 *LPDDSURFACEDESC2;

typedef IDirectDrawSurface4 *LPDIRECTDRAWSURFACE4;

typedef HRESULT __stdcall LPDDENUMSURFACESCALLBACK2_func(LPDIRECTDRAWSURFACE4, LPDDSURFACEDESC2, LPVOID);   /* the database's `LPDDENUMSURFACESCALLBACK2` */

typedef LPDDENUMSURFACESCALLBACK2_func *LPDDENUMSURFACESCALLBACK2;

typedef HRESULT __stdcall _func_10_conflict3(IDirectDraw4 *This, DWORD dwFlags, LPDDSURFACEDESC2 lpDDSD, LPVOID lpContext, LPDDENUMSURFACESCALLBACK2 lpEnumSurfacesCallback);   /* the database's `_func_10.conflict3` */

typedef HRESULT __stdcall _func_11_conflict3(IDirectDraw4 *This);   /* the database's `_func_11.conflict3` */

typedef DDCAPS *LPDDCAPS;

typedef HRESULT __stdcall _func_12_conflict2(IDirectDraw4 *This, LPDDCAPS lpDDDriverCaps, LPDDCAPS lpDDHELCaps);   /* the database's `_func_12.conflict2` */

typedef HRESULT __stdcall _func_13_conflict2(IDirectDraw4 *This, LPDDSURFACEDESC2 lpDDSurfaceDesc);   /* the database's `_func_13.conflict2` */

typedef HRESULT __stdcall _func_14_conflict2(IDirectDraw4 *This, LPDWORD lpNumCodes, LPDWORD lpCodes);   /* the database's `_func_14.conflict2` */

typedef HRESULT __stdcall _func_15_conflict2(IDirectDraw4 *This, LPDIRECTDRAWSURFACE4 *lplpGDIDDSurface);   /* the database's `_func_15.conflict2` */

typedef HRESULT __stdcall _func_16_conflict2(IDirectDraw4 *This, LPDWORD lpdwFrequency);   /* the database's `_func_16.conflict2` */

typedef HRESULT __stdcall _func_17_conflict2(IDirectDraw4 *This, LPDWORD lpdwScanLine);   /* the database's `_func_17.conflict2` */

typedef HRESULT __stdcall _func_18_conflict2(IDirectDraw4 *This, WINBOOL *lpbIsInVB);   /* the database's `_func_18.conflict2` */

typedef HRESULT __stdcall _func_19_conflict2(IDirectDraw4 *This, GUID *lpGUID);   /* the database's `_func_19.conflict2` */

typedef ULONG __stdcall _func_2_conflict25(IDirectDraw4 *This);   /* the database's `_func_2.conflict25` */

typedef HRESULT __stdcall _func_20_conflict2(IDirectDraw4 *This);   /* the database's `_func_20.conflict2` */

typedef HRESULT __stdcall _func_21_conflict2(IDirectDraw4 *This, HWND hWnd, DWORD dwFlags);   /* the database's `_func_21.conflict2` */

typedef HRESULT __stdcall _func_22_conflict2(IDirectDraw4 *This, DWORD dwWidth, DWORD dwHeight, DWORD dwBPP, DWORD dwRefreshRate, DWORD dwFlags);   /* the database's `_func_22.conflict2` */

typedef HRESULT __stdcall _func_23_conflict2(IDirectDraw4 *This, DWORD dwFlags, HANDLE hEvent);   /* the database's `_func_23.conflict2` */

typedef DDSCAPS2 *LPDDSCAPS2;

typedef HRESULT __stdcall _func_24_conflict1(IDirectDraw4 *This, LPDDSCAPS2 lpDDCaps, LPDWORD lpdwTotal, LPDWORD lpdwFree);   /* the database's `_func_24.conflict1` */

typedef HRESULT __stdcall _func_25_conflict(IDirectDraw4 *This, HDC hdc, LPDIRECTDRAWSURFACE4 *pSurf);   /* the database's `_func_25.conflict` */

typedef HRESULT __stdcall _func_26(IDirectDraw4 *This);

typedef HRESULT __stdcall _func_27(IDirectDraw4 *This);

typedef DDDEVICEIDENTIFIER *LPDDDEVICEIDENTIFIER;

typedef HRESULT __stdcall _func_28(IDirectDraw4 *This, LPDDDEVICEIDENTIFIER pDDDI, DWORD dwFlags);

typedef ULONG __stdcall _func_3_conflict11(IDirectDraw4 *This);   /* the database's `_func_3.conflict11` */

typedef HRESULT __stdcall _func_4_conflict10(IDirectDraw4 *This);   /* the database's `_func_4.conflict10` */

typedef IDirectDrawClipper *LPDIRECTDRAWCLIPPER;

typedef HRESULT __stdcall _func_5_conflict8(IDirectDraw4 *This, DWORD dwFlags, LPDIRECTDRAWCLIPPER *lplpDDClipper, IUnknown *pUnkOuter);   /* the database's `_func_5.conflict8` */

typedef IDirectDrawPalette *LPDIRECTDRAWPALETTE;

typedef tagPALETTEENTRY PALETTEENTRY;

typedef PALETTEENTRY *LPPALETTEENTRY;

typedef HRESULT __stdcall _func_6_conflict6(IDirectDraw4 *This, DWORD dwFlags, LPPALETTEENTRY lpColorTable, LPDIRECTDRAWPALETTE *lplpDDPalette, IUnknown *pUnkOuter);   /* the database's `_func_6.conflict6` */

typedef HRESULT __stdcall _func_7_conflict6(IDirectDraw4 *This, LPDDSURFACEDESC2 lpDDSurfaceDesc, LPDIRECTDRAWSURFACE4 *lplpDDSurface, IUnknown *pUnkOuter);   /* the database's `_func_7.conflict6` */

typedef HRESULT __stdcall _func_8_conflict4(IDirectDraw4 *This, LPDIRECTDRAWSURFACE4 lpDDSurface, LPDIRECTDRAWSURFACE4 *lplpDupDDSurface);   /* the database's `_func_8.conflict4` */

typedef HRESULT __stdcall LPDDENUMMODESCALLBACK2_func(LPDDSURFACEDESC2, LPVOID);   /* the database's `LPDDENUMMODESCALLBACK2` */

typedef LPDDENUMMODESCALLBACK2_func *LPDDENUMMODESCALLBACK2;

typedef HRESULT __stdcall _func_9_conflict4(IDirectDraw4 *This, DWORD dwFlags, LPDDSURFACEDESC2 lpDDSurfaceDesc, LPVOID lpContext, LPDDENUMMODESCALLBACK2 lpEnumModesCallback);   /* the database's `_func_9.conflict4` */

struct IDirectDraw4Vtbl {
    _func_1_conflict16 *QueryInterface;   /* 0x0 */
    _func_2_conflict25 *AddRef;   /* 0x4 */
    _func_3_conflict11 *Release;   /* 0x8 */
    _func_4_conflict10 *Compact;   /* 0xc */
    _func_5_conflict8 *CreateClipper;   /* 0x10 */
    _func_6_conflict6 *CreatePalette;   /* 0x14 */
    _func_7_conflict6 *CreateSurface;   /* 0x18 */
    _func_8_conflict4 *DuplicateSurface;   /* 0x1c */
    _func_9_conflict4 *EnumDisplayModes;   /* 0x20 */
    _func_10_conflict3 *EnumSurfaces;   /* 0x24 */
    _func_11_conflict3 *FlipToGDISurface;   /* 0x28 */
    _func_12_conflict2 *GetCaps;   /* 0x2c */
    _func_13_conflict2 *GetDisplayMode;   /* 0x30 */
    _func_14_conflict2 *GetFourCCCodes;   /* 0x34 */
    _func_15_conflict2 *GetGDISurface;   /* 0x38 */
    _func_16_conflict2 *GetMonitorFrequency;   /* 0x3c */
    _func_17_conflict2 *GetScanLine;   /* 0x40 */
    _func_18_conflict2 *GetVerticalBlankStatus;   /* 0x44 */
    _func_19_conflict2 *Initialize;   /* 0x48 */
    _func_20_conflict2 *RestoreDisplayMode;   /* 0x4c */
    _func_21_conflict2 *SetCooperativeLevel;   /* 0x50 */
    _func_22_conflict2 *SetDisplayMode;   /* 0x54 */
    _func_23_conflict2 *WaitForVerticalBlank;   /* 0x58 */
    _func_24_conflict1 *GetAvailableVidMem;   /* 0x5c */
    _func_25_conflict *GetSurfaceFromDC;   /* 0x60 */
    _func_26 *RestoreAllSurfaces;   /* 0x64 */
    _func_27 *TestCooperativeLevel;   /* 0x68 */
    _func_28 *GetDeviceIdentifier;   /* 0x6c */
};
RS3D_CHECK_SIZE(IDirectDraw4Vtbl, 0x70);
RS3D_CHECK_OFFSET(IDirectDraw4Vtbl, QueryInterface, 0x0);
RS3D_CHECK_OFFSET(IDirectDraw4Vtbl, AddRef, 0x4);
RS3D_CHECK_OFFSET(IDirectDraw4Vtbl, Release, 0x8);
RS3D_CHECK_OFFSET(IDirectDraw4Vtbl, Compact, 0xc);
RS3D_CHECK_OFFSET(IDirectDraw4Vtbl, CreateClipper, 0x10);
RS3D_CHECK_OFFSET(IDirectDraw4Vtbl, CreatePalette, 0x14);
RS3D_CHECK_OFFSET(IDirectDraw4Vtbl, CreateSurface, 0x18);
RS3D_CHECK_OFFSET(IDirectDraw4Vtbl, DuplicateSurface, 0x1c);
RS3D_CHECK_OFFSET(IDirectDraw4Vtbl, EnumDisplayModes, 0x20);
RS3D_CHECK_OFFSET(IDirectDraw4Vtbl, EnumSurfaces, 0x24);
RS3D_CHECK_OFFSET(IDirectDraw4Vtbl, FlipToGDISurface, 0x28);
RS3D_CHECK_OFFSET(IDirectDraw4Vtbl, GetCaps, 0x2c);
RS3D_CHECK_OFFSET(IDirectDraw4Vtbl, GetDisplayMode, 0x30);
RS3D_CHECK_OFFSET(IDirectDraw4Vtbl, GetFourCCCodes, 0x34);
RS3D_CHECK_OFFSET(IDirectDraw4Vtbl, GetGDISurface, 0x38);
RS3D_CHECK_OFFSET(IDirectDraw4Vtbl, GetMonitorFrequency, 0x3c);
RS3D_CHECK_OFFSET(IDirectDraw4Vtbl, GetScanLine, 0x40);
RS3D_CHECK_OFFSET(IDirectDraw4Vtbl, GetVerticalBlankStatus, 0x44);
RS3D_CHECK_OFFSET(IDirectDraw4Vtbl, Initialize, 0x48);
RS3D_CHECK_OFFSET(IDirectDraw4Vtbl, RestoreDisplayMode, 0x4c);
RS3D_CHECK_OFFSET(IDirectDraw4Vtbl, SetCooperativeLevel, 0x50);
RS3D_CHECK_OFFSET(IDirectDraw4Vtbl, SetDisplayMode, 0x54);
RS3D_CHECK_OFFSET(IDirectDraw4Vtbl, WaitForVerticalBlank, 0x58);
RS3D_CHECK_OFFSET(IDirectDraw4Vtbl, GetAvailableVidMem, 0x5c);
RS3D_CHECK_OFFSET(IDirectDraw4Vtbl, GetSurfaceFromDC, 0x60);
RS3D_CHECK_OFFSET(IDirectDraw4Vtbl, RestoreAllSurfaces, 0x64);
RS3D_CHECK_OFFSET(IDirectDraw4Vtbl, TestCooperativeLevel, 0x68);
RS3D_CHECK_OFFSET(IDirectDraw4Vtbl, GetDeviceIdentifier, 0x6c);

struct IDirectDrawClipper {
    IDirectDrawClipperVtbl *lpVtbl;   /* 0x0 */
};
RS3D_CHECK_SIZE(IDirectDrawClipper, 0x4);
RS3D_CHECK_OFFSET(IDirectDrawClipper, lpVtbl, 0x0);

typedef HRESULT __stdcall _func_1_conflict12(IDirectDrawClipper *This, IID *riid, void **ppvObject);   /* the database's `_func_1.conflict12` */

typedef ULONG __stdcall _func_2_conflict21(IDirectDrawClipper *This);   /* the database's `_func_2.conflict21` */

typedef ULONG __stdcall _func_3_conflict7(IDirectDrawClipper *This);   /* the database's `_func_3.conflict7` */

typedef tagRECT RECT;

typedef RECT *LPRECT;

typedef _RGNDATA RGNDATA;

typedef RGNDATA *LPRGNDATA;

typedef HRESULT __stdcall _func_4_conflict6(IDirectDrawClipper *This, LPRECT lpRect, LPRGNDATA lpClipList, LPDWORD lpdwSize);   /* the database's `_func_4.conflict6` */

typedef HRESULT __stdcall _func_5_conflict4(IDirectDrawClipper *This, HWND *lphWnd);   /* the database's `_func_5.conflict4` */

typedef IDirectDraw *LPDIRECTDRAW;

typedef HRESULT __stdcall _func_6_conflict2(IDirectDrawClipper *This, LPDIRECTDRAW lpDD, DWORD dwFlags);   /* the database's `_func_6.conflict2` */

typedef HRESULT __stdcall _func_7_conflict2(IDirectDrawClipper *This, WINBOOL *lpbChanged);   /* the database's `_func_7.conflict2` */

typedef HRESULT __stdcall _func_8_conflict(IDirectDrawClipper *This, LPRGNDATA lpClipList, DWORD dwFlags);   /* the database's `_func_8.conflict` */

typedef HRESULT __stdcall _func_9_conflict(IDirectDrawClipper *This, DWORD dwFlags, HWND hWnd);   /* the database's `_func_9.conflict` */

struct IDirectDrawClipperVtbl {
    _func_1_conflict12 *QueryInterface;   /* 0x0 */
    _func_2_conflict21 *AddRef;   /* 0x4 */
    _func_3_conflict7 *Release;   /* 0x8 */
    _func_4_conflict6 *GetClipList;   /* 0xc */
    _func_5_conflict4 *GetHWnd;   /* 0x10 */
    _func_6_conflict2 *Initialize;   /* 0x14 */
    _func_7_conflict2 *IsClipListChanged;   /* 0x18 */
    _func_8_conflict *SetClipList;   /* 0x1c */
    _func_9_conflict *SetHWnd;   /* 0x20 */
};
RS3D_CHECK_SIZE(IDirectDrawClipperVtbl, 0x24);
RS3D_CHECK_OFFSET(IDirectDrawClipperVtbl, QueryInterface, 0x0);
RS3D_CHECK_OFFSET(IDirectDrawClipperVtbl, AddRef, 0x4);
RS3D_CHECK_OFFSET(IDirectDrawClipperVtbl, Release, 0x8);
RS3D_CHECK_OFFSET(IDirectDrawClipperVtbl, GetClipList, 0xc);
RS3D_CHECK_OFFSET(IDirectDrawClipperVtbl, GetHWnd, 0x10);
RS3D_CHECK_OFFSET(IDirectDrawClipperVtbl, Initialize, 0x14);
RS3D_CHECK_OFFSET(IDirectDrawClipperVtbl, IsClipListChanged, 0x18);
RS3D_CHECK_OFFSET(IDirectDrawClipperVtbl, SetClipList, 0x1c);
RS3D_CHECK_OFFSET(IDirectDrawClipperVtbl, SetHWnd, 0x20);

struct IDirectDrawGammaControl {
    IDirectDrawGammaControlVtbl *lpVtbl;   /* 0x0 */
};
RS3D_CHECK_SIZE(IDirectDrawGammaControl, 0x4);
RS3D_CHECK_OFFSET(IDirectDrawGammaControl, lpVtbl, 0x0);

typedef HRESULT __stdcall _func_1_conflict24(IDirectDrawGammaControl *This, IID *riid, void **ppvObject);   /* the database's `_func_1.conflict24` */

typedef ULONG __stdcall _func_2_conflict33(IDirectDrawGammaControl *This);   /* the database's `_func_2.conflict33` */

typedef ULONG __stdcall _func_3_conflict19(IDirectDrawGammaControl *This);   /* the database's `_func_3.conflict19` */

typedef DDGAMMARAMP *LPDDGAMMARAMP;

typedef HRESULT __stdcall _func_4_conflict18(IDirectDrawGammaControl *This, DWORD dwFlags, LPDDGAMMARAMP lpGammaRamp);   /* the database's `_func_4.conflict18` */

typedef HRESULT __stdcall _func_5_conflict16(IDirectDrawGammaControl *This, DWORD dwFlags, LPDDGAMMARAMP lpGammaRamp);   /* the database's `_func_5.conflict16` */

struct IDirectDrawGammaControlVtbl {
    _func_1_conflict24 *QueryInterface;   /* 0x0 */
    _func_2_conflict33 *AddRef;   /* 0x4 */
    _func_3_conflict19 *Release;   /* 0x8 */
    _func_4_conflict18 *GetGammaRamp;   /* 0xc */
    _func_5_conflict16 *SetGammaRamp;   /* 0x10 */
};
RS3D_CHECK_SIZE(IDirectDrawGammaControlVtbl, 0x14);
RS3D_CHECK_OFFSET(IDirectDrawGammaControlVtbl, QueryInterface, 0x0);
RS3D_CHECK_OFFSET(IDirectDrawGammaControlVtbl, AddRef, 0x4);
RS3D_CHECK_OFFSET(IDirectDrawGammaControlVtbl, Release, 0x8);
RS3D_CHECK_OFFSET(IDirectDrawGammaControlVtbl, GetGammaRamp, 0xc);
RS3D_CHECK_OFFSET(IDirectDrawGammaControlVtbl, SetGammaRamp, 0x10);

struct IDirectDrawPalette {
    IDirectDrawPaletteVtbl *lpVtbl;   /* 0x0 */
};
RS3D_CHECK_SIZE(IDirectDrawPalette, 0x4);
RS3D_CHECK_OFFSET(IDirectDrawPalette, lpVtbl, 0x0);

typedef HRESULT __stdcall _func_1_conflict11(IDirectDrawPalette *This, IID *riid, void **ppvObject);   /* the database's `_func_1.conflict11` */

typedef ULONG __stdcall _func_2_conflict20(IDirectDrawPalette *This);   /* the database's `_func_2.conflict20` */

typedef ULONG __stdcall _func_3_conflict6(IDirectDrawPalette *This);   /* the database's `_func_3.conflict6` */

typedef HRESULT __stdcall _func_4_conflict5(IDirectDrawPalette *This, LPDWORD lpdwCaps);   /* the database's `_func_4.conflict5` */

typedef HRESULT __stdcall _func_5_conflict3(IDirectDrawPalette *This, DWORD dwFlags, DWORD dwBase, DWORD dwNumEntries, LPPALETTEENTRY lpEntries);   /* the database's `_func_5.conflict3` */

typedef HRESULT __stdcall _func_6_conflict1(IDirectDrawPalette *This, LPDIRECTDRAW lpDD, DWORD dwFlags, LPPALETTEENTRY lpDDColorTable);   /* the database's `_func_6.conflict1` */

typedef HRESULT __stdcall _func_7_conflict1(IDirectDrawPalette *This, DWORD dwFlags, DWORD dwStartingEntry, DWORD dwCount, LPPALETTEENTRY lpEntries);   /* the database's `_func_7.conflict1` */

struct IDirectDrawPaletteVtbl {
    _func_1_conflict11 *QueryInterface;   /* 0x0 */
    _func_2_conflict20 *AddRef;   /* 0x4 */
    _func_3_conflict6 *Release;   /* 0x8 */
    _func_4_conflict5 *GetCaps;   /* 0xc */
    _func_5_conflict3 *GetEntries;   /* 0x10 */
    _func_6_conflict1 *Initialize;   /* 0x14 */
    _func_7_conflict1 *SetEntries;   /* 0x18 */
};
RS3D_CHECK_SIZE(IDirectDrawPaletteVtbl, 0x1c);
RS3D_CHECK_OFFSET(IDirectDrawPaletteVtbl, QueryInterface, 0x0);
RS3D_CHECK_OFFSET(IDirectDrawPaletteVtbl, AddRef, 0x4);
RS3D_CHECK_OFFSET(IDirectDrawPaletteVtbl, Release, 0x8);
RS3D_CHECK_OFFSET(IDirectDrawPaletteVtbl, GetCaps, 0xc);
RS3D_CHECK_OFFSET(IDirectDrawPaletteVtbl, GetEntries, 0x10);
RS3D_CHECK_OFFSET(IDirectDrawPaletteVtbl, Initialize, 0x14);
RS3D_CHECK_OFFSET(IDirectDrawPaletteVtbl, SetEntries, 0x18);

struct IDirectDrawSurface {
    IDirectDrawSurfaceVtbl *lpVtbl;   /* 0x0 */
};
RS3D_CHECK_SIZE(IDirectDrawSurface, 0x4);
RS3D_CHECK_OFFSET(IDirectDrawSurface, lpVtbl, 0x0);

struct IDirectDrawSurface4 {
    IDirectDrawSurface4Vtbl *lpVtbl;   /* 0x0 */
};
RS3D_CHECK_SIZE(IDirectDrawSurface4, 0x4);
RS3D_CHECK_OFFSET(IDirectDrawSurface4, lpVtbl, 0x0);

typedef HRESULT __stdcall _func_1_conflict21(IDirectDrawSurface4 *This, IID *riid, void **ppvObject);   /* the database's `_func_1.conflict21` */

typedef HRESULT __stdcall _func_10_conflict8(IDirectDrawSurface4 *This, LPVOID lpContext, LPDDENUMSURFACESCALLBACK2 lpEnumSurfacesCallback);   /* the database's `_func_10.conflict8` */

typedef HRESULT __stdcall _func_11_conflict8(IDirectDrawSurface4 *This, DWORD dwFlags, LPVOID lpContext, LPDDENUMSURFACESCALLBACK2 lpfnCallback);   /* the database's `_func_11.conflict8` */

typedef HRESULT __stdcall _func_12_conflict7(IDirectDrawSurface4 *This, LPDIRECTDRAWSURFACE4 lpDDSurfaceTargetOverride, DWORD dwFlags);   /* the database's `_func_12.conflict7` */

typedef HRESULT __stdcall _func_13_conflict7(IDirectDrawSurface4 *This, LPDDSCAPS2 lpDDSCaps, LPDIRECTDRAWSURFACE4 *lplpDDAttachedSurface);   /* the database's `_func_13.conflict7` */

typedef HRESULT __stdcall _func_14_conflict7(IDirectDrawSurface4 *This, DWORD dwFlags);   /* the database's `_func_14.conflict7` */

typedef HRESULT __stdcall _func_15_conflict7(IDirectDrawSurface4 *This, LPDDSCAPS2 lpDDSCaps);   /* the database's `_func_15.conflict7` */

typedef HRESULT __stdcall _func_16_conflict7(IDirectDrawSurface4 *This, LPDIRECTDRAWCLIPPER *lplpDDClipper);   /* the database's `_func_16.conflict7` */

typedef DDCOLORKEY *LPDDCOLORKEY;

typedef HRESULT __stdcall _func_17_conflict7(IDirectDrawSurface4 *This, DWORD dwFlags, LPDDCOLORKEY lpDDColorKey);   /* the database's `_func_17.conflict7` */

typedef HRESULT __stdcall _func_18_conflict7(IDirectDrawSurface4 *This, HDC *lphDC);   /* the database's `_func_18.conflict7` */

typedef HRESULT __stdcall _func_19_conflict7(IDirectDrawSurface4 *This, DWORD dwFlags);   /* the database's `_func_19.conflict7` */

typedef ULONG __stdcall _func_2_conflict30(IDirectDrawSurface4 *This);   /* the database's `_func_2.conflict30` */

typedef HRESULT __stdcall _func_20_conflict7(IDirectDrawSurface4 *This, LPLONG lplX, LPLONG lplY);   /* the database's `_func_20.conflict7` */

typedef HRESULT __stdcall _func_21_conflict7(IDirectDrawSurface4 *This, LPDIRECTDRAWPALETTE *lplpDDPalette);   /* the database's `_func_21.conflict7` */

typedef DDPIXELFORMAT *LPDDPIXELFORMAT;

typedef HRESULT __stdcall _func_22_conflict7(IDirectDrawSurface4 *This, LPDDPIXELFORMAT lpDDPixelFormat);   /* the database's `_func_22.conflict7` */

typedef HRESULT __stdcall _func_23_conflict7(IDirectDrawSurface4 *This, LPDDSURFACEDESC2 lpDDSurfaceDesc);   /* the database's `_func_23.conflict7` */

typedef HRESULT __stdcall _func_24_conflict6(IDirectDrawSurface4 *This, LPDIRECTDRAW lpDD, LPDDSURFACEDESC2 lpDDSurfaceDesc);   /* the database's `_func_24.conflict6` */

typedef HRESULT __stdcall _func_25_conflict5(IDirectDrawSurface4 *This);   /* the database's `_func_25.conflict5` */

typedef HRESULT __stdcall _func_26_conflict4(IDirectDrawSurface4 *This, LPRECT lpDestRect, LPDDSURFACEDESC2 lpDDSurfaceDesc, DWORD dwFlags, HANDLE hEvent);   /* the database's `_func_26.conflict4` */

typedef HRESULT __stdcall _func_27_conflict4(IDirectDrawSurface4 *This, HDC hDC);   /* the database's `_func_27.conflict4` */

typedef HRESULT __stdcall _func_28_conflict4(IDirectDrawSurface4 *This);   /* the database's `_func_28.conflict4` */

typedef HRESULT __stdcall _func_29_conflict3(IDirectDrawSurface4 *This, LPDIRECTDRAWCLIPPER lpDDClipper);   /* the database's `_func_29.conflict3` */

typedef ULONG __stdcall _func_3_conflict16(IDirectDrawSurface4 *This);   /* the database's `_func_3.conflict16` */

typedef HRESULT __stdcall _func_30_conflict3(IDirectDrawSurface4 *This, DWORD dwFlags, LPDDCOLORKEY lpDDColorKey);   /* the database's `_func_30.conflict3` */

typedef HRESULT __stdcall _func_31_conflict2(IDirectDrawSurface4 *This, LONG lX, LONG lY);   /* the database's `_func_31.conflict2` */

typedef HRESULT __stdcall _func_32_conflict2(IDirectDrawSurface4 *This, LPDIRECTDRAWPALETTE lpDDPalette);   /* the database's `_func_32.conflict2` */

typedef HRESULT __stdcall _func_33_conflict2(IDirectDrawSurface4 *This, LPRECT lpSurfaceData);   /* the database's `_func_33.conflict2` */

typedef DDOVERLAYFX *LPDDOVERLAYFX;

typedef HRESULT __stdcall _func_34_conflict2(IDirectDrawSurface4 *This, LPRECT lpSrcRect, LPDIRECTDRAWSURFACE4 lpDDDestSurface, LPRECT lpDestRect, DWORD dwFlags, LPDDOVERLAYFX lpDDOverlayFx);   /* the database's `_func_34.conflict2` */

typedef HRESULT __stdcall _func_35_conflict2(IDirectDrawSurface4 *This, DWORD dwFlags);   /* the database's `_func_35.conflict2` */

typedef HRESULT __stdcall _func_36_conflict2(IDirectDrawSurface4 *This, DWORD dwFlags, LPDIRECTDRAWSURFACE4 lpDDSReference);   /* the database's `_func_36.conflict2` */

typedef HRESULT __stdcall _func_37_conflict1(IDirectDrawSurface4 *This, LPVOID *lplpDD);   /* the database's `_func_37.conflict1` */

typedef HRESULT __stdcall _func_38_conflict1(IDirectDrawSurface4 *This, DWORD dwFlags);   /* the database's `_func_38.conflict1` */

typedef HRESULT __stdcall _func_39_conflict1(IDirectDrawSurface4 *This, DWORD dwFlags);   /* the database's `_func_39.conflict1` */

typedef HRESULT __stdcall _func_4_conflict15(IDirectDrawSurface4 *This, LPDIRECTDRAWSURFACE4 lpDDSAttachedSurface);   /* the database's `_func_4.conflict15` */

typedef HRESULT __stdcall _func_40_conflict(IDirectDrawSurface4 *This, LPDDSURFACEDESC2 lpDDSD, DWORD dwFlags);   /* the database's `_func_40.conflict` */

typedef HRESULT __stdcall _func_41(IDirectDrawSurface4 *This, GUID *tag, LPVOID pData, DWORD cbSize, DWORD dwFlags);

typedef HRESULT __stdcall _func_42(IDirectDrawSurface4 *This, GUID *tag, LPVOID pBuffer, LPDWORD pcbBufferSize);

typedef HRESULT __stdcall _func_43(IDirectDrawSurface4 *This, GUID *tag);

typedef HRESULT __stdcall _func_44(IDirectDrawSurface4 *This, LPDWORD pValue);

typedef HRESULT __stdcall _func_45(IDirectDrawSurface4 *This);

typedef HRESULT __stdcall _func_5_conflict13(IDirectDrawSurface4 *This, LPRECT lpRect);   /* the database's `_func_5.conflict13` */

typedef DDBLTFX *LPDDBLTFX;

typedef HRESULT __stdcall _func_6_conflict11(IDirectDrawSurface4 *This, LPRECT lpDestRect, LPDIRECTDRAWSURFACE4 lpDDSrcSurface, LPRECT lpSrcRect, DWORD dwFlags, LPDDBLTFX lpDDBltFx);   /* the database's `_func_6.conflict11` */

typedef DDBLTBATCH *LPDDBLTBATCH;

typedef HRESULT __stdcall _func_7_conflict11(IDirectDrawSurface4 *This, LPDDBLTBATCH lpDDBltBatch, DWORD dwCount, DWORD dwFlags);   /* the database's `_func_7.conflict11` */

typedef HRESULT __stdcall _func_8_conflict9(IDirectDrawSurface4 *This, DWORD dwX, DWORD dwY, LPDIRECTDRAWSURFACE4 lpDDSrcSurface, LPRECT lpSrcRect, DWORD dwTrans);   /* the database's `_func_8.conflict9` */

typedef HRESULT __stdcall _func_9_conflict9(IDirectDrawSurface4 *This, DWORD dwFlags, LPDIRECTDRAWSURFACE4 lpDDSAttachedSurface);   /* the database's `_func_9.conflict9` */

struct IDirectDrawSurface4Vtbl {
    _func_1_conflict21 *QueryInterface;   /* 0x0 */
    _func_2_conflict30 *AddRef;   /* 0x4 */
    _func_3_conflict16 *Release;   /* 0x8 */
    _func_4_conflict15 *AddAttachedSurface;   /* 0xc */
    _func_5_conflict13 *AddOverlayDirtyRect;   /* 0x10 */
    _func_6_conflict11 *Blt;   /* 0x14 */
    _func_7_conflict11 *BltBatch;   /* 0x18 */
    _func_8_conflict9 *BltFast;   /* 0x1c */
    _func_9_conflict9 *DeleteAttachedSurface;   /* 0x20 */
    _func_10_conflict8 *EnumAttachedSurfaces;   /* 0x24 */
    _func_11_conflict8 *EnumOverlayZOrders;   /* 0x28 */
    _func_12_conflict7 *Flip;   /* 0x2c */
    _func_13_conflict7 *GetAttachedSurface;   /* 0x30 */
    _func_14_conflict7 *GetBltStatus;   /* 0x34 */
    _func_15_conflict7 *GetCaps;   /* 0x38 */
    _func_16_conflict7 *GetClipper;   /* 0x3c */
    _func_17_conflict7 *GetColorKey;   /* 0x40 */
    _func_18_conflict7 *GetDC;   /* 0x44 */
    _func_19_conflict7 *GetFlipStatus;   /* 0x48 */
    _func_20_conflict7 *GetOverlayPosition;   /* 0x4c */
    _func_21_conflict7 *GetPalette;   /* 0x50 */
    _func_22_conflict7 *GetPixelFormat;   /* 0x54 */
    _func_23_conflict7 *GetSurfaceDesc;   /* 0x58 */
    _func_24_conflict6 *Initialize;   /* 0x5c */
    _func_25_conflict5 *IsLost;   /* 0x60 */
    _func_26_conflict4 *Lock;   /* 0x64 */
    _func_27_conflict4 *ReleaseDC;   /* 0x68 */
    _func_28_conflict4 *Restore;   /* 0x6c */
    _func_29_conflict3 *SetClipper;   /* 0x70 */
    _func_30_conflict3 *SetColorKey;   /* 0x74 */
    _func_31_conflict2 *SetOverlayPosition;   /* 0x78 */
    _func_32_conflict2 *SetPalette;   /* 0x7c */
    _func_33_conflict2 *Unlock;   /* 0x80 */
    _func_34_conflict2 *UpdateOverlay;   /* 0x84 */
    _func_35_conflict2 *UpdateOverlayDisplay;   /* 0x88 */
    _func_36_conflict2 *UpdateOverlayZOrder;   /* 0x8c */
    _func_37_conflict1 *GetDDInterface;   /* 0x90 */
    _func_38_conflict1 *PageLock;   /* 0x94 */
    _func_39_conflict1 *PageUnlock;   /* 0x98 */
    _func_40_conflict *SetSurfaceDesc;   /* 0x9c */
    _func_41 *SetPrivateData;   /* 0xa0 */
    _func_42 *GetPrivateData;   /* 0xa4 */
    _func_43 *FreePrivateData;   /* 0xa8 */
    _func_44 *GetUniquenessValue;   /* 0xac */
    _func_45 *ChangeUniquenessValue;   /* 0xb0 */
};
RS3D_CHECK_SIZE(IDirectDrawSurface4Vtbl, 0xb4);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, QueryInterface, 0x0);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, AddRef, 0x4);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, Release, 0x8);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, AddAttachedSurface, 0xc);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, AddOverlayDirtyRect, 0x10);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, Blt, 0x14);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, BltBatch, 0x18);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, BltFast, 0x1c);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, DeleteAttachedSurface, 0x20);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, EnumAttachedSurfaces, 0x24);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, EnumOverlayZOrders, 0x28);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, Flip, 0x2c);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, GetAttachedSurface, 0x30);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, GetBltStatus, 0x34);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, GetCaps, 0x38);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, GetClipper, 0x3c);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, GetColorKey, 0x40);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, GetDC, 0x44);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, GetFlipStatus, 0x48);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, GetOverlayPosition, 0x4c);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, GetPalette, 0x50);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, GetPixelFormat, 0x54);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, GetSurfaceDesc, 0x58);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, Initialize, 0x5c);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, IsLost, 0x60);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, Lock, 0x64);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, ReleaseDC, 0x68);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, Restore, 0x6c);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, SetClipper, 0x70);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, SetColorKey, 0x74);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, SetOverlayPosition, 0x78);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, SetPalette, 0x7c);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, Unlock, 0x80);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, UpdateOverlay, 0x84);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, UpdateOverlayDisplay, 0x88);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, UpdateOverlayZOrder, 0x8c);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, GetDDInterface, 0x90);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, PageLock, 0x94);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, PageUnlock, 0x98);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, SetSurfaceDesc, 0x9c);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, SetPrivateData, 0xa0);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, GetPrivateData, 0xa4);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, FreePrivateData, 0xa8);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, GetUniquenessValue, 0xac);
RS3D_CHECK_OFFSET(IDirectDrawSurface4Vtbl, ChangeUniquenessValue, 0xb0);

typedef HRESULT __stdcall _func_1_conflict18(IDirectDrawSurface *This, IID *riid, void **ppvObject);   /* the database's `_func_1.conflict18` */

typedef DDSURFACEDESC *LPDDSURFACEDESC;

typedef IDirectDrawSurface *LPDIRECTDRAWSURFACE;

typedef HRESULT __stdcall LPDDENUMSURFACESCALLBACK_func(LPDIRECTDRAWSURFACE, LPDDSURFACEDESC, LPVOID);   /* the database's `LPDDENUMSURFACESCALLBACK` */

typedef LPDDENUMSURFACESCALLBACK_func *LPDDENUMSURFACESCALLBACK;

typedef HRESULT __stdcall _func_10_conflict5(IDirectDrawSurface *This, LPVOID lpContext, LPDDENUMSURFACESCALLBACK lpEnumSurfacesCallback);   /* the database's `_func_10.conflict5` */

typedef HRESULT __stdcall _func_11_conflict5(IDirectDrawSurface *This, DWORD dwFlags, LPVOID lpContext, LPDDENUMSURFACESCALLBACK lpfnCallback);   /* the database's `_func_11.conflict5` */

typedef HRESULT __stdcall _func_12_conflict4(IDirectDrawSurface *This, LPDIRECTDRAWSURFACE lpDDSurfaceTargetOverride, DWORD dwFlags);   /* the database's `_func_12.conflict4` */

typedef DDSCAPS *LPDDSCAPS;

typedef HRESULT __stdcall _func_13_conflict4(IDirectDrawSurface *This, LPDDSCAPS lpDDSCaps, LPDIRECTDRAWSURFACE *lplpDDAttachedSurface);   /* the database's `_func_13.conflict4` */

typedef HRESULT __stdcall _func_14_conflict4(IDirectDrawSurface *This, DWORD dwFlags);   /* the database's `_func_14.conflict4` */

typedef HRESULT __stdcall _func_15_conflict4(IDirectDrawSurface *This, LPDDSCAPS lpDDSCaps);   /* the database's `_func_15.conflict4` */

typedef HRESULT __stdcall _func_16_conflict4(IDirectDrawSurface *This, LPDIRECTDRAWCLIPPER *lplpDDClipper);   /* the database's `_func_16.conflict4` */

typedef HRESULT __stdcall _func_17_conflict4(IDirectDrawSurface *This, DWORD dwFlags, LPDDCOLORKEY lpDDColorKey);   /* the database's `_func_17.conflict4` */

typedef HRESULT __stdcall _func_18_conflict4(IDirectDrawSurface *This, HDC *lphDC);   /* the database's `_func_18.conflict4` */

typedef HRESULT __stdcall _func_19_conflict4(IDirectDrawSurface *This, DWORD dwFlags);   /* the database's `_func_19.conflict4` */

typedef ULONG __stdcall _func_2_conflict27(IDirectDrawSurface *This);   /* the database's `_func_2.conflict27` */

typedef HRESULT __stdcall _func_20_conflict4(IDirectDrawSurface *This, LPLONG lplX, LPLONG lplY);   /* the database's `_func_20.conflict4` */

typedef HRESULT __stdcall _func_21_conflict4(IDirectDrawSurface *This, LPDIRECTDRAWPALETTE *lplpDDPalette);   /* the database's `_func_21.conflict4` */

typedef HRESULT __stdcall _func_22_conflict4(IDirectDrawSurface *This, LPDDPIXELFORMAT lpDDPixelFormat);   /* the database's `_func_22.conflict4` */

typedef HRESULT __stdcall _func_23_conflict4(IDirectDrawSurface *This, LPDDSURFACEDESC lpDDSurfaceDesc);   /* the database's `_func_23.conflict4` */

typedef HRESULT __stdcall _func_24_conflict3(IDirectDrawSurface *This, LPDIRECTDRAW lpDD, LPDDSURFACEDESC lpDDSurfaceDesc);   /* the database's `_func_24.conflict3` */

typedef HRESULT __stdcall _func_25_conflict2(IDirectDrawSurface *This);   /* the database's `_func_25.conflict2` */

typedef HRESULT __stdcall _func_26_conflict1(IDirectDrawSurface *This, LPRECT lpDestRect, LPDDSURFACEDESC lpDDSurfaceDesc, DWORD dwFlags, HANDLE hEvent);   /* the database's `_func_26.conflict1` */

typedef HRESULT __stdcall _func_27_conflict1(IDirectDrawSurface *This, HDC hDC);   /* the database's `_func_27.conflict1` */

typedef HRESULT __stdcall _func_28_conflict1(IDirectDrawSurface *This);   /* the database's `_func_28.conflict1` */

typedef HRESULT __stdcall _func_29_conflict(IDirectDrawSurface *This, LPDIRECTDRAWCLIPPER lpDDClipper);   /* the database's `_func_29.conflict` */

typedef ULONG __stdcall _func_3_conflict13(IDirectDrawSurface *This);   /* the database's `_func_3.conflict13` */

typedef HRESULT __stdcall _func_30_conflict(IDirectDrawSurface *This, DWORD dwFlags, LPDDCOLORKEY lpDDColorKey);   /* the database's `_func_30.conflict` */

typedef HRESULT __stdcall _func_31(IDirectDrawSurface *This, LONG lX, LONG lY);

typedef HRESULT __stdcall _func_32(IDirectDrawSurface *This, LPDIRECTDRAWPALETTE lpDDPalette);

typedef HRESULT __stdcall _func_33(IDirectDrawSurface *This, LPVOID lpSurfaceData);

typedef HRESULT __stdcall _func_34(IDirectDrawSurface *This, LPRECT lpSrcRect, LPDIRECTDRAWSURFACE lpDDDestSurface, LPRECT lpDestRect, DWORD dwFlags, LPDDOVERLAYFX lpDDOverlayFx);

typedef HRESULT __stdcall _func_35(IDirectDrawSurface *This, DWORD dwFlags);

typedef HRESULT __stdcall _func_36(IDirectDrawSurface *This, DWORD dwFlags, LPDIRECTDRAWSURFACE lpDDSReference);

typedef HRESULT __stdcall _func_4_conflict12(IDirectDrawSurface *This, LPDIRECTDRAWSURFACE lpDDSAttachedSurface);   /* the database's `_func_4.conflict12` */

typedef HRESULT __stdcall _func_5_conflict10(IDirectDrawSurface *This, LPRECT lpRect);   /* the database's `_func_5.conflict10` */

typedef HRESULT __stdcall _func_6_conflict8(IDirectDrawSurface *This, LPRECT lpDestRect, LPDIRECTDRAWSURFACE lpDDSrcSurface, LPRECT lpSrcRect, DWORD dwFlags, LPDDBLTFX lpDDBltFx);   /* the database's `_func_6.conflict8` */

typedef HRESULT __stdcall _func_7_conflict8(IDirectDrawSurface *This, LPDDBLTBATCH lpDDBltBatch, DWORD dwCount, DWORD dwFlags);   /* the database's `_func_7.conflict8` */

typedef HRESULT __stdcall _func_8_conflict6(IDirectDrawSurface *This, DWORD dwX, DWORD dwY, LPDIRECTDRAWSURFACE lpDDSrcSurface, LPRECT lpSrcRect, DWORD dwTrans);   /* the database's `_func_8.conflict6` */

typedef HRESULT __stdcall _func_9_conflict6(IDirectDrawSurface *This, DWORD dwFlags, LPDIRECTDRAWSURFACE lpDDSAttachedSurface);   /* the database's `_func_9.conflict6` */

struct IDirectDrawSurfaceVtbl {
    _func_1_conflict18 *QueryInterface;   /* 0x0 */
    _func_2_conflict27 *AddRef;   /* 0x4 */
    _func_3_conflict13 *Release;   /* 0x8 */
    _func_4_conflict12 *AddAttachedSurface;   /* 0xc */
    _func_5_conflict10 *AddOverlayDirtyRect;   /* 0x10 */
    _func_6_conflict8 *Blt;   /* 0x14 */
    _func_7_conflict8 *BltBatch;   /* 0x18 */
    _func_8_conflict6 *BltFast;   /* 0x1c */
    _func_9_conflict6 *DeleteAttachedSurface;   /* 0x20 */
    _func_10_conflict5 *EnumAttachedSurfaces;   /* 0x24 */
    _func_11_conflict5 *EnumOverlayZOrders;   /* 0x28 */
    _func_12_conflict4 *Flip;   /* 0x2c */
    _func_13_conflict4 *GetAttachedSurface;   /* 0x30 */
    _func_14_conflict4 *GetBltStatus;   /* 0x34 */
    _func_15_conflict4 *GetCaps;   /* 0x38 */
    _func_16_conflict4 *GetClipper;   /* 0x3c */
    _func_17_conflict4 *GetColorKey;   /* 0x40 */
    _func_18_conflict4 *GetDC;   /* 0x44 */
    _func_19_conflict4 *GetFlipStatus;   /* 0x48 */
    _func_20_conflict4 *GetOverlayPosition;   /* 0x4c */
    _func_21_conflict4 *GetPalette;   /* 0x50 */
    _func_22_conflict4 *GetPixelFormat;   /* 0x54 */
    _func_23_conflict4 *GetSurfaceDesc;   /* 0x58 */
    _func_24_conflict3 *Initialize;   /* 0x5c */
    _func_25_conflict2 *IsLost;   /* 0x60 */
    _func_26_conflict1 *Lock;   /* 0x64 */
    _func_27_conflict1 *ReleaseDC;   /* 0x68 */
    _func_28_conflict1 *Restore;   /* 0x6c */
    _func_29_conflict *SetClipper;   /* 0x70 */
    _func_30_conflict *SetColorKey;   /* 0x74 */
    _func_31 *SetOverlayPosition;   /* 0x78 */
    _func_32 *SetPalette;   /* 0x7c */
    _func_33 *Unlock;   /* 0x80 */
    _func_34 *UpdateOverlay;   /* 0x84 */
    _func_35 *UpdateOverlayDisplay;   /* 0x88 */
    _func_36 *UpdateOverlayZOrder;   /* 0x8c */
};
RS3D_CHECK_SIZE(IDirectDrawSurfaceVtbl, 0x90);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, QueryInterface, 0x0);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, AddRef, 0x4);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, Release, 0x8);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, AddAttachedSurface, 0xc);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, AddOverlayDirtyRect, 0x10);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, Blt, 0x14);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, BltBatch, 0x18);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, BltFast, 0x1c);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, DeleteAttachedSurface, 0x20);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, EnumAttachedSurfaces, 0x24);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, EnumOverlayZOrders, 0x28);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, Flip, 0x2c);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, GetAttachedSurface, 0x30);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, GetBltStatus, 0x34);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, GetCaps, 0x38);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, GetClipper, 0x3c);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, GetColorKey, 0x40);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, GetDC, 0x44);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, GetFlipStatus, 0x48);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, GetOverlayPosition, 0x4c);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, GetPalette, 0x50);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, GetPixelFormat, 0x54);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, GetSurfaceDesc, 0x58);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, Initialize, 0x5c);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, IsLost, 0x60);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, Lock, 0x64);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, ReleaseDC, 0x68);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, Restore, 0x6c);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, SetClipper, 0x70);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, SetColorKey, 0x74);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, SetOverlayPosition, 0x78);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, SetPalette, 0x7c);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, Unlock, 0x80);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, UpdateOverlay, 0x84);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, UpdateOverlayDisplay, 0x88);
RS3D_CHECK_OFFSET(IDirectDrawSurfaceVtbl, UpdateOverlayZOrder, 0x8c);

typedef HRESULT __stdcall _func_1_conflict13(IDirectDraw *This, IID *riid, void **ppvObject);   /* the database's `_func_1.conflict13` */

typedef HRESULT __stdcall _func_10_conflict(IDirectDraw *This, DWORD dwFlags, LPDDSURFACEDESC lpDDSD, LPVOID lpContext, LPDDENUMSURFACESCALLBACK lpEnumSurfacesCallback);   /* the database's `_func_10.conflict` */

typedef HRESULT __stdcall _func_11_conflict(IDirectDraw *This);   /* the database's `_func_11.conflict` */

typedef HRESULT __stdcall _func_12(IDirectDraw *This, LPDDCAPS lpDDDriverCaps, LPDDCAPS lpDDHELCaps);

typedef HRESULT __stdcall _func_13(IDirectDraw *This, LPDDSURFACEDESC lpDDSurfaceDesc);

typedef HRESULT __stdcall _func_14(IDirectDraw *This, LPDWORD lpNumCodes, LPDWORD lpCodes);

typedef HRESULT __stdcall _func_15(IDirectDraw *This, LPDIRECTDRAWSURFACE *lplpGDIDDSurface);

typedef HRESULT __stdcall _func_16(IDirectDraw *This, LPDWORD lpdwFrequency);

typedef HRESULT __stdcall _func_17(IDirectDraw *This, LPDWORD lpdwScanLine);

typedef HRESULT __stdcall _func_18(IDirectDraw *This, WINBOOL *lpbIsInVB);

typedef HRESULT __stdcall _func_19(IDirectDraw *This, GUID *lpGUID);

typedef ULONG __stdcall _func_2_conflict22(IDirectDraw *This);   /* the database's `_func_2.conflict22` */

typedef HRESULT __stdcall _func_20(IDirectDraw *This);

typedef HRESULT __stdcall _func_21(IDirectDraw *This, HWND hWnd, DWORD dwFlags);

typedef HRESULT __stdcall _func_22(IDirectDraw *This, DWORD dwWidth, DWORD dwHeight, DWORD dwBPP);

typedef HRESULT __stdcall _func_23(IDirectDraw *This, DWORD dwFlags, HANDLE hEvent);

typedef ULONG __stdcall _func_3_conflict8(IDirectDraw *This);   /* the database's `_func_3.conflict8` */

typedef HRESULT __stdcall _func_4_conflict7(IDirectDraw *This);   /* the database's `_func_4.conflict7` */

typedef HRESULT __stdcall _func_5_conflict5(IDirectDraw *This, DWORD dwFlags, LPDIRECTDRAWCLIPPER *lplpDDClipper, IUnknown *pUnkOuter);   /* the database's `_func_5.conflict5` */

typedef HRESULT __stdcall _func_6_conflict3(IDirectDraw *This, DWORD dwFlags, LPPALETTEENTRY lpColorTable, LPDIRECTDRAWPALETTE *lplpDDPalette, IUnknown *pUnkOuter);   /* the database's `_func_6.conflict3` */

typedef HRESULT __stdcall _func_7_conflict3(IDirectDraw *This, LPDDSURFACEDESC lpDDSurfaceDesc, LPDIRECTDRAWSURFACE *lplpDDSurface, IUnknown *pUnkOuter);   /* the database's `_func_7.conflict3` */

typedef HRESULT __stdcall _func_8_conflict1(IDirectDraw *This, LPDIRECTDRAWSURFACE lpDDSurface, LPDIRECTDRAWSURFACE *lplpDupDDSurface);   /* the database's `_func_8.conflict1` */

typedef HRESULT __stdcall LPDDENUMMODESCALLBACK_func(LPDDSURFACEDESC, LPVOID);   /* the database's `LPDDENUMMODESCALLBACK` */

typedef LPDDENUMMODESCALLBACK_func *LPDDENUMMODESCALLBACK;

typedef HRESULT __stdcall _func_9_conflict1(IDirectDraw *This, DWORD dwFlags, LPDDSURFACEDESC lpDDSurfaceDesc, LPVOID lpContext, LPDDENUMMODESCALLBACK lpEnumModesCallback);   /* the database's `_func_9.conflict1` */

struct IDirectDrawVtbl {
    _func_1_conflict13 *QueryInterface;   /* 0x0 */
    _func_2_conflict22 *AddRef;   /* 0x4 */
    _func_3_conflict8 *Release;   /* 0x8 */
    _func_4_conflict7 *Compact;   /* 0xc */
    _func_5_conflict5 *CreateClipper;   /* 0x10 */
    _func_6_conflict3 *CreatePalette;   /* 0x14 */
    _func_7_conflict3 *CreateSurface;   /* 0x18 */
    _func_8_conflict1 *DuplicateSurface;   /* 0x1c */
    _func_9_conflict1 *EnumDisplayModes;   /* 0x20 */
    _func_10_conflict *EnumSurfaces;   /* 0x24 */
    _func_11_conflict *FlipToGDISurface;   /* 0x28 */
    _func_12 *GetCaps;   /* 0x2c */
    _func_13 *GetDisplayMode;   /* 0x30 */
    _func_14 *GetFourCCCodes;   /* 0x34 */
    _func_15 *GetGDISurface;   /* 0x38 */
    _func_16 *GetMonitorFrequency;   /* 0x3c */
    _func_17 *GetScanLine;   /* 0x40 */
    _func_18 *GetVerticalBlankStatus;   /* 0x44 */
    _func_19 *Initialize;   /* 0x48 */
    _func_20 *RestoreDisplayMode;   /* 0x4c */
    _func_21 *SetCooperativeLevel;   /* 0x50 */
    _func_22 *SetDisplayMode;   /* 0x54 */
    _func_23 *WaitForVerticalBlank;   /* 0x58 */
};
RS3D_CHECK_SIZE(IDirectDrawVtbl, 0x5c);
RS3D_CHECK_OFFSET(IDirectDrawVtbl, QueryInterface, 0x0);
RS3D_CHECK_OFFSET(IDirectDrawVtbl, AddRef, 0x4);
RS3D_CHECK_OFFSET(IDirectDrawVtbl, Release, 0x8);
RS3D_CHECK_OFFSET(IDirectDrawVtbl, Compact, 0xc);
RS3D_CHECK_OFFSET(IDirectDrawVtbl, CreateClipper, 0x10);
RS3D_CHECK_OFFSET(IDirectDrawVtbl, CreatePalette, 0x14);
RS3D_CHECK_OFFSET(IDirectDrawVtbl, CreateSurface, 0x18);
RS3D_CHECK_OFFSET(IDirectDrawVtbl, DuplicateSurface, 0x1c);
RS3D_CHECK_OFFSET(IDirectDrawVtbl, EnumDisplayModes, 0x20);
RS3D_CHECK_OFFSET(IDirectDrawVtbl, EnumSurfaces, 0x24);
RS3D_CHECK_OFFSET(IDirectDrawVtbl, FlipToGDISurface, 0x28);
RS3D_CHECK_OFFSET(IDirectDrawVtbl, GetCaps, 0x2c);
RS3D_CHECK_OFFSET(IDirectDrawVtbl, GetDisplayMode, 0x30);
RS3D_CHECK_OFFSET(IDirectDrawVtbl, GetFourCCCodes, 0x34);
RS3D_CHECK_OFFSET(IDirectDrawVtbl, GetGDISurface, 0x38);
RS3D_CHECK_OFFSET(IDirectDrawVtbl, GetMonitorFrequency, 0x3c);
RS3D_CHECK_OFFSET(IDirectDrawVtbl, GetScanLine, 0x40);
RS3D_CHECK_OFFSET(IDirectDrawVtbl, GetVerticalBlankStatus, 0x44);
RS3D_CHECK_OFFSET(IDirectDrawVtbl, Initialize, 0x48);
RS3D_CHECK_OFFSET(IDirectDrawVtbl, RestoreDisplayMode, 0x4c);
RS3D_CHECK_OFFSET(IDirectDrawVtbl, SetCooperativeLevel, 0x50);
RS3D_CHECK_OFFSET(IDirectDrawVtbl, SetDisplayMode, 0x54);
RS3D_CHECK_OFFSET(IDirectDrawVtbl, WaitForVerticalBlank, 0x58);

struct IDirectInputA {
    IDirectInputAVtbl *lpVtbl;   /* 0x0 */
};
RS3D_CHECK_SIZE(IDirectInputA, 0x4);
RS3D_CHECK_OFFSET(IDirectInputA, lpVtbl, 0x0);

typedef HRESULT __stdcall _func_1_conflict50(IDirectInputA *This, IID *riid, void **ppvObject);   /* the database's `_func_1.conflict50` */

typedef ULONG __stdcall _func_2_conflict59(IDirectInputA *This);   /* the database's `_func_2.conflict59` */

typedef ULONG __stdcall _func_3_conflict45(IDirectInputA *This);   /* the database's `_func_3.conflict45` */

typedef IDirectInputDeviceA *LPDIRECTINPUTDEVICEA;

typedef IUnknown *LPUNKNOWN;

typedef HRESULT __stdcall _func_4_conflict44(IDirectInputA *This, GUID *rguid, LPDIRECTINPUTDEVICEA *lplpDirectInputDevice, LPUNKNOWN pUnkOuter);   /* the database's `_func_4.conflict44` */

typedef DIDEVICEINSTANCEA *LPCDIDEVICEINSTANCEA;

typedef WINBOOL __stdcall LPDIENUMDEVICESCALLBACKA_func(LPCDIDEVICEINSTANCEA lpddi, LPVOID pvRef);   /* the database's `LPDIENUMDEVICESCALLBACKA` */

typedef LPDIENUMDEVICESCALLBACKA_func *LPDIENUMDEVICESCALLBACKA;

typedef HRESULT __stdcall _func_5_conflict42(IDirectInputA *This, DWORD dwDevType, LPDIENUMDEVICESCALLBACKA lpCallback, LPVOID pvRef, DWORD dwFlags);   /* the database's `_func_5.conflict42` */

typedef HRESULT __stdcall _func_6_conflict38(IDirectInputA *This, GUID *rguidInstance);   /* the database's `_func_6.conflict38` */

typedef HRESULT __stdcall _func_7_conflict34(IDirectInputA *This, HWND hwndOwner, DWORD dwFlags);   /* the database's `_func_7.conflict34` */

typedef HRESULT __stdcall _func_8_conflict32(IDirectInputA *This, HINSTANCE hinst, DWORD dwVersion);   /* the database's `_func_8.conflict32` */

struct IDirectInputAVtbl {
    _func_1_conflict50 *QueryInterface;   /* 0x0 */
    _func_2_conflict59 *AddRef;   /* 0x4 */
    _func_3_conflict45 *Release;   /* 0x8 */
    _func_4_conflict44 *CreateDevice;   /* 0xc */
    _func_5_conflict42 *EnumDevices;   /* 0x10 */
    _func_6_conflict38 *GetDeviceStatus;   /* 0x14 */
    _func_7_conflict34 *RunControlPanel;   /* 0x18 */
    _func_8_conflict32 *Initialize;   /* 0x1c */
};
RS3D_CHECK_SIZE(IDirectInputAVtbl, 0x20);
RS3D_CHECK_OFFSET(IDirectInputAVtbl, QueryInterface, 0x0);
RS3D_CHECK_OFFSET(IDirectInputAVtbl, AddRef, 0x4);
RS3D_CHECK_OFFSET(IDirectInputAVtbl, Release, 0x8);
RS3D_CHECK_OFFSET(IDirectInputAVtbl, CreateDevice, 0xc);
RS3D_CHECK_OFFSET(IDirectInputAVtbl, EnumDevices, 0x10);
RS3D_CHECK_OFFSET(IDirectInputAVtbl, GetDeviceStatus, 0x14);
RS3D_CHECK_OFFSET(IDirectInputAVtbl, RunControlPanel, 0x18);
RS3D_CHECK_OFFSET(IDirectInputAVtbl, Initialize, 0x1c);

struct IDirectInputDevice2A {
    IDirectInputDevice2AVtbl *lpVtbl;   /* 0x0 */
};
RS3D_CHECK_SIZE(IDirectInputDevice2A, 0x4);
RS3D_CHECK_OFFSET(IDirectInputDevice2A, lpVtbl, 0x0);

typedef HRESULT __stdcall _func_1_conflict48(IDirectInputDevice2A *This, IID *riid, void **ppvObject);   /* the database's `_func_1.conflict48` */

typedef HRESULT __stdcall _func_10_conflict22(IDirectInputDevice2A *This, DWORD cbData, LPVOID lpvData);   /* the database's `_func_10.conflict22` */

typedef DIDEVICEOBJECTDATA *LPDIDEVICEOBJECTDATA;

typedef HRESULT __stdcall _func_11_conflict21(IDirectInputDevice2A *This, DWORD cbObjectData, LPDIDEVICEOBJECTDATA rgdod, LPDWORD pdwInOut, DWORD dwFlags);   /* the database's `_func_11.conflict21` */

typedef DIDATAFORMAT *LPCDIDATAFORMAT;

typedef HRESULT __stdcall _func_12_conflict20(IDirectInputDevice2A *This, LPCDIDATAFORMAT lpdf);   /* the database's `_func_12.conflict20` */

typedef HRESULT __stdcall _func_13_conflict19(IDirectInputDevice2A *This, HANDLE hEvent);   /* the database's `_func_13.conflict19` */

typedef HRESULT __stdcall _func_14_conflict18(IDirectInputDevice2A *This, HWND hwnd, DWORD dwFlags);   /* the database's `_func_14.conflict18` */

typedef DIDEVICEOBJECTINSTANCEA *LPDIDEVICEOBJECTINSTANCEA;

typedef HRESULT __stdcall _func_15_conflict18(IDirectInputDevice2A *This, LPDIDEVICEOBJECTINSTANCEA pdidoi, DWORD dwObj, DWORD dwHow);   /* the database's `_func_15.conflict18` */

typedef DIDEVICEINSTANCEA *LPDIDEVICEINSTANCEA;

typedef HRESULT __stdcall _func_16_conflict18(IDirectInputDevice2A *This, LPDIDEVICEINSTANCEA pdidi);   /* the database's `_func_16.conflict18` */

typedef HRESULT __stdcall _func_17_conflict17(IDirectInputDevice2A *This, HWND hwndOwner, DWORD dwFlags);   /* the database's `_func_17.conflict17` */

typedef HRESULT __stdcall _func_18_conflict17(IDirectInputDevice2A *This, HINSTANCE hinst, DWORD dwVersion, GUID *rguid);   /* the database's `_func_18.conflict17` */

typedef DIEFFECT *LPCDIEFFECT;

typedef IDirectInputEffect *LPDIRECTINPUTEFFECT;

typedef HRESULT __stdcall _func_19_conflict14(IDirectInputDevice2A *This, GUID *rguid, LPCDIEFFECT lpeff, LPDIRECTINPUTEFFECT *ppdeff, LPUNKNOWN punkOuter);   /* the database's `_func_19.conflict14` */

typedef ULONG __stdcall _func_2_conflict57(IDirectInputDevice2A *This);   /* the database's `_func_2.conflict57` */

typedef DIEFFECTINFOA *LPCDIEFFECTINFOA;

typedef WINBOOL __stdcall LPDIENUMEFFECTSCALLBACKA_func(LPCDIEFFECTINFOA pdei, LPVOID pvRef);   /* the database's `LPDIENUMEFFECTSCALLBACKA` */

typedef LPDIENUMEFFECTSCALLBACKA_func *LPDIENUMEFFECTSCALLBACKA;

typedef HRESULT __stdcall _func_20_conflict14(IDirectInputDevice2A *This, LPDIENUMEFFECTSCALLBACKA lpCallback, LPVOID pvRef, DWORD dwEffType);   /* the database's `_func_20.conflict14` */

typedef DIEFFECTINFOA *LPDIEFFECTINFOA;

typedef HRESULT __stdcall _func_21_conflict14(IDirectInputDevice2A *This, LPDIEFFECTINFOA pdei, GUID *rguid);   /* the database's `_func_21.conflict14` */

typedef HRESULT __stdcall _func_22_conflict13(IDirectInputDevice2A *This, LPDWORD pdwOut);   /* the database's `_func_22.conflict13` */

typedef HRESULT __stdcall _func_23_conflict12(IDirectInputDevice2A *This, DWORD dwFlags);   /* the database's `_func_23.conflict12` */

typedef WINBOOL __stdcall LPDIENUMCREATEDEFFECTOBJECTSCALLBACK_func(LPDIRECTINPUTEFFECT, LPVOID);   /* the database's `LPDIENUMCREATEDEFFECTOBJECTSCALLBACK` */

typedef LPDIENUMCREATEDEFFECTOBJECTSCALLBACK_func *LPDIENUMCREATEDEFFECTOBJECTSCALLBACK;

typedef HRESULT __stdcall _func_24_conflict11(IDirectInputDevice2A *This, LPDIENUMCREATEDEFFECTOBJECTSCALLBACK lpCallback, LPVOID pvRef, DWORD fl);   /* the database's `_func_24.conflict11` */

typedef DIEFFESCAPE *LPDIEFFESCAPE;

typedef HRESULT __stdcall _func_25_conflict10(IDirectInputDevice2A *This, LPDIEFFESCAPE pesc);   /* the database's `_func_25.conflict10` */

typedef HRESULT __stdcall _func_26_conflict9(IDirectInputDevice2A *This);   /* the database's `_func_26.conflict9` */

typedef DIDEVICEOBJECTDATA *LPCDIDEVICEOBJECTDATA;

typedef HRESULT __stdcall _func_27_conflict9(IDirectInputDevice2A *This, DWORD cbObjectData, LPCDIDEVICEOBJECTDATA rgdod, LPDWORD pdwInOut, DWORD fl);   /* the database's `_func_27.conflict9` */

typedef ULONG __stdcall _func_3_conflict43(IDirectInputDevice2A *This);   /* the database's `_func_3.conflict43` */

typedef DIDEVCAPS *LPDIDEVCAPS;

typedef HRESULT __stdcall _func_4_conflict42(IDirectInputDevice2A *This, LPDIDEVCAPS lpDIDevCaps);   /* the database's `_func_4.conflict42` */

typedef DIDEVICEOBJECTINSTANCEA *LPCDIDEVICEOBJECTINSTANCEA;

typedef WINBOOL __stdcall LPDIENUMDEVICEOBJECTSCALLBACKA_func(LPCDIDEVICEOBJECTINSTANCEA, LPVOID);   /* the database's `LPDIENUMDEVICEOBJECTSCALLBACKA` */

typedef LPDIENUMDEVICEOBJECTSCALLBACKA_func *LPDIENUMDEVICEOBJECTSCALLBACKA;

typedef HRESULT __stdcall _func_5_conflict40(IDirectInputDevice2A *This, LPDIENUMDEVICEOBJECTSCALLBACKA lpCallback, LPVOID pvRef, DWORD dwFlags);   /* the database's `_func_5.conflict40` */

typedef DIPROPHEADER *LPDIPROPHEADER;

typedef HRESULT __stdcall _func_6_conflict36(IDirectInputDevice2A *This, GUID *rguidProp, LPDIPROPHEADER pdiph);   /* the database's `_func_6.conflict36` */

typedef DIPROPHEADER *LPCDIPROPHEADER;

typedef HRESULT __stdcall _func_7_conflict32(IDirectInputDevice2A *This, GUID *rguidProp, LPCDIPROPHEADER pdiph);   /* the database's `_func_7.conflict32` */

typedef HRESULT __stdcall _func_8_conflict30(IDirectInputDevice2A *This);   /* the database's `_func_8.conflict30` */

typedef HRESULT __stdcall _func_9_conflict27(IDirectInputDevice2A *This);   /* the database's `_func_9.conflict27` */

struct IDirectInputDevice2AVtbl {
    _func_1_conflict48 *QueryInterface;   /* 0x0 */
    _func_2_conflict57 *AddRef;   /* 0x4 */
    _func_3_conflict43 *Release;   /* 0x8 */
    _func_4_conflict42 *GetCapabilities;   /* 0xc */
    _func_5_conflict40 *EnumObjects;   /* 0x10 */
    _func_6_conflict36 *GetProperty;   /* 0x14 */
    _func_7_conflict32 *SetProperty;   /* 0x18 */
    _func_8_conflict30 *Acquire;   /* 0x1c */
    _func_9_conflict27 *Unacquire;   /* 0x20 */
    _func_10_conflict22 *GetDeviceState;   /* 0x24 */
    _func_11_conflict21 *GetDeviceData;   /* 0x28 */
    _func_12_conflict20 *SetDataFormat;   /* 0x2c */
    _func_13_conflict19 *SetEventNotification;   /* 0x30 */
    _func_14_conflict18 *SetCooperativeLevel;   /* 0x34 */
    _func_15_conflict18 *GetObjectInfo;   /* 0x38 */
    _func_16_conflict18 *GetDeviceInfo;   /* 0x3c */
    _func_17_conflict17 *RunControlPanel;   /* 0x40 */
    _func_18_conflict17 *Initialize;   /* 0x44 */
    _func_19_conflict14 *CreateEffect;   /* 0x48 */
    _func_20_conflict14 *EnumEffects;   /* 0x4c */
    _func_21_conflict14 *GetEffectInfo;   /* 0x50 */
    _func_22_conflict13 *GetForceFeedbackState;   /* 0x54 */
    _func_23_conflict12 *SendForceFeedbackCommand;   /* 0x58 */
    _func_24_conflict11 *EnumCreatedEffectObjects;   /* 0x5c */
    _func_25_conflict10 *Escape;   /* 0x60 */
    _func_26_conflict9 *Poll;   /* 0x64 */
    _func_27_conflict9 *SendDeviceData;   /* 0x68 */
};
RS3D_CHECK_SIZE(IDirectInputDevice2AVtbl, 0x6c);
RS3D_CHECK_OFFSET(IDirectInputDevice2AVtbl, QueryInterface, 0x0);
RS3D_CHECK_OFFSET(IDirectInputDevice2AVtbl, AddRef, 0x4);
RS3D_CHECK_OFFSET(IDirectInputDevice2AVtbl, Release, 0x8);
RS3D_CHECK_OFFSET(IDirectInputDevice2AVtbl, GetCapabilities, 0xc);
RS3D_CHECK_OFFSET(IDirectInputDevice2AVtbl, EnumObjects, 0x10);
RS3D_CHECK_OFFSET(IDirectInputDevice2AVtbl, GetProperty, 0x14);
RS3D_CHECK_OFFSET(IDirectInputDevice2AVtbl, SetProperty, 0x18);
RS3D_CHECK_OFFSET(IDirectInputDevice2AVtbl, Acquire, 0x1c);
RS3D_CHECK_OFFSET(IDirectInputDevice2AVtbl, Unacquire, 0x20);
RS3D_CHECK_OFFSET(IDirectInputDevice2AVtbl, GetDeviceState, 0x24);
RS3D_CHECK_OFFSET(IDirectInputDevice2AVtbl, GetDeviceData, 0x28);
RS3D_CHECK_OFFSET(IDirectInputDevice2AVtbl, SetDataFormat, 0x2c);
RS3D_CHECK_OFFSET(IDirectInputDevice2AVtbl, SetEventNotification, 0x30);
RS3D_CHECK_OFFSET(IDirectInputDevice2AVtbl, SetCooperativeLevel, 0x34);
RS3D_CHECK_OFFSET(IDirectInputDevice2AVtbl, GetObjectInfo, 0x38);
RS3D_CHECK_OFFSET(IDirectInputDevice2AVtbl, GetDeviceInfo, 0x3c);
RS3D_CHECK_OFFSET(IDirectInputDevice2AVtbl, RunControlPanel, 0x40);
RS3D_CHECK_OFFSET(IDirectInputDevice2AVtbl, Initialize, 0x44);
RS3D_CHECK_OFFSET(IDirectInputDevice2AVtbl, CreateEffect, 0x48);
RS3D_CHECK_OFFSET(IDirectInputDevice2AVtbl, EnumEffects, 0x4c);
RS3D_CHECK_OFFSET(IDirectInputDevice2AVtbl, GetEffectInfo, 0x50);
RS3D_CHECK_OFFSET(IDirectInputDevice2AVtbl, GetForceFeedbackState, 0x54);
RS3D_CHECK_OFFSET(IDirectInputDevice2AVtbl, SendForceFeedbackCommand, 0x58);
RS3D_CHECK_OFFSET(IDirectInputDevice2AVtbl, EnumCreatedEffectObjects, 0x5c);
RS3D_CHECK_OFFSET(IDirectInputDevice2AVtbl, Escape, 0x60);
RS3D_CHECK_OFFSET(IDirectInputDevice2AVtbl, Poll, 0x64);
RS3D_CHECK_OFFSET(IDirectInputDevice2AVtbl, SendDeviceData, 0x68);

struct IDirectInputDeviceA {
    IDirectInputDeviceAVtbl *lpVtbl;   /* 0x0 */
};
RS3D_CHECK_SIZE(IDirectInputDeviceA, 0x4);
RS3D_CHECK_OFFSET(IDirectInputDeviceA, lpVtbl, 0x0);

typedef HRESULT __stdcall _func_1_conflict46(IDirectInputDeviceA *This, IID *riid, void **ppvObject);   /* the database's `_func_1.conflict46` */

typedef HRESULT __stdcall _func_10_conflict20(IDirectInputDeviceA *This, DWORD cbData, LPVOID lpvData);   /* the database's `_func_10.conflict20` */

typedef HRESULT __stdcall _func_11_conflict19(IDirectInputDeviceA *This, DWORD cbObjectData, LPDIDEVICEOBJECTDATA rgdod, LPDWORD pdwInOut, DWORD dwFlags);   /* the database's `_func_11.conflict19` */

typedef HRESULT __stdcall _func_12_conflict18(IDirectInputDeviceA *This, LPCDIDATAFORMAT lpdf);   /* the database's `_func_12.conflict18` */

typedef HRESULT __stdcall _func_13_conflict17(IDirectInputDeviceA *This, HANDLE hEvent);   /* the database's `_func_13.conflict17` */

typedef HRESULT __stdcall _func_14_conflict16(IDirectInputDeviceA *This, HWND hwnd, DWORD dwFlags);   /* the database's `_func_14.conflict16` */

typedef HRESULT __stdcall _func_15_conflict16(IDirectInputDeviceA *This, LPDIDEVICEOBJECTINSTANCEA pdidoi, DWORD dwObj, DWORD dwHow);   /* the database's `_func_15.conflict16` */

typedef HRESULT __stdcall _func_16_conflict16(IDirectInputDeviceA *This, LPDIDEVICEINSTANCEA pdidi);   /* the database's `_func_16.conflict16` */

typedef HRESULT __stdcall _func_17_conflict15(IDirectInputDeviceA *This, HWND hwndOwner, DWORD dwFlags);   /* the database's `_func_17.conflict15` */

typedef HRESULT __stdcall _func_18_conflict15(IDirectInputDeviceA *This, HINSTANCE hinst, DWORD dwVersion, GUID *rguid);   /* the database's `_func_18.conflict15` */

typedef ULONG __stdcall _func_2_conflict55(IDirectInputDeviceA *This);   /* the database's `_func_2.conflict55` */

typedef ULONG __stdcall _func_3_conflict41(IDirectInputDeviceA *This);   /* the database's `_func_3.conflict41` */

typedef HRESULT __stdcall _func_4_conflict40(IDirectInputDeviceA *This, LPDIDEVCAPS lpDIDevCaps);   /* the database's `_func_4.conflict40` */

typedef HRESULT __stdcall _func_5_conflict38(IDirectInputDeviceA *This, LPDIENUMDEVICEOBJECTSCALLBACKA lpCallback, LPVOID pvRef, DWORD dwFlags);   /* the database's `_func_5.conflict38` */

typedef HRESULT __stdcall _func_6_conflict34(IDirectInputDeviceA *This, GUID *rguidProp, LPDIPROPHEADER pdiph);   /* the database's `_func_6.conflict34` */

typedef HRESULT __stdcall _func_7_conflict30(IDirectInputDeviceA *This, GUID *rguidProp, LPCDIPROPHEADER pdiph);   /* the database's `_func_7.conflict30` */

typedef HRESULT __stdcall _func_8_conflict28(IDirectInputDeviceA *This);   /* the database's `_func_8.conflict28` */

typedef HRESULT __stdcall _func_9_conflict25(IDirectInputDeviceA *This);   /* the database's `_func_9.conflict25` */

struct IDirectInputDeviceAVtbl {
    _func_1_conflict46 *QueryInterface;   /* 0x0 */
    _func_2_conflict55 *AddRef;   /* 0x4 */
    _func_3_conflict41 *Release;   /* 0x8 */
    _func_4_conflict40 *GetCapabilities;   /* 0xc */
    _func_5_conflict38 *EnumObjects;   /* 0x10 */
    _func_6_conflict34 *GetProperty;   /* 0x14 */
    _func_7_conflict30 *SetProperty;   /* 0x18 */
    _func_8_conflict28 *Acquire;   /* 0x1c */
    _func_9_conflict25 *Unacquire;   /* 0x20 */
    _func_10_conflict20 *GetDeviceState;   /* 0x24 */
    _func_11_conflict19 *GetDeviceData;   /* 0x28 */
    _func_12_conflict18 *SetDataFormat;   /* 0x2c */
    _func_13_conflict17 *SetEventNotification;   /* 0x30 */
    _func_14_conflict16 *SetCooperativeLevel;   /* 0x34 */
    _func_15_conflict16 *GetObjectInfo;   /* 0x38 */
    _func_16_conflict16 *GetDeviceInfo;   /* 0x3c */
    _func_17_conflict15 *RunControlPanel;   /* 0x40 */
    _func_18_conflict15 *Initialize;   /* 0x44 */
};
RS3D_CHECK_SIZE(IDirectInputDeviceAVtbl, 0x48);
RS3D_CHECK_OFFSET(IDirectInputDeviceAVtbl, QueryInterface, 0x0);
RS3D_CHECK_OFFSET(IDirectInputDeviceAVtbl, AddRef, 0x4);
RS3D_CHECK_OFFSET(IDirectInputDeviceAVtbl, Release, 0x8);
RS3D_CHECK_OFFSET(IDirectInputDeviceAVtbl, GetCapabilities, 0xc);
RS3D_CHECK_OFFSET(IDirectInputDeviceAVtbl, EnumObjects, 0x10);
RS3D_CHECK_OFFSET(IDirectInputDeviceAVtbl, GetProperty, 0x14);
RS3D_CHECK_OFFSET(IDirectInputDeviceAVtbl, SetProperty, 0x18);
RS3D_CHECK_OFFSET(IDirectInputDeviceAVtbl, Acquire, 0x1c);
RS3D_CHECK_OFFSET(IDirectInputDeviceAVtbl, Unacquire, 0x20);
RS3D_CHECK_OFFSET(IDirectInputDeviceAVtbl, GetDeviceState, 0x24);
RS3D_CHECK_OFFSET(IDirectInputDeviceAVtbl, GetDeviceData, 0x28);
RS3D_CHECK_OFFSET(IDirectInputDeviceAVtbl, SetDataFormat, 0x2c);
RS3D_CHECK_OFFSET(IDirectInputDeviceAVtbl, SetEventNotification, 0x30);
RS3D_CHECK_OFFSET(IDirectInputDeviceAVtbl, SetCooperativeLevel, 0x34);
RS3D_CHECK_OFFSET(IDirectInputDeviceAVtbl, GetObjectInfo, 0x38);
RS3D_CHECK_OFFSET(IDirectInputDeviceAVtbl, GetDeviceInfo, 0x3c);
RS3D_CHECK_OFFSET(IDirectInputDeviceAVtbl, RunControlPanel, 0x40);
RS3D_CHECK_OFFSET(IDirectInputDeviceAVtbl, Initialize, 0x44);

struct IDirectInputEffect {
    IDirectInputEffectVtbl *lpVtbl;   /* 0x0 */
};
RS3D_CHECK_SIZE(IDirectInputEffect, 0x4);
RS3D_CHECK_OFFSET(IDirectInputEffect, lpVtbl, 0x0);

typedef HRESULT __stdcall _func_1_conflict45(IDirectInputEffect *This, IID *riid, void **ppvObject);   /* the database's `_func_1.conflict45` */

typedef HRESULT __stdcall _func_10_conflict19(IDirectInputEffect *This, LPDWORD pdwFlags);   /* the database's `_func_10.conflict19` */

typedef HRESULT __stdcall _func_11_conflict18(IDirectInputEffect *This);   /* the database's `_func_11.conflict18` */

typedef HRESULT __stdcall _func_12_conflict17(IDirectInputEffect *This);   /* the database's `_func_12.conflict17` */

typedef HRESULT __stdcall _func_13_conflict16(IDirectInputEffect *This, LPDIEFFESCAPE);   /* the database's `_func_13.conflict16` */

typedef ULONG __stdcall _func_2_conflict54(IDirectInputEffect *This);   /* the database's `_func_2.conflict54` */

typedef ULONG __stdcall _func_3_conflict40(IDirectInputEffect *This);   /* the database's `_func_3.conflict40` */

typedef HRESULT __stdcall _func_4_conflict39(IDirectInputEffect *This, HINSTANCE, DWORD, GUID *);   /* the database's `_func_4.conflict39` */

typedef GUID *LPGUID;

typedef HRESULT __stdcall _func_5_conflict37(IDirectInputEffect *This, LPGUID);   /* the database's `_func_5.conflict37` */

typedef DIEFFECT *LPDIEFFECT;

typedef HRESULT __stdcall _func_6_conflict33(IDirectInputEffect *This, LPDIEFFECT, DWORD);   /* the database's `_func_6.conflict33` */

typedef HRESULT __stdcall _func_7_conflict29(IDirectInputEffect *This, LPCDIEFFECT peff, DWORD dwFlags);   /* the database's `_func_7.conflict29` */

typedef HRESULT __stdcall _func_8_conflict27(IDirectInputEffect *This, DWORD, DWORD);   /* the database's `_func_8.conflict27` */

typedef HRESULT __stdcall _func_9_conflict24(IDirectInputEffect *This);   /* the database's `_func_9.conflict24` */

struct IDirectInputEffectVtbl {
    _func_1_conflict45 *QueryInterface;   /* 0x0 */
    _func_2_conflict54 *AddRef;   /* 0x4 */
    _func_3_conflict40 *Release;   /* 0x8 */
    _func_4_conflict39 *Initialize;   /* 0xc */
    _func_5_conflict37 *GetEffectGuid;   /* 0x10 */
    _func_6_conflict33 *GetParameters;   /* 0x14 */
    _func_7_conflict29 *SetParameters;   /* 0x18 */
    _func_8_conflict27 *Start;   /* 0x1c */
    _func_9_conflict24 *Stop;   /* 0x20 */
    _func_10_conflict19 *GetEffectStatus;   /* 0x24 */
    _func_11_conflict18 *Download;   /* 0x28 */
    _func_12_conflict17 *Unload;   /* 0x2c */
    _func_13_conflict16 *Escape;   /* 0x30 */
};
RS3D_CHECK_SIZE(IDirectInputEffectVtbl, 0x34);
RS3D_CHECK_OFFSET(IDirectInputEffectVtbl, QueryInterface, 0x0);
RS3D_CHECK_OFFSET(IDirectInputEffectVtbl, AddRef, 0x4);
RS3D_CHECK_OFFSET(IDirectInputEffectVtbl, Release, 0x8);
RS3D_CHECK_OFFSET(IDirectInputEffectVtbl, Initialize, 0xc);
RS3D_CHECK_OFFSET(IDirectInputEffectVtbl, GetEffectGuid, 0x10);
RS3D_CHECK_OFFSET(IDirectInputEffectVtbl, GetParameters, 0x14);
RS3D_CHECK_OFFSET(IDirectInputEffectVtbl, SetParameters, 0x18);
RS3D_CHECK_OFFSET(IDirectInputEffectVtbl, Start, 0x1c);
RS3D_CHECK_OFFSET(IDirectInputEffectVtbl, Stop, 0x20);
RS3D_CHECK_OFFSET(IDirectInputEffectVtbl, GetEffectStatus, 0x24);
RS3D_CHECK_OFFSET(IDirectInputEffectVtbl, Download, 0x28);
RS3D_CHECK_OFFSET(IDirectInputEffectVtbl, Unload, 0x2c);
RS3D_CHECK_OFFSET(IDirectInputEffectVtbl, Escape, 0x30);

typedef tWAVEFORMATEX WAVEFORMATEX;

typedef long INT32;

struct INTERCEPTOR_VARS {
    int player;   /* 0x0 */
    float speed_scale;   /* 0x4 */
    ushort target;   /* 0x8 */
    uchar pad_0xa[2];   /* 0xa */
    hal_vec3 aim;   /* 0xc */
};
RS3D_CHECK_SIZE(INTERCEPTOR_VARS, 0x18);
RS3D_CHECK_OFFSET(INTERCEPTOR_VARS, player, 0x0);
RS3D_CHECK_OFFSET(INTERCEPTOR_VARS, speed_scale, 0x4);
RS3D_CHECK_OFFSET(INTERCEPTOR_VARS, target, 0x8);
RS3D_CHECK_OFFSET(INTERCEPTOR_VARS, pad_0xa, 0xa);
RS3D_CHECK_OFFSET(INTERCEPTOR_VARS, aim, 0xc);

typedef uint IPos;

struct ITEM_OBJECT_VARS {
    object_inst *inst;   /* 0x0 */
    l3d_techitem *l3dParam;   /* 0x4 */
    obj_common common;   /* 0x8 */
    hal_node *tnode_Krypton;   /* 0x38 */
    hob_tnode *tmpl_Krypton;   /* 0x3c */
    float radius;   /* 0x40 */
    float scale;   /* 0x44 */
    float riseHeight;   /* 0x48 */
    float risePhase;   /* 0x4c */
    float riseSpeed;   /* 0x50 */
    float riseOffset;   /* 0x54 */
    float bobPhase;   /* 0x58 */
    float bobSpeed;   /* 0x5c */
    float spinAngle;   /* 0x60 */
    float wavePhase;   /* 0x64 */
    float shrinkStep;   /* 0x68 */
    char OutOfRangeCount;   /* 0x6c */
    uchar pickedUp;   /* 0x6d */
    unsigned char _gap_0x6e[2];
};
RS3D_CHECK_SIZE(ITEM_OBJECT_VARS, 0x70);
RS3D_CHECK_OFFSET(ITEM_OBJECT_VARS, inst, 0x0);
RS3D_CHECK_OFFSET(ITEM_OBJECT_VARS, l3dParam, 0x4);
RS3D_CHECK_OFFSET(ITEM_OBJECT_VARS, common, 0x8);
RS3D_CHECK_OFFSET(ITEM_OBJECT_VARS, tnode_Krypton, 0x38);
RS3D_CHECK_OFFSET(ITEM_OBJECT_VARS, tmpl_Krypton, 0x3c);
RS3D_CHECK_OFFSET(ITEM_OBJECT_VARS, radius, 0x40);
RS3D_CHECK_OFFSET(ITEM_OBJECT_VARS, scale, 0x44);
RS3D_CHECK_OFFSET(ITEM_OBJECT_VARS, riseHeight, 0x48);
RS3D_CHECK_OFFSET(ITEM_OBJECT_VARS, risePhase, 0x4c);
RS3D_CHECK_OFFSET(ITEM_OBJECT_VARS, riseSpeed, 0x50);
RS3D_CHECK_OFFSET(ITEM_OBJECT_VARS, riseOffset, 0x54);
RS3D_CHECK_OFFSET(ITEM_OBJECT_VARS, bobPhase, 0x58);
RS3D_CHECK_OFFSET(ITEM_OBJECT_VARS, bobSpeed, 0x5c);
RS3D_CHECK_OFFSET(ITEM_OBJECT_VARS, spinAngle, 0x60);
RS3D_CHECK_OFFSET(ITEM_OBJECT_VARS, wavePhase, 0x64);
RS3D_CHECK_OFFSET(ITEM_OBJECT_VARS, shrinkStep, 0x68);
RS3D_CHECK_OFFSET(ITEM_OBJECT_VARS, OutOfRangeCount, 0x6c);
RS3D_CHECK_OFFSET(ITEM_OBJECT_VARS, pickedUp, 0x6d);

struct IUnknown {
    IUnknownVtbl *lpVtbl;   /* 0x0 */
};
RS3D_CHECK_SIZE(IUnknown, 0x4);
RS3D_CHECK_OFFSET(IUnknown, lpVtbl, 0x0);

typedef HRESULT __stdcall _func_1_conflict10(IUnknown *This, IID *riid, void **ppvObject);   /* the database's `_func_1.conflict10` */

typedef ULONG __stdcall _func_2_conflict19(IUnknown *This);   /* the database's `_func_2.conflict19` */

typedef ULONG __stdcall _func_3_conflict5(IUnknown *This);   /* the database's `_func_3.conflict5` */

struct IUnknownVtbl {
    _func_1_conflict10 *QueryInterface;   /* 0x0 */
    _func_2_conflict19 *AddRef;   /* 0x4 */
    _func_3_conflict5 *Release;   /* 0x8 */
};
RS3D_CHECK_SIZE(IUnknownVtbl, 0xc);
RS3D_CHECK_OFFSET(IUnknownVtbl, QueryInterface, 0x0);
RS3D_CHECK_OFFSET(IUnknownVtbl, AddRef, 0x4);
RS3D_CHECK_OFFSET(IUnknownVtbl, Release, 0x8);

typedef short JCOEF;

typedef JCOEF JBLOCK[64];

typedef JBLOCK *JBLOCKROW;

typedef JBLOCKROW *JBLOCKARRAY;

typedef JCOEF *JCOEFPTR;

typedef uint JDIMENSION;

typedef uchar UINT8;

typedef int boolean;

struct JHUFF_TBL {
    UINT8 bits[17];   /* 0x0 */
    UINT8 huffval[256];   /* 0x11 */
    unsigned char _gap_0x111[3];
    boolean sent_table;   /* 0x114 */
};
RS3D_CHECK_SIZE(JHUFF_TBL, 0x118);
RS3D_CHECK_OFFSET(JHUFF_TBL, bits, 0x0);
RS3D_CHECK_OFFSET(JHUFF_TBL, huffval, 0x11);
RS3D_CHECK_OFFSET(JHUFF_TBL, sent_table, 0x114);

typedef uchar JOCTET;

typedef ushort UINT16;

struct JQUANT_TBL {
    UINT16 quantval[64];   /* 0x0 */
    boolean sent_table;   /* 0x80 */
};
RS3D_CHECK_SIZE(JQUANT_TBL, 0x84);
RS3D_CHECK_OFFSET(JQUANT_TBL, quantval, 0x0);
RS3D_CHECK_OFFSET(JQUANT_TBL, sent_table, 0x80);

typedef uchar JSAMPLE;

typedef JSAMPLE *JSAMPROW;

typedef JSAMPROW *JSAMPARRAY;

typedef JSAMPARRAY *JSAMPIMAGE;

typedef int enum_1_conflict6;   /* enum, 4 bytes; the database's `enum_1.conflict6` */
enum {
    JBUF_PASS_THRU = 0,
    JBUF_SAVE_SOURCE = 1,
    JBUF_CRANK_DEST = 2,
    JBUF_SAVE_AND_PASS = 3
};

typedef enum_1_conflict6 J_BUF_MODE;

typedef int enum_1_conflict3;   /* enum, 4 bytes; the database's `enum_1.conflict3` */
enum {
    JCS_UNKNOWN = 0,
    JCS_GRAYSCALE = 1,
    JCS_RGB = 2,
    JCS_YCbCr = 3,
    JCS_CMYK = 4,
    JCS_YCCK = 5
};

typedef enum_1_conflict3 J_COLOR_SPACE;

typedef int enum_1_conflict4;   /* enum, 4 bytes; the database's `enum_1.conflict4` */
enum {
    JDCT_ISLOW = 0,
    JDCT_IFAST = 1,
    JDCT_FLOAT = 2
};

typedef enum_1_conflict4 J_DCT_METHOD;

typedef int enum_1_conflict5;   /* enum, 4 bytes; the database's `enum_1.conflict5` */
enum {
    JDITHER_NONE = 0,
    JDITHER_ORDERED = 1,
    JDITHER_FS = 2
};

typedef enum_1_conflict5 J_DITHER_MODE;

struct KEYMAP {
    ushort id;   /* 0x0 */
    sbyte transpose;   /* 0x2 */
    byte panning;   /* 0x3 */
    short prioOffset;   /* 0x4 */
    byte reserved[2];   /* 0x6 */
};
RS3D_CHECK_SIZE(KEYMAP, 0x8);
RS3D_CHECK_OFFSET(KEYMAP, id, 0x0);
RS3D_CHECK_OFFSET(KEYMAP, transpose, 0x2);
RS3D_CHECK_OFFSET(KEYMAP, panning, 0x3);
RS3D_CHECK_OFFSET(KEYMAP, prioOffset, 0x4);
RS3D_CHECK_OFFSET(KEYMAP, reserved, 0x6);

typedef _LARGE_INTEGER LARGE_INTEGER;

union hal_mesh_items {
    hal_prim_group *face;
    sfx_sprite *sprite;
    hal_hmtile *tile;
};
RS3D_CHECK_SIZE(hal_mesh_items, 0x4);

struct hal_mesh {
    hal_mesh *next;   /* 0x0 */
    hal_mesh *prev;   /* 0x4 */
    hal_mesh *instance_of;   /* 0x8 */
    uint format;   /* 0xc */
    hal_light *lights;   /* 0x10 */
    uint vertex_num;   /* 0x14 */
    uint num_normals;   /* 0x18 */
    float fixed_depth;   /* 0x1c */
    hal_mesh_items list;   /* 0x20 */
    void *vertices;   /* 0x24 */
    void *normals;   /* 0x28 */
    uint draw_state;   /* 0x2c */
    uint pass_stamp;   /* 0x30 */
    uchar *solid_dl;   /* 0x34 */
    uchar *trans_dl;   /* 0x38 */
    hal_dl_chunk *dl_head;   /* 0x3c */
    hal_dl_chunk *dl_tail;   /* 0x40 */
};
RS3D_CHECK_SIZE(hal_mesh, 0x44);
RS3D_CHECK_OFFSET(hal_mesh, next, 0x0);
RS3D_CHECK_OFFSET(hal_mesh, prev, 0x4);
RS3D_CHECK_OFFSET(hal_mesh, instance_of, 0x8);
RS3D_CHECK_OFFSET(hal_mesh, format, 0xc);
RS3D_CHECK_OFFSET(hal_mesh, lights, 0x10);
RS3D_CHECK_OFFSET(hal_mesh, vertex_num, 0x14);
RS3D_CHECK_OFFSET(hal_mesh, num_normals, 0x18);
RS3D_CHECK_OFFSET(hal_mesh, fixed_depth, 0x1c);
RS3D_CHECK_OFFSET(hal_mesh, list, 0x20);
RS3D_CHECK_OFFSET(hal_mesh, vertices, 0x24);
RS3D_CHECK_OFFSET(hal_mesh, normals, 0x28);
RS3D_CHECK_OFFSET(hal_mesh, draw_state, 0x2c);
RS3D_CHECK_OFFSET(hal_mesh, pass_stamp, 0x30);
RS3D_CHECK_OFFSET(hal_mesh, solid_dl, 0x34);
RS3D_CHECK_OFFSET(hal_mesh, trans_dl, 0x38);
RS3D_CHECK_OFFSET(hal_mesh, dl_head, 0x3c);
RS3D_CHECK_OFFSET(hal_mesh, dl_tail, 0x40);

struct hal_node {
    hal_node *next;   /* 0x0 */
    hal_node *prev;   /* 0x4 */
    hal_node *parent;   /* 0x8 */
    hal_node *child;   /* 0xc */
    hal_mesh *meshes;   /* 0x10 */
    uint field_0x14;   /* 0x14 */
    uint sfx_flags;   /* 0x18 */
    hal_matrix matrix;   /* 0x1c */
};
RS3D_CHECK_SIZE(hal_node, 0x4c);
RS3D_CHECK_OFFSET(hal_node, next, 0x0);
RS3D_CHECK_OFFSET(hal_node, prev, 0x4);
RS3D_CHECK_OFFSET(hal_node, parent, 0x8);
RS3D_CHECK_OFFSET(hal_node, child, 0xc);
RS3D_CHECK_OFFSET(hal_node, meshes, 0x10);
RS3D_CHECK_OFFSET(hal_node, field_0x14, 0x14);
RS3D_CHECK_OFFSET(hal_node, sfx_flags, 0x18);
RS3D_CHECK_OFFSET(hal_node, matrix, 0x1c);

struct object_inst {
    hob_object *obj;   /* 0x0 */
    float *lod_dists;   /* 0x4 */
    ushort flags;   /* 0x8 */
    uchar lod;   /* 0xa */
    uchar slot;   /* 0xb */
    hal_node parts[1];   /* 0xc */
};
RS3D_CHECK_SIZE(object_inst, 0x58);
RS3D_CHECK_OFFSET(object_inst, obj, 0x0);
RS3D_CHECK_OFFSET(object_inst, lod_dists, 0x4);
RS3D_CHECK_OFFSET(object_inst, flags, 0x8);
RS3D_CHECK_OFFSET(object_inst, lod, 0xa);
RS3D_CHECK_OFFSET(object_inst, slot, 0xb);
RS3D_CHECK_OFFSET(object_inst, parts, 0xc);

struct object_simple_inst {
    object_inst inst;   /* 0x0 */
    hal_mesh mesh;   /* 0x58 */
};
RS3D_CHECK_SIZE(object_simple_inst, 0x9c);
RS3D_CHECK_OFFSET(object_simple_inst, inst, 0x0);
RS3D_CHECK_OFFSET(object_simple_inst, mesh, 0x58);

struct LASER_VARS {
    object_simple_inst inst;   /* 0x0 */
    obj_common common;   /* 0x9c */
    hal_vec3 scale;   /* 0xcc */
    float age;   /* 0xd8 */
    float lifetime;   /* 0xdc */
    ushort owner;   /* 0xe0 */
    ushort light_id;   /* 0xe2 */
    ushort power;   /* 0xe4 */
    uchar type;   /* 0xe6 */
    byte snd_slot;   /* 0xe7 */
    hal_vec3 home_dir;   /* 0xe8 */
    float speed;   /* 0xf4 */
    float turn;   /* 0xf8 */
    float turn_rate;   /* 0xfc */
    ushort target_node;   /* 0x100 */
    ushort target;   /* 0x102 */
    uchar homing;   /* 0x104 */
    uchar pad_0x105[3];   /* 0x105 */
};
RS3D_CHECK_SIZE(LASER_VARS, 0x108);
RS3D_CHECK_OFFSET(LASER_VARS, inst, 0x0);
RS3D_CHECK_OFFSET(LASER_VARS, common, 0x9c);
RS3D_CHECK_OFFSET(LASER_VARS, scale, 0xcc);
RS3D_CHECK_OFFSET(LASER_VARS, age, 0xd8);
RS3D_CHECK_OFFSET(LASER_VARS, lifetime, 0xdc);
RS3D_CHECK_OFFSET(LASER_VARS, owner, 0xe0);
RS3D_CHECK_OFFSET(LASER_VARS, light_id, 0xe2);
RS3D_CHECK_OFFSET(LASER_VARS, power, 0xe4);
RS3D_CHECK_OFFSET(LASER_VARS, type, 0xe6);
RS3D_CHECK_OFFSET(LASER_VARS, snd_slot, 0xe7);
RS3D_CHECK_OFFSET(LASER_VARS, home_dir, 0xe8);
RS3D_CHECK_OFFSET(LASER_VARS, speed, 0xf4);
RS3D_CHECK_OFFSET(LASER_VARS, turn, 0xf8);
RS3D_CHECK_OFFSET(LASER_VARS, turn_rate, 0xfc);
RS3D_CHECK_OFFSET(LASER_VARS, target_node, 0x100);
RS3D_CHECK_OFFSET(LASER_VARS, target, 0x102);
RS3D_CHECK_OFFSET(LASER_VARS, homing, 0x104);
RS3D_CHECK_OFFSET(LASER_VARS, pad_0x105, 0x105);

struct LAYER {
    ushort id;   /* 0x0 */
    byte keyLow;   /* 0x2 */
    byte keyHigh;   /* 0x3 */
    sbyte transpose;   /* 0x4 */
    byte volume;   /* 0x5 */
    short prioOffset;   /* 0x6 */
    byte panning;   /* 0x8 */
    byte reserved[3];   /* 0x9 */
};
RS3D_CHECK_SIZE(LAYER, 0xc);
RS3D_CHECK_OFFSET(LAYER, id, 0x0);
RS3D_CHECK_OFFSET(LAYER, keyLow, 0x2);
RS3D_CHECK_OFFSET(LAYER, keyHigh, 0x3);
RS3D_CHECK_OFFSET(LAYER, transpose, 0x4);
RS3D_CHECK_OFFSET(LAYER, volume, 0x5);
RS3D_CHECK_OFFSET(LAYER, prioOffset, 0x6);
RS3D_CHECK_OFFSET(LAYER, panning, 0x8);
RS3D_CHECK_OFFSET(LAYER, reserved, 0x9);

struct LAYER_TAB {
    LAYER *data;   /* 0x0 */
    ushort id;   /* 0x4 */
    ushort num;   /* 0x6 */
};
RS3D_CHECK_SIZE(LAYER_TAB, 0x8);
RS3D_CHECK_OFFSET(LAYER_TAB, data, 0x0);
RS3D_CHECK_OFFSET(LAYER_TAB, id, 0x4);
RS3D_CHECK_OFFSET(LAYER_TAB, num, 0x6);

typedef DWORD LCID;

typedef _LIST_ENTRY LIST_ENTRY;

typedef double LONGLONG;

typedef long LONG_PTR;

typedef LONG_PTR LPARAM;

typedef BYTE *LPBYTE;

typedef RTL_CRITICAL_SECTION *PRTL_CRITICAL_SECTION;

typedef PRTL_CRITICAL_SECTION LPCRITICAL_SECTION;

typedef tagSCROLLINFO SCROLLINFO;

typedef SCROLLINFO *LPCSCROLLINFO;

typedef CHAR *LPCSTR;

typedef CHAR *LPSTR;

typedef WINBOOL __stdcall LPDDENUMCALLBACKEXA_func(GUID *guid, LPSTR driver_desc, LPSTR driver_name, LPVOID context, HMONITOR monitor);   /* the database's `LPDDENUMCALLBACKEXA` */

typedef LPDDENUMCALLBACKEXA_func *LPDDENUMCALLBACKEXA;

typedef DIOBJECTDATAFORMAT *LPDIOBJECTDATAFORMAT;

typedef IDirect3D3 *LPDIRECT3D3;

typedef IDirect3DDevice3 *LPDIRECT3DDEVICE3;

typedef IDirect3DTexture2 *LPDIRECT3DTEXTURE2;

typedef IDirect3DViewport3 *LPDIRECT3DVIEWPORT3;

typedef IDirectDraw4 *LPDIRECTDRAW4;

typedef IDirectInputA *LPDIRECTINPUTA;

typedef IDirectInputDevice2A *LPDIRECTINPUTDEVICE2A;

typedef _FILETIME *LPFILETIME;

typedef _MEMORYSTATUS *LPMEMORYSTATUS;

typedef tagMSG *LPMSG;

typedef wchar_t WCHAR;

typedef WCHAR OLECHAR;

typedef OLECHAR *LPOLESTR;

typedef _OSVERSIONINFOA *LPOSVERSIONINFOA;

typedef _OVERLAPPED *LPOVERLAPPED;

typedef tagPAINTSTRUCT *LPPAINTSTRUCT;

typedef _SECURITY_ATTRIBUTES *LPSECURITY_ATTRIBUTES;

typedef _SYSTEMTIME *LPSYSTEMTIME;

typedef _SYSTEM_INFO *LPSYSTEM_INFO;

typedef tagTEXTMETRICA *LPTEXTMETRICA;

typedef DWORD __stdcall PTHREAD_START_ROUTINE_func(LPVOID lpThreadParameter);   /* the database's `PTHREAD_START_ROUTINE` */

typedef PTHREAD_START_ROUTINE_func *PTHREAD_START_ROUTINE;

typedef PTHREAD_START_ROUTINE LPTHREAD_START_ROUTINE;

typedef uint UINT;

typedef void __stdcall TIMECALLBACK_func(UINT uTimerID, UINT uMsg, DWORD_PTR dwUser, DWORD_PTR dw1, DWORD_PTR dw2);   /* the database's `TIMECALLBACK` */

typedef TIMECALLBACK_func TIMECALLBACK;

typedef TIMECALLBACK *LPTIMECALLBACK;

typedef _WIN32_FIND_DATAA *LPWIN32_FIND_DATAA;

typedef WORD *LPWORD;

typedef LONG_PTR LRESULT;

typedef LONG LSTATUS;

typedef int __cdecl LecShare_BatchSubscribeFn(LecShare_Subscription *list, char *);

typedef LecShare_BatchSubscribeFn *LecShare_BatchSubscribeFnPtr;

typedef int __cdecl LecShare_BatchUnsubscribeFn(LecShare_Subscription *list);

typedef LecShare_BatchUnsubscribeFn *LecShare_BatchUnsubscribeFnPtr;

struct LecShare_Entry {
    char *Name;   /* 0x0 */
    void *Interface;   /* 0x4 */
    int RefCount;   /* 0x8 */
};
RS3D_CHECK_SIZE(LecShare_Entry, 0xc);
RS3D_CHECK_OFFSET(LecShare_Entry, Name, 0x0);
RS3D_CHECK_OFFSET(LecShare_Entry, Interface, 0x4);
RS3D_CHECK_OFFSET(LecShare_Entry, RefCount, 0x8);

typedef char * __cdecl LecShare_GetEntryFn(char *name, int index);

typedef LecShare_GetEntryFn *LecShare_GetEntryFnPtr;

typedef int __cdecl LecShare_GetNumEntriesFn(char *name);

typedef LecShare_GetNumEntriesFn *LecShare_GetNumEntriesFnPtr;

struct LecShare_Library {
    HMODULE Module;   /* 0x0 */
    char *FileName;   /* 0x4 */
    char *ProcName;   /* 0x8 */
    char *Config;   /* 0xc */
};
RS3D_CHECK_SIZE(LecShare_Library, 0x10);
RS3D_CHECK_OFFSET(LecShare_Library, Module, 0x0);
RS3D_CHECK_OFFSET(LecShare_Library, FileName, 0x4);
RS3D_CHECK_OFFSET(LecShare_Library, ProcName, 0x8);
RS3D_CHECK_OFFSET(LecShare_Library, Config, 0xc);

typedef int __cdecl LecShare_ModuleRegisterFn(LecShare_ServiceTable *lecshare, char *);

typedef LecShare_ModuleRegisterFn *LecShare_ModuleRegisterFnPtr;

struct LecShare_ModuleEntry {
    LecShare_ModuleRegisterFnPtr Register;   /* 0x0 */
    char *Config;   /* 0x4 */
};
RS3D_CHECK_SIZE(LecShare_ModuleEntry, 0x8);
RS3D_CHECK_OFFSET(LecShare_ModuleEntry, Register, 0x0);
RS3D_CHECK_OFFSET(LecShare_ModuleEntry, Config, 0x4);

typedef void __cdecl LecShare_ModuleShutdownFn(void);

typedef LecShare_ModuleShutdownFn *LecShare_ModuleShutdownFnPtr;

typedef int __cdecl LecShare_ModuleStartupFn(void);

typedef LecShare_ModuleStartupFn *LecShare_ModuleStartupFnPtr;

typedef void __cdecl LecShare_ModuleUnregisterFn(void);

typedef LecShare_ModuleUnregisterFn *LecShare_ModuleUnregisterFnPtr;

struct LecShare_ModuleInterface {
    LecShare_ModuleRegisterFnPtr Register;   /* 0x0 */
    LecShare_ModuleUnregisterFnPtr Unregister;   /* 0x4 */
    LecShare_ModuleStartupFnPtr Startup;   /* 0x8 */
    LecShare_ModuleShutdownFnPtr Shutdown;   /* 0xc */
};
RS3D_CHECK_SIZE(LecShare_ModuleInterface, 0x10);
RS3D_CHECK_OFFSET(LecShare_ModuleInterface, Register, 0x0);
RS3D_CHECK_OFFSET(LecShare_ModuleInterface, Unregister, 0x4);
RS3D_CHECK_OFFSET(LecShare_ModuleInterface, Startup, 0x8);
RS3D_CHECK_OFFSET(LecShare_ModuleInterface, Shutdown, 0xc);

typedef int __cdecl LecShare_PrintfFn(char *format, ...);

typedef LecShare_PrintfFn *LecShare_PrintfFnPtr;

typedef int __cdecl LecShare_RegisterFn(char *name, void *iface);

typedef LecShare_RegisterFn *LecShare_RegisterFnPtr;

struct LecShare_Registry {
    int Initialized;   /* 0x0 */
    char *DefaultConfig;   /* 0x4 */
    char *OverrideConfig;   /* 0x8 */
    LecShare_Entry *LastStarted;   /* 0xc */
    uint NumEntries;   /* 0x10 */
    LecShare_Entry Entries[512];   /* 0x14 */
    LecShare_Entry *Cursor;   /* 0x1814 */
};
RS3D_CHECK_SIZE(LecShare_Registry, 0x1818);
RS3D_CHECK_OFFSET(LecShare_Registry, Initialized, 0x0);
RS3D_CHECK_OFFSET(LecShare_Registry, DefaultConfig, 0x4);
RS3D_CHECK_OFFSET(LecShare_Registry, OverrideConfig, 0x8);
RS3D_CHECK_OFFSET(LecShare_Registry, LastStarted, 0xc);
RS3D_CHECK_OFFSET(LecShare_Registry, NumEntries, 0x10);
RS3D_CHECK_OFFSET(LecShare_Registry, Entries, 0x14);
RS3D_CHECK_OFFSET(LecShare_Registry, Cursor, 0x1814);

typedef void * __cdecl LecShare_SubscribeFn(char *name, char *);

typedef LecShare_SubscribeFn *LecShare_SubscribeFnPtr;

typedef int __cdecl LecShare_UnregisterFn(char *name);

typedef LecShare_UnregisterFn *LecShare_UnregisterFnPtr;

typedef int __cdecl LecShare_UnsubscribeFn(void *iface);

typedef LecShare_UnsubscribeFn *LecShare_UnsubscribeFnPtr;

struct LecShare_ServiceTable {
    LecShare_RegisterFnPtr Register;   /* 0x0 */
    LecShare_UnregisterFnPtr Unregister;   /* 0x4 */
    LecShare_SubscribeFnPtr Subscribe;   /* 0x8 */
    LecShare_UnsubscribeFnPtr Unsubscribe;   /* 0xc */
    LecShare_BatchSubscribeFnPtr BatchSubscribe;   /* 0x10 */
    LecShare_BatchUnsubscribeFnPtr BatchUnsubscribe;   /* 0x14 */
    LecShare_GetEntryFnPtr GetEntry;   /* 0x18 */
    LecShare_GetNumEntriesFnPtr GetNumEntries;   /* 0x1c */
    LecShare_PrintfFnPtr Printf;   /* 0x20 */
};
RS3D_CHECK_SIZE(LecShare_ServiceTable, 0x24);
RS3D_CHECK_OFFSET(LecShare_ServiceTable, Register, 0x0);
RS3D_CHECK_OFFSET(LecShare_ServiceTable, Unregister, 0x4);
RS3D_CHECK_OFFSET(LecShare_ServiceTable, Subscribe, 0x8);
RS3D_CHECK_OFFSET(LecShare_ServiceTable, Unsubscribe, 0xc);
RS3D_CHECK_OFFSET(LecShare_ServiceTable, BatchSubscribe, 0x10);
RS3D_CHECK_OFFSET(LecShare_ServiceTable, BatchUnsubscribe, 0x14);
RS3D_CHECK_OFFSET(LecShare_ServiceTable, GetEntry, 0x18);
RS3D_CHECK_OFFSET(LecShare_ServiceTable, GetNumEntries, 0x1c);
RS3D_CHECK_OFFSET(LecShare_ServiceTable, Printf, 0x20);

struct LecShare_Subscription {
    void **Interface;   /* 0x0 */
    char *Name;   /* 0x4 */
    char *Config;   /* 0x8 */
};
RS3D_CHECK_SIZE(LecShare_Subscription, 0xc);
RS3D_CHECK_OFFSET(LecShare_Subscription, Interface, 0x0);
RS3D_CHECK_OFFSET(LecShare_Subscription, Name, 0x4);
RS3D_CHECK_OFFSET(LecShare_Subscription, Config, 0x8);

struct MAC_MAINTAB {
    ushort num;   /* 0x0 */
    ushort subTabIndex;   /* 0x2 */
};
RS3D_CHECK_SIZE(MAC_MAINTAB, 0x4);
RS3D_CHECK_OFFSET(MAC_MAINTAB, num, 0x0);
RS3D_CHECK_OFFSET(MAC_MAINTAB, subTabIndex, 0x2);

struct MAC_SUBTAB {
    MSTEP *data;   /* 0x0 */
    ushort id;   /* 0x4 */
    ushort reserved;   /* 0x6 */
};
RS3D_CHECK_SIZE(MAC_SUBTAB, 0x8);
RS3D_CHECK_OFFSET(MAC_SUBTAB, data, 0x0);
RS3D_CHECK_OFFSET(MAC_SUBTAB, id, 0x4);
RS3D_CHECK_OFFSET(MAC_SUBTAB, reserved, 0x6);

struct MEM_LAYER {
    uint num;   /* 0x0 */
    LAYER entry[1];   /* 0x4 */
};
RS3D_CHECK_SIZE(MEM_LAYER, 0x10);
RS3D_CHECK_OFFSET(MEM_LAYER, num, 0x0);
RS3D_CHECK_OFFSET(MEM_LAYER, entry, 0x4);

struct MSTEP {
    uint para[2];   /* 0x0 */
};
RS3D_CHECK_SIZE(MSTEP, 0x8);
RS3D_CHECK_OFFSET(MSTEP, para, 0x0);

union MEM_BODY {
    MEM_LAYER layer;
    KEYMAP map[1];
    uchar tab[1];
    MSTEP cmd[1];
};
RS3D_CHECK_SIZE(MEM_BODY, 0x10);

struct MEM_DATA {
    uint nextOff;   /* 0x0 */
    ushort id;   /* 0x4 */
    ushort reserved;   /* 0x6 */
    MEM_BODY data;   /* 0x8 */
};
RS3D_CHECK_SIZE(MEM_DATA, 0x18);
RS3D_CHECK_OFFSET(MEM_DATA, nextOff, 0x0);
RS3D_CHECK_OFFSET(MEM_DATA, id, 0x4);
RS3D_CHECK_OFFSET(MEM_DATA, reserved, 0x6);
RS3D_CHECK_OFFSET(MEM_DATA, data, 0x8);

struct MIDI_CHANNEL_SETUP {
    byte program;   /* 0x0 */
    byte volume;   /* 0x1 */
    byte panning;   /* 0x2 */
    byte reverb;   /* 0x3 */
    byte chorus;   /* 0x4 */
    unsigned char _gap_0x5[3];
};
RS3D_CHECK_SIZE(MIDI_CHANNEL_SETUP, 0x8);
RS3D_CHECK_OFFSET(MIDI_CHANNEL_SETUP, program, 0x0);
RS3D_CHECK_OFFSET(MIDI_CHANNEL_SETUP, volume, 0x1);
RS3D_CHECK_OFFSET(MIDI_CHANNEL_SETUP, panning, 0x2);
RS3D_CHECK_OFFSET(MIDI_CHANNEL_SETUP, reverb, 0x3);
RS3D_CHECK_OFFSET(MIDI_CHANNEL_SETUP, chorus, 0x4);

struct MIDISETUP {
    ushort songId;   /* 0x0 */
    ushort reserved;   /* 0x2 */
    MIDI_CHANNEL_SETUP channel[16];   /* 0x4 */
};
RS3D_CHECK_SIZE(MIDISETUP, 0x84);
RS3D_CHECK_OFFSET(MIDISETUP, songId, 0x0);
RS3D_CHECK_OFFSET(MIDISETUP, reserved, 0x2);
RS3D_CHECK_OFFSET(MIDISETUP, channel, 0x4);

struct MISSILE_MSG {
    short Type;   /* 0x0 */
    ushort TargetID;   /* 0x2 */
    float SteerInterval;   /* 0x4 */
    float MaxActiveTime;   /* 0x8 */
    float MaxSpeed;   /* 0xc */
    float TurnRate;   /* 0x10 */
    uchar AvoidGround;   /* 0x14 */
    unsigned char _gap_0x15[3];
    float Value;   /* 0x18 */
    uchar Flag;   /* 0x1c */
    unsigned char _gap_0x1d[3];
};
RS3D_CHECK_SIZE(MISSILE_MSG, 0x20);
RS3D_CHECK_OFFSET(MISSILE_MSG, Type, 0x0);
RS3D_CHECK_OFFSET(MISSILE_MSG, TargetID, 0x2);
RS3D_CHECK_OFFSET(MISSILE_MSG, SteerInterval, 0x4);
RS3D_CHECK_OFFSET(MISSILE_MSG, MaxActiveTime, 0x8);
RS3D_CHECK_OFFSET(MISSILE_MSG, MaxSpeed, 0xc);
RS3D_CHECK_OFFSET(MISSILE_MSG, TurnRate, 0x10);
RS3D_CHECK_OFFSET(MISSILE_MSG, AvoidGround, 0x14);
RS3D_CHECK_OFFSET(MISSILE_MSG, Value, 0x18);
RS3D_CHECK_OFFSET(MISSILE_MSG, Flag, 0x1c);

struct MISSILE_VARS {
    object_inst *inst;   /* 0x0 */
    obj_common common;   /* 0x4 */
    hal_vec3 scale;   /* 0x34 */
    float age;   /* 0x40 */
    ushort owner;   /* 0x44 */
    ushort light_id;   /* 0x46 */
    ushort power;   /* 0x48 */
    short type;   /* 0x4a */
    ushort target_node;   /* 0x4c */
    ushort target;   /* 0x4e */
    char homing;   /* 0x50 */
    char has_target;   /* 0x51 */
    char burnt_out;   /* 0x52 */
    char AvoidGround;   /* 0x53 */
    float MaxActiveTime;   /* 0x54 */
    float Speed;   /* 0x58 */
    float extra_speed;   /* 0x5c */
    float SteerTimer;   /* 0x60 */
    float SteerInterval;   /* 0x64 */
    float TurnRate;   /* 0x68 */
    float MaxSpeed;   /* 0x6c */
    float homing_delay;   /* 0x70 */
    float beep_timer;   /* 0x74 */
    ushort trail_id;   /* 0x78 */
    uchar at_player;   /* 0x7a */
    uchar snd_on;   /* 0x7b */
    SND_EMITTER loop_snd;   /* 0x7c */
    byte snd_slot;   /* 0xc0 */
    uchar splits;   /* 0xc1 */
    uchar from_split;   /* 0xc2 */
    uchar split_homing;   /* 0xc3 */
};
RS3D_CHECK_SIZE(MISSILE_VARS, 0xc4);
RS3D_CHECK_OFFSET(MISSILE_VARS, inst, 0x0);
RS3D_CHECK_OFFSET(MISSILE_VARS, common, 0x4);
RS3D_CHECK_OFFSET(MISSILE_VARS, scale, 0x34);
RS3D_CHECK_OFFSET(MISSILE_VARS, age, 0x40);
RS3D_CHECK_OFFSET(MISSILE_VARS, owner, 0x44);
RS3D_CHECK_OFFSET(MISSILE_VARS, light_id, 0x46);
RS3D_CHECK_OFFSET(MISSILE_VARS, power, 0x48);
RS3D_CHECK_OFFSET(MISSILE_VARS, type, 0x4a);
RS3D_CHECK_OFFSET(MISSILE_VARS, target_node, 0x4c);
RS3D_CHECK_OFFSET(MISSILE_VARS, target, 0x4e);
RS3D_CHECK_OFFSET(MISSILE_VARS, homing, 0x50);
RS3D_CHECK_OFFSET(MISSILE_VARS, has_target, 0x51);
RS3D_CHECK_OFFSET(MISSILE_VARS, burnt_out, 0x52);
RS3D_CHECK_OFFSET(MISSILE_VARS, AvoidGround, 0x53);
RS3D_CHECK_OFFSET(MISSILE_VARS, MaxActiveTime, 0x54);
RS3D_CHECK_OFFSET(MISSILE_VARS, Speed, 0x58);
RS3D_CHECK_OFFSET(MISSILE_VARS, extra_speed, 0x5c);
RS3D_CHECK_OFFSET(MISSILE_VARS, SteerTimer, 0x60);
RS3D_CHECK_OFFSET(MISSILE_VARS, SteerInterval, 0x64);
RS3D_CHECK_OFFSET(MISSILE_VARS, TurnRate, 0x68);
RS3D_CHECK_OFFSET(MISSILE_VARS, MaxSpeed, 0x6c);
RS3D_CHECK_OFFSET(MISSILE_VARS, homing_delay, 0x70);
RS3D_CHECK_OFFSET(MISSILE_VARS, beep_timer, 0x74);
RS3D_CHECK_OFFSET(MISSILE_VARS, trail_id, 0x78);
RS3D_CHECK_OFFSET(MISSILE_VARS, at_player, 0x7a);
RS3D_CHECK_OFFSET(MISSILE_VARS, snd_on, 0x7b);
RS3D_CHECK_OFFSET(MISSILE_VARS, loop_snd, 0x7c);
RS3D_CHECK_OFFSET(MISSILE_VARS, snd_slot, 0xc0);
RS3D_CHECK_OFFSET(MISSILE_VARS, splits, 0xc1);
RS3D_CHECK_OFFSET(MISSILE_VARS, from_split, 0xc2);
RS3D_CHECK_OFFSET(MISSILE_VARS, split_homing, 0xc3);

typedef UINT MMRESULT;

typedef tagMSG MSG;

struct NABOO_VARS {
    int player;   /* 0x0 */
    uchar fire_side;   /* 0x4 */
    uchar pad_0x5[1];   /* 0x5 */
    ushort target;   /* 0x6 */
    hal_vec3 aim;   /* 0x8 */
    hob_tnode *flap_l_node;   /* 0x14 */
    hob_tnode *flap_r_node;   /* 0x18 */
    hal_node *flap_l_tn;   /* 0x1c */
    hal_node *flap_r_tn;   /* 0x20 */
};
RS3D_CHECK_SIZE(NABOO_VARS, 0x24);
RS3D_CHECK_OFFSET(NABOO_VARS, player, 0x0);
RS3D_CHECK_OFFSET(NABOO_VARS, fire_side, 0x4);
RS3D_CHECK_OFFSET(NABOO_VARS, pad_0x5, 0x5);
RS3D_CHECK_OFFSET(NABOO_VARS, target, 0x6);
RS3D_CHECK_OFFSET(NABOO_VARS, aim, 0x8);
RS3D_CHECK_OFFSET(NABOO_VARS, flap_l_node, 0x14);
RS3D_CHECK_OFFSET(NABOO_VARS, flap_r_node, 0x18);
RS3D_CHECK_OFFSET(NABOO_VARS, flap_l_tn, 0x1c);
RS3D_CHECK_OFFSET(NABOO_VARS, flap_r_tn, 0x20);

struct OBJECT_TYPE_MSG {
    ushort field_0x0;   /* 0x0 */
    short Type;   /* 0x2 */
    int Health;   /* 0x4 */
};
RS3D_CHECK_SIZE(OBJECT_TYPE_MSG, 0x8);
RS3D_CHECK_OFFSET(OBJECT_TYPE_MSG, field_0x0, 0x0);
RS3D_CHECK_OFFSET(OBJECT_TYPE_MSG, Type, 0x2);
RS3D_CHECK_OFFSET(OBJECT_TYPE_MSG, Health, 0x4);

struct OBJGEN_NEW_MSG {
    char *AppearName;   /* 0x0 */
    l3d_object *AppearObj;   /* 0x4 */
    hal_vec3 *AppearPos;   /* 0x8 */
    void *l3dCloneParam;   /* 0xc */
    int *GenKilled;   /* 0x10 */
    int *GenAlive;   /* 0x14 */
};
RS3D_CHECK_SIZE(OBJGEN_NEW_MSG, 0x18);
RS3D_CHECK_OFFSET(OBJGEN_NEW_MSG, AppearName, 0x0);
RS3D_CHECK_OFFSET(OBJGEN_NEW_MSG, AppearObj, 0x4);
RS3D_CHECK_OFFSET(OBJGEN_NEW_MSG, AppearPos, 0x8);
RS3D_CHECK_OFFSET(OBJGEN_NEW_MSG, l3dCloneParam, 0xc);
RS3D_CHECK_OFFSET(OBJGEN_NEW_MSG, GenKilled, 0x10);
RS3D_CHECK_OFFSET(OBJGEN_NEW_MSG, GenAlive, 0x14);

struct OBSTACLE_OBJECT_VARS {
    object_inst *inst;   /* 0x0 */
    obj_common common;   /* 0x4 */
    l3d_obstacle *l3dParam;   /* 0x34 */
    float radius;   /* 0x38 */
    uchar OutOfRangeCount;   /* 0x3c */
    uchar SpeechPlayed;   /* 0x3d */
    uchar TorpedoTarget;   /* 0x3e */
    uchar Visible;   /* 0x3f */
    sfx_glow glow;   /* 0x40 */
};
RS3D_CHECK_SIZE(OBSTACLE_OBJECT_VARS, 0x78);
RS3D_CHECK_OFFSET(OBSTACLE_OBJECT_VARS, inst, 0x0);
RS3D_CHECK_OFFSET(OBSTACLE_OBJECT_VARS, common, 0x4);
RS3D_CHECK_OFFSET(OBSTACLE_OBJECT_VARS, l3dParam, 0x34);
RS3D_CHECK_OFFSET(OBSTACLE_OBJECT_VARS, radius, 0x38);
RS3D_CHECK_OFFSET(OBSTACLE_OBJECT_VARS, OutOfRangeCount, 0x3c);
RS3D_CHECK_OFFSET(OBSTACLE_OBJECT_VARS, SpeechPlayed, 0x3d);
RS3D_CHECK_OFFSET(OBSTACLE_OBJECT_VARS, TorpedoTarget, 0x3e);
RS3D_CHECK_OFFSET(OBSTACLE_OBJECT_VARS, Visible, 0x3f);
RS3D_CHECK_OFFSET(OBSTACLE_OBJECT_VARS, glow, 0x40);

typedef tagPAINTSTRUCT PAINTSTRUCT;

typedef void __stdcall PFN_ConvertAndDownloadRle_fn(GrChipID_t tmu, FxU32 startAddress, GrLOD_t thisLod, GrLOD_t largeLod, GrAspectRatio_t aspectRatio, GrTextureFormat_t format, FxU32 evenOdd, FxU8 *bm_data, long bm_h, FxU32 u0, FxU32 v0, FxU32 width, FxU32 height, FxU32 dest_width, FxU32 dest_height, FxU16 *tlut);

typedef PFN_ConvertAndDownloadRle_fn *PFN_ConvertAndDownloadRle;

typedef void __stdcall PFN_grAADrawLine_fn(GrVertex *v1, GrVertex *v2);

typedef PFN_grAADrawLine_fn *PFN_grAADrawLine;

typedef void __stdcall PFN_grAADrawPoint_fn(GrVertex *pt);

typedef PFN_grAADrawPoint_fn *PFN_grAADrawPoint;

typedef void __stdcall PFN_grAADrawPolygon_fn(int nverts, int *ilist, GrVertex *vlist);

typedef PFN_grAADrawPolygon_fn *PFN_grAADrawPolygon;

typedef void __stdcall PFN_grAADrawPolygonVertexList_fn(int nverts, GrVertex *vlist);

typedef PFN_grAADrawPolygonVertexList_fn *PFN_grAADrawPolygonVertexList;

typedef void __stdcall PFN_grAADrawTriangle_fn(GrVertex *a, GrVertex *b, GrVertex *c, FxBool ab_antialias, FxBool bc_antialias, FxBool ca_antialias);

typedef PFN_grAADrawTriangle_fn *PFN_grAADrawTriangle;

typedef void __stdcall PFN_grAlphaBlendFunction_fn(GrAlphaBlendFnc_t rgb_sf, GrAlphaBlendFnc_t rgb_df, GrAlphaBlendFnc_t alpha_sf, GrAlphaBlendFnc_t alpha_df);

typedef PFN_grAlphaBlendFunction_fn *PFN_grAlphaBlendFunction;

typedef void __stdcall PFN_grAlphaCombine_fn(GrCombineFunction_t function, GrCombineFactor_t factor, GrCombineLocal_t local, GrCombineOther_t other, FxBool invert);

typedef PFN_grAlphaCombine_fn *PFN_grAlphaCombine;

typedef void __stdcall PFN_grAlphaControlsITRGBLighting_fn(FxBool enable);

typedef PFN_grAlphaControlsITRGBLighting_fn *PFN_grAlphaControlsITRGBLighting;

typedef void __stdcall PFN_grAlphaTestFunction_fn(GrCmpFnc_t function);

typedef PFN_grAlphaTestFunction_fn *PFN_grAlphaTestFunction;

typedef void __stdcall PFN_grAlphaTestReferenceValue_fn(GrAlpha_t value);

typedef PFN_grAlphaTestReferenceValue_fn *PFN_grAlphaTestReferenceValue;

typedef void __stdcall PFN_grBufferClear_fn(GrColor_t color, GrAlpha_t alpha, FxU16 depth);

typedef PFN_grBufferClear_fn *PFN_grBufferClear;

typedef int __stdcall PFN_grBufferNumPending_fn(void);

typedef PFN_grBufferNumPending_fn *PFN_grBufferNumPending;

typedef void __stdcall PFN_grBufferSwap_fn(int swap_interval);

typedef PFN_grBufferSwap_fn *PFN_grBufferSwap;

typedef void __stdcall PFN_grCheckForRoom_fn(FxI32 n);

typedef PFN_grCheckForRoom_fn *PFN_grCheckForRoom;

typedef void __stdcall PFN_grChromakeyMode_fn(GrChromakeyMode_t mode);

typedef PFN_grChromakeyMode_fn *PFN_grChromakeyMode;

typedef void __stdcall PFN_grChromakeyValue_fn(GrColor_t value);

typedef PFN_grChromakeyValue_fn *PFN_grChromakeyValue;

typedef void __stdcall PFN_grClipWindow_fn(FxU32 minx, FxU32 miny, FxU32 maxx, FxU32 maxy);

typedef PFN_grClipWindow_fn *PFN_grClipWindow;

typedef void __stdcall PFN_grColorCombine_fn(GrCombineFunction_t function, GrCombineFactor_t factor, GrCombineLocal_t local, GrCombineOther_t other, FxBool invert);

typedef PFN_grColorCombine_fn *PFN_grColorCombine;

typedef void __stdcall PFN_grColorMask_fn(FxBool rgb, FxBool a);

typedef PFN_grColorMask_fn *PFN_grColorMask;

typedef void __stdcall PFN_grConstantColorValue_fn(GrColor_t value);

typedef PFN_grConstantColorValue_fn *PFN_grConstantColorValue;

typedef void __stdcall PFN_grConstantColorValue4_fn(float a, float r, float g, float b);

typedef PFN_grConstantColorValue4_fn *PFN_grConstantColorValue4;

typedef void __stdcall PFN_grCullMode_fn(GrCullMode_t mode);

typedef PFN_grCullMode_fn *PFN_grCullMode;

typedef void __stdcall PFN_grDepthBiasLevel_fn(FxI16 level);

typedef PFN_grDepthBiasLevel_fn *PFN_grDepthBiasLevel;

typedef void __stdcall PFN_grDepthBufferFunction_fn(GrCmpFnc_t function);

typedef PFN_grDepthBufferFunction_fn *PFN_grDepthBufferFunction;

typedef void __stdcall PFN_grDepthBufferMode_fn(GrDepthBufferMode_t mode);

typedef PFN_grDepthBufferMode_fn *PFN_grDepthBufferMode;

typedef void __stdcall PFN_grDepthMask_fn(FxBool mask);

typedef PFN_grDepthMask_fn *PFN_grDepthMask;

typedef void __stdcall PFN_grDisableAllEffects_fn(void);

typedef PFN_grDisableAllEffects_fn *PFN_grDisableAllEffects;

typedef void __stdcall PFN_grDitherMode_fn(GrDitherMode_t mode);

typedef PFN_grDitherMode_fn *PFN_grDitherMode;

typedef void __stdcall PFN_grDrawLine_fn(GrVertex *v1, GrVertex *v2);

typedef PFN_grDrawLine_fn *PFN_grDrawLine;

typedef void __stdcall PFN_grDrawPlanarPolygon_fn(int nverts, int *ilist, GrVertex *vlist);

typedef PFN_grDrawPlanarPolygon_fn *PFN_grDrawPlanarPolygon;

typedef void __stdcall PFN_grDrawPlanarPolygonVertexList_fn(int nverts, GrVertex *vlist);

typedef PFN_grDrawPlanarPolygonVertexList_fn *PFN_grDrawPlanarPolygonVertexList;

typedef void __stdcall PFN_grDrawPoint_fn(GrVertex *pt);

typedef PFN_grDrawPoint_fn *PFN_grDrawPoint;

typedef void __stdcall PFN_grDrawPolygon_fn(int nverts, int *ilist, GrVertex *vlist);

typedef PFN_grDrawPolygon_fn *PFN_grDrawPolygon;

typedef void __stdcall PFN_grDrawPolygonVertexList_fn(int nverts, GrVertex *vlist);

typedef PFN_grDrawPolygonVertexList_fn *PFN_grDrawPolygonVertexList;

typedef void __stdcall PFN_grDrawTriangle_fn(GrVertex *a, GrVertex *b, GrVertex *c);

typedef PFN_grDrawTriangle_fn *PFN_grDrawTriangle;

typedef void __stdcall PFN_grErrorSetCallback_fn(GrErrorCallbackFnc_t fnc);

typedef PFN_grErrorSetCallback_fn *PFN_grErrorSetCallback;

typedef void __stdcall PFN_grFogColorValue_fn(GrColor_t fogcolor);

typedef PFN_grFogColorValue_fn *PFN_grFogColorValue;

typedef void __stdcall PFN_grFogMode_fn(GrFogMode_t mode);

typedef PFN_grFogMode_fn *PFN_grFogMode;

typedef void __stdcall PFN_grFogTable_fn(GrFog_t *ft);

typedef PFN_grFogTable_fn *PFN_grFogTable;

typedef void __stdcall PFN_grGammaCorrectionValue_fn(float value);

typedef PFN_grGammaCorrectionValue_fn *PFN_grGammaCorrectionValue;

typedef void __stdcall PFN_grGlideGetState_fn(GrState *state);

typedef PFN_grGlideGetState_fn *PFN_grGlideGetState;

typedef void __stdcall PFN_grGlideGetVersion_fn(char *version);

typedef PFN_grGlideGetVersion_fn *PFN_grGlideGetVersion;

typedef void __stdcall PFN_grGlideInit_fn(void);

typedef PFN_grGlideInit_fn *PFN_grGlideInit;

typedef void __stdcall PFN_grGlideSetState_fn(GrState *state);

typedef PFN_grGlideSetState_fn *PFN_grGlideSetState;

typedef void __stdcall PFN_grGlideShamelessPlug_fn(FxBool on);

typedef PFN_grGlideShamelessPlug_fn *PFN_grGlideShamelessPlug;

typedef void __stdcall PFN_grGlideShutdown_fn(void);

typedef PFN_grGlideShutdown_fn *PFN_grGlideShutdown;

typedef void __stdcall PFN_grHints_fn(GrHint_t hintType, FxU32 hintMask);

typedef PFN_grHints_fn *PFN_grHints;

typedef void __stdcall PFN_grLfbConstantAlpha_fn(GrAlpha_t alpha);

typedef PFN_grLfbConstantAlpha_fn *PFN_grLfbConstantAlpha;

typedef void __stdcall PFN_grLfbConstantDepth_fn(FxU16 depth);

typedef PFN_grLfbConstantDepth_fn *PFN_grLfbConstantDepth;

typedef FxBool __stdcall PFN_grLfbLock_fn(GrLock_t type, GrBuffer_t buffer, GrLfbWriteMode_t writeMode, GrOriginLocation_t origin, FxBool pixelPipeline, GrLfbInfo_t *info);

typedef PFN_grLfbLock_fn *PFN_grLfbLock;

typedef FxBool __stdcall PFN_grLfbReadRegion_fn(GrBuffer_t src_buffer, FxU32 src_x, FxU32 src_y, FxU32 src_width, FxU32 src_height, FxU32 dst_stride, void *dst_data);

typedef PFN_grLfbReadRegion_fn *PFN_grLfbReadRegion;

typedef FxBool __stdcall PFN_grLfbUnlock_fn(GrLock_t type, GrBuffer_t buffer);

typedef PFN_grLfbUnlock_fn *PFN_grLfbUnlock;

typedef void __stdcall PFN_grLfbWriteColorFormat_fn(GrColorFormat_t colorFormat);

typedef PFN_grLfbWriteColorFormat_fn *PFN_grLfbWriteColorFormat;

typedef void __stdcall PFN_grLfbWriteColorSwizzle_fn(FxBool swizzleBytes, FxBool swapWords);

typedef PFN_grLfbWriteColorSwizzle_fn *PFN_grLfbWriteColorSwizzle;

typedef FxBool __stdcall PFN_grLfbWriteRegion_fn(GrBuffer_t dst_buffer, FxU32 dst_x, FxU32 dst_y, GrLfbSrcFmt_t src_format, FxU32 src_width, FxU32 src_height, FxI32 src_stride, void *src_data);

typedef PFN_grLfbWriteRegion_fn *PFN_grLfbWriteRegion;

typedef void __stdcall PFN_grRenderBuffer_fn(GrBuffer_t buffer);

typedef PFN_grRenderBuffer_fn *PFN_grRenderBuffer;

typedef void __stdcall PFN_grResetTriStats_fn(void);

typedef PFN_grResetTriStats_fn *PFN_grResetTriStats;

typedef void __stdcall PFN_grSplash_fn(float x, float y, float width, float height, FxU32 frame);

typedef PFN_grSplash_fn *PFN_grSplash;

typedef FxBool __stdcall PFN_grSstControl_fn(FxU32 code);

typedef PFN_grSstControl_fn *PFN_grSstControl;

typedef void __stdcall PFN_grSstIdle_fn(void);

typedef PFN_grSstIdle_fn *PFN_grSstIdle;

typedef FxBool __stdcall PFN_grSstIsBusy_fn(void);

typedef PFN_grSstIsBusy_fn *PFN_grSstIsBusy;

typedef void __stdcall PFN_grSstOrigin_fn(GrOriginLocation_t origin);

typedef PFN_grSstOrigin_fn *PFN_grSstOrigin;

typedef void __stdcall PFN_grSstPerfStats_fn(GrSstPerfStats_t *pStats);

typedef PFN_grSstPerfStats_fn *PFN_grSstPerfStats;

typedef FxBool __stdcall PFN_grSstQueryBoards_fn(GrHwConfiguration *hwconfig);

typedef PFN_grSstQueryBoards_fn *PFN_grSstQueryBoards;

typedef FxBool __stdcall PFN_grSstQueryHardware_fn(GrHwConfiguration *hwconfig);

typedef PFN_grSstQueryHardware_fn *PFN_grSstQueryHardware;

typedef void __stdcall PFN_grSstResetPerfStats_fn(void);

typedef PFN_grSstResetPerfStats_fn *PFN_grSstResetPerfStats;

typedef FxU32 __stdcall PFN_grSstScreenHeight_fn(void);

typedef PFN_grSstScreenHeight_fn *PFN_grSstScreenHeight;

typedef FxU32 __stdcall PFN_grSstScreenWidth_fn(void);

typedef PFN_grSstScreenWidth_fn *PFN_grSstScreenWidth;

typedef void __stdcall PFN_grSstSelect_fn(int which_sst);

typedef PFN_grSstSelect_fn *PFN_grSstSelect;

typedef FxU32 __stdcall PFN_grSstStatus_fn(void);

typedef PFN_grSstStatus_fn *PFN_grSstStatus;

typedef FxBool __stdcall PFN_grSstVRetraceOn_fn(void);

typedef PFN_grSstVRetraceOn_fn *PFN_grSstVRetraceOn;

typedef FxU32 __stdcall PFN_grSstVideoLine_fn(void);

typedef PFN_grSstVideoLine_fn *PFN_grSstVideoLine;

typedef void __stdcall PFN_grSstWinClose_fn(void);

typedef PFN_grSstWinClose_fn *PFN_grSstWinClose;

typedef FxBool __stdcall PFN_grSstWinOpen_fn(FxU32 hWnd, GrScreenResolution_t screen_resolution, GrScreenRefresh_t refresh_rate, GrColorFormat_t color_format, GrOriginLocation_t origin_location, int nColBuffers, int nAuxBuffers);

typedef PFN_grSstWinOpen_fn *PFN_grSstWinOpen;

typedef FxU32 __stdcall PFN_grTexCalcMemRequired_fn(GrLOD_t lodmin, GrLOD_t lodmax, GrAspectRatio_t aspect, GrTextureFormat_t fmt);

typedef PFN_grTexCalcMemRequired_fn *PFN_grTexCalcMemRequired;

typedef void __stdcall PFN_grTexClampMode_fn(GrChipID_t tmu, GrTextureClampMode_t s_clampmode, GrTextureClampMode_t t_clampmode);

typedef PFN_grTexClampMode_fn *PFN_grTexClampMode;

typedef void __stdcall PFN_grTexCombine_fn(GrChipID_t tmu, GrCombineFunction_t rgb_function, GrCombineFactor_t rgb_factor, GrCombineFunction_t alpha_function, GrCombineFactor_t alpha_factor, FxBool rgb_invert, FxBool alpha_invert);

typedef PFN_grTexCombine_fn *PFN_grTexCombine;

typedef void __stdcall PFN_grTexCombineFunction_fn(GrChipID_t tmu, GrTextureCombineFnc_t fnc);

typedef PFN_grTexCombineFunction_fn *PFN_grTexCombineFunction;

typedef void __stdcall PFN_grTexDetailControl_fn(GrChipID_t tmu, int lod_bias, FxU8 detail_scale, float detail_max);

typedef PFN_grTexDetailControl_fn *PFN_grTexDetailControl;

typedef void __stdcall PFN_grTexDownloadMipMap_fn(GrChipID_t tmu, FxU32 startAddress, FxU32 evenOdd, GrTexInfo *info);

typedef PFN_grTexDownloadMipMap_fn *PFN_grTexDownloadMipMap;

typedef void __stdcall PFN_grTexDownloadMipMapLevel_fn(GrChipID_t tmu, FxU32 startAddress, GrLOD_t thisLod, GrLOD_t largeLod, GrAspectRatio_t aspectRatio, GrTextureFormat_t format, FxU32 evenOdd, void *data);

typedef PFN_grTexDownloadMipMapLevel_fn *PFN_grTexDownloadMipMapLevel;

typedef void __stdcall PFN_grTexDownloadMipMapLevelPartial_fn(GrChipID_t tmu, FxU32 startAddress, GrLOD_t thisLod, GrLOD_t largeLod, GrAspectRatio_t aspectRatio, GrTextureFormat_t format, FxU32 evenOdd, void *data, int start, int end);

typedef PFN_grTexDownloadMipMapLevelPartial_fn *PFN_grTexDownloadMipMapLevelPartial;

typedef void __stdcall PFN_grTexDownloadTable_fn(GrChipID_t tmu, GrTexTable_t type, void *data);

typedef PFN_grTexDownloadTable_fn *PFN_grTexDownloadTable;

typedef void __stdcall PFN_grTexDownloadTablePartial_fn(GrChipID_t tmu, GrTexTable_t type, void *data, int start, int end);

typedef PFN_grTexDownloadTablePartial_fn *PFN_grTexDownloadTablePartial;

typedef void __stdcall PFN_grTexFilterMode_fn(GrChipID_t tmu, GrTextureFilterMode_t minfilter_mode, GrTextureFilterMode_t magfilter_mode);

typedef PFN_grTexFilterMode_fn *PFN_grTexFilterMode;

typedef void __stdcall PFN_grTexLodBiasValue_fn(GrChipID_t tmu, float bias);

typedef PFN_grTexLodBiasValue_fn *PFN_grTexLodBiasValue;

typedef FxU32 __stdcall PFN_grTexMaxAddress_fn(GrChipID_t tmu);

typedef PFN_grTexMaxAddress_fn *PFN_grTexMaxAddress;

typedef FxU32 __stdcall PFN_grTexMinAddress_fn(GrChipID_t tmu);

typedef PFN_grTexMinAddress_fn *PFN_grTexMinAddress;

typedef void __stdcall PFN_grTexMipMapMode_fn(GrChipID_t tmu, GrMipMapMode_t mode, FxBool lodBlend);

typedef PFN_grTexMipMapMode_fn *PFN_grTexMipMapMode;

typedef void __stdcall PFN_grTexMultibase_fn(GrChipID_t tmu, FxBool enable);

typedef PFN_grTexMultibase_fn *PFN_grTexMultibase;

typedef void __stdcall PFN_grTexMultibaseAddress_fn(GrChipID_t tmu, GrTexBaseRange_t range, FxU32 startAddress, FxU32 evenOdd, GrTexInfo *info);

typedef PFN_grTexMultibaseAddress_fn *PFN_grTexMultibaseAddress;

typedef void __stdcall PFN_grTexNCCTable_fn(GrChipID_t tmu, GrNCCTable_t table);

typedef PFN_grTexNCCTable_fn *PFN_grTexNCCTable;

typedef void __stdcall PFN_grTexSource_fn(GrChipID_t tmu, FxU32 startAddress, FxU32 evenOdd, GrTexInfo *info);

typedef PFN_grTexSource_fn *PFN_grTexSource;

typedef FxU32 __stdcall PFN_grTexTextureMemRequired_fn(FxU32 evenOdd, GrTexInfo *info);

typedef PFN_grTexTextureMemRequired_fn *PFN_grTexTextureMemRequired;

typedef void __stdcall PFN_grTriStats_fn(FxU32 *trisProcessed, FxU32 *trisDrawn);

typedef PFN_grTriStats_fn *PFN_grTriStats;

typedef FxBool __stdcall PFN_gu3dfGetInfo_fn(char *filename, Gu3dfInfo *info);

typedef PFN_gu3dfGetInfo_fn *PFN_gu3dfGetInfo;

typedef FxBool __stdcall PFN_gu3dfLoad_fn(char *filename, Gu3dfInfo *data);

typedef PFN_gu3dfLoad_fn *PFN_gu3dfLoad;

typedef void __stdcall PFN_guAADrawTriangleWithClip_fn(GrVertex *a, GrVertex *b, GrVertex *c);

typedef PFN_guAADrawTriangleWithClip_fn *PFN_guAADrawTriangleWithClip;

typedef void __stdcall PFN_guAlphaSource_fn(GrAlphaSource_t mode);

typedef PFN_guAlphaSource_fn *PFN_guAlphaSource;

typedef void __stdcall PFN_guColorCombineFunction_fn(GrColorCombineFnc_t fnc);

typedef PFN_guColorCombineFunction_fn *PFN_guColorCombineFunction;

typedef void __stdcall PFN_guDrawPolygonVertexListWithClip_fn(int nverts, GrVertex *vlist);

typedef PFN_guDrawPolygonVertexListWithClip_fn *PFN_guDrawPolygonVertexListWithClip;

typedef void __stdcall PFN_guDrawTriangleWithClip_fn(GrVertex *a, GrVertex *b, GrVertex *c);

typedef PFN_guDrawTriangleWithClip_fn *PFN_guDrawTriangleWithClip;

typedef int __stdcall PFN_guEncodeRLE16_fn(void *dst, void *src, FxU32 width, FxU32 height);

typedef PFN_guEncodeRLE16_fn *PFN_guEncodeRLE16;

typedef FxU16 __stdcall PFN_guEndianSwapBytes_fn(FxU16 value);

typedef PFN_guEndianSwapBytes_fn *PFN_guEndianSwapBytes;

typedef FxU32 __stdcall PFN_guEndianSwapWords_fn(FxU32 value);

typedef PFN_guEndianSwapWords_fn *PFN_guEndianSwapWords;

typedef void __stdcall PFN_guFogGenerateExp_fn(GrFog_t *fogtable, float density);

typedef PFN_guFogGenerateExp_fn *PFN_guFogGenerateExp;

typedef void __stdcall PFN_guFogGenerateExp2_fn(GrFog_t *fogtable, float density);

typedef PFN_guFogGenerateExp2_fn *PFN_guFogGenerateExp2;

typedef void __stdcall PFN_guFogGenerateLinear_fn(GrFog_t *fogtable, float nearZ, float farZ);

typedef PFN_guFogGenerateLinear_fn *PFN_guFogGenerateLinear;

typedef float __stdcall PFN_guFogTableIndexToW_fn(int i);

typedef PFN_guFogTableIndexToW_fn *PFN_guFogTableIndexToW;

typedef GrMipMapId_t __stdcall PFN_guTexAllocateMemory_fn(GrChipID_t tmu, FxU8 odd_even_mask, int width, int height, GrTextureFormat_t fmt, GrMipMapMode_t mm_mode, GrLOD_t smallest_lod, GrLOD_t largest_lod, GrAspectRatio_t aspect, GrTextureClampMode_t s_clamp_mode, GrTextureClampMode_t t_clamp_mode, GrTextureFilterMode_t minfilter_mode, GrTextureFilterMode_t magfilter_mode, float lod_bias, FxBool trilinear);

typedef PFN_guTexAllocateMemory_fn *PFN_guTexAllocateMemory;

typedef FxBool __stdcall PFN_guTexChangeAttributes_fn(GrMipMapId_t mmid, int width, int height, GrTextureFormat_t fmt, GrMipMapMode_t mm_mode, GrLOD_t smallest_lod, GrLOD_t largest_lod, GrAspectRatio_t aspect, GrTextureClampMode_t s_clamp_mode, GrTextureClampMode_t t_clamp_mode, GrTextureFilterMode_t minFilterMode, GrTextureFilterMode_t magFilterMode);

typedef PFN_guTexChangeAttributes_fn *PFN_guTexChangeAttributes;

typedef void __stdcall PFN_guTexCombineFunction_fn(GrChipID_t tmu, GrTextureCombineFnc_t fnc);

typedef PFN_guTexCombineFunction_fn *PFN_guTexCombineFunction;

typedef FxU16 * __stdcall PFN_guTexCreateColorMipMap_fn(void);

typedef PFN_guTexCreateColorMipMap_fn *PFN_guTexCreateColorMipMap;

typedef void __stdcall PFN_guTexDownloadMipMap_fn(GrMipMapId_t mmid, void *src, GuNccTable *table);

typedef PFN_guTexDownloadMipMap_fn *PFN_guTexDownloadMipMap;

typedef void __stdcall PFN_guTexDownloadMipMapLevel_fn(GrMipMapId_t mmid, GrLOD_t lod, void **src);

typedef PFN_guTexDownloadMipMapLevel_fn *PFN_guTexDownloadMipMapLevel;

typedef GrMipMapId_t __stdcall PFN_guTexGetCurrentMipMap_fn(GrChipID_t tmu);

typedef PFN_guTexGetCurrentMipMap_fn *PFN_guTexGetCurrentMipMap;

typedef GrMipMapInfo * __stdcall PFN_guTexGetMipMapInfo_fn(GrMipMapId_t mmid);

typedef PFN_guTexGetMipMapInfo_fn *PFN_guTexGetMipMapInfo;

typedef FxU32 __stdcall PFN_guTexMemQueryAvail_fn(GrChipID_t tmu);

typedef PFN_guTexMemQueryAvail_fn *PFN_guTexMemQueryAvail;

typedef void __stdcall PFN_guTexMemReset_fn(void);

typedef PFN_guTexMemReset_fn *PFN_guTexMemReset;

typedef void __stdcall PFN_guTexSource_fn(GrMipMapId_t id);

typedef PFN_guTexSource_fn *PFN_guTexSource;

struct PGEN_OBJECT_VARS {
    obj_common common;   /* 0x0 */
    object_inst *inst;   /* 0x30 */
    obj_common beam_frame;   /* 0x34 */
    object_inst *binst;   /* 0x64 */
    l3d_pgen *l3dParam;   /* 0x68 */
    AI_VARS *ai;   /* 0x6c */
    hal_node *base_tn;   /* 0x70 */
    hal_node *main_tn;   /* 0x74 */
    hal_node *top_tn;   /* 0x78 */
    hal_node *cb_tn[8];   /* 0x7c */
    hob_tnode *base_node;   /* 0x9c */
    hob_tnode *main_node;   /* 0xa0 */
    hob_tnode *top_node;   /* 0xa4 */
    hob_tnode *cb_node[8];   /* 0xa8 */
    hal_vec3 beam_scale;   /* 0xc8 */
    int cb_health[8];   /* 0xd4 */
    ushort cb_ids[8];   /* 0xf4 */
    ushort part_ids[2];   /* 0x104 */
    ushort landed_ids[2];   /* 0x108 */
    hal_vec3 PartLandPos[2];   /* 0x10c */
    uchar PartsExploded;   /* 0x124 */
    uchar state;   /* 0x125 */
    short cbs_destroyed;   /* 0x126 */
    float radius;   /* 0x128 */
    float scale;   /* 0x12c */
    float main_angle;   /* 0x130 */
    float base_angle;   /* 0x134 */
    float cb_angle;   /* 0x138 */
    float collapse_time;   /* 0x13c */
    float collapse;   /* 0x140 */
    ushort hit_node;   /* 0x144 */
    ushort side_node;   /* 0x146 */
    ushort class_node;   /* 0x148 */
    ushort class5_node;   /* 0x14a */
    int OutOfRangeCount;   /* 0x14c */
    SND_EMITTER loop_snd;   /* 0x150 */
    uchar field_0x194[68];   /* 0x194 */
    uchar snd_on;   /* 0x1d8 */
    uchar pad_0x1d9[3];   /* 0x1d9 */
    sfx_glow glow;   /* 0x1dc */
};
RS3D_CHECK_SIZE(PGEN_OBJECT_VARS, 0x214);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, common, 0x0);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, inst, 0x30);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, beam_frame, 0x34);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, binst, 0x64);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, l3dParam, 0x68);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, ai, 0x6c);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, base_tn, 0x70);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, main_tn, 0x74);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, top_tn, 0x78);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, cb_tn, 0x7c);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, base_node, 0x9c);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, main_node, 0xa0);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, top_node, 0xa4);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, cb_node, 0xa8);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, beam_scale, 0xc8);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, cb_health, 0xd4);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, cb_ids, 0xf4);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, part_ids, 0x104);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, landed_ids, 0x108);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, PartLandPos, 0x10c);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, PartsExploded, 0x124);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, state, 0x125);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, cbs_destroyed, 0x126);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, radius, 0x128);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, scale, 0x12c);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, main_angle, 0x130);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, base_angle, 0x134);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, cb_angle, 0x138);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, collapse_time, 0x13c);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, collapse, 0x140);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, hit_node, 0x144);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, side_node, 0x146);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, class_node, 0x148);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, class5_node, 0x14a);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, OutOfRangeCount, 0x14c);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, loop_snd, 0x150);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, field_0x194, 0x194);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, snd_on, 0x1d8);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, pad_0x1d9, 0x1d9);
RS3D_CHECK_OFFSET(PGEN_OBJECT_VARS, glow, 0x1dc);

typedef HKEY *PHKEY;

typedef LONG *PLONG;

typedef tagPOINT POINT;

struct POOL_DATA {
    uint macroOff;   /* 0x0 */
    uint curveOff;   /* 0x4 */
    uint keymapOff;   /* 0x8 */
    uint layerOff;   /* 0xc */
};
RS3D_CHECK_SIZE(POOL_DATA, 0x10);
RS3D_CHECK_OFFSET(POOL_DATA, macroOff, 0x0);
RS3D_CHECK_OFFSET(POOL_DATA, curveOff, 0x4);
RS3D_CHECK_OFFSET(POOL_DATA, keymapOff, 0x8);
RS3D_CHECK_OFFSET(POOL_DATA, layerOff, 0xc);

typedef void *PVOID;

struct saved_game {
    char Name[21];   /* 0x0 */
    uchar Rank;   /* 0x15 */
    uchar Level;   /* 0x16 */
    char Date[32];   /* 0x17 */
    uchar Medals[5];   /* 0x37 */
    uint Upgrades;   /* 0x3c */
    uchar SlotId;   /* 0x40 */
    unsigned char _gap_0x41[3];
};
RS3D_CHECK_SIZE(saved_game, 0x44);
RS3D_CHECK_OFFSET(saved_game, Name, 0x0);
RS3D_CHECK_OFFSET(saved_game, Rank, 0x15);
RS3D_CHECK_OFFSET(saved_game, Level, 0x16);
RS3D_CHECK_OFFSET(saved_game, Date, 0x17);
RS3D_CHECK_OFFSET(saved_game, Medals, 0x37);
RS3D_CHECK_OFFSET(saved_game, Upgrades, 0x3c);
RS3D_CHECK_OFFSET(saved_game, SlotId, 0x40);

struct PlayerProfile {
    char Name[20];   /* 0x0 */
    saved_game Save;   /* 0x14 */
    int SlotId;   /* 0x58 */
    int ListOrder;   /* 0x5c */
    byte LoadedBackup;   /* 0x60 */
    unsigned char _gap_0x61[3];
};
RS3D_CHECK_SIZE(PlayerProfile, 0x64);
RS3D_CHECK_OFFSET(PlayerProfile, Name, 0x0);
RS3D_CHECK_OFFSET(PlayerProfile, Save, 0x14);
RS3D_CHECK_OFFSET(PlayerProfile, SlotId, 0x58);
RS3D_CHECK_OFFSET(PlayerProfile, ListOrder, 0x5c);
RS3D_CHECK_OFFSET(PlayerProfile, LoadedBackup, 0x60);

struct PlayerSettings {
    int Audio[5];   /* 0x0 */
    int Video[5];   /* 0x14 */
    int General[5];   /* 0x28 */
    uint Cheats[2];   /* 0x3c */
    char CheatNames[35][11];   /* 0x44 */
    unsigned char _gap_0x1c5[1];
    ushort Control[5][34];   /* 0x1c6 */
    ushort ControlAxis[5][5];   /* 0x31a */
    ushort ControlMisc[5][6];   /* 0x34c */
};
RS3D_CHECK_SIZE(PlayerSettings, 0x388);
RS3D_CHECK_OFFSET(PlayerSettings, Audio, 0x0);
RS3D_CHECK_OFFSET(PlayerSettings, Video, 0x14);
RS3D_CHECK_OFFSET(PlayerSettings, General, 0x28);
RS3D_CHECK_OFFSET(PlayerSettings, Cheats, 0x3c);
RS3D_CHECK_OFFSET(PlayerSettings, CheatNames, 0x44);
RS3D_CHECK_OFFSET(PlayerSettings, Control, 0x1c6);
RS3D_CHECK_OFFSET(PlayerSettings, ControlAxis, 0x31a);
RS3D_CHECK_OFFSET(PlayerSettings, ControlMisc, 0x34c);

typedef ushort ush;

typedef ush Pos;

typedef Pos Posf;

struct RDISH_OBJECT_VARS {
    obj_common common;   /* 0x0 */
    object_inst *inst;   /* 0x30 */
    l3d_rdish *l3dParam;   /* 0x34 */
    AI_VARS *ai;   /* 0x38 */
    hal_node *tnode_Dish;   /* 0x3c */
    hal_node *tnode_Antenna;   /* 0x40 */
    hob_tnode *node_Dish;   /* 0x44 */
    hob_tnode *node_Antenna;   /* 0x48 */
    float Radius;   /* 0x4c */
    float Scale;   /* 0x50 */
    float Yaw;   /* 0x54 */
    float Pitch;   /* 0x58 */
    float DishOffsetY;   /* 0x5c */
    float TrackingSpeed;   /* 0x60 */
    ushort HitGroupNode;   /* 0x64 */
    ushort RadarGroupNode;   /* 0x66 */
    ushort SideGroupNode;   /* 0x68 */
    ushort Class5GroupNode;   /* 0x6a */
    SND_EMITTER loop_snd;   /* 0x6c */
    uchar snd_on;   /* 0xb0 */
    uchar State;   /* 0xb1 */
    short OutOfRangeCount;   /* 0xb2 */
    sfx_glow glow;   /* 0xb4 */
};
RS3D_CHECK_SIZE(RDISH_OBJECT_VARS, 0xec);
RS3D_CHECK_OFFSET(RDISH_OBJECT_VARS, common, 0x0);
RS3D_CHECK_OFFSET(RDISH_OBJECT_VARS, inst, 0x30);
RS3D_CHECK_OFFSET(RDISH_OBJECT_VARS, l3dParam, 0x34);
RS3D_CHECK_OFFSET(RDISH_OBJECT_VARS, ai, 0x38);
RS3D_CHECK_OFFSET(RDISH_OBJECT_VARS, tnode_Dish, 0x3c);
RS3D_CHECK_OFFSET(RDISH_OBJECT_VARS, tnode_Antenna, 0x40);
RS3D_CHECK_OFFSET(RDISH_OBJECT_VARS, node_Dish, 0x44);
RS3D_CHECK_OFFSET(RDISH_OBJECT_VARS, node_Antenna, 0x48);
RS3D_CHECK_OFFSET(RDISH_OBJECT_VARS, Radius, 0x4c);
RS3D_CHECK_OFFSET(RDISH_OBJECT_VARS, Scale, 0x50);
RS3D_CHECK_OFFSET(RDISH_OBJECT_VARS, Yaw, 0x54);
RS3D_CHECK_OFFSET(RDISH_OBJECT_VARS, Pitch, 0x58);
RS3D_CHECK_OFFSET(RDISH_OBJECT_VARS, DishOffsetY, 0x5c);
RS3D_CHECK_OFFSET(RDISH_OBJECT_VARS, TrackingSpeed, 0x60);
RS3D_CHECK_OFFSET(RDISH_OBJECT_VARS, HitGroupNode, 0x64);
RS3D_CHECK_OFFSET(RDISH_OBJECT_VARS, RadarGroupNode, 0x66);
RS3D_CHECK_OFFSET(RDISH_OBJECT_VARS, SideGroupNode, 0x68);
RS3D_CHECK_OFFSET(RDISH_OBJECT_VARS, Class5GroupNode, 0x6a);
RS3D_CHECK_OFFSET(RDISH_OBJECT_VARS, loop_snd, 0x6c);
RS3D_CHECK_OFFSET(RDISH_OBJECT_VARS, snd_on, 0xb0);
RS3D_CHECK_OFFSET(RDISH_OBJECT_VARS, State, 0xb1);
RS3D_CHECK_OFFSET(RDISH_OBJECT_VARS, OutOfRangeCount, 0xb2);
RS3D_CHECK_OFFSET(RDISH_OBJECT_VARS, glow, 0xb4);

typedef ACCESS_MASK REGSAM;

typedef _RGNDATAHEADER RGNDATAHEADER;

struct RUN_LIST {
    RUN_LIST *next;   /* 0x0 */
    float vol;   /* 0x4 */
    SND_EMITTER *em;   /* 0x8 */
};
RS3D_CHECK_SIZE(RUN_LIST, 0xc);
RS3D_CHECK_OFFSET(RUN_LIST, next, 0x0);
RS3D_CHECK_OFFSET(RUN_LIST, vol, 0x4);
RS3D_CHECK_OFFSET(RUN_LIST, em, 0x8);

struct ResModeInfo {
    int Width;   /* 0x0 */
    int Height;   /* 0x4 */
    int Mode;   /* 0x8 */
};
RS3D_CHECK_SIZE(ResModeInfo, 0xc);
RS3D_CHECK_OFFSET(ResModeInfo, Width, 0x0);
RS3D_CHECK_OFFSET(ResModeInfo, Height, 0x4);
RS3D_CHECK_OFFSET(ResModeInfo, Mode, 0x8);

struct SAL_MIX0_VOICE {
    short *start;   /* 0x0 */
    int len;   /* 0x4 */
    short *loop;   /* 0x8 */
    uint looplen;   /* 0xc */
    int tail;   /* 0x10 */
    ushort pitch;   /* 0x14 */
    byte active;   /* 0x16 */
    byte flags;   /* 0x17 */
    short *pos;   /* 0x18 */
    int remain;   /* 0x1c */
    uint frac;   /* 0x20 */
    float interp;   /* 0x24 */
    float vol[2];   /* 0x28 */
    float startlevel;   /* 0x30 */
    float step;   /* 0x34 */
    float level;   /* 0x38 */
    ushort attack;   /* 0x3c */
    ushort decay;   /* 0x3e */
    float sustain;   /* 0x40 */
    ushort release;   /* 0x44 */
    byte phase;   /* 0x46 */
    byte keyon;   /* 0x47 */
    float time;   /* 0x48 */
    float dpop[2];   /* 0x4c */
};
RS3D_CHECK_SIZE(SAL_MIX0_VOICE, 0x54);
RS3D_CHECK_OFFSET(SAL_MIX0_VOICE, start, 0x0);
RS3D_CHECK_OFFSET(SAL_MIX0_VOICE, len, 0x4);
RS3D_CHECK_OFFSET(SAL_MIX0_VOICE, loop, 0x8);
RS3D_CHECK_OFFSET(SAL_MIX0_VOICE, looplen, 0xc);
RS3D_CHECK_OFFSET(SAL_MIX0_VOICE, tail, 0x10);
RS3D_CHECK_OFFSET(SAL_MIX0_VOICE, pitch, 0x14);
RS3D_CHECK_OFFSET(SAL_MIX0_VOICE, active, 0x16);
RS3D_CHECK_OFFSET(SAL_MIX0_VOICE, flags, 0x17);
RS3D_CHECK_OFFSET(SAL_MIX0_VOICE, pos, 0x18);
RS3D_CHECK_OFFSET(SAL_MIX0_VOICE, remain, 0x1c);
RS3D_CHECK_OFFSET(SAL_MIX0_VOICE, frac, 0x20);
RS3D_CHECK_OFFSET(SAL_MIX0_VOICE, interp, 0x24);
RS3D_CHECK_OFFSET(SAL_MIX0_VOICE, vol, 0x28);
RS3D_CHECK_OFFSET(SAL_MIX0_VOICE, startlevel, 0x30);
RS3D_CHECK_OFFSET(SAL_MIX0_VOICE, step, 0x34);
RS3D_CHECK_OFFSET(SAL_MIX0_VOICE, level, 0x38);
RS3D_CHECK_OFFSET(SAL_MIX0_VOICE, attack, 0x3c);
RS3D_CHECK_OFFSET(SAL_MIX0_VOICE, decay, 0x3e);
RS3D_CHECK_OFFSET(SAL_MIX0_VOICE, sustain, 0x40);
RS3D_CHECK_OFFSET(SAL_MIX0_VOICE, release, 0x44);
RS3D_CHECK_OFFSET(SAL_MIX0_VOICE, phase, 0x46);
RS3D_CHECK_OFFSET(SAL_MIX0_VOICE, keyon, 0x47);
RS3D_CHECK_OFFSET(SAL_MIX0_VOICE, time, 0x48);
RS3D_CHECK_OFFSET(SAL_MIX0_VOICE, dpop, 0x4c);

struct SAL_MIX1_DPOP_FLOAT {
    float out[4];   /* 0x0 */
};
RS3D_CHECK_SIZE(SAL_MIX1_DPOP_FLOAT, 0x10);
RS3D_CHECK_OFFSET(SAL_MIX1_DPOP_FLOAT, out, 0x0);

struct SAL_MIX1_DPOP_INT {
    short out0[4];   /* 0x0 */
    short out1[4];   /* 0x8 */
    short out2[4];   /* 0x10 */
    short out3[4];   /* 0x18 */
};
RS3D_CHECK_SIZE(SAL_MIX1_DPOP_INT, 0x20);
RS3D_CHECK_OFFSET(SAL_MIX1_DPOP_INT, out0, 0x0);
RS3D_CHECK_OFFSET(SAL_MIX1_DPOP_INT, out1, 0x8);
RS3D_CHECK_OFFSET(SAL_MIX1_DPOP_INT, out2, 0x10);
RS3D_CHECK_OFFSET(SAL_MIX1_DPOP_INT, out3, 0x18);

union SAL_MIX1_DPOP {
    SAL_MIX1_DPOP_INT i;
    SAL_MIX1_DPOP_FLOAT f;
};
RS3D_CHECK_SIZE(SAL_MIX1_DPOP, 0x20);

union SAL_MIX1_DPOP_SUM {
    int i;
    float f;
};
RS3D_CHECK_SIZE(SAL_MIX1_DPOP_SUM, 0x4);

struct SAL_MIX1_RAMP_FLOAT {
    float vol[4];   /* 0x0 */
    float delta[4];   /* 0x10 */
};
RS3D_CHECK_SIZE(SAL_MIX1_RAMP_FLOAT, 0x20);
RS3D_CHECK_OFFSET(SAL_MIX1_RAMP_FLOAT, vol, 0x0);
RS3D_CHECK_OFFSET(SAL_MIX1_RAMP_FLOAT, delta, 0x10);

struct SAL_MIX1_RAMP_INT {
    int vol0[4];   /* 0x0 */
    int vol1[4];   /* 0x10 */
};
RS3D_CHECK_SIZE(SAL_MIX1_RAMP_INT, 0x20);
RS3D_CHECK_OFFSET(SAL_MIX1_RAMP_INT, vol0, 0x0);
RS3D_CHECK_OFFSET(SAL_MIX1_RAMP_INT, vol1, 0x10);

union SAL_MIX1_RAMP {
    SAL_MIX1_RAMP_INT i;
    SAL_MIX1_RAMP_FLOAT f;
};
RS3D_CHECK_SIZE(SAL_MIX1_RAMP, 0x20);

struct SAL_MIX1_PARA {
    SAL_MIX1_RAMP ramp;   /* 0x0 */
    int vol2[4];   /* 0x20 */
    int vol3[4];   /* 0x30 */
    int delta0[4];   /* 0x40 */
    int delta1[4];   /* 0x50 */
    int delta2[4];   /* 0x60 */
    int delta3[4];   /* 0x70 */
    short *base;   /* 0x80 */
    void *dest0;   /* 0x84 */
    void *dest1;   /* 0x88 */
    void *dest2;   /* 0x8c */
    void *dest3;   /* 0x90 */
    int wraplimit;   /* 0x94 */
    int wrapbase;   /* 0x98 */
    uint stepint;   /* 0x9c */
    uint stepfrac;   /* 0xa0 */
    uint pos;   /* 0xa4 */
    uint frac;   /* 0xa8 */
    uint len;   /* 0xac */
    SAL_MIX1_DPOP dpop;   /* 0xb0 */
};
RS3D_CHECK_SIZE(SAL_MIX1_PARA, 0xd0);
RS3D_CHECK_OFFSET(SAL_MIX1_PARA, ramp, 0x0);
RS3D_CHECK_OFFSET(SAL_MIX1_PARA, vol2, 0x20);
RS3D_CHECK_OFFSET(SAL_MIX1_PARA, vol3, 0x30);
RS3D_CHECK_OFFSET(SAL_MIX1_PARA, delta0, 0x40);
RS3D_CHECK_OFFSET(SAL_MIX1_PARA, delta1, 0x50);
RS3D_CHECK_OFFSET(SAL_MIX1_PARA, delta2, 0x60);
RS3D_CHECK_OFFSET(SAL_MIX1_PARA, delta3, 0x70);
RS3D_CHECK_OFFSET(SAL_MIX1_PARA, base, 0x80);
RS3D_CHECK_OFFSET(SAL_MIX1_PARA, dest0, 0x84);
RS3D_CHECK_OFFSET(SAL_MIX1_PARA, dest1, 0x88);
RS3D_CHECK_OFFSET(SAL_MIX1_PARA, dest2, 0x8c);
RS3D_CHECK_OFFSET(SAL_MIX1_PARA, dest3, 0x90);
RS3D_CHECK_OFFSET(SAL_MIX1_PARA, wraplimit, 0x94);
RS3D_CHECK_OFFSET(SAL_MIX1_PARA, wrapbase, 0x98);
RS3D_CHECK_OFFSET(SAL_MIX1_PARA, stepint, 0x9c);
RS3D_CHECK_OFFSET(SAL_MIX1_PARA, stepfrac, 0xa0);
RS3D_CHECK_OFFSET(SAL_MIX1_PARA, pos, 0xa4);
RS3D_CHECK_OFFSET(SAL_MIX1_PARA, frac, 0xa8);
RS3D_CHECK_OFFSET(SAL_MIX1_PARA, len, 0xac);
RS3D_CHECK_OFFSET(SAL_MIX1_PARA, dpop, 0xb0);

struct SAL_MIX1_VOICE {
    byte active;   /* 0x0 */
    byte phase;   /* 0x1 */
    byte keyon;   /* 0x2 */
    byte volreset;   /* 0x3 */
    short *base;   /* 0x4 */
    uint pos;   /* 0x8 */
    uint frac;   /* 0xc */
    uint loop;   /* 0x10 */
    uint end;   /* 0x14 */
    uint looplen;   /* 0x18 */
    uint pitch;   /* 0x1c */
    short vol[4];   /* 0x20 */
    int lastvol[4];   /* 0x28 */
    ushort attack;   /* 0x38 */
    ushort decay;   /* 0x3a */
    uint sustain;   /* 0x3c */
    ushort release;   /* 0x40 */
    unsigned char _gap_0x42[2];
    int level;   /* 0x44 */
    int startlevel;   /* 0x48 */
    uint time;   /* 0x4c */
    SAL_MIX1_DPOP dpop;   /* 0x50 */
};
RS3D_CHECK_SIZE(SAL_MIX1_VOICE, 0x70);
RS3D_CHECK_OFFSET(SAL_MIX1_VOICE, active, 0x0);
RS3D_CHECK_OFFSET(SAL_MIX1_VOICE, phase, 0x1);
RS3D_CHECK_OFFSET(SAL_MIX1_VOICE, keyon, 0x2);
RS3D_CHECK_OFFSET(SAL_MIX1_VOICE, volreset, 0x3);
RS3D_CHECK_OFFSET(SAL_MIX1_VOICE, base, 0x4);
RS3D_CHECK_OFFSET(SAL_MIX1_VOICE, pos, 0x8);
RS3D_CHECK_OFFSET(SAL_MIX1_VOICE, frac, 0xc);
RS3D_CHECK_OFFSET(SAL_MIX1_VOICE, loop, 0x10);
RS3D_CHECK_OFFSET(SAL_MIX1_VOICE, end, 0x14);
RS3D_CHECK_OFFSET(SAL_MIX1_VOICE, looplen, 0x18);
RS3D_CHECK_OFFSET(SAL_MIX1_VOICE, pitch, 0x1c);
RS3D_CHECK_OFFSET(SAL_MIX1_VOICE, vol, 0x20);
RS3D_CHECK_OFFSET(SAL_MIX1_VOICE, lastvol, 0x28);
RS3D_CHECK_OFFSET(SAL_MIX1_VOICE, attack, 0x38);
RS3D_CHECK_OFFSET(SAL_MIX1_VOICE, decay, 0x3a);
RS3D_CHECK_OFFSET(SAL_MIX1_VOICE, sustain, 0x3c);
RS3D_CHECK_OFFSET(SAL_MIX1_VOICE, release, 0x40);
RS3D_CHECK_OFFSET(SAL_MIX1_VOICE, level, 0x44);
RS3D_CHECK_OFFSET(SAL_MIX1_VOICE, startlevel, 0x48);
RS3D_CHECK_OFFSET(SAL_MIX1_VOICE, time, 0x4c);
RS3D_CHECK_OFFSET(SAL_MIX1_VOICE, dpop, 0x50);

struct SAL_REVERB {
    uint tapCount;   /* 0x0 */
    float *delayLine;   /* 0x4 */
    uint index;   /* 0x8 */
    uint indexMask;   /* 0xc */
    float feedbackGain[2];   /* 0x10 */
    float dryGain[2];   /* 0x18 */
    float wetGain[2];   /* 0x20 */
    float tapGain[16][2];   /* 0x28 */
    uint tapLag[16][2];   /* 0xa8 */
};
RS3D_CHECK_SIZE(SAL_REVERB, 0x128);
RS3D_CHECK_OFFSET(SAL_REVERB, tapCount, 0x0);
RS3D_CHECK_OFFSET(SAL_REVERB, delayLine, 0x4);
RS3D_CHECK_OFFSET(SAL_REVERB, index, 0x8);
RS3D_CHECK_OFFSET(SAL_REVERB, indexMask, 0xc);
RS3D_CHECK_OFFSET(SAL_REVERB, feedbackGain, 0x10);
RS3D_CHECK_OFFSET(SAL_REVERB, dryGain, 0x18);
RS3D_CHECK_OFFSET(SAL_REVERB, wetGain, 0x20);
RS3D_CHECK_OFFSET(SAL_REVERB, tapGain, 0x28);
RS3D_CHECK_OFFSET(SAL_REVERB, tapLag, 0xa8);

struct SAMPLE_HEADER {
    uint info;   /* 0x0 */
    uint length;   /* 0x4 */
    uint loopOffset;   /* 0x8 */
    uint loopLength;   /* 0xc */
};
RS3D_CHECK_SIZE(SAMPLE_HEADER, 0x10);
RS3D_CHECK_OFFSET(SAMPLE_HEADER, info, 0x0);
RS3D_CHECK_OFFSET(SAMPLE_HEADER, length, 0x4);
RS3D_CHECK_OFFSET(SAMPLE_HEADER, loopOffset, 0x8);
RS3D_CHECK_OFFSET(SAMPLE_HEADER, loopLength, 0xc);

struct SAMPLE_INFO {
    uint info;   /* 0x0 */
    void *addr;   /* 0x4 */
    uint offset;   /* 0x8 */
    uint length;   /* 0xc */
    uint loop;   /* 0x10 */
    uint loopLength;   /* 0x14 */
    byte compType;   /* 0x18 */
    unsigned char _gap_0x19[3];
};
RS3D_CHECK_SIZE(SAMPLE_INFO, 0x1c);
RS3D_CHECK_OFFSET(SAMPLE_INFO, info, 0x0);
RS3D_CHECK_OFFSET(SAMPLE_INFO, addr, 0x4);
RS3D_CHECK_OFFSET(SAMPLE_INFO, offset, 0x8);
RS3D_CHECK_OFFSET(SAMPLE_INFO, length, 0xc);
RS3D_CHECK_OFFSET(SAMPLE_INFO, loop, 0x10);
RS3D_CHECK_OFFSET(SAMPLE_INFO, loopLength, 0x14);
RS3D_CHECK_OFFSET(SAMPLE_INFO, compType, 0x18);

struct SAMPLE_TAB {
    SAMPLE_HEADER *header;   /* 0x0 */
    void *data;   /* 0x4 */
    ushort id;   /* 0x8 */
    ushort reserved;   /* 0xa */
};
RS3D_CHECK_SIZE(SAMPLE_TAB, 0xc);
RS3D_CHECK_OFFSET(SAMPLE_TAB, header, 0x0);
RS3D_CHECK_OFFSET(SAMPLE_TAB, data, 0x4);
RS3D_CHECK_OFFSET(SAMPLE_TAB, id, 0x8);
RS3D_CHECK_OFFSET(SAMPLE_TAB, reserved, 0xa);

struct SDIR_DATA {
    ushort id;   /* 0x0 */
    ushort ref_cnt;   /* 0x2 */
    uint offset;   /* 0x4 */
    SAMPLE_HEADER header;   /* 0x8 */
};
RS3D_CHECK_SIZE(SDIR_DATA, 0x18);
RS3D_CHECK_OFFSET(SDIR_DATA, id, 0x0);
RS3D_CHECK_OFFSET(SDIR_DATA, ref_cnt, 0x2);
RS3D_CHECK_OFFSET(SDIR_DATA, offset, 0x4);
RS3D_CHECK_OFFSET(SDIR_DATA, header, 0x8);

struct SEQ_ARR {
    uint tTab;   /* 0x0 */
    uint pTab;   /* 0x4 */
    uint tmTab;   /* 0x8 */
    uint mTrack;   /* 0xc */
    uint bpm;   /* 0x10 */
    uint loopPoint;   /* 0x14 */
};
RS3D_CHECK_SIZE(SEQ_ARR, 0x18);
RS3D_CHECK_OFFSET(SEQ_ARR, tTab, 0x0);
RS3D_CHECK_OFFSET(SEQ_ARR, pTab, 0x4);
RS3D_CHECK_OFFSET(SEQ_ARR, tmTab, 0x8);
RS3D_CHECK_OFFSET(SEQ_ARR, mTrack, 0xc);
RS3D_CHECK_OFFSET(SEQ_ARR, bpm, 0x10);
RS3D_CHECK_OFFSET(SEQ_ARR, loopPoint, 0x14);

struct SEQ_ARRTRACK {
    SEQ_TENTRY *base;   /* 0x0 */
    SEQ_TENTRY *cur;   /* 0x4 */
    uint timeFrac;   /* 0x8 */
    uint time;   /* 0xc */
};
RS3D_CHECK_SIZE(SEQ_ARRTRACK, 0x10);
RS3D_CHECK_OFFSET(SEQ_ARRTRACK, base, 0x0);
RS3D_CHECK_OFFSET(SEQ_ARRTRACK, cur, 0x4);
RS3D_CHECK_OFFSET(SEQ_ARRTRACK, timeFrac, 0x8);
RS3D_CHECK_OFFSET(SEQ_ARRTRACK, time, 0xc);

struct SEQ_TRACK {
    uint timeFrac;   /* 0x0 */
    uint time;   /* 0x4 */
    SEQ_NOTE_DATA *event;   /* 0x8 */
    byte *pitchStream;   /* 0xc */
    byte *modStream;   /* 0x10 */
    ushort pitch;   /* 0x14 */
    ushort mod;   /* 0x16 */
    uint pitchTime;   /* 0x18 */
    uint modTime;   /* 0x1c */
    byte midi;   /* 0x20 */
    sbyte velOffset;   /* 0x21 */
    sbyte keyOffset;   /* 0x22 */
    byte trackId;   /* 0x23 */
};
RS3D_CHECK_SIZE(SEQ_TRACK, 0x24);
RS3D_CHECK_OFFSET(SEQ_TRACK, timeFrac, 0x0);
RS3D_CHECK_OFFSET(SEQ_TRACK, time, 0x4);
RS3D_CHECK_OFFSET(SEQ_TRACK, event, 0x8);
RS3D_CHECK_OFFSET(SEQ_TRACK, pitchStream, 0xc);
RS3D_CHECK_OFFSET(SEQ_TRACK, modStream, 0x10);
RS3D_CHECK_OFFSET(SEQ_TRACK, pitch, 0x14);
RS3D_CHECK_OFFSET(SEQ_TRACK, mod, 0x16);
RS3D_CHECK_OFFSET(SEQ_TRACK, pitchTime, 0x18);
RS3D_CHECK_OFFSET(SEQ_TRACK, modTime, 0x1c);
RS3D_CHECK_OFFSET(SEQ_TRACK, midi, 0x20);
RS3D_CHECK_OFFSET(SEQ_TRACK, velOffset, 0x21);
RS3D_CHECK_OFFSET(SEQ_TRACK, keyOffset, 0x22);
RS3D_CHECK_OFFSET(SEQ_TRACK, trackId, 0x23);

struct SND_CROSSFADE {
    uint seqId;   /* 0x0 */
    ushort fadeOutTime;   /* 0x4 */
    unsigned char _gap_0x6[2];
    uint newSeqId;   /* 0x8 */
    ushort fadeInTime;   /* 0xc */
    unsigned char _gap_0xe[2];
    void *arrfile;   /* 0x10 */
    ushort sgid;   /* 0x14 */
    ushort sid;   /* 0x16 */
    uchar volume;   /* 0x18 */
    unsigned char _gap_0x19[3];
    uint mask1;   /* 0x1c */
    uint mask2;   /* 0x20 */
    ushort speed;   /* 0x24 */
    byte flags;   /* 0x26 */
    unsigned char _gap_0x27[1];
};
RS3D_CHECK_SIZE(SND_CROSSFADE, 0x28);
RS3D_CHECK_OFFSET(SND_CROSSFADE, seqId, 0x0);
RS3D_CHECK_OFFSET(SND_CROSSFADE, fadeOutTime, 0x4);
RS3D_CHECK_OFFSET(SND_CROSSFADE, newSeqId, 0x8);
RS3D_CHECK_OFFSET(SND_CROSSFADE, fadeInTime, 0xc);
RS3D_CHECK_OFFSET(SND_CROSSFADE, arrfile, 0x10);
RS3D_CHECK_OFFSET(SND_CROSSFADE, sgid, 0x14);
RS3D_CHECK_OFFSET(SND_CROSSFADE, sid, 0x16);
RS3D_CHECK_OFFSET(SND_CROSSFADE, volume, 0x18);
RS3D_CHECK_OFFSET(SND_CROSSFADE, mask1, 0x1c);
RS3D_CHECK_OFFSET(SND_CROSSFADE, mask2, 0x20);
RS3D_CHECK_OFFSET(SND_CROSSFADE, speed, 0x24);
RS3D_CHECK_OFFSET(SND_CROSSFADE, flags, 0x26);

struct SEQ_INSTANCE {
    uint id;   /* 0x0 */
    SEQ_PAGE *normPages;   /* 0x4 */
    BYTE normTrans[128];   /* 0x8 */
    SEQ_PAGE *drumPages;   /* 0x88 */
    BYTE drumTrans[128];   /* 0x8c */
    SEQ_ARR *song;   /* 0x10c */
    uint mask[2];   /* 0x110 */
    uint tickDeltaFrac;   /* 0x118 */
    int tickDelta;   /* 0x11c */
    int tickDeltaHalf;   /* 0x120 */
    uint bpm;   /* 0x124 */
    SEQ_ARRTRACK arr[64];   /* 0x128 */
    byte trackVolGroup[64];   /* 0x528 */
    SEQ_TRACK track[64];   /* 0x568 */
    SEQ_MTRACK_DATA *mtrackBase;   /* 0xe68 */
    SEQ_MTRACK_DATA *mtrackCur;   /* 0xe6c */
    uint mtrackTimeFrac;   /* 0xe70 */
    uint mtrackTime;   /* 0xe74 */
    SEQ_NOTE *notes;   /* 0xe78 */
    SEQ_NOTE *keyOffNotes;   /* 0xe7c */
    uint prg[16];   /* 0xe80 */
    byte running;   /* 0xec0 */
    byte free;   /* 0xec1 */
    ushort speed;   /* 0xec2 */
    byte vGroup;   /* 0xec4 */
    byte noLoop;   /* 0xec5 */
    ushort loopCnt;   /* 0xec6 */
    SND_CROSSFADE xfade;   /* 0xec8 */
    uint *xfadeNewSeqId;   /* 0xef0 */
    byte xfadePending;   /* 0xef4 */
    unsigned char _gap_0xef5[3];
};
RS3D_CHECK_SIZE(SEQ_INSTANCE, 0xef8);
RS3D_CHECK_OFFSET(SEQ_INSTANCE, id, 0x0);
RS3D_CHECK_OFFSET(SEQ_INSTANCE, normPages, 0x4);
RS3D_CHECK_OFFSET(SEQ_INSTANCE, normTrans, 0x8);
RS3D_CHECK_OFFSET(SEQ_INSTANCE, drumPages, 0x88);
RS3D_CHECK_OFFSET(SEQ_INSTANCE, drumTrans, 0x8c);
RS3D_CHECK_OFFSET(SEQ_INSTANCE, song, 0x10c);
RS3D_CHECK_OFFSET(SEQ_INSTANCE, mask, 0x110);
RS3D_CHECK_OFFSET(SEQ_INSTANCE, tickDeltaFrac, 0x118);
RS3D_CHECK_OFFSET(SEQ_INSTANCE, tickDelta, 0x11c);
RS3D_CHECK_OFFSET(SEQ_INSTANCE, tickDeltaHalf, 0x120);
RS3D_CHECK_OFFSET(SEQ_INSTANCE, bpm, 0x124);
RS3D_CHECK_OFFSET(SEQ_INSTANCE, arr, 0x128);
RS3D_CHECK_OFFSET(SEQ_INSTANCE, trackVolGroup, 0x528);
RS3D_CHECK_OFFSET(SEQ_INSTANCE, track, 0x568);
RS3D_CHECK_OFFSET(SEQ_INSTANCE, mtrackBase, 0xe68);
RS3D_CHECK_OFFSET(SEQ_INSTANCE, mtrackCur, 0xe6c);
RS3D_CHECK_OFFSET(SEQ_INSTANCE, mtrackTimeFrac, 0xe70);
RS3D_CHECK_OFFSET(SEQ_INSTANCE, mtrackTime, 0xe74);
RS3D_CHECK_OFFSET(SEQ_INSTANCE, notes, 0xe78);
RS3D_CHECK_OFFSET(SEQ_INSTANCE, keyOffNotes, 0xe7c);
RS3D_CHECK_OFFSET(SEQ_INSTANCE, prg, 0xe80);
RS3D_CHECK_OFFSET(SEQ_INSTANCE, running, 0xec0);
RS3D_CHECK_OFFSET(SEQ_INSTANCE, free, 0xec1);
RS3D_CHECK_OFFSET(SEQ_INSTANCE, speed, 0xec2);
RS3D_CHECK_OFFSET(SEQ_INSTANCE, vGroup, 0xec4);
RS3D_CHECK_OFFSET(SEQ_INSTANCE, noLoop, 0xec5);
RS3D_CHECK_OFFSET(SEQ_INSTANCE, loopCnt, 0xec6);
RS3D_CHECK_OFFSET(SEQ_INSTANCE, xfade, 0xec8);
RS3D_CHECK_OFFSET(SEQ_INSTANCE, xfadeNewSeqId, 0xef0);
RS3D_CHECK_OFFSET(SEQ_INSTANCE, xfadePending, 0xef4);

struct SEQ_MTRACK_DATA {
    uint time;   /* 0x0 */
    uint bpm;   /* 0x4 */
};
RS3D_CHECK_SIZE(SEQ_MTRACK_DATA, 0x8);
RS3D_CHECK_OFFSET(SEQ_MTRACK_DATA, time, 0x0);
RS3D_CHECK_OFFSET(SEQ_MTRACK_DATA, bpm, 0x4);

struct SEQ_NOTE {
    SEQ_NOTE *next;   /* 0x0 */
    SEQ_NOTE *prev;   /* 0x4 */
    uint vid;   /* 0x8 */
    int endTime;   /* 0xc */
    uint timeFrac;   /* 0x10 */
    int time;   /* 0x14 */
};
RS3D_CHECK_SIZE(SEQ_NOTE, 0x18);
RS3D_CHECK_OFFSET(SEQ_NOTE, next, 0x0);
RS3D_CHECK_OFFSET(SEQ_NOTE, prev, 0x4);
RS3D_CHECK_OFFSET(SEQ_NOTE, vid, 0x8);
RS3D_CHECK_OFFSET(SEQ_NOTE, endTime, 0xc);
RS3D_CHECK_OFFSET(SEQ_NOTE, timeFrac, 0x10);
RS3D_CHECK_OFFSET(SEQ_NOTE, time, 0x14);

struct SEQ_NOTE_DATA {
    uint time;   /* 0x0 */
    ushort length;   /* 0x4 */
    uchar key;   /* 0x6 */
    uchar velocity;   /* 0x7 */
};
RS3D_CHECK_SIZE(SEQ_NOTE_DATA, 0x8);
RS3D_CHECK_OFFSET(SEQ_NOTE_DATA, time, 0x0);
RS3D_CHECK_OFFSET(SEQ_NOTE_DATA, length, 0x4);
RS3D_CHECK_OFFSET(SEQ_NOTE_DATA, key, 0x6);
RS3D_CHECK_OFFSET(SEQ_NOTE_DATA, velocity, 0x7);

struct SEQ_PAGE {
    ushort macro;   /* 0x0 */
    byte prio;   /* 0x2 */
    byte maxVoices;   /* 0x3 */
    byte midi;   /* 0x4 */
    byte index;   /* 0x5 */
    unsigned char _gap_0x6[2];
};
RS3D_CHECK_SIZE(SEQ_PAGE, 0x8);
RS3D_CHECK_OFFSET(SEQ_PAGE, macro, 0x0);
RS3D_CHECK_OFFSET(SEQ_PAGE, prio, 0x2);
RS3D_CHECK_OFFSET(SEQ_PAGE, maxVoices, 0x3);
RS3D_CHECK_OFFSET(SEQ_PAGE, midi, 0x4);
RS3D_CHECK_OFFSET(SEQ_PAGE, index, 0x5);

struct SEQ_PATTERN {
    uint headerLen;   /* 0x0 */
    uint pitchBend;   /* 0x4 */
    uint modulation;   /* 0x8 */
    SEQ_NOTE_DATA noteData[1];   /* 0xc */
};
RS3D_CHECK_SIZE(SEQ_PATTERN, 0x14);
RS3D_CHECK_OFFSET(SEQ_PATTERN, headerLen, 0x0);
RS3D_CHECK_OFFSET(SEQ_PATTERN, pitchBend, 0x4);
RS3D_CHECK_OFFSET(SEQ_PATTERN, modulation, 0x8);
RS3D_CHECK_OFFSET(SEQ_PATTERN, noteData, 0xc);

struct SEQ_TENTRY_ADD {
    sbyte transpose;   /* 0x0 */
    sbyte velocityAdd;   /* 0x1 */
};
RS3D_CHECK_SIZE(SEQ_TENTRY_ADD, 0x2);
RS3D_CHECK_OFFSET(SEQ_TENTRY_ADD, transpose, 0x0);
RS3D_CHECK_OFFSET(SEQ_TENTRY_ADD, velocityAdd, 0x1);

union SEQ_TENTRY_ARG {
    ushort loopEntry;
    SEQ_TENTRY_ADD add;
};
RS3D_CHECK_SIZE(SEQ_TENTRY_ARG, 0x2);

struct SEQ_TENTRY {
    uint time;   /* 0x0 */
    uchar prgChange;   /* 0x4 */
    uchar volume;   /* 0x5 */
    uchar res[2];   /* 0x6 */
    ushort pattern;   /* 0x8 */
    SEQ_TENTRY_ARG arg;   /* 0xa */
};
RS3D_CHECK_SIZE(SEQ_TENTRY, 0xc);
RS3D_CHECK_OFFSET(SEQ_TENTRY, time, 0x0);
RS3D_CHECK_OFFSET(SEQ_TENTRY, prgChange, 0x4);
RS3D_CHECK_OFFSET(SEQ_TENTRY, volume, 0x5);
RS3D_CHECK_OFFSET(SEQ_TENTRY, res, 0x6);
RS3D_CHECK_OFFSET(SEQ_TENTRY, pattern, 0x8);
RS3D_CHECK_OFFSET(SEQ_TENTRY, arg, 0xa);

struct SFX_DETACH_END_MSG {
    ushort id;   /* 0x0 */
    uchar pad_0x2[2];   /* 0x2 */
    hal_vec3 pos;   /* 0x4 */
};
RS3D_CHECK_SIZE(SFX_DETACH_END_MSG, 0x10);
RS3D_CHECK_OFFSET(SFX_DETACH_END_MSG, id, 0x0);
RS3D_CHECK_OFFSET(SFX_DETACH_END_MSG, pad_0x2, 0x2);
RS3D_CHECK_OFFSET(SFX_DETACH_END_MSG, pos, 0x4);

struct SFX_DETACH_NEW_MSG {
    ushort parent;   /* 0x0 */
    uchar pad_0x2[2];   /* 0x2 */
    char *node_name;   /* 0x4 */
    hal_vec3 vel;   /* 0x8 */
    float gravity;   /* 0x14 */
    float lifetime;   /* 0x18 */
    float bounce;   /* 0x1c */
    hal_vec3 offset;   /* 0x20 */
    float spin;   /* 0x2c */
};
RS3D_CHECK_SIZE(SFX_DETACH_NEW_MSG, 0x30);
RS3D_CHECK_OFFSET(SFX_DETACH_NEW_MSG, parent, 0x0);
RS3D_CHECK_OFFSET(SFX_DETACH_NEW_MSG, pad_0x2, 0x2);
RS3D_CHECK_OFFSET(SFX_DETACH_NEW_MSG, node_name, 0x4);
RS3D_CHECK_OFFSET(SFX_DETACH_NEW_MSG, vel, 0x8);
RS3D_CHECK_OFFSET(SFX_DETACH_NEW_MSG, gravity, 0x14);
RS3D_CHECK_OFFSET(SFX_DETACH_NEW_MSG, lifetime, 0x18);
RS3D_CHECK_OFFSET(SFX_DETACH_NEW_MSG, bounce, 0x1c);
RS3D_CHECK_OFFSET(SFX_DETACH_NEW_MSG, offset, 0x20);
RS3D_CHECK_OFFSET(SFX_DETACH_NEW_MSG, spin, 0x2c);

struct SFX_DETACH_VARS {
    ushort watch_group;   /* 0x0 */
    unsigned char _gap_0x2[2];
    hal_node *tnode;   /* 0x4 */
    obj_common common;   /* 0x8 */
    float gravity;   /* 0x38 */
    float bounce;   /* 0x3c */
    float lifetime;   /* 0x40 */
    hal_matrix matrix;   /* 0x44 */
    hal_vec3 offset;   /* 0x74 */
    hal_vec3 axis;   /* 0x80 */
    float spin;   /* 0x8c */
    float bounce_time;   /* 0x90 */
};
RS3D_CHECK_SIZE(SFX_DETACH_VARS, 0x94);
RS3D_CHECK_OFFSET(SFX_DETACH_VARS, watch_group, 0x0);
RS3D_CHECK_OFFSET(SFX_DETACH_VARS, tnode, 0x4);
RS3D_CHECK_OFFSET(SFX_DETACH_VARS, common, 0x8);
RS3D_CHECK_OFFSET(SFX_DETACH_VARS, gravity, 0x38);
RS3D_CHECK_OFFSET(SFX_DETACH_VARS, bounce, 0x3c);
RS3D_CHECK_OFFSET(SFX_DETACH_VARS, lifetime, 0x40);
RS3D_CHECK_OFFSET(SFX_DETACH_VARS, matrix, 0x44);
RS3D_CHECK_OFFSET(SFX_DETACH_VARS, offset, 0x74);
RS3D_CHECK_OFFSET(SFX_DETACH_VARS, axis, 0x80);
RS3D_CHECK_OFFSET(SFX_DETACH_VARS, spin, 0x8c);
RS3D_CHECK_OFFSET(SFX_DETACH_VARS, bounce_time, 0x90);

struct SFX_ION_SPARK_NEW_MSG {
    float spread;   /* 0x0 */
    float size;   /* 0x4 */
    ushort parent;   /* 0x8 */
    unsigned char _gap_0xa[2];
};
RS3D_CHECK_SIZE(SFX_ION_SPARK_NEW_MSG, 0xc);
RS3D_CHECK_OFFSET(SFX_ION_SPARK_NEW_MSG, spread, 0x0);
RS3D_CHECK_OFFSET(SFX_ION_SPARK_NEW_MSG, size, 0x4);
RS3D_CHECK_OFFSET(SFX_ION_SPARK_NEW_MSG, parent, 0x8);

struct SFX_ION_SPARK_VARS {
    hal_vec3 pos;   /* 0x0 */
    float frame;   /* 0xc */
    hal_node node;   /* 0x10 */
    hal_mesh mesh;   /* 0x5c */
    sfx_sprite sprite;   /* 0xa0 */
    float age;   /* 0xd0 */
    float alpha;   /* 0xd4 */
    float base_size;   /* 0xd8 */
    float size;   /* 0xdc */
    float size_rate;   /* 0xe0 */
    float spread;   /* 0xe4 */
    hal_vec3 offset;   /* 0xe8 */
    ushort parent;   /* 0xf4 */
    ushort watch_group;   /* 0xf6 */
};
RS3D_CHECK_SIZE(SFX_ION_SPARK_VARS, 0xf8);
RS3D_CHECK_OFFSET(SFX_ION_SPARK_VARS, pos, 0x0);
RS3D_CHECK_OFFSET(SFX_ION_SPARK_VARS, frame, 0xc);
RS3D_CHECK_OFFSET(SFX_ION_SPARK_VARS, node, 0x10);
RS3D_CHECK_OFFSET(SFX_ION_SPARK_VARS, mesh, 0x5c);
RS3D_CHECK_OFFSET(SFX_ION_SPARK_VARS, sprite, 0xa0);
RS3D_CHECK_OFFSET(SFX_ION_SPARK_VARS, age, 0xd0);
RS3D_CHECK_OFFSET(SFX_ION_SPARK_VARS, alpha, 0xd4);
RS3D_CHECK_OFFSET(SFX_ION_SPARK_VARS, base_size, 0xd8);
RS3D_CHECK_OFFSET(SFX_ION_SPARK_VARS, size, 0xdc);
RS3D_CHECK_OFFSET(SFX_ION_SPARK_VARS, size_rate, 0xe0);
RS3D_CHECK_OFFSET(SFX_ION_SPARK_VARS, spread, 0xe4);
RS3D_CHECK_OFFSET(SFX_ION_SPARK_VARS, offset, 0xe8);
RS3D_CHECK_OFFSET(SFX_ION_SPARK_VARS, parent, 0xf4);
RS3D_CHECK_OFFSET(SFX_ION_SPARK_VARS, watch_group, 0xf6);

struct SFX_MODEL_FLAGS {
    char *name;   /* 0x0 */
    uint flags;   /* 0x4 */
};
RS3D_CHECK_SIZE(SFX_MODEL_FLAGS, 0x8);
RS3D_CHECK_OFFSET(SFX_MODEL_FLAGS, name, 0x0);
RS3D_CHECK_OFFSET(SFX_MODEL_FLAGS, flags, 0x4);

struct SHIELD_NEW_MSG {
    obj_common common;   /* 0x0 */
    hal_vec3 scale;   /* 0x30 */
    ushort parent;   /* 0x3c */
    unsigned char _gap_0x3e[2];
    char *model_name;   /* 0x40 */
};
RS3D_CHECK_SIZE(SHIELD_NEW_MSG, 0x44);
RS3D_CHECK_OFFSET(SHIELD_NEW_MSG, common, 0x0);
RS3D_CHECK_OFFSET(SHIELD_NEW_MSG, scale, 0x30);
RS3D_CHECK_OFFSET(SHIELD_NEW_MSG, parent, 0x3c);
RS3D_CHECK_OFFSET(SHIELD_NEW_MSG, model_name, 0x40);

struct shield_ripple {
    uchar rgb[3];   /* 0x0 */
    uchar alpha;   /* 0x3 */
    float drgb[3];   /* 0x4 */
    float dalpha;   /* 0x10 */
    float min_dot;   /* 0x14 */
    short dir[3];   /* 0x18 */
    uchar field_0x1e[2];   /* 0x1e */
    ushort flags;   /* 0x20 */
    uchar pad_0x22[2];   /* 0x22 */
    float rot_x;   /* 0x24 */
    float rot_y;   /* 0x28 */
    float rot_z;   /* 0x2c */
    float phase;   /* 0x30 */
    float phase_rate;   /* 0x34 */
    float amplitude;   /* 0x38 */
};
RS3D_CHECK_SIZE(shield_ripple, 0x3c);
RS3D_CHECK_OFFSET(shield_ripple, rgb, 0x0);
RS3D_CHECK_OFFSET(shield_ripple, alpha, 0x3);
RS3D_CHECK_OFFSET(shield_ripple, drgb, 0x4);
RS3D_CHECK_OFFSET(shield_ripple, dalpha, 0x10);
RS3D_CHECK_OFFSET(shield_ripple, min_dot, 0x14);
RS3D_CHECK_OFFSET(shield_ripple, dir, 0x18);
RS3D_CHECK_OFFSET(shield_ripple, field_0x1e, 0x1e);
RS3D_CHECK_OFFSET(shield_ripple, flags, 0x20);
RS3D_CHECK_OFFSET(shield_ripple, pad_0x22, 0x22);
RS3D_CHECK_OFFSET(shield_ripple, rot_x, 0x24);
RS3D_CHECK_OFFSET(shield_ripple, rot_y, 0x28);
RS3D_CHECK_OFFSET(shield_ripple, rot_z, 0x2c);
RS3D_CHECK_OFFSET(shield_ripple, phase, 0x30);
RS3D_CHECK_OFFSET(shield_ripple, phase_rate, 0x34);
RS3D_CHECK_OFFSET(shield_ripple, amplitude, 0x38);

struct shield_fx {
    uint **ilist;   /* 0x0 */
    hal_mesh *mesh;   /* 0x4 */
    shield_ripple ripple[4];   /* 0x8 */
};
RS3D_CHECK_SIZE(shield_fx, 0xf8);
RS3D_CHECK_OFFSET(shield_fx, ilist, 0x0);
RS3D_CHECK_OFFSET(shield_fx, mesh, 0x4);
RS3D_CHECK_OFFSET(shield_fx, ripple, 0x8);

struct SHIELD_OBJECT_VARS {
    object_inst *inst;   /* 0x0 */
    l3d_shield *l3dParam;   /* 0x4 */
    obj_common common;   /* 0x8 */
    shield_fx fx;   /* 0x38 */
    float timer;   /* 0x130 */
    uchar field_0x134[4];   /* 0x134 */
    float radius;   /* 0x138 */
    hal_vec3 scale;   /* 0x13c */
    hal_matrix rel_mtx;   /* 0x148 */
    ushort parent;   /* 0x178 */
    short OutOfRangeCount;   /* 0x17a */
    uchar state;   /* 0x17c */
    uchar pad_0x17d[3];   /* 0x17d */
};
RS3D_CHECK_SIZE(SHIELD_OBJECT_VARS, 0x180);
RS3D_CHECK_OFFSET(SHIELD_OBJECT_VARS, inst, 0x0);
RS3D_CHECK_OFFSET(SHIELD_OBJECT_VARS, l3dParam, 0x4);
RS3D_CHECK_OFFSET(SHIELD_OBJECT_VARS, common, 0x8);
RS3D_CHECK_OFFSET(SHIELD_OBJECT_VARS, fx, 0x38);
RS3D_CHECK_OFFSET(SHIELD_OBJECT_VARS, timer, 0x130);
RS3D_CHECK_OFFSET(SHIELD_OBJECT_VARS, field_0x134, 0x134);
RS3D_CHECK_OFFSET(SHIELD_OBJECT_VARS, radius, 0x138);
RS3D_CHECK_OFFSET(SHIELD_OBJECT_VARS, scale, 0x13c);
RS3D_CHECK_OFFSET(SHIELD_OBJECT_VARS, rel_mtx, 0x148);
RS3D_CHECK_OFFSET(SHIELD_OBJECT_VARS, parent, 0x178);
RS3D_CHECK_OFFSET(SHIELD_OBJECT_VARS, OutOfRangeCount, 0x17a);
RS3D_CHECK_OFFSET(SHIELD_OBJECT_VARS, state, 0x17c);
RS3D_CHECK_OFFSET(SHIELD_OBJECT_VARS, pad_0x17d, 0x17d);

struct SHOCK_NEW_MSG {
    obj_common *common;   /* 0x0 */
    hal_rgba *color;   /* 0x4 */
    int kind;   /* 0x8 */
    float start_size;   /* 0xc */
    float end_size;   /* 0x10 */
    float duration;   /* 0x14 */
};
RS3D_CHECK_SIZE(SHOCK_NEW_MSG, 0x18);
RS3D_CHECK_OFFSET(SHOCK_NEW_MSG, common, 0x0);
RS3D_CHECK_OFFSET(SHOCK_NEW_MSG, color, 0x4);
RS3D_CHECK_OFFSET(SHOCK_NEW_MSG, kind, 0x8);
RS3D_CHECK_OFFSET(SHOCK_NEW_MSG, start_size, 0xc);
RS3D_CHECK_OFFSET(SHOCK_NEW_MSG, end_size, 0x10);
RS3D_CHECK_OFFSET(SHOCK_NEW_MSG, duration, 0x14);

struct SHOCK_VARS {
    object_simple_inst *inst;   /* 0x0 */
    obj_common common;   /* 0x4 */
    hal_rgba color;   /* 0x34 */
    int kind;   /* 0x38 */
    float start_size;   /* 0x3c */
    float size_range;   /* 0x40 */
    float life;   /* 0x44 */
    float fade_rate;   /* 0x48 */
    float spin_rate;   /* 0x4c */
    float spin;   /* 0x50 */
};
RS3D_CHECK_SIZE(SHOCK_VARS, 0x54);
RS3D_CHECK_OFFSET(SHOCK_VARS, inst, 0x0);
RS3D_CHECK_OFFSET(SHOCK_VARS, common, 0x4);
RS3D_CHECK_OFFSET(SHOCK_VARS, color, 0x34);
RS3D_CHECK_OFFSET(SHOCK_VARS, kind, 0x38);
RS3D_CHECK_OFFSET(SHOCK_VARS, start_size, 0x3c);
RS3D_CHECK_OFFSET(SHOCK_VARS, size_range, 0x40);
RS3D_CHECK_OFFSET(SHOCK_VARS, life, 0x44);
RS3D_CHECK_OFFSET(SHOCK_VARS, fade_rate, 0x48);
RS3D_CHECK_OFFSET(SHOCK_VARS, spin_rate, 0x4c);
RS3D_CHECK_OFFSET(SHOCK_VARS, spin, 0x50);

struct SHUTTLE_OBJECT_VARS {
    obj_common common;   /* 0x0 */
    object_inst *inst;   /* 0x30 */
    l3d_shuttle *l3dParam;   /* 0x34 */
    AI_VARS *ai;   /* 0x38 */
    hal_node *tnode_Wing1;   /* 0x3c */
    hal_node *tnode_Wing2;   /* 0x40 */
    hob_tnode *wing1_node;   /* 0x44 */
    hob_tnode *wing2_node;   /* 0x48 */
    float radius;   /* 0x4c */
    float scale;   /* 0x50 */
    ushort hit_node;   /* 0x54 */
    ushort radar_node;   /* 0x56 */
    ushort side_node;   /* 0x58 */
    ushort class5_node;   /* 0x5a */
    short ShotPoint;   /* 0x5c */
    short State;   /* 0x5e */
    float WingAngle;   /* 0x60 */
    float WingPos;   /* 0x64 */
    float WingSpeed;   /* 0x68 */
    int updates_out_of_range;   /* 0x6c */
    hal_vec3 SpinAxis;   /* 0x70 */
    float SpinSpeed;   /* 0x7c */
    SND_EMITTER loop_snd;   /* 0x80 */
    uchar snd_on;   /* 0xc4 */
    uchar Type;   /* 0xc5 */
    unsigned char _gap_0xc6[2];
    sfx_glow glow;   /* 0xc8 */
};
RS3D_CHECK_SIZE(SHUTTLE_OBJECT_VARS, 0x100);
RS3D_CHECK_OFFSET(SHUTTLE_OBJECT_VARS, common, 0x0);
RS3D_CHECK_OFFSET(SHUTTLE_OBJECT_VARS, inst, 0x30);
RS3D_CHECK_OFFSET(SHUTTLE_OBJECT_VARS, l3dParam, 0x34);
RS3D_CHECK_OFFSET(SHUTTLE_OBJECT_VARS, ai, 0x38);
RS3D_CHECK_OFFSET(SHUTTLE_OBJECT_VARS, tnode_Wing1, 0x3c);
RS3D_CHECK_OFFSET(SHUTTLE_OBJECT_VARS, tnode_Wing2, 0x40);
RS3D_CHECK_OFFSET(SHUTTLE_OBJECT_VARS, wing1_node, 0x44);
RS3D_CHECK_OFFSET(SHUTTLE_OBJECT_VARS, wing2_node, 0x48);
RS3D_CHECK_OFFSET(SHUTTLE_OBJECT_VARS, radius, 0x4c);
RS3D_CHECK_OFFSET(SHUTTLE_OBJECT_VARS, scale, 0x50);
RS3D_CHECK_OFFSET(SHUTTLE_OBJECT_VARS, hit_node, 0x54);
RS3D_CHECK_OFFSET(SHUTTLE_OBJECT_VARS, radar_node, 0x56);
RS3D_CHECK_OFFSET(SHUTTLE_OBJECT_VARS, side_node, 0x58);
RS3D_CHECK_OFFSET(SHUTTLE_OBJECT_VARS, class5_node, 0x5a);
RS3D_CHECK_OFFSET(SHUTTLE_OBJECT_VARS, ShotPoint, 0x5c);
RS3D_CHECK_OFFSET(SHUTTLE_OBJECT_VARS, State, 0x5e);
RS3D_CHECK_OFFSET(SHUTTLE_OBJECT_VARS, WingAngle, 0x60);
RS3D_CHECK_OFFSET(SHUTTLE_OBJECT_VARS, WingPos, 0x64);
RS3D_CHECK_OFFSET(SHUTTLE_OBJECT_VARS, WingSpeed, 0x68);
RS3D_CHECK_OFFSET(SHUTTLE_OBJECT_VARS, updates_out_of_range, 0x6c);
RS3D_CHECK_OFFSET(SHUTTLE_OBJECT_VARS, SpinAxis, 0x70);
RS3D_CHECK_OFFSET(SHUTTLE_OBJECT_VARS, SpinSpeed, 0x7c);
RS3D_CHECK_OFFSET(SHUTTLE_OBJECT_VARS, loop_snd, 0x80);
RS3D_CHECK_OFFSET(SHUTTLE_OBJECT_VARS, snd_on, 0xc4);
RS3D_CHECK_OFFSET(SHUTTLE_OBJECT_VARS, Type, 0xc5);
RS3D_CHECK_OFFSET(SHUTTLE_OBJECT_VARS, glow, 0xc8);

typedef ULONG_PTR SIZE_T;

struct SMOKE_NEW_MSG {
    hal_vec3 *pos;   /* 0x0 */
    float size;   /* 0x4 */
    hal_rgba *color;   /* 0x8 */
};
RS3D_CHECK_SIZE(SMOKE_NEW_MSG, 0xc);
RS3D_CHECK_OFFSET(SMOKE_NEW_MSG, pos, 0x0);
RS3D_CHECK_OFFSET(SMOKE_NEW_MSG, size, 0x4);
RS3D_CHECK_OFFSET(SMOKE_NEW_MSG, color, 0x8);

struct SND_LISTENER {
    SND_LISTENER *next;   /* 0x0 */
    SND_LISTENER *prev;   /* 0x4 */
    uint flags;   /* 0x8 */
    float pos[3];   /* 0xc */
    float dir[3];   /* 0x18 */
    float heading[3];   /* 0x24 */
    float right[3];   /* 0x30 */
    float down[3];   /* 0x3c */
    float mat[12];   /* 0x48 */
    float surround_dis_front;   /* 0x78 */
    float surround_dis_back;   /* 0x7c */
    float soundspeed;   /* 0x80 */
    float vol;   /* 0x84 */
};
RS3D_CHECK_SIZE(SND_LISTENER, 0x88);
RS3D_CHECK_OFFSET(SND_LISTENER, next, 0x0);
RS3D_CHECK_OFFSET(SND_LISTENER, prev, 0x4);
RS3D_CHECK_OFFSET(SND_LISTENER, flags, 0x8);
RS3D_CHECK_OFFSET(SND_LISTENER, pos, 0xc);
RS3D_CHECK_OFFSET(SND_LISTENER, dir, 0x18);
RS3D_CHECK_OFFSET(SND_LISTENER, heading, 0x24);
RS3D_CHECK_OFFSET(SND_LISTENER, right, 0x30);
RS3D_CHECK_OFFSET(SND_LISTENER, down, 0x3c);
RS3D_CHECK_OFFSET(SND_LISTENER, mat, 0x48);
RS3D_CHECK_OFFSET(SND_LISTENER, surround_dis_front, 0x78);
RS3D_CHECK_OFFSET(SND_LISTENER, surround_dis_back, 0x7c);
RS3D_CHECK_OFFSET(SND_LISTENER, soundspeed, 0x80);
RS3D_CHECK_OFFSET(SND_LISTENER, vol, 0x84);

struct SND_PLAYBACKINFO {
    uint frq;   /* 0x0 */
    byte stereo;   /* 0x4 */
    byte bits;   /* 0x5 */
    char devname[256];   /* 0x6 */
    char version_text[256];   /* 0x106 */
    unsigned char _gap_0x206[2];
};
RS3D_CHECK_SIZE(SND_PLAYBACKINFO, 0x208);
RS3D_CHECK_OFFSET(SND_PLAYBACKINFO, frq, 0x0);
RS3D_CHECK_OFFSET(SND_PLAYBACKINFO, stereo, 0x4);
RS3D_CHECK_OFFSET(SND_PLAYBACKINFO, bits, 0x5);
RS3D_CHECK_OFFSET(SND_PLAYBACKINFO, devname, 0x6);
RS3D_CHECK_OFFSET(SND_PLAYBACKINFO, version_text, 0x106);

struct SND_PLAYPARA {
    uint flags;   /* 0x0 */
    uint mask1;   /* 0x4 */
    uint mask2;   /* 0x8 */
    ushort speed;   /* 0xc */
    ushort fadeInTime;   /* 0xe */
    byte volume;   /* 0x10 */
    unsigned char _gap_0x11[1];
    byte trackVolGroupCount;   /* 0x12 */
    unsigned char _gap_0x13[1];
    SND_SEQVOLDEF *trackVolGroups;   /* 0x14 */
    byte volGroupCount;   /* 0x18 */
    unsigned char _gap_0x19[3];
    byte *volGroups;   /* 0x1c */
};
RS3D_CHECK_SIZE(SND_PLAYPARA, 0x20);
RS3D_CHECK_OFFSET(SND_PLAYPARA, flags, 0x0);
RS3D_CHECK_OFFSET(SND_PLAYPARA, mask1, 0x4);
RS3D_CHECK_OFFSET(SND_PLAYPARA, mask2, 0x8);
RS3D_CHECK_OFFSET(SND_PLAYPARA, speed, 0xc);
RS3D_CHECK_OFFSET(SND_PLAYPARA, fadeInTime, 0xe);
RS3D_CHECK_OFFSET(SND_PLAYPARA, volume, 0x10);
RS3D_CHECK_OFFSET(SND_PLAYPARA, trackVolGroupCount, 0x12);
RS3D_CHECK_OFFSET(SND_PLAYPARA, trackVolGroups, 0x14);
RS3D_CHECK_OFFSET(SND_PLAYPARA, volGroupCount, 0x18);
RS3D_CHECK_OFFSET(SND_PLAYPARA, volGroups, 0x1c);

struct SND_REVERB {
    ushort buf_size;   /* 0x0 */
    ushort ref_off[8];   /* 0x2 */
    byte ref_vol[8];   /* 0x12 */
    byte ref_num;   /* 0x1a */
    byte fb_vol;   /* 0x1b */
    byte filter;   /* 0x1c */
    unsigned char _gap_0x1d[1];
    short filter_coef[4];   /* 0x1e */
};
RS3D_CHECK_SIZE(SND_REVERB, 0x26);
RS3D_CHECK_OFFSET(SND_REVERB, buf_size, 0x0);
RS3D_CHECK_OFFSET(SND_REVERB, ref_off, 0x2);
RS3D_CHECK_OFFSET(SND_REVERB, ref_vol, 0x12);
RS3D_CHECK_OFFSET(SND_REVERB, ref_num, 0x1a);
RS3D_CHECK_OFFSET(SND_REVERB, fb_vol, 0x1b);
RS3D_CHECK_OFFSET(SND_REVERB, filter, 0x1c);
RS3D_CHECK_OFFSET(SND_REVERB, filter_coef, 0x1e);

struct SND_SEQVOLDEF {
    byte track;   /* 0x0 */
    byte volGroup;   /* 0x1 */
};
RS3D_CHECK_SIZE(SND_SEQVOLDEF, 0x2);
RS3D_CHECK_OFFSET(SND_SEQVOLDEF, track, 0x0);
RS3D_CHECK_OFFSET(SND_SEQVOLDEF, volGroup, 0x1);

typedef bool __fastcall SND_STREAM_UPDATE_CALLBACK_fn(short *buffer1, uint len1, short *buffer2, uint len2, uint user);

typedef SND_STREAM_UPDATE_CALLBACK_fn *SND_STREAM_UPDATE_CALLBACK;

struct SOUNDBOX_OBJECT_VARS {
    undefined4 field_0x0;   /* 0x0 */
    l3d_soundbox *l3dParam;   /* 0x4 */
    obj_common common;   /* 0x8 */
    float InnerLeft;   /* 0x38 */
    float InnerBottom;   /* 0x3c */
    float InnerRight;   /* 0x40 */
    float InnerTop;   /* 0x44 */
    float RetriggerTimer;   /* 0x48 */
    bool RetriggerWait;   /* 0x4c */
    bool Entered;   /* 0x4d */
    bool HasInnerBox;   /* 0x4e */
    unsigned char _gap_0x4f[1];
};
RS3D_CHECK_SIZE(SOUNDBOX_OBJECT_VARS, 0x50);
RS3D_CHECK_OFFSET(SOUNDBOX_OBJECT_VARS, field_0x0, 0x0);
RS3D_CHECK_OFFSET(SOUNDBOX_OBJECT_VARS, l3dParam, 0x4);
RS3D_CHECK_OFFSET(SOUNDBOX_OBJECT_VARS, common, 0x8);
RS3D_CHECK_OFFSET(SOUNDBOX_OBJECT_VARS, InnerLeft, 0x38);
RS3D_CHECK_OFFSET(SOUNDBOX_OBJECT_VARS, InnerBottom, 0x3c);
RS3D_CHECK_OFFSET(SOUNDBOX_OBJECT_VARS, InnerRight, 0x40);
RS3D_CHECK_OFFSET(SOUNDBOX_OBJECT_VARS, InnerTop, 0x44);
RS3D_CHECK_OFFSET(SOUNDBOX_OBJECT_VARS, RetriggerTimer, 0x48);
RS3D_CHECK_OFFSET(SOUNDBOX_OBJECT_VARS, RetriggerWait, 0x4c);
RS3D_CHECK_OFFSET(SOUNDBOX_OBJECT_VARS, Entered, 0x4d);
RS3D_CHECK_OFFSET(SOUNDBOX_OBJECT_VARS, HasInnerBox, 0x4e);

struct SPEEDER_VARS {
    int player;   /* 0x0 */
    float brake_l_t;   /* 0x4 */
    float brake_r_t;   /* 0x8 */
    hal_node *flap_a;   /* 0xc */
    hal_node *flap_b;   /* 0x10 */
    hal_node *flap_c;   /* 0x14 */
    hal_node *flap_d;   /* 0x18 */
    hob_tnode *flap_a_node;   /* 0x1c */
    hob_tnode *flap_b_node;   /* 0x20 */
    hob_tnode *flap_c_node;   /* 0x24 */
    hob_tnode *flap_d_node;   /* 0x28 */
    uchar harpoon_out;   /* 0x2c */
    uchar towing;   /* 0x2d */
    uchar lap_speech_done;   /* 0x2e */
    byte harpoons_left;   /* 0x2f */
    obj_common points[4];   /* 0x30 */
    ushort tow_target;   /* 0xf0 */
    uchar pad_0xf2[2];   /* 0xf2 */
    int point_idx;   /* 0xf4 */
    float tow_timer;   /* 0xf8 */
    hal_vec3 tow_start;   /* 0xfc */
    byte wrap_state[2];   /* 0x108 */
    byte wrap_laps;   /* 0x10a */
    uchar pad_0x10b[1];   /* 0x10b */
    ushort target;   /* 0x10c */
    uchar pad_0x10e[2];   /* 0x10e */
    hal_vec3 aim;   /* 0x110 */
    uchar fire_latch;   /* 0x11c */
    uchar pad_0x11d[3];   /* 0x11d */
};
RS3D_CHECK_SIZE(SPEEDER_VARS, 0x120);
RS3D_CHECK_OFFSET(SPEEDER_VARS, player, 0x0);
RS3D_CHECK_OFFSET(SPEEDER_VARS, brake_l_t, 0x4);
RS3D_CHECK_OFFSET(SPEEDER_VARS, brake_r_t, 0x8);
RS3D_CHECK_OFFSET(SPEEDER_VARS, flap_a, 0xc);
RS3D_CHECK_OFFSET(SPEEDER_VARS, flap_b, 0x10);
RS3D_CHECK_OFFSET(SPEEDER_VARS, flap_c, 0x14);
RS3D_CHECK_OFFSET(SPEEDER_VARS, flap_d, 0x18);
RS3D_CHECK_OFFSET(SPEEDER_VARS, flap_a_node, 0x1c);
RS3D_CHECK_OFFSET(SPEEDER_VARS, flap_b_node, 0x20);
RS3D_CHECK_OFFSET(SPEEDER_VARS, flap_c_node, 0x24);
RS3D_CHECK_OFFSET(SPEEDER_VARS, flap_d_node, 0x28);
RS3D_CHECK_OFFSET(SPEEDER_VARS, harpoon_out, 0x2c);
RS3D_CHECK_OFFSET(SPEEDER_VARS, towing, 0x2d);
RS3D_CHECK_OFFSET(SPEEDER_VARS, lap_speech_done, 0x2e);
RS3D_CHECK_OFFSET(SPEEDER_VARS, harpoons_left, 0x2f);
RS3D_CHECK_OFFSET(SPEEDER_VARS, points, 0x30);
RS3D_CHECK_OFFSET(SPEEDER_VARS, tow_target, 0xf0);
RS3D_CHECK_OFFSET(SPEEDER_VARS, pad_0xf2, 0xf2);
RS3D_CHECK_OFFSET(SPEEDER_VARS, point_idx, 0xf4);
RS3D_CHECK_OFFSET(SPEEDER_VARS, tow_timer, 0xf8);
RS3D_CHECK_OFFSET(SPEEDER_VARS, tow_start, 0xfc);
RS3D_CHECK_OFFSET(SPEEDER_VARS, wrap_state, 0x108);
RS3D_CHECK_OFFSET(SPEEDER_VARS, wrap_laps, 0x10a);
RS3D_CHECK_OFFSET(SPEEDER_VARS, pad_0x10b, 0x10b);
RS3D_CHECK_OFFSET(SPEEDER_VARS, target, 0x10c);
RS3D_CHECK_OFFSET(SPEEDER_VARS, pad_0x10e, 0x10e);
RS3D_CHECK_OFFSET(SPEEDER_VARS, aim, 0x110);
RS3D_CHECK_OFFSET(SPEEDER_VARS, fire_latch, 0x11c);
RS3D_CHECK_OFFSET(SPEEDER_VARS, pad_0x11d, 0x11d);

struct START_GROUP {
    uint id;   /* 0x0 */
    START_LIST *list;   /* 0x4 */
    RUN_LIST *running;   /* 0x8 */
};
RS3D_CHECK_SIZE(START_GROUP, 0xc);
RS3D_CHECK_OFFSET(START_GROUP, id, 0x0);
RS3D_CHECK_OFFSET(START_GROUP, list, 0x4);
RS3D_CHECK_OFFSET(START_GROUP, running, 0x8);

struct START_LIST {
    START_LIST *next;   /* 0x0 */
    float vol;   /* 0x4 */
    float xPan;   /* 0x8 */
    float yPan;   /* 0xc */
    float zPan;   /* 0x10 */
    float pitch;   /* 0x14 */
    SND_EMITTER *em;   /* 0x18 */
};
RS3D_CHECK_SIZE(START_LIST, 0x1c);
RS3D_CHECK_OFFSET(START_LIST, next, 0x0);
RS3D_CHECK_OFFSET(START_LIST, vol, 0x4);
RS3D_CHECK_OFFSET(START_LIST, xPan, 0x8);
RS3D_CHECK_OFFSET(START_LIST, yPan, 0xc);
RS3D_CHECK_OFFSET(START_LIST, zPan, 0x10);
RS3D_CHECK_OFFSET(START_LIST, pitch, 0x14);
RS3D_CHECK_OFFSET(START_LIST, em, 0x18);

struct STREAM_INFO {
    byte state;   /* 0x0 */
    unsigned char _gap_0x1[3];
    SND_STREAM_UPDATE_CALLBACK updateFunction;   /* 0x4 */
    short *buffer;   /* 0x8 */
    uint size;   /* 0xc */
    uint last;   /* 0x10 */
    uint user;   /* 0x14 */
};
RS3D_CHECK_SIZE(STREAM_INFO, 0x18);
RS3D_CHECK_OFFSET(STREAM_INFO, state, 0x0);
RS3D_CHECK_OFFSET(STREAM_INFO, updateFunction, 0x4);
RS3D_CHECK_OFFSET(STREAM_INFO, buffer, 0x8);
RS3D_CHECK_OFFSET(STREAM_INFO, size, 0xc);
RS3D_CHECK_OFFSET(STREAM_INFO, last, 0x10);
RS3D_CHECK_OFFSET(STREAM_INFO, user, 0x14);

struct SYNTHMasterFader {
    int volume;   /* 0x0 */
    int target;   /* 0x4 */
    int delta;   /* 0x8 */
    int time;   /* 0xc */
    uint seqId;   /* 0x10 */
    byte type;   /* 0x14 */
    byte seqMode;   /* 0x15 */
    unsigned char _gap_0x16[2];
    int pauseVolume;   /* 0x18 */
    int pauseTarget;   /* 0x1c */
    int pauseDelta;   /* 0x20 */
    int pauseTime;   /* 0x24 */
};
RS3D_CHECK_SIZE(SYNTHMasterFader, 0x28);
RS3D_CHECK_OFFSET(SYNTHMasterFader, volume, 0x0);
RS3D_CHECK_OFFSET(SYNTHMasterFader, target, 0x4);
RS3D_CHECK_OFFSET(SYNTHMasterFader, delta, 0x8);
RS3D_CHECK_OFFSET(SYNTHMasterFader, time, 0xc);
RS3D_CHECK_OFFSET(SYNTHMasterFader, seqId, 0x10);
RS3D_CHECK_OFFSET(SYNTHMasterFader, type, 0x14);
RS3D_CHECK_OFFSET(SYNTHMasterFader, seqMode, 0x15);
RS3D_CHECK_OFFSET(SYNTHMasterFader, pauseVolume, 0x18);
RS3D_CHECK_OFFSET(SYNTHMasterFader, pauseTarget, 0x1c);
RS3D_CHECK_OFFSET(SYNTHMasterFader, pauseDelta, 0x20);
RS3D_CHECK_OFFSET(SYNTHMasterFader, pauseTime, 0x24);

struct SYNTH_LFO {
    uint time;   /* 0x0 */
    uint period;   /* 0x4 */
    short value;   /* 0x8 */
    unsigned char _gap_0xa[2];
};
RS3D_CHECK_SIZE(SYNTH_LFO, 0xc);
RS3D_CHECK_OFFSET(SYNTH_LFO, time, 0x0);
RS3D_CHECK_OFFSET(SYNTH_LFO, period, 0x4);
RS3D_CHECK_OFFSET(SYNTH_LFO, value, 0x8);

struct SYNTH_VOICE_SETUP {
    byte vol;   /* 0x0 */
    byte pan;   /* 0x1 */
    byte midi;   /* 0x2 */
    byte midiSet;   /* 0x3 */
    byte track;   /* 0x4 */
};
RS3D_CHECK_SIZE(SYNTH_VOICE_SETUP, 0x5);
RS3D_CHECK_OFFSET(SYNTH_VOICE_SETUP, vol, 0x0);
RS3D_CHECK_OFFSET(SYNTH_VOICE_SETUP, pan, 0x1);
RS3D_CHECK_OFFSET(SYNTH_VOICE_SETUP, midi, 0x2);
RS3D_CHECK_OFFSET(SYNTH_VOICE_SETUP, midiSet, 0x3);
RS3D_CHECK_OFFSET(SYNTH_VOICE_SETUP, track, 0x4);

struct SYNTH_VOICE {
    MSTEP *addr;   /* 0x0 */
    MSTEP *curAddr;   /* 0x4 */
    CALLSTACK callStack;   /* 0x8 */
    uint child;   /* 0x10 */
    uint parent;   /* 0x14 */
    VID_LIST *vidList;   /* 0x18 */
    MSTEP *trapEventAddr;   /* 0x1c */
    MSTEP *trapEventCurAddr;   /* 0x20 */
    uint cFlags;   /* 0x24 */
    uint age;   /* 0x28 */
    ushort ageSpeed;   /* 0x2c */
    byte prio;   /* 0x2e */
    byte track;   /* 0x2f */
    uint volume;   /* 0x30 */
    uint orgVolume;   /* 0x34 */
    uint panning;   /* 0x38 */
    int panDelta;   /* 0x3c */
    int wait;   /* 0x40 */
    int sweepOff[2];   /* 0x44 */
    byte sweepNum[2];   /* 0x4c */
    byte midi;   /* 0x4e */
    byte midiSet;   /* 0x4f */
    byte fxFlag;   /* 0x50 */
    unsigned char _gap_0x51[1];
    ushort orgNote;   /* 0x52 */
    ushort curNote;   /* 0x54 */
    SYNTH_VOICE_SETUP setup;   /* 0x56 */
    unsigned char _gap_0x5b[1];
    void *sAddr;   /* 0x5c */
    uint sInfo;   /* 0x60 */
    uint id;   /* 0x64 */
    ushort macroId;   /* 0x68 */
    unsigned char _gap_0x6a[2];
    ushort loop;   /* 0x6c */
    byte pbLowerKeyRange;   /* 0x6e */
    byte pbUpperKeyRange;   /* 0x6f */
    uint curPitch;   /* 0x70 */
    uint vibCurTime;   /* 0x74 */
    uint vibPeriod;   /* 0x78 */
    int vibCurOffset;   /* 0x7c */
    byte vibKeyRange;   /* 0x80 */
    byte vibCentRange;   /* 0x81 */
    unsigned char _gap_0x82[2];
    int sweepAdd[2];   /* 0x84 */
    int envDelta;   /* 0x8c */
    uint envTarget;   /* 0x90 */
    uint portTime;   /* 0x94 */
    uint portDuration;   /* 0x98 */
    uint portCurPitch;   /* 0x9c */
    byte portType;   /* 0xa0 */
    unsigned char _gap_0xa1[3];
    uint panTime;   /* 0xa4 */
    uint panTarget;   /* 0xa8 */
    byte sweepCnt[2];   /* 0xac */
    unsigned char _gap_0xae[2];
    uint envTime;   /* 0xb0 */
    ushort pbLast;   /* 0xb4 */
    ushort allocId;   /* 0xb6 */
    unsigned char _gap_0xb8[1];
    byte block;   /* 0xb9 */
    byte vGroup;   /* 0xba */
    byte setupVGroup;   /* 0xbb */
    sbyte curDetune;   /* 0xbc */
    byte lastNote;   /* 0xbd */
    ushort curOutputVolume;   /* 0xbe */
    CTRL_DEST inpVolume;   /* 0xc0 */
    CTRL_DEST inpPanning;   /* 0xd2 */
    CTRL_DEST inpSurroundPanning;   /* 0xe4 */
    CTRL_DEST inpPitchBend;   /* 0xf6 */
    CTRL_DEST inpDoppler;   /* 0x108 */
    CTRL_DEST inpModulation;   /* 0x11a */
    CTRL_DEST inpPedal;   /* 0x12c */
    CTRL_DEST inpPortamento;   /* 0x13e */
    CTRL_DEST inpReverb;   /* 0x150 */
    unsigned char _gap_0x162[2];
    SYNTH_LFO lfo[2];   /* 0x164 */
};
RS3D_CHECK_SIZE(SYNTH_VOICE, 0x17c);
RS3D_CHECK_OFFSET(SYNTH_VOICE, addr, 0x0);
RS3D_CHECK_OFFSET(SYNTH_VOICE, curAddr, 0x4);
RS3D_CHECK_OFFSET(SYNTH_VOICE, callStack, 0x8);
RS3D_CHECK_OFFSET(SYNTH_VOICE, child, 0x10);
RS3D_CHECK_OFFSET(SYNTH_VOICE, parent, 0x14);
RS3D_CHECK_OFFSET(SYNTH_VOICE, vidList, 0x18);
RS3D_CHECK_OFFSET(SYNTH_VOICE, trapEventAddr, 0x1c);
RS3D_CHECK_OFFSET(SYNTH_VOICE, trapEventCurAddr, 0x20);
RS3D_CHECK_OFFSET(SYNTH_VOICE, cFlags, 0x24);
RS3D_CHECK_OFFSET(SYNTH_VOICE, age, 0x28);
RS3D_CHECK_OFFSET(SYNTH_VOICE, ageSpeed, 0x2c);
RS3D_CHECK_OFFSET(SYNTH_VOICE, prio, 0x2e);
RS3D_CHECK_OFFSET(SYNTH_VOICE, track, 0x2f);
RS3D_CHECK_OFFSET(SYNTH_VOICE, volume, 0x30);
RS3D_CHECK_OFFSET(SYNTH_VOICE, orgVolume, 0x34);
RS3D_CHECK_OFFSET(SYNTH_VOICE, panning, 0x38);
RS3D_CHECK_OFFSET(SYNTH_VOICE, panDelta, 0x3c);
RS3D_CHECK_OFFSET(SYNTH_VOICE, wait, 0x40);
RS3D_CHECK_OFFSET(SYNTH_VOICE, sweepOff, 0x44);
RS3D_CHECK_OFFSET(SYNTH_VOICE, sweepNum, 0x4c);
RS3D_CHECK_OFFSET(SYNTH_VOICE, midi, 0x4e);
RS3D_CHECK_OFFSET(SYNTH_VOICE, midiSet, 0x4f);
RS3D_CHECK_OFFSET(SYNTH_VOICE, fxFlag, 0x50);
RS3D_CHECK_OFFSET(SYNTH_VOICE, orgNote, 0x52);
RS3D_CHECK_OFFSET(SYNTH_VOICE, curNote, 0x54);
RS3D_CHECK_OFFSET(SYNTH_VOICE, setup, 0x56);
RS3D_CHECK_OFFSET(SYNTH_VOICE, sAddr, 0x5c);
RS3D_CHECK_OFFSET(SYNTH_VOICE, sInfo, 0x60);
RS3D_CHECK_OFFSET(SYNTH_VOICE, id, 0x64);
RS3D_CHECK_OFFSET(SYNTH_VOICE, macroId, 0x68);
RS3D_CHECK_OFFSET(SYNTH_VOICE, loop, 0x6c);
RS3D_CHECK_OFFSET(SYNTH_VOICE, pbLowerKeyRange, 0x6e);
RS3D_CHECK_OFFSET(SYNTH_VOICE, pbUpperKeyRange, 0x6f);
RS3D_CHECK_OFFSET(SYNTH_VOICE, curPitch, 0x70);
RS3D_CHECK_OFFSET(SYNTH_VOICE, vibCurTime, 0x74);
RS3D_CHECK_OFFSET(SYNTH_VOICE, vibPeriod, 0x78);
RS3D_CHECK_OFFSET(SYNTH_VOICE, vibCurOffset, 0x7c);
RS3D_CHECK_OFFSET(SYNTH_VOICE, vibKeyRange, 0x80);
RS3D_CHECK_OFFSET(SYNTH_VOICE, vibCentRange, 0x81);
RS3D_CHECK_OFFSET(SYNTH_VOICE, sweepAdd, 0x84);
RS3D_CHECK_OFFSET(SYNTH_VOICE, envDelta, 0x8c);
RS3D_CHECK_OFFSET(SYNTH_VOICE, envTarget, 0x90);
RS3D_CHECK_OFFSET(SYNTH_VOICE, portTime, 0x94);
RS3D_CHECK_OFFSET(SYNTH_VOICE, portDuration, 0x98);
RS3D_CHECK_OFFSET(SYNTH_VOICE, portCurPitch, 0x9c);
RS3D_CHECK_OFFSET(SYNTH_VOICE, portType, 0xa0);
RS3D_CHECK_OFFSET(SYNTH_VOICE, panTime, 0xa4);
RS3D_CHECK_OFFSET(SYNTH_VOICE, panTarget, 0xa8);
RS3D_CHECK_OFFSET(SYNTH_VOICE, sweepCnt, 0xac);
RS3D_CHECK_OFFSET(SYNTH_VOICE, envTime, 0xb0);
RS3D_CHECK_OFFSET(SYNTH_VOICE, pbLast, 0xb4);
RS3D_CHECK_OFFSET(SYNTH_VOICE, allocId, 0xb6);
RS3D_CHECK_OFFSET(SYNTH_VOICE, block, 0xb9);
RS3D_CHECK_OFFSET(SYNTH_VOICE, vGroup, 0xba);
RS3D_CHECK_OFFSET(SYNTH_VOICE, setupVGroup, 0xbb);
RS3D_CHECK_OFFSET(SYNTH_VOICE, curDetune, 0xbc);
RS3D_CHECK_OFFSET(SYNTH_VOICE, lastNote, 0xbd);
RS3D_CHECK_OFFSET(SYNTH_VOICE, curOutputVolume, 0xbe);
RS3D_CHECK_OFFSET(SYNTH_VOICE, inpVolume, 0xc0);
RS3D_CHECK_OFFSET(SYNTH_VOICE, inpPanning, 0xd2);
RS3D_CHECK_OFFSET(SYNTH_VOICE, inpSurroundPanning, 0xe4);
RS3D_CHECK_OFFSET(SYNTH_VOICE, inpPitchBend, 0xf6);
RS3D_CHECK_OFFSET(SYNTH_VOICE, inpDoppler, 0x108);
RS3D_CHECK_OFFSET(SYNTH_VOICE, inpModulation, 0x11a);
RS3D_CHECK_OFFSET(SYNTH_VOICE, inpPedal, 0x12c);
RS3D_CHECK_OFFSET(SYNTH_VOICE, inpPortamento, 0x13e);
RS3D_CHECK_OFFSET(SYNTH_VOICE, inpReverb, 0x150);
RS3D_CHECK_OFFSET(SYNTH_VOICE, lfo, 0x164);

typedef _SYSTEMTIME SYSTEMTIME;

struct T16_VARS {
    int player;   /* 0x0 */
    float speed_scale;   /* 0x4 */
};
RS3D_CHECK_SIZE(T16_VARS, 0x8);
RS3D_CHECK_OFFSET(T16_VARS, player, 0x0);
RS3D_CHECK_OFFSET(T16_VARS, speed_scale, 0x4);

struct TDROID_OBJECT_VARS {
    obj_common common;   /* 0x0 */
    object_inst *inst;   /* 0x30 */
    l3d_tdroid *l3dParam;   /* 0x34 */
    AI_VARS *ai;   /* 0x38 */
    hal_node *tnode_Guns;   /* 0x3c */
    hal_node *tnode_Barrels;   /* 0x40 */
    hob_tnode *guns_node;   /* 0x44 */
    hob_tnode *barrels_node;   /* 0x48 */
    float radius;   /* 0x4c */
    float scale;   /* 0x50 */
    float Yaw;   /* 0x54 */
    float Pitch;   /* 0x58 */
    float guns_y;   /* 0x5c */
    ushort hit_node;   /* 0x60 */
    ushort radar_node;   /* 0x62 */
    ushort side_node;   /* 0x64 */
    ushort class5_node;   /* 0x66 */
    SND_EMITTER loop_snd_a;   /* 0x68 */
    SND_EMITTER loop_snd_b;   /* 0xac */
    bool snd_a_on;   /* 0xf0 */
    bool snd_b_on;   /* 0xf1 */
    char updates_out_of_range;   /* 0xf2 */
    uchar State;   /* 0xf3 */
    float TrackingSpeed;   /* 0xf4 */
    float RecoilTime;   /* 0xf8 */
    float RecoilAmount;   /* 0xfc */
};
RS3D_CHECK_SIZE(TDROID_OBJECT_VARS, 0x100);
RS3D_CHECK_OFFSET(TDROID_OBJECT_VARS, common, 0x0);
RS3D_CHECK_OFFSET(TDROID_OBJECT_VARS, inst, 0x30);
RS3D_CHECK_OFFSET(TDROID_OBJECT_VARS, l3dParam, 0x34);
RS3D_CHECK_OFFSET(TDROID_OBJECT_VARS, ai, 0x38);
RS3D_CHECK_OFFSET(TDROID_OBJECT_VARS, tnode_Guns, 0x3c);
RS3D_CHECK_OFFSET(TDROID_OBJECT_VARS, tnode_Barrels, 0x40);
RS3D_CHECK_OFFSET(TDROID_OBJECT_VARS, guns_node, 0x44);
RS3D_CHECK_OFFSET(TDROID_OBJECT_VARS, barrels_node, 0x48);
RS3D_CHECK_OFFSET(TDROID_OBJECT_VARS, radius, 0x4c);
RS3D_CHECK_OFFSET(TDROID_OBJECT_VARS, scale, 0x50);
RS3D_CHECK_OFFSET(TDROID_OBJECT_VARS, Yaw, 0x54);
RS3D_CHECK_OFFSET(TDROID_OBJECT_VARS, Pitch, 0x58);
RS3D_CHECK_OFFSET(TDROID_OBJECT_VARS, guns_y, 0x5c);
RS3D_CHECK_OFFSET(TDROID_OBJECT_VARS, hit_node, 0x60);
RS3D_CHECK_OFFSET(TDROID_OBJECT_VARS, radar_node, 0x62);
RS3D_CHECK_OFFSET(TDROID_OBJECT_VARS, side_node, 0x64);
RS3D_CHECK_OFFSET(TDROID_OBJECT_VARS, class5_node, 0x66);
RS3D_CHECK_OFFSET(TDROID_OBJECT_VARS, loop_snd_a, 0x68);
RS3D_CHECK_OFFSET(TDROID_OBJECT_VARS, loop_snd_b, 0xac);
RS3D_CHECK_OFFSET(TDROID_OBJECT_VARS, snd_a_on, 0xf0);
RS3D_CHECK_OFFSET(TDROID_OBJECT_VARS, snd_b_on, 0xf1);
RS3D_CHECK_OFFSET(TDROID_OBJECT_VARS, updates_out_of_range, 0xf2);
RS3D_CHECK_OFFSET(TDROID_OBJECT_VARS, State, 0xf3);
RS3D_CHECK_OFFSET(TDROID_OBJECT_VARS, TrackingSpeed, 0xf4);
RS3D_CHECK_OFFSET(TDROID_OBJECT_VARS, RecoilTime, 0xf8);
RS3D_CHECK_OFFSET(TDROID_OBJECT_VARS, RecoilAmount, 0xfc);

struct TIE_OBJECT_VARS {
    obj_common common;   /* 0x0 */
    object_inst *inst;   /* 0x30 */
    l3d_tie *l3dParam;   /* 0x34 */
    AI_VARS *ai;   /* 0x38 */
    shadow *shadow;   /* 0x3c */
    SND_EMITTER loop_snd;   /* 0x40 */
    ushort snd_pitch;   /* 0x84 */
    uchar snd_on;   /* 0x86 */
    uchar State;   /* 0x87 */
    short field_0x88;   /* 0x88 */
    short Type;   /* 0x8a */
    float radius;   /* 0x8c */
    ushort hit_node;   /* 0x90 */
    ushort radar_node;   /* 0x92 */
    ushort side_node;   /* 0x94 */
    ushort class5_node;   /* 0x96 */
    hal_vec3 SpinAxis;   /* 0x98 */
    float SpinSpeed;   /* 0xa4 */
    float BombTimer;   /* 0xa8 */
    float BombInterval;   /* 0xac */
    float BombPower;   /* 0xb0 */
    float BombRadius;   /* 0xb4 */
    short BombsLeft;   /* 0xb8 */
    bool Bombing;   /* 0xba */
    bool DropStraight;   /* 0xbb */
    bool Debris;   /* 0xbc */
    char updates_out_of_range;   /* 0xbd */
    unsigned char _gap_0xbe[2];
};
RS3D_CHECK_SIZE(TIE_OBJECT_VARS, 0xc0);
RS3D_CHECK_OFFSET(TIE_OBJECT_VARS, common, 0x0);
RS3D_CHECK_OFFSET(TIE_OBJECT_VARS, inst, 0x30);
RS3D_CHECK_OFFSET(TIE_OBJECT_VARS, l3dParam, 0x34);
RS3D_CHECK_OFFSET(TIE_OBJECT_VARS, ai, 0x38);
RS3D_CHECK_OFFSET(TIE_OBJECT_VARS, shadow, 0x3c);
RS3D_CHECK_OFFSET(TIE_OBJECT_VARS, loop_snd, 0x40);
RS3D_CHECK_OFFSET(TIE_OBJECT_VARS, snd_pitch, 0x84);
RS3D_CHECK_OFFSET(TIE_OBJECT_VARS, snd_on, 0x86);
RS3D_CHECK_OFFSET(TIE_OBJECT_VARS, State, 0x87);
RS3D_CHECK_OFFSET(TIE_OBJECT_VARS, field_0x88, 0x88);
RS3D_CHECK_OFFSET(TIE_OBJECT_VARS, Type, 0x8a);
RS3D_CHECK_OFFSET(TIE_OBJECT_VARS, radius, 0x8c);
RS3D_CHECK_OFFSET(TIE_OBJECT_VARS, hit_node, 0x90);
RS3D_CHECK_OFFSET(TIE_OBJECT_VARS, radar_node, 0x92);
RS3D_CHECK_OFFSET(TIE_OBJECT_VARS, side_node, 0x94);
RS3D_CHECK_OFFSET(TIE_OBJECT_VARS, class5_node, 0x96);
RS3D_CHECK_OFFSET(TIE_OBJECT_VARS, SpinAxis, 0x98);
RS3D_CHECK_OFFSET(TIE_OBJECT_VARS, SpinSpeed, 0xa4);
RS3D_CHECK_OFFSET(TIE_OBJECT_VARS, BombTimer, 0xa8);
RS3D_CHECK_OFFSET(TIE_OBJECT_VARS, BombInterval, 0xac);
RS3D_CHECK_OFFSET(TIE_OBJECT_VARS, BombPower, 0xb0);
RS3D_CHECK_OFFSET(TIE_OBJECT_VARS, BombRadius, 0xb4);
RS3D_CHECK_OFFSET(TIE_OBJECT_VARS, BombsLeft, 0xb8);
RS3D_CHECK_OFFSET(TIE_OBJECT_VARS, Bombing, 0xba);
RS3D_CHECK_OFFSET(TIE_OBJECT_VARS, DropStraight, 0xbb);
RS3D_CHECK_OFFSET(TIE_OBJECT_VARS, Debris, 0xbc);
RS3D_CHECK_OFFSET(TIE_OBJECT_VARS, updates_out_of_range, 0xbd);

struct TRAIL_NEW_MSG {
    ushort parent;   /* 0x0 */
    short life;   /* 0x2 */
    uchar node;   /* 0x4 */
    uchar pad_0x5[3];   /* 0x5 */
    int group;   /* 0x8 */
    float width;   /* 0xc */
    hal_vec3 *offset;   /* 0x10 */
    hal_rgba *color;   /* 0x14 */
    uchar parent_cant_die;   /* 0x18 */
    uchar color_list;   /* 0x19 */
    uchar pad_0x1a[2];   /* 0x1a */
};
RS3D_CHECK_SIZE(TRAIL_NEW_MSG, 0x1c);
RS3D_CHECK_OFFSET(TRAIL_NEW_MSG, parent, 0x0);
RS3D_CHECK_OFFSET(TRAIL_NEW_MSG, life, 0x2);
RS3D_CHECK_OFFSET(TRAIL_NEW_MSG, node, 0x4);
RS3D_CHECK_OFFSET(TRAIL_NEW_MSG, pad_0x5, 0x5);
RS3D_CHECK_OFFSET(TRAIL_NEW_MSG, group, 0x8);
RS3D_CHECK_OFFSET(TRAIL_NEW_MSG, width, 0xc);
RS3D_CHECK_OFFSET(TRAIL_NEW_MSG, offset, 0x10);
RS3D_CHECK_OFFSET(TRAIL_NEW_MSG, color, 0x14);
RS3D_CHECK_OFFSET(TRAIL_NEW_MSG, parent_cant_die, 0x18);
RS3D_CHECK_OFFSET(TRAIL_NEW_MSG, color_list, 0x19);
RS3D_CHECK_OFFSET(TRAIL_NEW_MSG, pad_0x1a, 0x1a);

struct hal_vec3s {
    short x;   /* 0x0 */
    short y;   /* 0x2 */
    short z;   /* 0x4 */
    short pad;   /* 0x6 */
};
RS3D_CHECK_SIZE(hal_vec3s, 0x8);
RS3D_CHECK_OFFSET(hal_vec3s, x, 0x0);
RS3D_CHECK_OFFSET(hal_vec3s, y, 0x2);
RS3D_CHECK_OFFSET(hal_vec3s, z, 0x4);
RS3D_CHECK_OFFSET(hal_vec3s, pad, 0x6);

struct hal_prim_group {
    hal_prim_group *next;   /* 0x0 */
    hal_prim_group *prev;   /* 0x4 */
    void *faces;   /* 0x8 */
    uint face_num;   /* 0xc */
};
RS3D_CHECK_SIZE(hal_prim_group, 0x10);
RS3D_CHECK_OFFSET(hal_prim_group, next, 0x0);
RS3D_CHECK_OFFSET(hal_prim_group, prev, 0x4);
RS3D_CHECK_OFFSET(hal_prim_group, faces, 0x8);
RS3D_CHECK_OFFSET(hal_prim_group, face_num, 0xc);

struct hal_quad_gouraud {
    uint flags;   /* 0x0 */
    uint mode;   /* 0x4 */
    uint material;   /* 0x8 */
    ushort verts[4];   /* 0xc */
    short uv[8];   /* 0x14 */
    hal_rgba colors[4];   /* 0x24 */
};
RS3D_CHECK_SIZE(hal_quad_gouraud, 0x34);
RS3D_CHECK_OFFSET(hal_quad_gouraud, flags, 0x0);
RS3D_CHECK_OFFSET(hal_quad_gouraud, mode, 0x4);
RS3D_CHECK_OFFSET(hal_quad_gouraud, material, 0x8);
RS3D_CHECK_OFFSET(hal_quad_gouraud, verts, 0xc);
RS3D_CHECK_OFFSET(hal_quad_gouraud, uv, 0x14);
RS3D_CHECK_OFFSET(hal_quad_gouraud, colors, 0x24);

struct sfx_trail_model {
    hal_node node;   /* 0x0 */
    hal_mesh mesh;   /* 0x4c */
    hal_prim_group group;   /* 0x90 */
    hal_quad_gouraud quads[7];   /* 0xa0 */
};
RS3D_CHECK_SIZE(sfx_trail_model, 0x20c);
RS3D_CHECK_OFFSET(sfx_trail_model, node, 0x0);
RS3D_CHECK_OFFSET(sfx_trail_model, mesh, 0x4c);
RS3D_CHECK_OFFSET(sfx_trail_model, group, 0x90);
RS3D_CHECK_OFFSET(sfx_trail_model, quads, 0xa0);

struct TRAIL_VARS {
    ushort watch_group;   /* 0x0 */
    ushort parent;   /* 0x2 */
    ushort count;   /* 0x4 */
    ushort segments;   /* 0x6 */
    uchar updated;   /* 0x8 */
    uchar shrink;   /* 0x9 */
    uchar fade;   /* 0xa */
    uchar node;   /* 0xb */
    int group;   /* 0xc */
    float width;   /* 0x10 */
    float pairs_due;   /* 0x14 */
    float step;   /* 0x18 */
    hal_vec3 last_pos;   /* 0x1c */
    hal_vec3 offset;   /* 0x28 */
    hal_rgba color;   /* 0x34 */
    hal_rgba *colors;   /* 0x38 */
    sfx_trail_model mesh;   /* 0x3c */
    hal_vec3s verts[16];   /* 0x248 */
};
RS3D_CHECK_SIZE(TRAIL_VARS, 0x2c8);
RS3D_CHECK_OFFSET(TRAIL_VARS, watch_group, 0x0);
RS3D_CHECK_OFFSET(TRAIL_VARS, parent, 0x2);
RS3D_CHECK_OFFSET(TRAIL_VARS, count, 0x4);
RS3D_CHECK_OFFSET(TRAIL_VARS, segments, 0x6);
RS3D_CHECK_OFFSET(TRAIL_VARS, updated, 0x8);
RS3D_CHECK_OFFSET(TRAIL_VARS, shrink, 0x9);
RS3D_CHECK_OFFSET(TRAIL_VARS, fade, 0xa);
RS3D_CHECK_OFFSET(TRAIL_VARS, node, 0xb);
RS3D_CHECK_OFFSET(TRAIL_VARS, group, 0xc);
RS3D_CHECK_OFFSET(TRAIL_VARS, width, 0x10);
RS3D_CHECK_OFFSET(TRAIL_VARS, pairs_due, 0x14);
RS3D_CHECK_OFFSET(TRAIL_VARS, step, 0x18);
RS3D_CHECK_OFFSET(TRAIL_VARS, last_pos, 0x1c);
RS3D_CHECK_OFFSET(TRAIL_VARS, offset, 0x28);
RS3D_CHECK_OFFSET(TRAIL_VARS, color, 0x34);
RS3D_CHECK_OFFSET(TRAIL_VARS, colors, 0x38);
RS3D_CHECK_OFFSET(TRAIL_VARS, mesh, 0x3c);
RS3D_CHECK_OFFSET(TRAIL_VARS, verts, 0x248);

struct TRAIN_AI_VARS {
    float BobPhase;   /* 0x0 */
    float BobSpeed;   /* 0x4 */
    float TrackingSpeed;   /* 0x8 */
    float MoveSpeed;   /* 0xc */
    float RecoilTime[3];   /* 0x10 */
    float RecoilAmount[3];   /* 0x1c */
    SND_EMITTER loop_snd_a;   /* 0x28 */
    SND_EMITTER loop_snd_b;   /* 0x6c */
    uchar snd_a_on;   /* 0xb0 */
    uchar snd_b_on;   /* 0xb1 */
    uchar snd_b_vol;   /* 0xb2 */
    uchar HatchOpen;   /* 0xb3 */
    AI_GUN MissileGun;   /* 0xb4 */
};
RS3D_CHECK_SIZE(TRAIN_AI_VARS, 0xe0);
RS3D_CHECK_OFFSET(TRAIN_AI_VARS, BobPhase, 0x0);
RS3D_CHECK_OFFSET(TRAIN_AI_VARS, BobSpeed, 0x4);
RS3D_CHECK_OFFSET(TRAIN_AI_VARS, TrackingSpeed, 0x8);
RS3D_CHECK_OFFSET(TRAIN_AI_VARS, MoveSpeed, 0xc);
RS3D_CHECK_OFFSET(TRAIN_AI_VARS, RecoilTime, 0x10);
RS3D_CHECK_OFFSET(TRAIN_AI_VARS, RecoilAmount, 0x1c);
RS3D_CHECK_OFFSET(TRAIN_AI_VARS, loop_snd_a, 0x28);
RS3D_CHECK_OFFSET(TRAIN_AI_VARS, loop_snd_b, 0x6c);
RS3D_CHECK_OFFSET(TRAIN_AI_VARS, snd_a_on, 0xb0);
RS3D_CHECK_OFFSET(TRAIN_AI_VARS, snd_b_on, 0xb1);
RS3D_CHECK_OFFSET(TRAIN_AI_VARS, snd_b_vol, 0xb2);
RS3D_CHECK_OFFSET(TRAIN_AI_VARS, HatchOpen, 0xb3);
RS3D_CHECK_OFFSET(TRAIN_AI_VARS, MissileGun, 0xb4);

struct TRAIN_GUN_TYPE {
    char *TopNames[3];   /* 0x0 */
    char *BarrelNames[3];   /* 0xc */
    char *RohrNames[3];   /* 0x18 */
    float GunOffsets[3][3];   /* 0x24 */
    float BaseAngle[3];   /* 0x48 */
    float MaxYaw[3];   /* 0x54 */
    float MinYaw[3];   /* 0x60 */
    float MaxPitch[3];   /* 0x6c */
    float MinPitch[3];   /* 0x78 */
    float Recoil[3];   /* 0x84 */
};
RS3D_CHECK_SIZE(TRAIN_GUN_TYPE, 0x90);
RS3D_CHECK_OFFSET(TRAIN_GUN_TYPE, TopNames, 0x0);
RS3D_CHECK_OFFSET(TRAIN_GUN_TYPE, BarrelNames, 0xc);
RS3D_CHECK_OFFSET(TRAIN_GUN_TYPE, RohrNames, 0x18);
RS3D_CHECK_OFFSET(TRAIN_GUN_TYPE, GunOffsets, 0x24);
RS3D_CHECK_OFFSET(TRAIN_GUN_TYPE, BaseAngle, 0x48);
RS3D_CHECK_OFFSET(TRAIN_GUN_TYPE, MaxYaw, 0x54);
RS3D_CHECK_OFFSET(TRAIN_GUN_TYPE, MinYaw, 0x60);
RS3D_CHECK_OFFSET(TRAIN_GUN_TYPE, MaxPitch, 0x6c);
RS3D_CHECK_OFFSET(TRAIN_GUN_TYPE, MinPitch, 0x78);
RS3D_CHECK_OFFSET(TRAIN_GUN_TYPE, Recoil, 0x84);

struct TRAIN_OBJECT_VARS {
    obj_common common;   /* 0x0 */
    object_inst *inst;   /* 0x30 */
    l3d_tr_engine *l3dParam;   /* 0x34 */
    AI_VARS *ai;   /* 0x38 */
    hal_node *tnode_Top[3];   /* 0x3c */
    hal_node *tnode_Barrel[3];   /* 0x48 */
    hal_node *tnode_Rohr[3];   /* 0x54 */
    hob_tnode *tmpl_Top[3];   /* 0x60 */
    hob_tnode *tmpl_Barrel[3];   /* 0x6c */
    hob_tnode *tmpl_Rohr[3];   /* 0x78 */
    float radius;   /* 0x84 */
    float scale;   /* 0x88 */
    float GunYaw[3];   /* 0x8c */
    float GunPitch[3];   /* 0x98 */
    shadow *shadow;   /* 0xa4 */
    ushort HitGroupNode;   /* 0xa8 */
    ushort RadarGroupNode;   /* 0xaa */
    ushort SideGroupNode;   /* 0xac */
    ushort Class5GroupNode;   /* 0xae */
    char OutOfRangeCount;   /* 0xb0 */
    uchar Disabled;   /* 0xb1 */
    uchar Type;   /* 0xb2 */
    char Explosions;   /* 0xb3 */
    short State;   /* 0xb4 */
    short ShotPoint;   /* 0xb6 */
    float FallSpeed;   /* 0xb8 */
    float FallSpin;   /* 0xbc */
    float ExplosionTimer;   /* 0xc0 */
    uchar FallSpinAxis;   /* 0xc4 */
    uchar SmokeStarted;   /* 0xc5 */
    uchar Derailed;   /* 0xc6 */
    uchar HatchFrames;   /* 0xc7 */
    ushort HatchAnimID;   /* 0xc8 */
    ushort LinkID[16];   /* 0xca */
    uchar LinkActive[16];   /* 0xea */
    short NumLinks;   /* 0xfa */
    char LinkDelay;   /* 0xfc */
    uchar LinksFound;   /* 0xfd */
    unsigned char _gap_0xfe[2];
};
RS3D_CHECK_SIZE(TRAIN_OBJECT_VARS, 0x100);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, common, 0x0);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, inst, 0x30);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, l3dParam, 0x34);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, ai, 0x38);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, tnode_Top, 0x3c);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, tnode_Barrel, 0x48);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, tnode_Rohr, 0x54);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, tmpl_Top, 0x60);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, tmpl_Barrel, 0x6c);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, tmpl_Rohr, 0x78);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, radius, 0x84);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, scale, 0x88);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, GunYaw, 0x8c);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, GunPitch, 0x98);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, shadow, 0xa4);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, HitGroupNode, 0xa8);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, RadarGroupNode, 0xaa);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, SideGroupNode, 0xac);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, Class5GroupNode, 0xae);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, OutOfRangeCount, 0xb0);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, Disabled, 0xb1);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, Type, 0xb2);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, Explosions, 0xb3);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, State, 0xb4);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, ShotPoint, 0xb6);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, FallSpeed, 0xb8);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, FallSpin, 0xbc);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, ExplosionTimer, 0xc0);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, FallSpinAxis, 0xc4);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, SmokeStarted, 0xc5);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, Derailed, 0xc6);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, HatchFrames, 0xc7);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, HatchAnimID, 0xc8);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, LinkID, 0xca);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, LinkActive, 0xea);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, NumLinks, 0xfa);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, LinkDelay, 0xfc);
RS3D_CHECK_OFFSET(TRAIN_OBJECT_VARS, LinksFound, 0xfd);

struct TRAIN_SHADOW_TYPE {
    float fade_dist;   /* 0x0 */
    float light_shift;   /* 0x4 */
    float size_z;   /* 0x8 */
    float size_x;   /* 0xc */
    float dir_offset;   /* 0x10 */
    float opacity;   /* 0x14 */
    ushort type;   /* 0x18 */
    unsigned char _gap_0x1a[2];
};
RS3D_CHECK_SIZE(TRAIN_SHADOW_TYPE, 0x1c);
RS3D_CHECK_OFFSET(TRAIN_SHADOW_TYPE, fade_dist, 0x0);
RS3D_CHECK_OFFSET(TRAIN_SHADOW_TYPE, light_shift, 0x4);
RS3D_CHECK_OFFSET(TRAIN_SHADOW_TYPE, size_z, 0x8);
RS3D_CHECK_OFFSET(TRAIN_SHADOW_TYPE, size_x, 0xc);
RS3D_CHECK_OFFSET(TRAIN_SHADOW_TYPE, dir_offset, 0x10);
RS3D_CHECK_OFFSET(TRAIN_SHADOW_TYPE, opacity, 0x14);
RS3D_CHECK_OFFSET(TRAIN_SHADOW_TYPE, type, 0x18);

struct TRAIN_SHOT_TYPE {
    hal_vec3 ShotScale[3];   /* 0x0 */
    float ShotSpeed[3];   /* 0x24 */
};
RS3D_CHECK_SIZE(TRAIN_SHOT_TYPE, 0x30);
RS3D_CHECK_OFFSET(TRAIN_SHOT_TYPE, ShotScale, 0x0);
RS3D_CHECK_OFFSET(TRAIN_SHOT_TYPE, ShotSpeed, 0x24);

struct TROOPER_OBJECT_VARS {
    obj_common common;   /* 0x0 */
    object_inst *inst;   /* 0x30 */
    l3d_trooper *l3dParam;   /* 0x34 */
    AI_VARS *ai;   /* 0x38 */
    shadow *shadow;   /* 0x3c */
    float radius;   /* 0x40 */
    float scale;   /* 0x44 */
    float Yaw;   /* 0x48 */
    float Pitch;   /* 0x4c */
    ushort hit_node;   /* 0x50 */
    ushort radar_node;   /* 0x52 */
    ushort side_node;   /* 0x54 */
    ushort class5_node;   /* 0x56 */
    float MoveSpeed;   /* 0x58 */
    float TrackingSpeed;   /* 0x5c */
    short Type;   /* 0x60 */
    short AnimFrame;   /* 0x62 */
    short State;   /* 0x64 */
    bool ShotDone;   /* 0x66 */
    char OutOfRangeCount;   /* 0x67 */
    float TargetTimer;   /* 0x68 */
};
RS3D_CHECK_SIZE(TROOPER_OBJECT_VARS, 0x6c);
RS3D_CHECK_OFFSET(TROOPER_OBJECT_VARS, common, 0x0);
RS3D_CHECK_OFFSET(TROOPER_OBJECT_VARS, inst, 0x30);
RS3D_CHECK_OFFSET(TROOPER_OBJECT_VARS, l3dParam, 0x34);
RS3D_CHECK_OFFSET(TROOPER_OBJECT_VARS, ai, 0x38);
RS3D_CHECK_OFFSET(TROOPER_OBJECT_VARS, shadow, 0x3c);
RS3D_CHECK_OFFSET(TROOPER_OBJECT_VARS, radius, 0x40);
RS3D_CHECK_OFFSET(TROOPER_OBJECT_VARS, scale, 0x44);
RS3D_CHECK_OFFSET(TROOPER_OBJECT_VARS, Yaw, 0x48);
RS3D_CHECK_OFFSET(TROOPER_OBJECT_VARS, Pitch, 0x4c);
RS3D_CHECK_OFFSET(TROOPER_OBJECT_VARS, hit_node, 0x50);
RS3D_CHECK_OFFSET(TROOPER_OBJECT_VARS, radar_node, 0x52);
RS3D_CHECK_OFFSET(TROOPER_OBJECT_VARS, side_node, 0x54);
RS3D_CHECK_OFFSET(TROOPER_OBJECT_VARS, class5_node, 0x56);
RS3D_CHECK_OFFSET(TROOPER_OBJECT_VARS, MoveSpeed, 0x58);
RS3D_CHECK_OFFSET(TROOPER_OBJECT_VARS, TrackingSpeed, 0x5c);
RS3D_CHECK_OFFSET(TROOPER_OBJECT_VARS, Type, 0x60);
RS3D_CHECK_OFFSET(TROOPER_OBJECT_VARS, AnimFrame, 0x62);
RS3D_CHECK_OFFSET(TROOPER_OBJECT_VARS, State, 0x64);
RS3D_CHECK_OFFSET(TROOPER_OBJECT_VARS, ShotDone, 0x66);
RS3D_CHECK_OFFSET(TROOPER_OBJECT_VARS, OutOfRangeCount, 0x67);
RS3D_CHECK_OFFSET(TROOPER_OBJECT_VARS, TargetTimer, 0x68);

typedef uint UINT_PTR;

struct VID_LIST {
    VID_LIST *next;   /* 0x0 */
    VID_LIST *prev;   /* 0x4 */
    uint vid;   /* 0x8 */
    uint voice;   /* 0xc */
};
RS3D_CHECK_SIZE(VID_LIST, 0x10);
RS3D_CHECK_OFFSET(VID_LIST, next, 0x0);
RS3D_CHECK_OFFSET(VID_LIST, prev, 0x4);
RS3D_CHECK_OFFSET(VID_LIST, vid, 0x8);
RS3D_CHECK_OFFSET(VID_LIST, voice, 0xc);

struct VWING_VARS {
    int player;   /* 0x0 */
    hob_tnode *flap_l_node;   /* 0x4 */
    hob_tnode *flap_r_node;   /* 0x8 */
    hal_node *flap_l_tn;   /* 0xc */
    hal_node *flap_r_tn;   /* 0x10 */
    float gun_roll;   /* 0x14 */
    float heat;   /* 0x18 */
    uchar overheated;   /* 0x1c */
    uchar wait_release;   /* 0x1d */
    uchar shot_count;   /* 0x1e */
    uchar pad_0x1f[1];   /* 0x1f */
    ushort target;   /* 0x20 */
    uchar pad_0x22[2];   /* 0x22 */
    hal_vec3 aim;   /* 0x24 */
};
RS3D_CHECK_SIZE(VWING_VARS, 0x30);
RS3D_CHECK_OFFSET(VWING_VARS, player, 0x0);
RS3D_CHECK_OFFSET(VWING_VARS, flap_l_node, 0x4);
RS3D_CHECK_OFFSET(VWING_VARS, flap_r_node, 0x8);
RS3D_CHECK_OFFSET(VWING_VARS, flap_l_tn, 0xc);
RS3D_CHECK_OFFSET(VWING_VARS, flap_r_tn, 0x10);
RS3D_CHECK_OFFSET(VWING_VARS, gun_roll, 0x14);
RS3D_CHECK_OFFSET(VWING_VARS, heat, 0x18);
RS3D_CHECK_OFFSET(VWING_VARS, overheated, 0x1c);
RS3D_CHECK_OFFSET(VWING_VARS, wait_release, 0x1d);
RS3D_CHECK_OFFSET(VWING_VARS, shot_count, 0x1e);
RS3D_CHECK_OFFSET(VWING_VARS, pad_0x1f, 0x1f);
RS3D_CHECK_OFFSET(VWING_VARS, target, 0x20);
RS3D_CHECK_OFFSET(VWING_VARS, pad_0x22, 0x22);
RS3D_CHECK_OFFSET(VWING_VARS, aim, 0x24);

struct WAKE_NEW_MSG {
    obj_common *common;   /* 0x0 */
    hal_vec3 *spray_offset;   /* 0x4 */
    hal_rgba *rgba;   /* 0x8 */
    hal_rgba *spray_colors;   /* 0xc */
    float spread;   /* 0x10 */
    float length;   /* 0x14 */
    float yaw;   /* 0x18 */
    float roll;   /* 0x1c */
    float rate;   /* 0x20 */
    float spray_size;   /* 0x24 */
    float spray_speed;   /* 0x28 */
    ushort parent;   /* 0x2c */
    unsigned char _gap_0x2e[2];
};
RS3D_CHECK_SIZE(WAKE_NEW_MSG, 0x30);
RS3D_CHECK_OFFSET(WAKE_NEW_MSG, common, 0x0);
RS3D_CHECK_OFFSET(WAKE_NEW_MSG, spray_offset, 0x4);
RS3D_CHECK_OFFSET(WAKE_NEW_MSG, rgba, 0x8);
RS3D_CHECK_OFFSET(WAKE_NEW_MSG, spray_colors, 0xc);
RS3D_CHECK_OFFSET(WAKE_NEW_MSG, spread, 0x10);
RS3D_CHECK_OFFSET(WAKE_NEW_MSG, length, 0x14);
RS3D_CHECK_OFFSET(WAKE_NEW_MSG, yaw, 0x18);
RS3D_CHECK_OFFSET(WAKE_NEW_MSG, roll, 0x1c);
RS3D_CHECK_OFFSET(WAKE_NEW_MSG, rate, 0x20);
RS3D_CHECK_OFFSET(WAKE_NEW_MSG, spray_size, 0x24);
RS3D_CHECK_OFFSET(WAKE_NEW_MSG, spray_speed, 0x28);
RS3D_CHECK_OFFSET(WAKE_NEW_MSG, parent, 0x2c);

struct WAKE_VARS {
    obj_common common;   /* 0x0 */
    obj_common common2;   /* 0x30 */
    hal_vec3 start_dir;   /* 0x60 */
    hal_vec3 start_down;   /* 0x6c */
    object_inst *inst;   /* 0x78 */
    object_inst *inst2;   /* 0x7c */
    hal_vec3 scale;   /* 0x80 */
    float grow[3];   /* 0x8c */
    hal_rgba rgba;   /* 0x98 */
    float radius;   /* 0x9c */
    float rate;   /* 0xa0 */
    float age;   /* 0xa4 */
};
RS3D_CHECK_SIZE(WAKE_VARS, 0xa8);
RS3D_CHECK_OFFSET(WAKE_VARS, common, 0x0);
RS3D_CHECK_OFFSET(WAKE_VARS, common2, 0x30);
RS3D_CHECK_OFFSET(WAKE_VARS, start_dir, 0x60);
RS3D_CHECK_OFFSET(WAKE_VARS, start_down, 0x6c);
RS3D_CHECK_OFFSET(WAKE_VARS, inst, 0x78);
RS3D_CHECK_OFFSET(WAKE_VARS, inst2, 0x7c);
RS3D_CHECK_OFFSET(WAKE_VARS, scale, 0x80);
RS3D_CHECK_OFFSET(WAKE_VARS, grow, 0x8c);
RS3D_CHECK_OFFSET(WAKE_VARS, rgba, 0x98);
RS3D_CHECK_OFFSET(WAKE_VARS, radius, 0x9c);
RS3D_CHECK_OFFSET(WAKE_VARS, rate, 0xa0);
RS3D_CHECK_OFFSET(WAKE_VARS, age, 0xa4);

struct WATER_COLUMN_STATE {
    float height;   /* 0x0 */
    float angle;   /* 0x4 */
    float angle_sweep;   /* 0x8 */
    float end_size;   /* 0xc */
};
RS3D_CHECK_SIZE(WATER_COLUMN_STATE, 0x10);
RS3D_CHECK_OFFSET(WATER_COLUMN_STATE, height, 0x0);
RS3D_CHECK_OFFSET(WATER_COLUMN_STATE, angle, 0x4);
RS3D_CHECK_OFFSET(WATER_COLUMN_STATE, angle_sweep, 0x8);
RS3D_CHECK_OFFSET(WATER_COLUMN_STATE, end_size, 0xc);

union WATER_FLAG {
    bool over_water;
    bool shock_made;
};
RS3D_CHECK_SIZE(WATER_FLAG, 0x1);

union WATER_INST {
    object_inst *normal;
    object_simple_inst *simple;
};
RS3D_CHECK_SIZE(WATER_INST, 0x4);

struct WATER_NEW_MSG {
    hal_vec3 *scale;   /* 0x0 */
    hal_vec3 *pos;   /* 0x4 */
    hal_rgba *rgba;   /* 0x8 */
    float grow;   /* 0xc */
    float rate;   /* 0x10 */
    unsigned char _gap_0x14[4];
    float height;   /* 0x18 */
    ushort parent;   /* 0x1c */
    ushort kind;   /* 0x1e */
};
RS3D_CHECK_SIZE(WATER_NEW_MSG, 0x20);
RS3D_CHECK_OFFSET(WATER_NEW_MSG, scale, 0x0);
RS3D_CHECK_OFFSET(WATER_NEW_MSG, pos, 0x4);
RS3D_CHECK_OFFSET(WATER_NEW_MSG, rgba, 0x8);
RS3D_CHECK_OFFSET(WATER_NEW_MSG, grow, 0xc);
RS3D_CHECK_OFFSET(WATER_NEW_MSG, rate, 0x10);
RS3D_CHECK_OFFSET(WATER_NEW_MSG, height, 0x18);
RS3D_CHECK_OFFSET(WATER_NEW_MSG, parent, 0x1c);
RS3D_CHECK_OFFSET(WATER_NEW_MSG, kind, 0x1e);

struct WATER_SPRAY_STATE {
    float fast_phase;   /* 0x0 */
    float slow_phase;   /* 0x4 */
    float base_height;   /* 0x8 */
    float strength;   /* 0xc */
};
RS3D_CHECK_SIZE(WATER_SPRAY_STATE, 0x10);
RS3D_CHECK_OFFSET(WATER_SPRAY_STATE, fast_phase, 0x0);
RS3D_CHECK_OFFSET(WATER_SPRAY_STATE, slow_phase, 0x4);
RS3D_CHECK_OFFSET(WATER_SPRAY_STATE, base_height, 0x8);
RS3D_CHECK_OFFSET(WATER_SPRAY_STATE, strength, 0xc);

union WATER_STATE {
    WATER_SPRAY_STATE spray;
    WATER_COLUMN_STATE column;
};
RS3D_CHECK_SIZE(WATER_STATE, 0x10);

struct WATER_VARS {
    obj_common common;   /* 0x0 */
    WATER_INST inst;   /* 0x30 */
    hal_vec3 scale;   /* 0x34 */
    hal_rgba rgba;   /* 0x40 */
    float radius;   /* 0x44 */
    float age;   /* 0x48 */
    WATER_STATE state;   /* 0x4c */
    float grow;   /* 0x5c */
    float rate;   /* 0x60 */
    ushort parent;   /* 0x64 */
    ushort watch_group;   /* 0x66 */
    uchar kind;   /* 0x68 */
    WATER_FLAG flag;   /* 0x69 */
    unsigned char _gap_0x6a[2];
};
RS3D_CHECK_SIZE(WATER_VARS, 0x6c);
RS3D_CHECK_OFFSET(WATER_VARS, common, 0x0);
RS3D_CHECK_OFFSET(WATER_VARS, inst, 0x30);
RS3D_CHECK_OFFSET(WATER_VARS, scale, 0x34);
RS3D_CHECK_OFFSET(WATER_VARS, rgba, 0x40);
RS3D_CHECK_OFFSET(WATER_VARS, radius, 0x44);
RS3D_CHECK_OFFSET(WATER_VARS, age, 0x48);
RS3D_CHECK_OFFSET(WATER_VARS, state, 0x4c);
RS3D_CHECK_OFFSET(WATER_VARS, grow, 0x5c);
RS3D_CHECK_OFFSET(WATER_VARS, rate, 0x60);
RS3D_CHECK_OFFSET(WATER_VARS, parent, 0x64);
RS3D_CHECK_OFFSET(WATER_VARS, watch_group, 0x66);
RS3D_CHECK_OFFSET(WATER_VARS, kind, 0x68);
RS3D_CHECK_OFFSET(WATER_VARS, flag, 0x69);

struct WDEV_DEBRIS_OBJECT_VARS {
    obj_common common;   /* 0x0 */
    object_inst *inst;   /* 0x30 */
    float Scale;   /* 0x34 */
    float ScaleRate;   /* 0x38 */
    hal_vec3 SpinAxis;   /* 0x3c */
    float SpinSpeed;   /* 0x48 */
};
RS3D_CHECK_SIZE(WDEV_DEBRIS_OBJECT_VARS, 0x4c);
RS3D_CHECK_OFFSET(WDEV_DEBRIS_OBJECT_VARS, common, 0x0);
RS3D_CHECK_OFFSET(WDEV_DEBRIS_OBJECT_VARS, inst, 0x30);
RS3D_CHECK_OFFSET(WDEV_DEBRIS_OBJECT_VARS, Scale, 0x34);
RS3D_CHECK_OFFSET(WDEV_DEBRIS_OBJECT_VARS, ScaleRate, 0x38);
RS3D_CHECK_OFFSET(WDEV_DEBRIS_OBJECT_VARS, SpinAxis, 0x3c);
RS3D_CHECK_OFFSET(WDEV_DEBRIS_OBJECT_VARS, SpinSpeed, 0x48);

struct WDEV_GUN_NEW_MSG {
    l3d_wdev_gun *l3dParam;   /* 0x0 */
    obj_common common;   /* 0x4 */
    float scale;   /* 0x34 */
    ushort ParentID;   /* 0x38 */
    short Type;   /* 0x3a */
};
RS3D_CHECK_SIZE(WDEV_GUN_NEW_MSG, 0x3c);
RS3D_CHECK_OFFSET(WDEV_GUN_NEW_MSG, l3dParam, 0x0);
RS3D_CHECK_OFFSET(WDEV_GUN_NEW_MSG, common, 0x4);
RS3D_CHECK_OFFSET(WDEV_GUN_NEW_MSG, scale, 0x34);
RS3D_CHECK_OFFSET(WDEV_GUN_NEW_MSG, ParentID, 0x38);
RS3D_CHECK_OFFSET(WDEV_GUN_NEW_MSG, Type, 0x3a);

struct WDEV_GUN_OBJECT_VARS {
    obj_common common;   /* 0x0 */
    object_inst *inst;   /* 0x30 */
    l3d_wdev_gun *l3dParam;   /* 0x34 */
    AI_VARS *ai;   /* 0x38 */
    hal_node *tnode_Top;   /* 0x3c */
    hal_node *tnode_Barrel;   /* 0x40 */
    hal_node *tnode_Rohr;   /* 0x44 */
    hob_tnode *tmpl_Top;   /* 0x48 */
    hob_tnode *tmpl_Barrel;   /* 0x4c */
    hob_tnode *tmpl_Rohr;   /* 0x50 */
    hal_matrix RelMatrix;   /* 0x54 */
    float scale;   /* 0x84 */
    float radius;   /* 0x88 */
    float Yaw;   /* 0x8c */
    float Pitch;   /* 0x90 */
    float TrackingSpeed;   /* 0x94 */
    float RecoilTime;   /* 0x98 */
    float RecoilAmount;   /* 0x9c */
    int MissilesLeft;   /* 0xa0 */
    short Type;   /* 0xa4 */
    ushort ParentID;   /* 0xa6 */
    ushort hit_node;   /* 0xa8 */
    ushort side_node;   /* 0xaa */
    short State;   /* 0xac */
    short ShotPoint;   /* 0xae */
    float ExplosionTimer;   /* 0xb0 */
    short Explosions;   /* 0xb4 */
    unsigned char _gap_0xb6[2];
};
RS3D_CHECK_SIZE(WDEV_GUN_OBJECT_VARS, 0xb8);
RS3D_CHECK_OFFSET(WDEV_GUN_OBJECT_VARS, common, 0x0);
RS3D_CHECK_OFFSET(WDEV_GUN_OBJECT_VARS, inst, 0x30);
RS3D_CHECK_OFFSET(WDEV_GUN_OBJECT_VARS, l3dParam, 0x34);
RS3D_CHECK_OFFSET(WDEV_GUN_OBJECT_VARS, ai, 0x38);
RS3D_CHECK_OFFSET(WDEV_GUN_OBJECT_VARS, tnode_Top, 0x3c);
RS3D_CHECK_OFFSET(WDEV_GUN_OBJECT_VARS, tnode_Barrel, 0x40);
RS3D_CHECK_OFFSET(WDEV_GUN_OBJECT_VARS, tnode_Rohr, 0x44);
RS3D_CHECK_OFFSET(WDEV_GUN_OBJECT_VARS, tmpl_Top, 0x48);
RS3D_CHECK_OFFSET(WDEV_GUN_OBJECT_VARS, tmpl_Barrel, 0x4c);
RS3D_CHECK_OFFSET(WDEV_GUN_OBJECT_VARS, tmpl_Rohr, 0x50);
RS3D_CHECK_OFFSET(WDEV_GUN_OBJECT_VARS, RelMatrix, 0x54);
RS3D_CHECK_OFFSET(WDEV_GUN_OBJECT_VARS, scale, 0x84);
RS3D_CHECK_OFFSET(WDEV_GUN_OBJECT_VARS, radius, 0x88);
RS3D_CHECK_OFFSET(WDEV_GUN_OBJECT_VARS, Yaw, 0x8c);
RS3D_CHECK_OFFSET(WDEV_GUN_OBJECT_VARS, Pitch, 0x90);
RS3D_CHECK_OFFSET(WDEV_GUN_OBJECT_VARS, TrackingSpeed, 0x94);
RS3D_CHECK_OFFSET(WDEV_GUN_OBJECT_VARS, RecoilTime, 0x98);
RS3D_CHECK_OFFSET(WDEV_GUN_OBJECT_VARS, RecoilAmount, 0x9c);
RS3D_CHECK_OFFSET(WDEV_GUN_OBJECT_VARS, MissilesLeft, 0xa0);
RS3D_CHECK_OFFSET(WDEV_GUN_OBJECT_VARS, Type, 0xa4);
RS3D_CHECK_OFFSET(WDEV_GUN_OBJECT_VARS, ParentID, 0xa6);
RS3D_CHECK_OFFSET(WDEV_GUN_OBJECT_VARS, hit_node, 0xa8);
RS3D_CHECK_OFFSET(WDEV_GUN_OBJECT_VARS, side_node, 0xaa);
RS3D_CHECK_OFFSET(WDEV_GUN_OBJECT_VARS, State, 0xac);
RS3D_CHECK_OFFSET(WDEV_GUN_OBJECT_VARS, ShotPoint, 0xae);
RS3D_CHECK_OFFSET(WDEV_GUN_OBJECT_VARS, ExplosionTimer, 0xb0);
RS3D_CHECK_OFFSET(WDEV_GUN_OBJECT_VARS, Explosions, 0xb4);

struct WDEV_GUN_TYPE {
    char *TopName;   /* 0x0 */
    char *BarrelName;   /* 0x4 */
    char *RohrName;   /* 0x8 */
    float GunOffset[3];   /* 0xc */
    hal_vec3 ShotScale;   /* 0x18 */
    float ShotSpeed;   /* 0x24 */
    float MinYaw;   /* 0x28 */
    float MaxYaw;   /* 0x2c */
    float MinPitch;   /* 0x30 */
    float MaxPitch;   /* 0x34 */
    float Recoil;   /* 0x38 */
};
RS3D_CHECK_SIZE(WDEV_GUN_TYPE, 0x3c);
RS3D_CHECK_OFFSET(WDEV_GUN_TYPE, TopName, 0x0);
RS3D_CHECK_OFFSET(WDEV_GUN_TYPE, BarrelName, 0x4);
RS3D_CHECK_OFFSET(WDEV_GUN_TYPE, RohrName, 0x8);
RS3D_CHECK_OFFSET(WDEV_GUN_TYPE, GunOffset, 0xc);
RS3D_CHECK_OFFSET(WDEV_GUN_TYPE, ShotScale, 0x18);
RS3D_CHECK_OFFSET(WDEV_GUN_TYPE, ShotSpeed, 0x24);
RS3D_CHECK_OFFSET(WDEV_GUN_TYPE, MinYaw, 0x28);
RS3D_CHECK_OFFSET(WDEV_GUN_TYPE, MaxYaw, 0x2c);
RS3D_CHECK_OFFSET(WDEV_GUN_TYPE, MinPitch, 0x30);
RS3D_CHECK_OFFSET(WDEV_GUN_TYPE, MaxPitch, 0x34);
RS3D_CHECK_OFFSET(WDEV_GUN_TYPE, Recoil, 0x38);

struct particle_force {
    hal_vec3 pos;   /* 0x0 */
    hal_vec3 accel;   /* 0xc */
    float radius_sq;   /* 0x18 */
    float pull;   /* 0x1c */
    uchar positional;   /* 0x20 */
    unsigned char _gap_0x21[3];
};
RS3D_CHECK_SIZE(particle_force, 0x24);
RS3D_CHECK_OFFSET(particle_force, pos, 0x0);
RS3D_CHECK_OFFSET(particle_force, accel, 0xc);
RS3D_CHECK_OFFSET(particle_force, radius_sq, 0x18);
RS3D_CHECK_OFFSET(particle_force, pull, 0x1c);
RS3D_CHECK_OFFSET(particle_force, positional, 0x20);

struct WDEV_OBJECT_VARS {
    obj_common common;   /* 0x0 */
    object_inst *inst;   /* 0x30 */
    l3d_wdev *l3dParam;   /* 0x34 */
    AI_VARS *ai;   /* 0x38 */
    float radius;   /* 0x3c */
    float scale;   /* 0x40 */
    float ScaleY;   /* 0x44 */
    float ScaleYMin;   /* 0x48 */
    ushort hit_node;   /* 0x4c */
    ushort radar_node;   /* 0x4e */
    ushort side_node;   /* 0x50 */
    ushort class5_node;   /* 0x52 */
    float BobPhase;   /* 0x54 */
    float BobSpeed;   /* 0x58 */
    float TiltAngle;   /* 0x5c */
    float TiltPhase;   /* 0x60 */
    float TiltRate;   /* 0x64 */
    float TiltAmount;   /* 0x68 */
    float TiltBlend;   /* 0x6c */
    hal_quat TiltQuat;   /* 0x70 */
    hal_quat NewTiltQuat;   /* 0x80 */
    hal_vec3 TiltAxis;   /* 0x90 */
    unsigned char _gap_0x9c[12];
    hal_vec3 VortexOffsets[4];   /* 0xa8 */
    uchar FirstLostMask;   /* 0xd8 */
    uchar Destroyed;   /* 0xd9 */
    unsigned char _gap_0xda[2];
    float VacuumCos;   /* 0xdc */
    float VacuumRange;   /* 0xe0 */
    float VacuumPull;   /* 0xe4 */
    int VortexHits[4];   /* 0xe8 */
    uchar Shielded;   /* 0xf8 */
    uchar LostVortices;   /* 0xf9 */
    short NumLostVortices;   /* 0xfa */
    ushort VortexIDs[4];   /* 0xfc */
    ushort DyingVortexIDs[4];   /* 0x104 */
    ushort ShieldIDs[4];   /* 0x10c */
    ushort AttachedIDs[4];   /* 0x114 */
    ushort DetachIDs[4];   /* 0x11c */
    int OutOfRangeCount;   /* 0x124 */
    SND_EMITTER loop_snd_a;   /* 0x128 */
    SND_EMITTER loop_snd_b;   /* 0x16c */
    uchar snd_a_on;   /* 0x1b0 */
    uchar snd_b_on;   /* 0x1b1 */
    short State;   /* 0x1b2 */
    short NumChildren;   /* 0x1b4 */
    ushort ChildIDs[32];   /* 0x1b6 */
    ushort GeneratorID;   /* 0x1f6 */
    obj_common BaseCommon;   /* 0x1f8 */
    particle_force DebrisAttached[4];   /* 0x228 */
    float DebrisTimer;   /* 0x2b8 */
    sfx_glow glow;   /* 0x2bc */
};
RS3D_CHECK_SIZE(WDEV_OBJECT_VARS, 0x2f4);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, common, 0x0);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, inst, 0x30);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, l3dParam, 0x34);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, ai, 0x38);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, radius, 0x3c);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, scale, 0x40);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, ScaleY, 0x44);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, ScaleYMin, 0x48);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, hit_node, 0x4c);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, radar_node, 0x4e);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, side_node, 0x50);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, class5_node, 0x52);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, BobPhase, 0x54);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, BobSpeed, 0x58);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, TiltAngle, 0x5c);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, TiltPhase, 0x60);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, TiltRate, 0x64);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, TiltAmount, 0x68);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, TiltBlend, 0x6c);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, TiltQuat, 0x70);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, NewTiltQuat, 0x80);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, TiltAxis, 0x90);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, VortexOffsets, 0xa8);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, FirstLostMask, 0xd8);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, Destroyed, 0xd9);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, VacuumCos, 0xdc);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, VacuumRange, 0xe0);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, VacuumPull, 0xe4);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, VortexHits, 0xe8);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, Shielded, 0xf8);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, LostVortices, 0xf9);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, NumLostVortices, 0xfa);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, VortexIDs, 0xfc);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, DyingVortexIDs, 0x104);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, ShieldIDs, 0x10c);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, AttachedIDs, 0x114);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, DetachIDs, 0x11c);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, OutOfRangeCount, 0x124);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, loop_snd_a, 0x128);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, loop_snd_b, 0x16c);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, snd_a_on, 0x1b0);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, snd_b_on, 0x1b1);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, State, 0x1b2);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, NumChildren, 0x1b4);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, ChildIDs, 0x1b6);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, GeneratorID, 0x1f6);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, BaseCommon, 0x1f8);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, DebrisAttached, 0x228);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, DebrisTimer, 0x2b8);
RS3D_CHECK_OFFSET(WDEV_OBJECT_VARS, glow, 0x2bc);

struct WDEV_SHLD_GEN_NEW_MSG {
    obj_common common;   /* 0x0 */
    float scale;   /* 0x30 */
    int Health[4];   /* 0x34 */
    ushort ParentID;   /* 0x44 */
    unsigned char _gap_0x46[2];
};
RS3D_CHECK_SIZE(WDEV_SHLD_GEN_NEW_MSG, 0x48);
RS3D_CHECK_OFFSET(WDEV_SHLD_GEN_NEW_MSG, common, 0x0);
RS3D_CHECK_OFFSET(WDEV_SHLD_GEN_NEW_MSG, scale, 0x30);
RS3D_CHECK_OFFSET(WDEV_SHLD_GEN_NEW_MSG, Health, 0x34);
RS3D_CHECK_OFFSET(WDEV_SHLD_GEN_NEW_MSG, ParentID, 0x44);

struct WDEV_SHLD_GEN_OBJECT_VARS {
    obj_common common;   /* 0x0 */
    object_inst *inst;   /* 0x30 */
    AI_VARS *ai;   /* 0x34 */
    float radius;   /* 0x38 */
    float scale;   /* 0x3c */
    hal_matrix RelMatrix;   /* 0x40 */
    ushort ParentID;   /* 0x70 */
    unsigned char _gap_0x72[6];
    ushort hit_node;   /* 0x78 */
    ushort side_node;   /* 0x7a */
    short State;   /* 0x7c */
    unsigned char _gap_0x7e[2];
    SND_EMITTER loop_snd;   /* 0x80 */
    uchar snd_on;   /* 0xc4 */
    unsigned char _gap_0xc5[3];
};
RS3D_CHECK_SIZE(WDEV_SHLD_GEN_OBJECT_VARS, 0xc8);
RS3D_CHECK_OFFSET(WDEV_SHLD_GEN_OBJECT_VARS, common, 0x0);
RS3D_CHECK_OFFSET(WDEV_SHLD_GEN_OBJECT_VARS, inst, 0x30);
RS3D_CHECK_OFFSET(WDEV_SHLD_GEN_OBJECT_VARS, ai, 0x34);
RS3D_CHECK_OFFSET(WDEV_SHLD_GEN_OBJECT_VARS, radius, 0x38);
RS3D_CHECK_OFFSET(WDEV_SHLD_GEN_OBJECT_VARS, scale, 0x3c);
RS3D_CHECK_OFFSET(WDEV_SHLD_GEN_OBJECT_VARS, RelMatrix, 0x40);
RS3D_CHECK_OFFSET(WDEV_SHLD_GEN_OBJECT_VARS, ParentID, 0x70);
RS3D_CHECK_OFFSET(WDEV_SHLD_GEN_OBJECT_VARS, hit_node, 0x78);
RS3D_CHECK_OFFSET(WDEV_SHLD_GEN_OBJECT_VARS, side_node, 0x7a);
RS3D_CHECK_OFFSET(WDEV_SHLD_GEN_OBJECT_VARS, State, 0x7c);
RS3D_CHECK_OFFSET(WDEV_SHLD_GEN_OBJECT_VARS, loop_snd, 0x80);
RS3D_CHECK_OFFSET(WDEV_SHLD_GEN_OBJECT_VARS, snd_on, 0xc4);

struct WDEV_VORTEX_NEW_MSG {
    obj_common common;   /* 0x0 */
    hal_vec3 scale;   /* 0x30 */
    ushort parent;   /* 0x3c */
    short index;   /* 0x3e */
    object_inst *inst;   /* 0x40 */
};
RS3D_CHECK_SIZE(WDEV_VORTEX_NEW_MSG, 0x44);
RS3D_CHECK_OFFSET(WDEV_VORTEX_NEW_MSG, common, 0x0);
RS3D_CHECK_OFFSET(WDEV_VORTEX_NEW_MSG, scale, 0x30);
RS3D_CHECK_OFFSET(WDEV_VORTEX_NEW_MSG, parent, 0x3c);
RS3D_CHECK_OFFSET(WDEV_VORTEX_NEW_MSG, index, 0x3e);
RS3D_CHECK_OFFSET(WDEV_VORTEX_NEW_MSG, inst, 0x40);

struct WDEV_VORTEX_OBJECT_VARS {
    obj_common common;   /* 0x0 */
    object_inst *inst;   /* 0x30 */
    float base_scale;   /* 0x34 */
    hal_vec3 scale;   /* 0x38 */
    float radius;   /* 0x44 */
    float SpinAngle;   /* 0x48 */
    ushort ParentID;   /* 0x4c */
    ushort hit_node;   /* 0x4e */
    ushort side_node;   /* 0x50 */
    short Index;   /* 0x52 */
    SND_EMITTER loop_snd;   /* 0x54 */
    uchar snd_on;   /* 0x98 */
    uchar Ending;   /* 0x99 */
    ushort SprayID;   /* 0x9a */
    object_inst *cutscene_inst;   /* 0x9c */
};
RS3D_CHECK_SIZE(WDEV_VORTEX_OBJECT_VARS, 0xa0);
RS3D_CHECK_OFFSET(WDEV_VORTEX_OBJECT_VARS, common, 0x0);
RS3D_CHECK_OFFSET(WDEV_VORTEX_OBJECT_VARS, inst, 0x30);
RS3D_CHECK_OFFSET(WDEV_VORTEX_OBJECT_VARS, base_scale, 0x34);
RS3D_CHECK_OFFSET(WDEV_VORTEX_OBJECT_VARS, scale, 0x38);
RS3D_CHECK_OFFSET(WDEV_VORTEX_OBJECT_VARS, radius, 0x44);
RS3D_CHECK_OFFSET(WDEV_VORTEX_OBJECT_VARS, SpinAngle, 0x48);
RS3D_CHECK_OFFSET(WDEV_VORTEX_OBJECT_VARS, ParentID, 0x4c);
RS3D_CHECK_OFFSET(WDEV_VORTEX_OBJECT_VARS, hit_node, 0x4e);
RS3D_CHECK_OFFSET(WDEV_VORTEX_OBJECT_VARS, side_node, 0x50);
RS3D_CHECK_OFFSET(WDEV_VORTEX_OBJECT_VARS, Index, 0x52);
RS3D_CHECK_OFFSET(WDEV_VORTEX_OBJECT_VARS, loop_snd, 0x54);
RS3D_CHECK_OFFSET(WDEV_VORTEX_OBJECT_VARS, snd_on, 0x98);
RS3D_CHECK_OFFSET(WDEV_VORTEX_OBJECT_VARS, Ending, 0x99);
RS3D_CHECK_OFFSET(WDEV_VORTEX_OBJECT_VARS, SprayID, 0x9a);
RS3D_CHECK_OFFSET(WDEV_VORTEX_OBJECT_VARS, cutscene_inst, 0x9c);

struct layer {
    layer *next;   /* 0x0 */
    layer *prev;   /* 0x4 */
    ushort width;   /* 0x8 */
    ushort height;   /* 0xa */
    ushort *map;   /* 0xc */
    layer_pos *offsets;   /* 0x10 */
    uint flags;   /* 0x14 */
    float x;   /* 0x18 */
    float y;   /* 0x1c */
    float depth;   /* 0x20 */
    float scale_x;   /* 0x24 */
    float scale_y;   /* 0x28 */
    uchar r;   /* 0x2c */
    uchar g;   /* 0x2d */
    uchar b;   /* 0x2e */
    uchar a;   /* 0x2f */
};
RS3D_CHECK_SIZE(layer, 0x30);
RS3D_CHECK_OFFSET(layer, next, 0x0);
RS3D_CHECK_OFFSET(layer, prev, 0x4);
RS3D_CHECK_OFFSET(layer, width, 0x8);
RS3D_CHECK_OFFSET(layer, height, 0xa);
RS3D_CHECK_OFFSET(layer, map, 0xc);
RS3D_CHECK_OFFSET(layer, offsets, 0x10);
RS3D_CHECK_OFFSET(layer, flags, 0x14);
RS3D_CHECK_OFFSET(layer, x, 0x18);
RS3D_CHECK_OFFSET(layer, y, 0x1c);
RS3D_CHECK_OFFSET(layer, depth, 0x20);
RS3D_CHECK_OFFSET(layer, scale_x, 0x24);
RS3D_CHECK_OFFSET(layer, scale_y, 0x28);
RS3D_CHECK_OFFSET(layer, r, 0x2c);
RS3D_CHECK_OFFSET(layer, g, 0x2d);
RS3D_CHECK_OFFSET(layer, b, 0x2e);
RS3D_CHECK_OFFSET(layer, a, 0x2f);

struct WEAPONS2_VARS {
    uchar type;   /* 0x0 */
    uchar state;   /* 0x1 */
    uchar ammo;   /* 0x2 */
    uchar ammo_start;   /* 0x3 */
    uchar upgraded;   /* 0x4 */
    bool show_crosshair;   /* 0x5 */
    bool fire_on_release;   /* 0x6 */
    bool released;   /* 0x7 */
    uchar marker_alpha;   /* 0x8 */
    unsigned char _gap_0x9[1];
    ushort mid[10];   /* 0xa */
    unsigned char _gap_0x1e[2];
    float state_timer;   /* 0x20 */
    float fade;   /* 0x24 */
    layer layers[10];   /* 0x28 */
    ushort lock_id;   /* 0x208 */
    unsigned char _gap_0x20a[2];
    float lock_timer;   /* 0x20c */
    uchar locked;   /* 0x210 */
    bool fire_unguided;   /* 0x211 */
    ushort lock_group;   /* 0x212 */
    float switch_time;   /* 0x214 */
    float aim_time;   /* 0x218 */
    hal_vec3 lock_pos;   /* 0x21c */
    bool ground_aim_ok;   /* 0x228 */
    unsigned char _gap_0x229[3];
    float charge_time;   /* 0x22c */
    SND_EMITTER snd;   /* 0x230 */
    uchar snd_on;   /* 0x274 */
    unsigned char _gap_0x275[3];
};
RS3D_CHECK_SIZE(WEAPONS2_VARS, 0x278);
RS3D_CHECK_OFFSET(WEAPONS2_VARS, type, 0x0);
RS3D_CHECK_OFFSET(WEAPONS2_VARS, state, 0x1);
RS3D_CHECK_OFFSET(WEAPONS2_VARS, ammo, 0x2);
RS3D_CHECK_OFFSET(WEAPONS2_VARS, ammo_start, 0x3);
RS3D_CHECK_OFFSET(WEAPONS2_VARS, upgraded, 0x4);
RS3D_CHECK_OFFSET(WEAPONS2_VARS, show_crosshair, 0x5);
RS3D_CHECK_OFFSET(WEAPONS2_VARS, fire_on_release, 0x6);
RS3D_CHECK_OFFSET(WEAPONS2_VARS, released, 0x7);
RS3D_CHECK_OFFSET(WEAPONS2_VARS, marker_alpha, 0x8);
RS3D_CHECK_OFFSET(WEAPONS2_VARS, mid, 0xa);
RS3D_CHECK_OFFSET(WEAPONS2_VARS, state_timer, 0x20);
RS3D_CHECK_OFFSET(WEAPONS2_VARS, fade, 0x24);
RS3D_CHECK_OFFSET(WEAPONS2_VARS, layers, 0x28);
RS3D_CHECK_OFFSET(WEAPONS2_VARS, lock_id, 0x208);
RS3D_CHECK_OFFSET(WEAPONS2_VARS, lock_timer, 0x20c);
RS3D_CHECK_OFFSET(WEAPONS2_VARS, locked, 0x210);
RS3D_CHECK_OFFSET(WEAPONS2_VARS, fire_unguided, 0x211);
RS3D_CHECK_OFFSET(WEAPONS2_VARS, lock_group, 0x212);
RS3D_CHECK_OFFSET(WEAPONS2_VARS, switch_time, 0x214);
RS3D_CHECK_OFFSET(WEAPONS2_VARS, aim_time, 0x218);
RS3D_CHECK_OFFSET(WEAPONS2_VARS, lock_pos, 0x21c);
RS3D_CHECK_OFFSET(WEAPONS2_VARS, ground_aim_ok, 0x228);
RS3D_CHECK_OFFSET(WEAPONS2_VARS, charge_time, 0x22c);
RS3D_CHECK_OFFSET(WEAPONS2_VARS, snd, 0x230);
RS3D_CHECK_OFFSET(WEAPONS2_VARS, snd_on, 0x274);

struct WEAPON_NEW_MSG {
    float Scale[3];   /* 0x0 */
    obj_common *Launch;   /* 0xc */
    float Speed;   /* 0x10 */
    int Type;   /* 0x14 */
    ushort Owner;   /* 0x18 */
    short Light;   /* 0x1a */
    ushort Power;   /* 0x1c */
    uchar pad_0x1e[2];   /* 0x1e */
};
RS3D_CHECK_SIZE(WEAPON_NEW_MSG, 0x20);
RS3D_CHECK_OFFSET(WEAPON_NEW_MSG, Scale, 0x0);
RS3D_CHECK_OFFSET(WEAPON_NEW_MSG, Launch, 0xc);
RS3D_CHECK_OFFSET(WEAPON_NEW_MSG, Speed, 0x10);
RS3D_CHECK_OFFSET(WEAPON_NEW_MSG, Type, 0x14);
RS3D_CHECK_OFFSET(WEAPON_NEW_MSG, Owner, 0x18);
RS3D_CHECK_OFFSET(WEAPON_NEW_MSG, Light, 0x1a);
RS3D_CHECK_OFFSET(WEAPON_NEW_MSG, Power, 0x1c);
RS3D_CHECK_OFFSET(WEAPON_NEW_MSG, pad_0x1e, 0x1e);

struct WINGMAN_SPEECH {
    float HitTime;   /* 0x0 */
    float HitDelay;   /* 0x4 */
    unsigned char _gap_0x8[4];
    uchar DamagedSaid;   /* 0xc */
    unsigned char _gap_0xd[3];
    float FlyingTime;   /* 0x10 */
    uchar FlyingSaid;   /* 0x14 */
    unsigned char _gap_0x15[3];
    float WreckTime;   /* 0x18 */
    uchar WreckSaid;   /* 0x1c */
    unsigned char _gap_0x1d[19];
};
RS3D_CHECK_SIZE(WINGMAN_SPEECH, 0x30);
RS3D_CHECK_OFFSET(WINGMAN_SPEECH, HitTime, 0x0);
RS3D_CHECK_OFFSET(WINGMAN_SPEECH, HitDelay, 0x4);
RS3D_CHECK_OFFSET(WINGMAN_SPEECH, DamagedSaid, 0xc);
RS3D_CHECK_OFFSET(WINGMAN_SPEECH, FlyingTime, 0x10);
RS3D_CHECK_OFFSET(WINGMAN_SPEECH, FlyingSaid, 0x14);
RS3D_CHECK_OFFSET(WINGMAN_SPEECH, WreckTime, 0x18);
RS3D_CHECK_OFFSET(WINGMAN_SPEECH, WreckSaid, 0x1c);

struct WINGMAN_OBJECT_VARS {
    obj_common common;   /* 0x0 */
    object_inst *inst;   /* 0x30 */
    l3d_wingman *l3dParam;   /* 0x34 */
    AI_VARS *ai;   /* 0x38 */
    shadow *shadow;   /* 0x3c */
    float radius;   /* 0x40 */
    float scale;   /* 0x44 */
    ushort hit_node;   /* 0x48 */
    ushort radar_node;   /* 0x4a */
    ushort side_node;   /* 0x4c */
    ushort class5_node;   /* 0x4e */
    ushort engine_sound;   /* 0x50 */
    char updates_out_of_range;   /* 0x52 */
    uchar Weapon;   /* 0x53 */
    float slide_time;   /* 0x54 */
    float ground_offset;   /* 0x58 */
    uchar State;   /* 0x5c */
    uchar Type;   /* 0x5d */
    uchar GunIndex;   /* 0x5e */
    uchar field_0x5f;   /* 0x5f */
    float crash_sound_timer;   /* 0x60 */
    float highest_y;   /* 0x64 */
    WINGMAN_SPEECH speech;   /* 0x68 */
    hal_node *tnode_Wing1;   /* 0x98 */
    hal_node *tnode_Wing2;   /* 0x9c */
    SND_EMITTER loop_snd;   /* 0xa0 */
    float WingAngle;   /* 0xe4 */
    float WingPos;   /* 0xe8 */
    float WingSpeed;   /* 0xec */
    uchar snd_on;   /* 0xf0 */
    uchar snd_vol;   /* 0xf1 */
    unsigned char _gap_0xf2[2];
    uchar collided;   /* 0xf4 */
    unsigned char _gap_0xf5[3];
};
RS3D_CHECK_SIZE(WINGMAN_OBJECT_VARS, 0xf8);
RS3D_CHECK_OFFSET(WINGMAN_OBJECT_VARS, common, 0x0);
RS3D_CHECK_OFFSET(WINGMAN_OBJECT_VARS, inst, 0x30);
RS3D_CHECK_OFFSET(WINGMAN_OBJECT_VARS, l3dParam, 0x34);
RS3D_CHECK_OFFSET(WINGMAN_OBJECT_VARS, ai, 0x38);
RS3D_CHECK_OFFSET(WINGMAN_OBJECT_VARS, shadow, 0x3c);
RS3D_CHECK_OFFSET(WINGMAN_OBJECT_VARS, radius, 0x40);
RS3D_CHECK_OFFSET(WINGMAN_OBJECT_VARS, scale, 0x44);
RS3D_CHECK_OFFSET(WINGMAN_OBJECT_VARS, hit_node, 0x48);
RS3D_CHECK_OFFSET(WINGMAN_OBJECT_VARS, radar_node, 0x4a);
RS3D_CHECK_OFFSET(WINGMAN_OBJECT_VARS, side_node, 0x4c);
RS3D_CHECK_OFFSET(WINGMAN_OBJECT_VARS, class5_node, 0x4e);
RS3D_CHECK_OFFSET(WINGMAN_OBJECT_VARS, engine_sound, 0x50);
RS3D_CHECK_OFFSET(WINGMAN_OBJECT_VARS, updates_out_of_range, 0x52);
RS3D_CHECK_OFFSET(WINGMAN_OBJECT_VARS, Weapon, 0x53);
RS3D_CHECK_OFFSET(WINGMAN_OBJECT_VARS, slide_time, 0x54);
RS3D_CHECK_OFFSET(WINGMAN_OBJECT_VARS, ground_offset, 0x58);
RS3D_CHECK_OFFSET(WINGMAN_OBJECT_VARS, State, 0x5c);
RS3D_CHECK_OFFSET(WINGMAN_OBJECT_VARS, Type, 0x5d);
RS3D_CHECK_OFFSET(WINGMAN_OBJECT_VARS, GunIndex, 0x5e);
RS3D_CHECK_OFFSET(WINGMAN_OBJECT_VARS, field_0x5f, 0x5f);
RS3D_CHECK_OFFSET(WINGMAN_OBJECT_VARS, crash_sound_timer, 0x60);
RS3D_CHECK_OFFSET(WINGMAN_OBJECT_VARS, highest_y, 0x64);
RS3D_CHECK_OFFSET(WINGMAN_OBJECT_VARS, speech, 0x68);
RS3D_CHECK_OFFSET(WINGMAN_OBJECT_VARS, tnode_Wing1, 0x98);
RS3D_CHECK_OFFSET(WINGMAN_OBJECT_VARS, tnode_Wing2, 0x9c);
RS3D_CHECK_OFFSET(WINGMAN_OBJECT_VARS, loop_snd, 0xa0);
RS3D_CHECK_OFFSET(WINGMAN_OBJECT_VARS, WingAngle, 0xe4);
RS3D_CHECK_OFFSET(WINGMAN_OBJECT_VARS, WingPos, 0xe8);
RS3D_CHECK_OFFSET(WINGMAN_OBJECT_VARS, WingSpeed, 0xec);
RS3D_CHECK_OFFSET(WINGMAN_OBJECT_VARS, snd_on, 0xf0);
RS3D_CHECK_OFFSET(WINGMAN_OBJECT_VARS, snd_vol, 0xf1);
RS3D_CHECK_OFFSET(WINGMAN_OBJECT_VARS, collided, 0xf4);

typedef tagWNDCLASSA WNDCLASSA;

typedef UINT_PTR WPARAM;

typedef LRESULT __stdcall WNDPROC_func(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);   /* the database's `WNDPROC` */

typedef WNDPROC_func *WNDPROC;

struct XWING_VARS {
    int player;   /* 0x0 */
    float wing_t;   /* 0x4 */
    int wing_state;   /* 0x8 */
    hal_node *wing_a;   /* 0xc */
    hal_node *wing_b;   /* 0x10 */
    float speed_scale;   /* 0x14 */
    uchar closed_fire_held;   /* 0x18 */
    uchar fire_side;   /* 0x19 */
    ushort target;   /* 0x1a */
    hal_vec3 aim;   /* 0x1c */
};
RS3D_CHECK_SIZE(XWING_VARS, 0x28);
RS3D_CHECK_OFFSET(XWING_VARS, player, 0x0);
RS3D_CHECK_OFFSET(XWING_VARS, wing_t, 0x4);
RS3D_CHECK_OFFSET(XWING_VARS, wing_state, 0x8);
RS3D_CHECK_OFFSET(XWING_VARS, wing_a, 0xc);
RS3D_CHECK_OFFSET(XWING_VARS, wing_b, 0x10);
RS3D_CHECK_OFFSET(XWING_VARS, speed_scale, 0x14);
RS3D_CHECK_OFFSET(XWING_VARS, closed_fire_held, 0x18);
RS3D_CHECK_OFFSET(XWING_VARS, fire_side, 0x19);
RS3D_CHECK_OFFSET(XWING_VARS, target, 0x1a);
RS3D_CHECK_OFFSET(XWING_VARS, aim, 0x1c);

struct YACHT_OBJECT_VARS {
    obj_common common;   /* 0x0 */
    object_inst *inst;   /* 0x30 */
    l3d_yacht *l3dParam;   /* 0x34 */
    AI_VARS *ai;   /* 0x38 */
    float radius;   /* 0x3c */
    ushort hit_node;   /* 0x40 */
    ushort radar_node;   /* 0x42 */
    ushort side_node;   /* 0x44 */
    ushort class5_node;   /* 0x46 */
    float field_0x48;   /* 0x48 */
    int updates_out_of_range;   /* 0x4c */
    int max_ion_health;   /* 0x50 */
    int ion_health;   /* 0x54 */
    float rock_phase_x;   /* 0x58 */
    float rock_phase_z;   /* 0x5c */
    float rock_rate_x;   /* 0x60 */
    float rock_rate_z;   /* 0x64 */
    float rock_amplitude;   /* 0x68 */
    hal_vec3 rest_dir;   /* 0x6c */
    hal_vec3 rest_down;   /* 0x78 */
    SND_EMITTER loop_snd;   /* 0x84 */
    uchar snd_on;   /* 0xc8 */
    uchar spline_state;   /* 0xc9 */
    uchar pad_0xca[2];   /* 0xca */
    sfx_glow glow;   /* 0xcc */
};
RS3D_CHECK_SIZE(YACHT_OBJECT_VARS, 0x104);
RS3D_CHECK_OFFSET(YACHT_OBJECT_VARS, common, 0x0);
RS3D_CHECK_OFFSET(YACHT_OBJECT_VARS, inst, 0x30);
RS3D_CHECK_OFFSET(YACHT_OBJECT_VARS, l3dParam, 0x34);
RS3D_CHECK_OFFSET(YACHT_OBJECT_VARS, ai, 0x38);
RS3D_CHECK_OFFSET(YACHT_OBJECT_VARS, radius, 0x3c);
RS3D_CHECK_OFFSET(YACHT_OBJECT_VARS, hit_node, 0x40);
RS3D_CHECK_OFFSET(YACHT_OBJECT_VARS, radar_node, 0x42);
RS3D_CHECK_OFFSET(YACHT_OBJECT_VARS, side_node, 0x44);
RS3D_CHECK_OFFSET(YACHT_OBJECT_VARS, class5_node, 0x46);
RS3D_CHECK_OFFSET(YACHT_OBJECT_VARS, field_0x48, 0x48);
RS3D_CHECK_OFFSET(YACHT_OBJECT_VARS, updates_out_of_range, 0x4c);
RS3D_CHECK_OFFSET(YACHT_OBJECT_VARS, max_ion_health, 0x50);
RS3D_CHECK_OFFSET(YACHT_OBJECT_VARS, ion_health, 0x54);
RS3D_CHECK_OFFSET(YACHT_OBJECT_VARS, rock_phase_x, 0x58);
RS3D_CHECK_OFFSET(YACHT_OBJECT_VARS, rock_phase_z, 0x5c);
RS3D_CHECK_OFFSET(YACHT_OBJECT_VARS, rock_rate_x, 0x60);
RS3D_CHECK_OFFSET(YACHT_OBJECT_VARS, rock_rate_z, 0x64);
RS3D_CHECK_OFFSET(YACHT_OBJECT_VARS, rock_amplitude, 0x68);
RS3D_CHECK_OFFSET(YACHT_OBJECT_VARS, rest_dir, 0x6c);
RS3D_CHECK_OFFSET(YACHT_OBJECT_VARS, rest_down, 0x78);
RS3D_CHECK_OFFSET(YACHT_OBJECT_VARS, loop_snd, 0x84);
RS3D_CHECK_OFFSET(YACHT_OBJECT_VARS, snd_on, 0xc8);
RS3D_CHECK_OFFSET(YACHT_OBJECT_VARS, spline_state, 0xc9);
RS3D_CHECK_OFFSET(YACHT_OBJECT_VARS, pad_0xca, 0xca);
RS3D_CHECK_OFFSET(YACHT_OBJECT_VARS, glow, 0xcc);

struct YWING_VARS {
    int player;   /* 0x0 */
    ushort target;   /* 0x4 */
    uchar pad_0x6[2];   /* 0x6 */
    float gun_yaw_target;   /* 0x8 */
    float gun_yaw;   /* 0xc */
    hob_tnode *gun_node;   /* 0x10 */
    hal_node *gun_tn;   /* 0x14 */
};
RS3D_CHECK_SIZE(YWING_VARS, 0x18);
RS3D_CHECK_OFFSET(YWING_VARS, player, 0x0);
RS3D_CHECK_OFFSET(YWING_VARS, target, 0x4);
RS3D_CHECK_OFFSET(YWING_VARS, pad_0x6, 0x6);
RS3D_CHECK_OFFSET(YWING_VARS, gun_yaw_target, 0x8);
RS3D_CHECK_OFFSET(YWING_VARS, gun_yaw, 0xc);
RS3D_CHECK_OFFSET(YWING_VARS, gun_node, 0x10);
RS3D_CHECK_OFFSET(YWING_VARS, gun_tn, 0x14);

struct _D3DCLIPSTATUS {
    DWORD dwFlags;   /* 0x0 */
    DWORD dwStatus;   /* 0x4 */
    float minx;   /* 0x8 */
    float maxx;   /* 0xc */
    float miny;   /* 0x10 */
    float maxy;   /* 0x14 */
    float minz;   /* 0x18 */
    float maxz;   /* 0x1c */
};
RS3D_CHECK_SIZE(_D3DCLIPSTATUS, 0x20);
RS3D_CHECK_OFFSET(_D3DCLIPSTATUS, dwFlags, 0x0);
RS3D_CHECK_OFFSET(_D3DCLIPSTATUS, dwStatus, 0x4);
RS3D_CHECK_OFFSET(_D3DCLIPSTATUS, minx, 0x8);
RS3D_CHECK_OFFSET(_D3DCLIPSTATUS, maxx, 0xc);
RS3D_CHECK_OFFSET(_D3DCLIPSTATUS, miny, 0x10);
RS3D_CHECK_OFFSET(_D3DCLIPSTATUS, maxy, 0x14);
RS3D_CHECK_OFFSET(_D3DCLIPSTATUS, minz, 0x18);
RS3D_CHECK_OFFSET(_D3DCLIPSTATUS, maxz, 0x1c);

union _union_2_conflict11 {   /* the database's `_union_2.conflict11` */
    D3DVALUE r;
    D3DVALUE dvR;
};
RS3D_CHECK_SIZE(_union_2_conflict11, 0x4);

union _union_3_conflict6 {   /* the database's `_union_3.conflict6` */
    D3DVALUE g;
    D3DVALUE dvG;
};
RS3D_CHECK_SIZE(_union_3_conflict6, 0x4);

union _union_4_conflict4 {   /* the database's `_union_4.conflict4` */
    D3DVALUE b;
    D3DVALUE dvB;
};
RS3D_CHECK_SIZE(_union_4_conflict4, 0x4);

union _union_5_conflict1 {   /* the database's `_union_5.conflict1` */
    D3DVALUE a;
    D3DVALUE dvA;
};
RS3D_CHECK_SIZE(_union_5_conflict1, 0x4);

struct _D3DCOLORVALUE {
    _union_2_conflict11 field_0x0;   /* 0x0 */
    _union_3_conflict6 field_0x4;   /* 0x4 */
    _union_4_conflict4 field_0x8;   /* 0x8 */
    _union_5_conflict1 field_0xc;   /* 0xc */
};
RS3D_CHECK_SIZE(_D3DCOLORVALUE, 0x10);
RS3D_CHECK_OFFSET(_D3DCOLORVALUE, field_0x0, 0x0);
RS3D_CHECK_OFFSET(_D3DCOLORVALUE, field_0x4, 0x4);
RS3D_CHECK_OFFSET(_D3DCOLORVALUE, field_0x8, 0x8);
RS3D_CHECK_OFFSET(_D3DCOLORVALUE, field_0xc, 0xc);

struct _D3DDP_PTRSTRIDE {
    void *lpvData;   /* 0x0 */
    DWORD dwStride;   /* 0x4 */
};
RS3D_CHECK_SIZE(_D3DDP_PTRSTRIDE, 0x8);
RS3D_CHECK_OFFSET(_D3DDP_PTRSTRIDE, lpvData, 0x0);
RS3D_CHECK_OFFSET(_D3DDP_PTRSTRIDE, dwStride, 0x4);

struct _D3DDRAWPRIMITIVESTRIDEDDATA {
    D3DDP_PTRSTRIDE position;   /* 0x0 */
    D3DDP_PTRSTRIDE normal;   /* 0x8 */
    D3DDP_PTRSTRIDE diffuse;   /* 0x10 */
    D3DDP_PTRSTRIDE specular;   /* 0x18 */
    D3DDP_PTRSTRIDE textureCoords[8];   /* 0x20 */
};
RS3D_CHECK_SIZE(_D3DDRAWPRIMITIVESTRIDEDDATA, 0x60);
RS3D_CHECK_OFFSET(_D3DDRAWPRIMITIVESTRIDEDDATA, position, 0x0);
RS3D_CHECK_OFFSET(_D3DDRAWPRIMITIVESTRIDEDDATA, normal, 0x8);
RS3D_CHECK_OFFSET(_D3DDRAWPRIMITIVESTRIDEDDATA, diffuse, 0x10);
RS3D_CHECK_OFFSET(_D3DDRAWPRIMITIVESTRIDEDDATA, specular, 0x18);
RS3D_CHECK_OFFSET(_D3DDRAWPRIMITIVESTRIDEDDATA, textureCoords, 0x20);

struct _D3DLIGHTINGCAPS {
    DWORD dwSize;   /* 0x0 */
    DWORD dwCaps;   /* 0x4 */
    DWORD dwLightingModel;   /* 0x8 */
    DWORD dwNumLights;   /* 0xc */
};
RS3D_CHECK_SIZE(_D3DLIGHTINGCAPS, 0x10);
RS3D_CHECK_OFFSET(_D3DLIGHTINGCAPS, dwSize, 0x0);
RS3D_CHECK_OFFSET(_D3DLIGHTINGCAPS, dwCaps, 0x4);
RS3D_CHECK_OFFSET(_D3DLIGHTINGCAPS, dwLightingModel, 0x8);
RS3D_CHECK_OFFSET(_D3DLIGHTINGCAPS, dwNumLights, 0xc);

struct _D3DTRANSFORMCAPS {
    DWORD dwSize;   /* 0x0 */
    DWORD dwCaps;   /* 0x4 */
};
RS3D_CHECK_SIZE(_D3DTRANSFORMCAPS, 0x8);
RS3D_CHECK_OFFSET(_D3DTRANSFORMCAPS, dwSize, 0x0);
RS3D_CHECK_OFFSET(_D3DTRANSFORMCAPS, dwCaps, 0x4);

struct _D3dPrimCaps {
    DWORD dwSize;   /* 0x0 */
    DWORD dwMiscCaps;   /* 0x4 */
    DWORD dwRasterCaps;   /* 0x8 */
    DWORD dwZCmpCaps;   /* 0xc */
    DWORD dwSrcBlendCaps;   /* 0x10 */
    DWORD dwDestBlendCaps;   /* 0x14 */
    DWORD dwAlphaCmpCaps;   /* 0x18 */
    DWORD dwShadeCaps;   /* 0x1c */
    DWORD dwTextureCaps;   /* 0x20 */
    DWORD dwTextureFilterCaps;   /* 0x24 */
    DWORD dwTextureBlendCaps;   /* 0x28 */
    DWORD dwTextureAddressCaps;   /* 0x2c */
    DWORD dwStippleWidth;   /* 0x30 */
    DWORD dwStippleHeight;   /* 0x34 */
};
RS3D_CHECK_SIZE(_D3dPrimCaps, 0x38);
RS3D_CHECK_OFFSET(_D3dPrimCaps, dwSize, 0x0);
RS3D_CHECK_OFFSET(_D3dPrimCaps, dwMiscCaps, 0x4);
RS3D_CHECK_OFFSET(_D3dPrimCaps, dwRasterCaps, 0x8);
RS3D_CHECK_OFFSET(_D3dPrimCaps, dwZCmpCaps, 0xc);
RS3D_CHECK_OFFSET(_D3dPrimCaps, dwSrcBlendCaps, 0x10);
RS3D_CHECK_OFFSET(_D3dPrimCaps, dwDestBlendCaps, 0x14);
RS3D_CHECK_OFFSET(_D3dPrimCaps, dwAlphaCmpCaps, 0x18);
RS3D_CHECK_OFFSET(_D3dPrimCaps, dwShadeCaps, 0x1c);
RS3D_CHECK_OFFSET(_D3dPrimCaps, dwTextureCaps, 0x20);
RS3D_CHECK_OFFSET(_D3dPrimCaps, dwTextureFilterCaps, 0x24);
RS3D_CHECK_OFFSET(_D3dPrimCaps, dwTextureBlendCaps, 0x28);
RS3D_CHECK_OFFSET(_D3dPrimCaps, dwTextureAddressCaps, 0x2c);
RS3D_CHECK_OFFSET(_D3dPrimCaps, dwStippleWidth, 0x30);
RS3D_CHECK_OFFSET(_D3dPrimCaps, dwStippleHeight, 0x34);

struct _D3DDeviceDesc {
    DWORD dwSize;   /* 0x0 */
    DWORD dwFlags;   /* 0x4 */
    D3DCOLORMODEL dcmColorModel;   /* 0x8 */
    DWORD dwDevCaps;   /* 0xc */
    D3DTRANSFORMCAPS dtcTransformCaps;   /* 0x10 */
    WINBOOL bClipping;   /* 0x18 */
    D3DLIGHTINGCAPS dlcLightingCaps;   /* 0x1c */
    D3DPRIMCAPS dpcLineCaps;   /* 0x2c */
    D3DPRIMCAPS dpcTriCaps;   /* 0x64 */
    DWORD dwDeviceRenderBitDepth;   /* 0x9c */
    DWORD dwDeviceZBufferBitDepth;   /* 0xa0 */
    DWORD dwMaxBufferSize;   /* 0xa4 */
    DWORD dwMaxVertexCount;   /* 0xa8 */
    DWORD dwMinTextureWidth;   /* 0xac */
    DWORD dwMinTextureHeight;   /* 0xb0 */
    DWORD dwMaxTextureWidth;   /* 0xb4 */
    DWORD dwMaxTextureHeight;   /* 0xb8 */
    DWORD dwMinStippleWidth;   /* 0xbc */
    DWORD dwMaxStippleWidth;   /* 0xc0 */
    DWORD dwMinStippleHeight;   /* 0xc4 */
    DWORD dwMaxStippleHeight;   /* 0xc8 */
    DWORD dwMaxTextureRepeat;   /* 0xcc */
    DWORD dwMaxTextureAspectRatio;   /* 0xd0 */
    DWORD dwMaxAnisotropy;   /* 0xd4 */
    D3DVALUE dvGuardBandLeft;   /* 0xd8 */
    D3DVALUE dvGuardBandTop;   /* 0xdc */
    D3DVALUE dvGuardBandRight;   /* 0xe0 */
    D3DVALUE dvGuardBandBottom;   /* 0xe4 */
    D3DVALUE dvExtentsAdjust;   /* 0xe8 */
    DWORD dwStencilCaps;   /* 0xec */
    DWORD dwFVFCaps;   /* 0xf0 */
    DWORD dwTextureOpCaps;   /* 0xf4 */
    WORD wMaxTextureBlendStages;   /* 0xf8 */
    WORD wMaxSimultaneousTextures;   /* 0xfa */
};
RS3D_CHECK_SIZE(_D3DDeviceDesc, 0xfc);
RS3D_CHECK_OFFSET(_D3DDeviceDesc, dwSize, 0x0);
RS3D_CHECK_OFFSET(_D3DDeviceDesc, dwFlags, 0x4);
RS3D_CHECK_OFFSET(_D3DDeviceDesc, dcmColorModel, 0x8);
RS3D_CHECK_OFFSET(_D3DDeviceDesc, dwDevCaps, 0xc);
RS3D_CHECK_OFFSET(_D3DDeviceDesc, dtcTransformCaps, 0x10);
RS3D_CHECK_OFFSET(_D3DDeviceDesc, bClipping, 0x18);
RS3D_CHECK_OFFSET(_D3DDeviceDesc, dlcLightingCaps, 0x1c);
RS3D_CHECK_OFFSET(_D3DDeviceDesc, dpcLineCaps, 0x2c);
RS3D_CHECK_OFFSET(_D3DDeviceDesc, dpcTriCaps, 0x64);
RS3D_CHECK_OFFSET(_D3DDeviceDesc, dwDeviceRenderBitDepth, 0x9c);
RS3D_CHECK_OFFSET(_D3DDeviceDesc, dwDeviceZBufferBitDepth, 0xa0);
RS3D_CHECK_OFFSET(_D3DDeviceDesc, dwMaxBufferSize, 0xa4);
RS3D_CHECK_OFFSET(_D3DDeviceDesc, dwMaxVertexCount, 0xa8);
RS3D_CHECK_OFFSET(_D3DDeviceDesc, dwMinTextureWidth, 0xac);
RS3D_CHECK_OFFSET(_D3DDeviceDesc, dwMinTextureHeight, 0xb0);
RS3D_CHECK_OFFSET(_D3DDeviceDesc, dwMaxTextureWidth, 0xb4);
RS3D_CHECK_OFFSET(_D3DDeviceDesc, dwMaxTextureHeight, 0xb8);
RS3D_CHECK_OFFSET(_D3DDeviceDesc, dwMinStippleWidth, 0xbc);
RS3D_CHECK_OFFSET(_D3DDeviceDesc, dwMaxStippleWidth, 0xc0);
RS3D_CHECK_OFFSET(_D3DDeviceDesc, dwMinStippleHeight, 0xc4);
RS3D_CHECK_OFFSET(_D3DDeviceDesc, dwMaxStippleHeight, 0xc8);
RS3D_CHECK_OFFSET(_D3DDeviceDesc, dwMaxTextureRepeat, 0xcc);
RS3D_CHECK_OFFSET(_D3DDeviceDesc, dwMaxTextureAspectRatio, 0xd0);
RS3D_CHECK_OFFSET(_D3DDeviceDesc, dwMaxAnisotropy, 0xd4);
RS3D_CHECK_OFFSET(_D3DDeviceDesc, dvGuardBandLeft, 0xd8);
RS3D_CHECK_OFFSET(_D3DDeviceDesc, dvGuardBandTop, 0xdc);
RS3D_CHECK_OFFSET(_D3DDeviceDesc, dvGuardBandRight, 0xe0);
RS3D_CHECK_OFFSET(_D3DDeviceDesc, dvGuardBandBottom, 0xe4);
RS3D_CHECK_OFFSET(_D3DDeviceDesc, dvExtentsAdjust, 0xe8);
RS3D_CHECK_OFFSET(_D3DDeviceDesc, dwStencilCaps, 0xec);
RS3D_CHECK_OFFSET(_D3DDeviceDesc, dwFVFCaps, 0xf0);
RS3D_CHECK_OFFSET(_D3DDeviceDesc, dwTextureOpCaps, 0xf4);
RS3D_CHECK_OFFSET(_D3DDeviceDesc, wMaxTextureBlendStages, 0xf8);
RS3D_CHECK_OFFSET(_D3DDeviceDesc, wMaxSimultaneousTextures, 0xfa);

union _union_2_conflict12 {   /* the database's `_union_2.conflict12` */
    LONG x1;
    LONG lX1;
};
RS3D_CHECK_SIZE(_union_2_conflict12, 0x4);

union _union_3_conflict7 {   /* the database's `_union_3.conflict7` */
    LONG y1;
    LONG lY1;
};
RS3D_CHECK_SIZE(_union_3_conflict7, 0x4);

union _union_4_conflict5 {   /* the database's `_union_4.conflict5` */
    LONG x2;
    LONG lX2;
};
RS3D_CHECK_SIZE(_union_4_conflict5, 0x4);

union _union_5_conflict2 {   /* the database's `_union_5.conflict2` */
    LONG y2;
    LONG lY2;
};
RS3D_CHECK_SIZE(_union_5_conflict2, 0x4);

struct _D3DRECT {
    _union_2_conflict12 field_0x0;   /* 0x0 */
    _union_3_conflict7 field_0x4;   /* 0x4 */
    _union_4_conflict5 field_0x8;   /* 0x8 */
    _union_5_conflict2 field_0xc;   /* 0xc */
};
RS3D_CHECK_SIZE(_D3DRECT, 0x10);
RS3D_CHECK_OFFSET(_D3DRECT, field_0x0, 0x0);
RS3D_CHECK_OFFSET(_D3DRECT, field_0x4, 0x4);
RS3D_CHECK_OFFSET(_D3DRECT, field_0x8, 0x8);
RS3D_CHECK_OFFSET(_D3DRECT, field_0xc, 0xc);

struct _D3DSTATUS {
    DWORD dwFlags;   /* 0x0 */
    DWORD dwStatus;   /* 0x4 */
    D3DRECT drExtent;   /* 0x8 */
};
RS3D_CHECK_SIZE(_D3DSTATUS, 0x18);
RS3D_CHECK_OFFSET(_D3DSTATUS, dwFlags, 0x0);
RS3D_CHECK_OFFSET(_D3DSTATUS, dwStatus, 0x4);
RS3D_CHECK_OFFSET(_D3DSTATUS, drExtent, 0x8);

struct _D3DEXECUTEDATA {
    DWORD dwSize;   /* 0x0 */
    DWORD dwVertexOffset;   /* 0x4 */
    DWORD dwVertexCount;   /* 0x8 */
    DWORD dwInstructionOffset;   /* 0xc */
    DWORD dwInstructionLength;   /* 0x10 */
    DWORD dwHVertexOffset;   /* 0x14 */
    D3DSTATUS dsStatus;   /* 0x18 */
};
RS3D_CHECK_SIZE(_D3DEXECUTEDATA, 0x30);
RS3D_CHECK_OFFSET(_D3DEXECUTEDATA, dwSize, 0x0);
RS3D_CHECK_OFFSET(_D3DEXECUTEDATA, dwVertexOffset, 0x4);
RS3D_CHECK_OFFSET(_D3DEXECUTEDATA, dwVertexCount, 0x8);
RS3D_CHECK_OFFSET(_D3DEXECUTEDATA, dwInstructionOffset, 0xc);
RS3D_CHECK_OFFSET(_D3DEXECUTEDATA, dwInstructionLength, 0x10);
RS3D_CHECK_OFFSET(_D3DEXECUTEDATA, dwHVertexOffset, 0x14);
RS3D_CHECK_OFFSET(_D3DEXECUTEDATA, dsStatus, 0x18);

struct _D3DExecuteBufferDesc {
    DWORD dwSize;   /* 0x0 */
    DWORD dwFlags;   /* 0x4 */
    DWORD dwCaps;   /* 0x8 */
    DWORD dwBufferSize;   /* 0xc */
    void *lpData;   /* 0x10 */
};
RS3D_CHECK_SIZE(_D3DExecuteBufferDesc, 0x14);
RS3D_CHECK_OFFSET(_D3DExecuteBufferDesc, dwSize, 0x0);
RS3D_CHECK_OFFSET(_D3DExecuteBufferDesc, dwFlags, 0x4);
RS3D_CHECK_OFFSET(_D3DExecuteBufferDesc, dwCaps, 0x8);
RS3D_CHECK_OFFSET(_D3DExecuteBufferDesc, dwBufferSize, 0xc);
RS3D_CHECK_OFFSET(_D3DExecuteBufferDesc, lpData, 0x10);

struct _D3DFINDDEVICERESULT {
    DWORD dwSize;   /* 0x0 */
    GUID guid;   /* 0x4 */
    D3DDEVICEDESC ddHwDesc;   /* 0x14 */
    D3DDEVICEDESC ddSwDesc;   /* 0x110 */
};
RS3D_CHECK_SIZE(_D3DFINDDEVICERESULT, 0x20c);
RS3D_CHECK_OFFSET(_D3DFINDDEVICERESULT, dwSize, 0x0);
RS3D_CHECK_OFFSET(_D3DFINDDEVICERESULT, guid, 0x4);
RS3D_CHECK_OFFSET(_D3DFINDDEVICERESULT, ddHwDesc, 0x14);
RS3D_CHECK_OFFSET(_D3DFINDDEVICERESULT, ddSwDesc, 0x110);

struct _D3DFINDDEVICESEARCH {
    DWORD dwSize;   /* 0x0 */
    DWORD dwFlags;   /* 0x4 */
    WINBOOL bHardware;   /* 0x8 */
    D3DCOLORMODEL dcmColorModel;   /* 0xc */
    GUID guid;   /* 0x10 */
    DWORD dwCaps;   /* 0x20 */
    D3DPRIMCAPS dpcPrimCaps;   /* 0x24 */
};
RS3D_CHECK_SIZE(_D3DFINDDEVICESEARCH, 0x5c);
RS3D_CHECK_OFFSET(_D3DFINDDEVICESEARCH, dwSize, 0x0);
RS3D_CHECK_OFFSET(_D3DFINDDEVICESEARCH, dwFlags, 0x4);
RS3D_CHECK_OFFSET(_D3DFINDDEVICESEARCH, bHardware, 0x8);
RS3D_CHECK_OFFSET(_D3DFINDDEVICESEARCH, dcmColorModel, 0xc);
RS3D_CHECK_OFFSET(_D3DFINDDEVICESEARCH, guid, 0x10);
RS3D_CHECK_OFFSET(_D3DFINDDEVICESEARCH, dwCaps, 0x20);
RS3D_CHECK_OFFSET(_D3DFINDDEVICESEARCH, dpcPrimCaps, 0x24);

union _union_2_conflict13 {   /* the database's `_union_2.conflict13` */
    D3DVALUE hx;
    D3DVALUE dvHX;
};
RS3D_CHECK_SIZE(_union_2_conflict13, 0x4);

union _union_3_conflict8 {   /* the database's `_union_3.conflict8` */
    D3DVALUE hy;
    D3DVALUE dvHY;
};
RS3D_CHECK_SIZE(_union_3_conflict8, 0x4);

union _union_4_conflict6 {   /* the database's `_union_4.conflict6` */
    D3DVALUE hz;
    D3DVALUE dvHZ;
};
RS3D_CHECK_SIZE(_union_4_conflict6, 0x4);

struct _D3DHVERTEX {
    DWORD dwFlags;   /* 0x0 */
    _union_2_conflict13 field_0x4;   /* 0x4 */
    _union_3_conflict8 field_0x8;   /* 0x8 */
    _union_4_conflict6 field_0xc;   /* 0xc */
};
RS3D_CHECK_SIZE(_D3DHVERTEX, 0x10);
RS3D_CHECK_OFFSET(_D3DHVERTEX, dwFlags, 0x0);
RS3D_CHECK_OFFSET(_D3DHVERTEX, field_0x4, 0x4);
RS3D_CHECK_OFFSET(_D3DHVERTEX, field_0x8, 0x8);
RS3D_CHECK_OFFSET(_D3DHVERTEX, field_0xc, 0xc);

union _union_2_conflict10 {   /* the database's `_union_2.conflict10` */
    D3DVALUE x;
    D3DVALUE dvX;
};
RS3D_CHECK_SIZE(_union_2_conflict10, 0x4);

union _union_3_conflict5 {   /* the database's `_union_3.conflict5` */
    D3DVALUE y;
    D3DVALUE dvY;
};
RS3D_CHECK_SIZE(_union_3_conflict5, 0x4);

union _union_4_conflict3 {   /* the database's `_union_4.conflict3` */
    D3DVALUE z;
    D3DVALUE dvZ;
};
RS3D_CHECK_SIZE(_union_4_conflict3, 0x4);

struct _D3DVECTOR {
    _union_2_conflict10 field_0x0;   /* 0x0 */
    _union_3_conflict5 field_0x4;   /* 0x4 */
    _union_4_conflict3 field_0x8;   /* 0x8 */
};
RS3D_CHECK_SIZE(_D3DVECTOR, 0xc);
RS3D_CHECK_OFFSET(_D3DVECTOR, field_0x0, 0x0);
RS3D_CHECK_OFFSET(_D3DVECTOR, field_0x4, 0x4);
RS3D_CHECK_OFFSET(_D3DVECTOR, field_0x8, 0x8);

struct _D3DLIGHT {
    DWORD dwSize;   /* 0x0 */
    D3DLIGHTTYPE dltType;   /* 0x4 */
    D3DCOLORVALUE dcvColor;   /* 0x8 */
    D3DVECTOR dvPosition;   /* 0x18 */
    D3DVECTOR dvDirection;   /* 0x24 */
    D3DVALUE dvRange;   /* 0x30 */
    D3DVALUE dvFalloff;   /* 0x34 */
    D3DVALUE dvAttenuation0;   /* 0x38 */
    D3DVALUE dvAttenuation1;   /* 0x3c */
    D3DVALUE dvAttenuation2;   /* 0x40 */
    D3DVALUE dvTheta;   /* 0x44 */
    D3DVALUE dvPhi;   /* 0x48 */
};
RS3D_CHECK_SIZE(_D3DLIGHT, 0x4c);
RS3D_CHECK_OFFSET(_D3DLIGHT, dwSize, 0x0);
RS3D_CHECK_OFFSET(_D3DLIGHT, dltType, 0x4);
RS3D_CHECK_OFFSET(_D3DLIGHT, dcvColor, 0x8);
RS3D_CHECK_OFFSET(_D3DLIGHT, dvPosition, 0x18);
RS3D_CHECK_OFFSET(_D3DLIGHT, dvDirection, 0x24);
RS3D_CHECK_OFFSET(_D3DLIGHT, dvRange, 0x30);
RS3D_CHECK_OFFSET(_D3DLIGHT, dvFalloff, 0x34);
RS3D_CHECK_OFFSET(_D3DLIGHT, dvAttenuation0, 0x38);
RS3D_CHECK_OFFSET(_D3DLIGHT, dvAttenuation1, 0x3c);
RS3D_CHECK_OFFSET(_D3DLIGHT, dvAttenuation2, 0x40);
RS3D_CHECK_OFFSET(_D3DLIGHT, dvTheta, 0x44);
RS3D_CHECK_OFFSET(_D3DLIGHT, dvPhi, 0x48);

struct _D3DLIGHTDATA {
    DWORD dwSize;   /* 0x0 */
    D3DLIGHTINGELEMENT *lpIn;   /* 0x4 */
    DWORD dwInSize;   /* 0x8 */
    D3DTLVERTEX *lpOut;   /* 0xc */
    DWORD dwOutSize;   /* 0x10 */
};
RS3D_CHECK_SIZE(_D3DLIGHTDATA, 0x14);
RS3D_CHECK_OFFSET(_D3DLIGHTDATA, dwSize, 0x0);
RS3D_CHECK_OFFSET(_D3DLIGHTDATA, lpIn, 0x4);
RS3D_CHECK_OFFSET(_D3DLIGHTDATA, dwInSize, 0x8);
RS3D_CHECK_OFFSET(_D3DLIGHTDATA, lpOut, 0xc);
RS3D_CHECK_OFFSET(_D3DLIGHTDATA, dwOutSize, 0x10);

struct _D3DLIGHTINGELEMENT {
    D3DVECTOR dvPosition;   /* 0x0 */
    D3DVECTOR dvNormal;   /* 0xc */
};
RS3D_CHECK_SIZE(_D3DLIGHTINGELEMENT, 0x18);
RS3D_CHECK_OFFSET(_D3DLIGHTINGELEMENT, dvPosition, 0x0);
RS3D_CHECK_OFFSET(_D3DLIGHTINGELEMENT, dvNormal, 0xc);

union _union_2_conflict15 {   /* the database's `_union_2.conflict15` */
    D3DCOLORVALUE diffuse;
    D3DCOLORVALUE dcvDiffuse;
};
RS3D_CHECK_SIZE(_union_2_conflict15, 0x10);

union _union_3_conflict10 {   /* the database's `_union_3.conflict10` */
    D3DCOLORVALUE ambient;
    D3DCOLORVALUE dcvAmbient;
};
RS3D_CHECK_SIZE(_union_3_conflict10, 0x10);

union _union_4_conflict8 {   /* the database's `_union_4.conflict8` */
    D3DCOLORVALUE specular;
    D3DCOLORVALUE dcvSpecular;
};
RS3D_CHECK_SIZE(_union_4_conflict8, 0x10);

union _union_5_conflict6 {   /* the database's `_union_5.conflict6` */
    D3DCOLORVALUE emissive;
    D3DCOLORVALUE dcvEmissive;
};
RS3D_CHECK_SIZE(_union_5_conflict6, 0x10);

union _union_6_conflict5 {   /* the database's `_union_6.conflict5` */
    D3DVALUE power;
    D3DVALUE dvPower;
};
RS3D_CHECK_SIZE(_union_6_conflict5, 0x4);

struct _D3DMATERIAL {
    DWORD dwSize;   /* 0x0 */
    _union_2_conflict15 field_0x4;   /* 0x4 */
    _union_3_conflict10 field_0x14;   /* 0x14 */
    _union_4_conflict8 field_0x24;   /* 0x24 */
    _union_5_conflict6 field_0x34;   /* 0x34 */
    _union_6_conflict5 field_0x44;   /* 0x44 */
    D3DTEXTUREHANDLE hTexture;   /* 0x48 */
    DWORD dwRampSize;   /* 0x4c */
};
RS3D_CHECK_SIZE(_D3DMATERIAL, 0x50);
RS3D_CHECK_OFFSET(_D3DMATERIAL, dwSize, 0x0);
RS3D_CHECK_OFFSET(_D3DMATERIAL, field_0x4, 0x4);
RS3D_CHECK_OFFSET(_D3DMATERIAL, field_0x14, 0x14);
RS3D_CHECK_OFFSET(_D3DMATERIAL, field_0x24, 0x24);
RS3D_CHECK_OFFSET(_D3DMATERIAL, field_0x34, 0x34);
RS3D_CHECK_OFFSET(_D3DMATERIAL, field_0x44, 0x44);
RS3D_CHECK_OFFSET(_D3DMATERIAL, hTexture, 0x48);
RS3D_CHECK_OFFSET(_D3DMATERIAL, dwRampSize, 0x4c);

struct _D3DMATRIX {
    D3DVALUE _11;   /* 0x0 */
    D3DVALUE _12;   /* 0x4 */
    D3DVALUE _13;   /* 0x8 */
    D3DVALUE _14;   /* 0xc */
    D3DVALUE _21;   /* 0x10 */
    D3DVALUE _22;   /* 0x14 */
    D3DVALUE _23;   /* 0x18 */
    D3DVALUE _24;   /* 0x1c */
    D3DVALUE _31;   /* 0x20 */
    D3DVALUE _32;   /* 0x24 */
    D3DVALUE _33;   /* 0x28 */
    D3DVALUE _34;   /* 0x2c */
    D3DVALUE _41;   /* 0x30 */
    D3DVALUE _42;   /* 0x34 */
    D3DVALUE _43;   /* 0x38 */
    D3DVALUE _44;   /* 0x3c */
};
RS3D_CHECK_SIZE(_D3DMATRIX, 0x40);
RS3D_CHECK_OFFSET(_D3DMATRIX, _11, 0x0);
RS3D_CHECK_OFFSET(_D3DMATRIX, _12, 0x4);
RS3D_CHECK_OFFSET(_D3DMATRIX, _13, 0x8);
RS3D_CHECK_OFFSET(_D3DMATRIX, _14, 0xc);
RS3D_CHECK_OFFSET(_D3DMATRIX, _21, 0x10);
RS3D_CHECK_OFFSET(_D3DMATRIX, _22, 0x14);
RS3D_CHECK_OFFSET(_D3DMATRIX, _23, 0x18);
RS3D_CHECK_OFFSET(_D3DMATRIX, _24, 0x1c);
RS3D_CHECK_OFFSET(_D3DMATRIX, _31, 0x20);
RS3D_CHECK_OFFSET(_D3DMATRIX, _32, 0x24);
RS3D_CHECK_OFFSET(_D3DMATRIX, _33, 0x28);
RS3D_CHECK_OFFSET(_D3DMATRIX, _34, 0x2c);
RS3D_CHECK_OFFSET(_D3DMATRIX, _41, 0x30);
RS3D_CHECK_OFFSET(_D3DMATRIX, _42, 0x34);
RS3D_CHECK_OFFSET(_D3DMATRIX, _43, 0x38);
RS3D_CHECK_OFFSET(_D3DMATRIX, _44, 0x3c);

struct _D3DPICKRECORD {
    BYTE bOpcode;   /* 0x0 */
    BYTE bPad;   /* 0x1 */
    unsigned char _gap_0x2[2];
    DWORD dwOffset;   /* 0x4 */
    D3DVALUE dvZ;   /* 0x8 */
};
RS3D_CHECK_SIZE(_D3DPICKRECORD, 0xc);
RS3D_CHECK_OFFSET(_D3DPICKRECORD, bOpcode, 0x0);
RS3D_CHECK_OFFSET(_D3DPICKRECORD, bPad, 0x1);
RS3D_CHECK_OFFSET(_D3DPICKRECORD, dwOffset, 0x4);
RS3D_CHECK_OFFSET(_D3DPICKRECORD, dvZ, 0x8);

union _union_2_conflict14 {   /* the database's `_union_2.conflict14` */
    D3DVALUE sx;
    D3DVALUE dvSX;
};
RS3D_CHECK_SIZE(_union_2_conflict14, 0x4);

union _union_3_conflict9 {   /* the database's `_union_3.conflict9` */
    D3DVALUE sy;
    D3DVALUE dvSY;
};
RS3D_CHECK_SIZE(_union_3_conflict9, 0x4);

union _union_4_conflict7 {   /* the database's `_union_4.conflict7` */
    D3DVALUE sz;
    D3DVALUE dvSZ;
};
RS3D_CHECK_SIZE(_union_4_conflict7, 0x4);

union _union_5_conflict3 {   /* the database's `_union_5.conflict3` */
    D3DVALUE rhw;
    D3DVALUE dvRHW;
};
RS3D_CHECK_SIZE(_union_5_conflict3, 0x4);

union _union_6_conflict2 {   /* the database's `_union_6.conflict2` */
    D3DCOLOR color;
    D3DCOLOR dcColor;
};
RS3D_CHECK_SIZE(_union_6_conflict2, 0x4);

union _union_7_conflict {   /* the database's `_union_7.conflict` */
    D3DCOLOR specular;
    D3DCOLOR dcSpecular;
};
RS3D_CHECK_SIZE(_union_7_conflict, 0x4);

union _union_8 {
    D3DVALUE tu;
    D3DVALUE dvTU;
};
RS3D_CHECK_SIZE(_union_8, 0x4);

union _union_9 {
    D3DVALUE tv;
    D3DVALUE dvTV;
};
RS3D_CHECK_SIZE(_union_9, 0x4);

struct _D3DTLVERTEX {
    _union_2_conflict14 field_0x0;   /* 0x0 */
    _union_3_conflict9 field_0x4;   /* 0x4 */
    _union_4_conflict7 field_0x8;   /* 0x8 */
    _union_5_conflict3 field_0xc;   /* 0xc */
    _union_6_conflict2 field_0x10;   /* 0x10 */
    _union_7_conflict field_0x14;   /* 0x14 */
    _union_8 field_0x18;   /* 0x18 */
    _union_9 field_0x1c;   /* 0x1c */
};
RS3D_CHECK_SIZE(_D3DTLVERTEX, 0x20);
RS3D_CHECK_OFFSET(_D3DTLVERTEX, field_0x0, 0x0);
RS3D_CHECK_OFFSET(_D3DTLVERTEX, field_0x4, 0x4);
RS3D_CHECK_OFFSET(_D3DTLVERTEX, field_0x8, 0x8);
RS3D_CHECK_OFFSET(_D3DTLVERTEX, field_0xc, 0xc);
RS3D_CHECK_OFFSET(_D3DTLVERTEX, field_0x10, 0x10);
RS3D_CHECK_OFFSET(_D3DTLVERTEX, field_0x14, 0x14);
RS3D_CHECK_OFFSET(_D3DTLVERTEX, field_0x18, 0x18);
RS3D_CHECK_OFFSET(_D3DTLVERTEX, field_0x1c, 0x1c);

struct _D3DTRANSFORMDATA {
    DWORD dwSize;   /* 0x0 */
    void *lpIn;   /* 0x4 */
    DWORD dwInSize;   /* 0x8 */
    void *lpOut;   /* 0xc */
    DWORD dwOutSize;   /* 0x10 */
    D3DHVERTEX *lpHOut;   /* 0x14 */
    DWORD dwClip;   /* 0x18 */
    DWORD dwClipIntersection;   /* 0x1c */
    DWORD dwClipUnion;   /* 0x20 */
    D3DRECT drExtent;   /* 0x24 */
};
RS3D_CHECK_SIZE(_D3DTRANSFORMDATA, 0x34);
RS3D_CHECK_OFFSET(_D3DTRANSFORMDATA, dwSize, 0x0);
RS3D_CHECK_OFFSET(_D3DTRANSFORMDATA, lpIn, 0x4);
RS3D_CHECK_OFFSET(_D3DTRANSFORMDATA, dwInSize, 0x8);
RS3D_CHECK_OFFSET(_D3DTRANSFORMDATA, lpOut, 0xc);
RS3D_CHECK_OFFSET(_D3DTRANSFORMDATA, dwOutSize, 0x10);
RS3D_CHECK_OFFSET(_D3DTRANSFORMDATA, lpHOut, 0x14);
RS3D_CHECK_OFFSET(_D3DTRANSFORMDATA, dwClip, 0x18);
RS3D_CHECK_OFFSET(_D3DTRANSFORMDATA, dwClipIntersection, 0x1c);
RS3D_CHECK_OFFSET(_D3DTRANSFORMDATA, dwClipUnion, 0x20);
RS3D_CHECK_OFFSET(_D3DTRANSFORMDATA, drExtent, 0x24);

struct _D3DVERTEXBUFFERDESC {
    DWORD dwSize;   /* 0x0 */
    DWORD dwCaps;   /* 0x4 */
    DWORD dwFVF;   /* 0x8 */
    DWORD dwNumVertices;   /* 0xc */
};
RS3D_CHECK_SIZE(_D3DVERTEXBUFFERDESC, 0x10);
RS3D_CHECK_OFFSET(_D3DVERTEXBUFFERDESC, dwSize, 0x0);
RS3D_CHECK_OFFSET(_D3DVERTEXBUFFERDESC, dwCaps, 0x4);
RS3D_CHECK_OFFSET(_D3DVERTEXBUFFERDESC, dwFVF, 0x8);
RS3D_CHECK_OFFSET(_D3DVERTEXBUFFERDESC, dwNumVertices, 0xc);

struct _D3DVIEWPORT {
    DWORD dwSize;   /* 0x0 */
    DWORD dwX;   /* 0x4 */
    DWORD dwY;   /* 0x8 */
    DWORD dwWidth;   /* 0xc */
    DWORD dwHeight;   /* 0x10 */
    D3DVALUE dvScaleX;   /* 0x14 */
    D3DVALUE dvScaleY;   /* 0x18 */
    D3DVALUE dvMaxX;   /* 0x1c */
    D3DVALUE dvMaxY;   /* 0x20 */
    D3DVALUE dvMinZ;   /* 0x24 */
    D3DVALUE dvMaxZ;   /* 0x28 */
};
RS3D_CHECK_SIZE(_D3DVIEWPORT, 0x2c);
RS3D_CHECK_OFFSET(_D3DVIEWPORT, dwSize, 0x0);
RS3D_CHECK_OFFSET(_D3DVIEWPORT, dwX, 0x4);
RS3D_CHECK_OFFSET(_D3DVIEWPORT, dwY, 0x8);
RS3D_CHECK_OFFSET(_D3DVIEWPORT, dwWidth, 0xc);
RS3D_CHECK_OFFSET(_D3DVIEWPORT, dwHeight, 0x10);
RS3D_CHECK_OFFSET(_D3DVIEWPORT, dvScaleX, 0x14);
RS3D_CHECK_OFFSET(_D3DVIEWPORT, dvScaleY, 0x18);
RS3D_CHECK_OFFSET(_D3DVIEWPORT, dvMaxX, 0x1c);
RS3D_CHECK_OFFSET(_D3DVIEWPORT, dvMaxY, 0x20);
RS3D_CHECK_OFFSET(_D3DVIEWPORT, dvMinZ, 0x24);
RS3D_CHECK_OFFSET(_D3DVIEWPORT, dvMaxZ, 0x28);

struct _D3DVIEWPORT2 {
    DWORD dwSize;   /* 0x0 */
    DWORD dwX;   /* 0x4 */
    DWORD dwY;   /* 0x8 */
    DWORD dwWidth;   /* 0xc */
    DWORD dwHeight;   /* 0x10 */
    D3DVALUE dvClipX;   /* 0x14 */
    D3DVALUE dvClipY;   /* 0x18 */
    D3DVALUE dvClipWidth;   /* 0x1c */
    D3DVALUE dvClipHeight;   /* 0x20 */
    D3DVALUE dvMinZ;   /* 0x24 */
    D3DVALUE dvMaxZ;   /* 0x28 */
};
RS3D_CHECK_SIZE(_D3DVIEWPORT2, 0x2c);
RS3D_CHECK_OFFSET(_D3DVIEWPORT2, dwSize, 0x0);
RS3D_CHECK_OFFSET(_D3DVIEWPORT2, dwX, 0x4);
RS3D_CHECK_OFFSET(_D3DVIEWPORT2, dwY, 0x8);
RS3D_CHECK_OFFSET(_D3DVIEWPORT2, dwWidth, 0xc);
RS3D_CHECK_OFFSET(_D3DVIEWPORT2, dwHeight, 0x10);
RS3D_CHECK_OFFSET(_D3DVIEWPORT2, dvClipX, 0x14);
RS3D_CHECK_OFFSET(_D3DVIEWPORT2, dvClipY, 0x18);
RS3D_CHECK_OFFSET(_D3DVIEWPORT2, dvClipWidth, 0x1c);
RS3D_CHECK_OFFSET(_D3DVIEWPORT2, dvClipHeight, 0x20);
RS3D_CHECK_OFFSET(_D3DVIEWPORT2, dvMinZ, 0x24);
RS3D_CHECK_OFFSET(_D3DVIEWPORT2, dvMaxZ, 0x28);

struct _DDBLTBATCH {
    LPRECT lprDest;   /* 0x0 */
    LPDIRECTDRAWSURFACE lpDDSSrc;   /* 0x4 */
    LPRECT lprSrc;   /* 0x8 */
    DWORD dwFlags;   /* 0xc */
    LPDDBLTFX lpDDBltFx;   /* 0x10 */
};
RS3D_CHECK_SIZE(_DDBLTBATCH, 0x14);
RS3D_CHECK_OFFSET(_DDBLTBATCH, lprDest, 0x0);
RS3D_CHECK_OFFSET(_DDBLTBATCH, lpDDSSrc, 0x4);
RS3D_CHECK_OFFSET(_DDBLTBATCH, lprSrc, 0x8);
RS3D_CHECK_OFFSET(_DDBLTBATCH, dwFlags, 0xc);
RS3D_CHECK_OFFSET(_DDBLTBATCH, lpDDBltFx, 0x10);

struct _DDCOLORKEY {
    DWORD dwColorSpaceLowValue;   /* 0x0 */
    DWORD dwColorSpaceHighValue;   /* 0x4 */
};
RS3D_CHECK_SIZE(_DDCOLORKEY, 0x8);
RS3D_CHECK_OFFSET(_DDCOLORKEY, dwColorSpaceLowValue, 0x0);
RS3D_CHECK_OFFSET(_DDCOLORKEY, dwColorSpaceHighValue, 0x4);

union _union_2_conflict8 {   /* the database's `_union_2.conflict8` */
    DWORD dwZDestConst;
    LPDIRECTDRAWSURFACE lpDDSZBufferDest;
};
RS3D_CHECK_SIZE(_union_2_conflict8, 0x4);

union _union_3_conflict3 {   /* the database's `_union_3.conflict3` */
    DWORD dwZSrcConst;
    LPDIRECTDRAWSURFACE lpDDSZBufferSrc;
};
RS3D_CHECK_SIZE(_union_3_conflict3, 0x4);

union _union_4_conflict2 {   /* the database's `_union_4.conflict2` */
    DWORD dwAlphaDestConst;
    LPDIRECTDRAWSURFACE lpDDSAlphaDest;
};
RS3D_CHECK_SIZE(_union_4_conflict2, 0x4);

union _union_5_conflict {   /* the database's `_union_5.conflict` */
    DWORD dwAlphaSrcConst;
    LPDIRECTDRAWSURFACE lpDDSAlphaSrc;
};
RS3D_CHECK_SIZE(_union_5_conflict, 0x4);

union _union_6_conflict1 {   /* the database's `_union_6.conflict1` */
    DWORD dwFillColor;
    DWORD dwFillDepth;
    DWORD dwFillPixel;
    LPDIRECTDRAWSURFACE lpDDSPattern;
};
RS3D_CHECK_SIZE(_union_6_conflict1, 0x4);

struct _DDBLTFX {
    DWORD dwSize;   /* 0x0 */
    DWORD dwDDFX;   /* 0x4 */
    DWORD dwROP;   /* 0x8 */
    DWORD dwDDROP;   /* 0xc */
    DWORD dwRotationAngle;   /* 0x10 */
    DWORD dwZBufferOpCode;   /* 0x14 */
    DWORD dwZBufferLow;   /* 0x18 */
    DWORD dwZBufferHigh;   /* 0x1c */
    DWORD dwZBufferBaseDest;   /* 0x20 */
    DWORD dwZDestConstBitDepth;   /* 0x24 */
    _union_2_conflict8 field_0x28;   /* 0x28 */
    DWORD dwZSrcConstBitDepth;   /* 0x2c */
    _union_3_conflict3 field_0x30;   /* 0x30 */
    DWORD dwAlphaEdgeBlendBitDepth;   /* 0x34 */
    DWORD dwAlphaEdgeBlend;   /* 0x38 */
    DWORD dwReserved;   /* 0x3c */
    DWORD dwAlphaDestConstBitDepth;   /* 0x40 */
    _union_4_conflict2 field_0x44;   /* 0x44 */
    DWORD dwAlphaSrcConstBitDepth;   /* 0x48 */
    _union_5_conflict field_0x4c;   /* 0x4c */
    _union_6_conflict1 field_0x50;   /* 0x50 */
    DDCOLORKEY ddckDestColorkey;   /* 0x54 */
    DDCOLORKEY ddckSrcColorkey;   /* 0x5c */
};
RS3D_CHECK_SIZE(_DDBLTFX, 0x64);
RS3D_CHECK_OFFSET(_DDBLTFX, dwSize, 0x0);
RS3D_CHECK_OFFSET(_DDBLTFX, dwDDFX, 0x4);
RS3D_CHECK_OFFSET(_DDBLTFX, dwROP, 0x8);
RS3D_CHECK_OFFSET(_DDBLTFX, dwDDROP, 0xc);
RS3D_CHECK_OFFSET(_DDBLTFX, dwRotationAngle, 0x10);
RS3D_CHECK_OFFSET(_DDBLTFX, dwZBufferOpCode, 0x14);
RS3D_CHECK_OFFSET(_DDBLTFX, dwZBufferLow, 0x18);
RS3D_CHECK_OFFSET(_DDBLTFX, dwZBufferHigh, 0x1c);
RS3D_CHECK_OFFSET(_DDBLTFX, dwZBufferBaseDest, 0x20);
RS3D_CHECK_OFFSET(_DDBLTFX, dwZDestConstBitDepth, 0x24);
RS3D_CHECK_OFFSET(_DDBLTFX, field_0x28, 0x28);
RS3D_CHECK_OFFSET(_DDBLTFX, dwZSrcConstBitDepth, 0x2c);
RS3D_CHECK_OFFSET(_DDBLTFX, field_0x30, 0x30);
RS3D_CHECK_OFFSET(_DDBLTFX, dwAlphaEdgeBlendBitDepth, 0x34);
RS3D_CHECK_OFFSET(_DDBLTFX, dwAlphaEdgeBlend, 0x38);
RS3D_CHECK_OFFSET(_DDBLTFX, dwReserved, 0x3c);
RS3D_CHECK_OFFSET(_DDBLTFX, dwAlphaDestConstBitDepth, 0x40);
RS3D_CHECK_OFFSET(_DDBLTFX, field_0x44, 0x44);
RS3D_CHECK_OFFSET(_DDBLTFX, dwAlphaSrcConstBitDepth, 0x48);
RS3D_CHECK_OFFSET(_DDBLTFX, field_0x4c, 0x4c);
RS3D_CHECK_OFFSET(_DDBLTFX, field_0x50, 0x50);
RS3D_CHECK_OFFSET(_DDBLTFX, ddckDestColorkey, 0x54);
RS3D_CHECK_OFFSET(_DDBLTFX, ddckSrcColorkey, 0x5c);

struct _DDSCAPS {
    DWORD dwCaps;   /* 0x0 */
};
RS3D_CHECK_SIZE(_DDSCAPS, 0x4);
RS3D_CHECK_OFFSET(_DDSCAPS, dwCaps, 0x0);

union _union_2_conflict5 {   /* the database's `_union_2.conflict5` */
    DWORD dwCaps4;
    DWORD dwVolumeDepth;
};
RS3D_CHECK_SIZE(_union_2_conflict5, 0x4);

struct _DDSCAPS2 {
    DWORD dwCaps;   /* 0x0 */
    DWORD dwCaps2;   /* 0x4 */
    DWORD dwCaps3;   /* 0x8 */
    _union_2_conflict5 field_0xc;   /* 0xc */
};
RS3D_CHECK_SIZE(_DDSCAPS2, 0x10);
RS3D_CHECK_OFFSET(_DDSCAPS2, dwCaps, 0x0);
RS3D_CHECK_OFFSET(_DDSCAPS2, dwCaps2, 0x4);
RS3D_CHECK_OFFSET(_DDSCAPS2, dwCaps3, 0x8);
RS3D_CHECK_OFFSET(_DDSCAPS2, field_0xc, 0xc);

struct _DDCAPS_DX7 {
    DWORD dwSize;   /* 0x0 */
    DWORD dwCaps;   /* 0x4 */
    DWORD dwCaps2;   /* 0x8 */
    DWORD dwCKeyCaps;   /* 0xc */
    DWORD dwFXCaps;   /* 0x10 */
    DWORD dwFXAlphaCaps;   /* 0x14 */
    DWORD dwPalCaps;   /* 0x18 */
    DWORD dwSVCaps;   /* 0x1c */
    DWORD dwAlphaBltConstBitDepths;   /* 0x20 */
    DWORD dwAlphaBltPixelBitDepths;   /* 0x24 */
    DWORD dwAlphaBltSurfaceBitDepths;   /* 0x28 */
    DWORD dwAlphaOverlayConstBitDepths;   /* 0x2c */
    DWORD dwAlphaOverlayPixelBitDepths;   /* 0x30 */
    DWORD dwAlphaOverlaySurfaceBitDepths;   /* 0x34 */
    DWORD dwZBufferBitDepths;   /* 0x38 */
    DWORD dwVidMemTotal;   /* 0x3c */
    DWORD dwVidMemFree;   /* 0x40 */
    DWORD dwMaxVisibleOverlays;   /* 0x44 */
    DWORD dwCurrVisibleOverlays;   /* 0x48 */
    DWORD dwNumFourCCCodes;   /* 0x4c */
    DWORD dwAlignBoundarySrc;   /* 0x50 */
    DWORD dwAlignSizeSrc;   /* 0x54 */
    DWORD dwAlignBoundaryDest;   /* 0x58 */
    DWORD dwAlignSizeDest;   /* 0x5c */
    DWORD dwAlignStrideAlign;   /* 0x60 */
    DWORD dwRops[8];   /* 0x64 */
    DDSCAPS ddsOldCaps;   /* 0x84 */
    DWORD dwMinOverlayStretch;   /* 0x88 */
    DWORD dwMaxOverlayStretch;   /* 0x8c */
    DWORD dwMinLiveVideoStretch;   /* 0x90 */
    DWORD dwMaxLiveVideoStretch;   /* 0x94 */
    DWORD dwMinHwCodecStretch;   /* 0x98 */
    DWORD dwMaxHwCodecStretch;   /* 0x9c */
    DWORD dwReserved1;   /* 0xa0 */
    DWORD dwReserved2;   /* 0xa4 */
    DWORD dwReserved3;   /* 0xa8 */
    DWORD dwSVBCaps;   /* 0xac */
    DWORD dwSVBCKeyCaps;   /* 0xb0 */
    DWORD dwSVBFXCaps;   /* 0xb4 */
    DWORD dwSVBRops[8];   /* 0xb8 */
    DWORD dwVSBCaps;   /* 0xd8 */
    DWORD dwVSBCKeyCaps;   /* 0xdc */
    DWORD dwVSBFXCaps;   /* 0xe0 */
    DWORD dwVSBRops[8];   /* 0xe4 */
    DWORD dwSSBCaps;   /* 0x104 */
    DWORD dwSSBCKeyCaps;   /* 0x108 */
    DWORD dwSSBFXCaps;   /* 0x10c */
    DWORD dwSSBRops[8];   /* 0x110 */
    DWORD dwMaxVideoPorts;   /* 0x130 */
    DWORD dwCurrVideoPorts;   /* 0x134 */
    DWORD dwSVBCaps2;   /* 0x138 */
    DWORD dwNLVBCaps;   /* 0x13c */
    DWORD dwNLVBCaps2;   /* 0x140 */
    DWORD dwNLVBCKeyCaps;   /* 0x144 */
    DWORD dwNLVBFXCaps;   /* 0x148 */
    DWORD dwNLVBRops[8];   /* 0x14c */
    DDSCAPS2 ddsCaps;   /* 0x16c */
};
RS3D_CHECK_SIZE(_DDCAPS_DX7, 0x17c);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwSize, 0x0);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwCaps, 0x4);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwCaps2, 0x8);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwCKeyCaps, 0xc);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwFXCaps, 0x10);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwFXAlphaCaps, 0x14);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwPalCaps, 0x18);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwSVCaps, 0x1c);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwAlphaBltConstBitDepths, 0x20);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwAlphaBltPixelBitDepths, 0x24);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwAlphaBltSurfaceBitDepths, 0x28);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwAlphaOverlayConstBitDepths, 0x2c);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwAlphaOverlayPixelBitDepths, 0x30);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwAlphaOverlaySurfaceBitDepths, 0x34);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwZBufferBitDepths, 0x38);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwVidMemTotal, 0x3c);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwVidMemFree, 0x40);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwMaxVisibleOverlays, 0x44);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwCurrVisibleOverlays, 0x48);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwNumFourCCCodes, 0x4c);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwAlignBoundarySrc, 0x50);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwAlignSizeSrc, 0x54);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwAlignBoundaryDest, 0x58);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwAlignSizeDest, 0x5c);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwAlignStrideAlign, 0x60);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwRops, 0x64);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, ddsOldCaps, 0x84);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwMinOverlayStretch, 0x88);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwMaxOverlayStretch, 0x8c);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwMinLiveVideoStretch, 0x90);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwMaxLiveVideoStretch, 0x94);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwMinHwCodecStretch, 0x98);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwMaxHwCodecStretch, 0x9c);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwReserved1, 0xa0);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwReserved2, 0xa4);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwReserved3, 0xa8);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwSVBCaps, 0xac);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwSVBCKeyCaps, 0xb0);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwSVBFXCaps, 0xb4);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwSVBRops, 0xb8);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwVSBCaps, 0xd8);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwVSBCKeyCaps, 0xdc);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwVSBFXCaps, 0xe0);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwVSBRops, 0xe4);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwSSBCaps, 0x104);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwSSBCKeyCaps, 0x108);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwSSBFXCaps, 0x10c);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwSSBRops, 0x110);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwMaxVideoPorts, 0x130);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwCurrVideoPorts, 0x134);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwSVBCaps2, 0x138);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwNLVBCaps, 0x13c);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwNLVBCaps2, 0x140);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwNLVBCKeyCaps, 0x144);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwNLVBFXCaps, 0x148);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, dwNLVBRops, 0x14c);
RS3D_CHECK_OFFSET(_DDCAPS_DX7, ddsCaps, 0x16c);

union _union_2_conflict9 {   /* the database's `_union_2.conflict9` */
    DWORD dwAlphaDestConst;
    LPDIRECTDRAWSURFACE lpDDSAlphaDest;
};
RS3D_CHECK_SIZE(_union_2_conflict9, 0x4);

union _union_3_conflict4 {   /* the database's `_union_3.conflict4` */
    DWORD dwAlphaSrcConst;
    LPDIRECTDRAWSURFACE lpDDSAlphaSrc;
};
RS3D_CHECK_SIZE(_union_3_conflict4, 0x4);

struct _DDOVERLAYFX {
    DWORD dwSize;   /* 0x0 */
    DWORD dwAlphaEdgeBlendBitDepth;   /* 0x4 */
    DWORD dwAlphaEdgeBlend;   /* 0x8 */
    DWORD dwReserved;   /* 0xc */
    DWORD dwAlphaDestConstBitDepth;   /* 0x10 */
    _union_2_conflict9 field_0x14;   /* 0x14 */
    DWORD dwAlphaSrcConstBitDepth;   /* 0x18 */
    _union_3_conflict4 field_0x1c;   /* 0x1c */
    DDCOLORKEY dckDestColorkey;   /* 0x20 */
    DDCOLORKEY dckSrcColorkey;   /* 0x28 */
    DWORD dwDDFX;   /* 0x30 */
    DWORD dwFlags;   /* 0x34 */
};
RS3D_CHECK_SIZE(_DDOVERLAYFX, 0x38);
RS3D_CHECK_OFFSET(_DDOVERLAYFX, dwSize, 0x0);
RS3D_CHECK_OFFSET(_DDOVERLAYFX, dwAlphaEdgeBlendBitDepth, 0x4);
RS3D_CHECK_OFFSET(_DDOVERLAYFX, dwAlphaEdgeBlend, 0x8);
RS3D_CHECK_OFFSET(_DDOVERLAYFX, dwReserved, 0xc);
RS3D_CHECK_OFFSET(_DDOVERLAYFX, dwAlphaDestConstBitDepth, 0x10);
RS3D_CHECK_OFFSET(_DDOVERLAYFX, field_0x14, 0x14);
RS3D_CHECK_OFFSET(_DDOVERLAYFX, dwAlphaSrcConstBitDepth, 0x18);
RS3D_CHECK_OFFSET(_DDOVERLAYFX, field_0x1c, 0x1c);
RS3D_CHECK_OFFSET(_DDOVERLAYFX, dckDestColorkey, 0x20);
RS3D_CHECK_OFFSET(_DDOVERLAYFX, dckSrcColorkey, 0x28);
RS3D_CHECK_OFFSET(_DDOVERLAYFX, dwDDFX, 0x30);
RS3D_CHECK_OFFSET(_DDOVERLAYFX, dwFlags, 0x34);

union _union_2_conflict6 {   /* the database's `_union_2.conflict6` */
    DWORD dwRGBBitCount;
    DWORD dwYUVBitCount;
    DWORD dwZBufferBitDepth;
    DWORD dwAlphaBitDepth;
    DWORD dwLuminanceBitCount;
    DWORD dwBumpBitCount;
    DWORD dwPrivateFormatBitCount;
};
RS3D_CHECK_SIZE(_union_2_conflict6, 0x4);

union _union_3_conflict {   /* the database's `_union_3.conflict` */
    DWORD dwRBitMask;
    DWORD dwYBitMask;
    DWORD dwStencilBitDepth;
    DWORD dwLuminanceBitMask;
    DWORD dwBumpDuBitMask;
    DWORD dwOperations;
};
RS3D_CHECK_SIZE(_union_3_conflict, 0x4);

struct _struct_5 {
    WORD wFlipMSTypes;   /* 0x0 */
    WORD wBltMSTypes;   /* 0x2 */
};
RS3D_CHECK_SIZE(_struct_5, 0x4);
RS3D_CHECK_OFFSET(_struct_5, wFlipMSTypes, 0x0);
RS3D_CHECK_OFFSET(_struct_5, wBltMSTypes, 0x2);

union _union_4_conflict {   /* the database's `_union_4.conflict` */
    DWORD dwGBitMask;
    DWORD dwUBitMask;
    DWORD dwZBitMask;
    DWORD dwBumpDvBitMask;
    _struct_5 MultiSampleCaps;
};
RS3D_CHECK_SIZE(_union_4_conflict, 0x4);

union _union_6 {
    DWORD dwBBitMask;
    DWORD dwVBitMask;
    DWORD dwStencilBitMask;
    DWORD dwBumpLuminanceBitMask;
};
RS3D_CHECK_SIZE(_union_6, 0x4);

union _union_7 {
    DWORD dwRGBAlphaBitMask;
    DWORD dwYUVAlphaBitMask;
    DWORD dwLuminanceAlphaBitMask;
    DWORD dwRGBZBitMask;
    DWORD dwYUVZBitMask;
};
RS3D_CHECK_SIZE(_union_7, 0x4);

struct _DDPIXELFORMAT {
    DWORD dwSize;   /* 0x0 */
    DWORD dwFlags;   /* 0x4 */
    DWORD dwFourCC;   /* 0x8 */
    _union_2_conflict6 field_0xc;   /* 0xc */
    _union_3_conflict field_0x10;   /* 0x10 */
    _union_4_conflict field_0x14;   /* 0x14 */
    _union_6 field_0x18;   /* 0x18 */
    _union_7 field_0x1c;   /* 0x1c */
};
RS3D_CHECK_SIZE(_DDPIXELFORMAT, 0x20);
RS3D_CHECK_OFFSET(_DDPIXELFORMAT, dwSize, 0x0);
RS3D_CHECK_OFFSET(_DDPIXELFORMAT, dwFlags, 0x4);
RS3D_CHECK_OFFSET(_DDPIXELFORMAT, dwFourCC, 0x8);
RS3D_CHECK_OFFSET(_DDPIXELFORMAT, field_0xc, 0xc);
RS3D_CHECK_OFFSET(_DDPIXELFORMAT, field_0x10, 0x10);
RS3D_CHECK_OFFSET(_DDPIXELFORMAT, field_0x14, 0x14);
RS3D_CHECK_OFFSET(_DDPIXELFORMAT, field_0x18, 0x18);
RS3D_CHECK_OFFSET(_DDPIXELFORMAT, field_0x1c, 0x1c);

union _union_2_conflict7 {   /* the database's `_union_2.conflict7` */
    LONG lPitch;
    DWORD dwLinearSize;
};
RS3D_CHECK_SIZE(_union_2_conflict7, 0x4);

union _union_3_conflict1 {   /* the database's `_union_3.conflict1` */
    DWORD dwMipMapCount;
    DWORD dwZBufferBitDepth;
    DWORD dwRefreshRate;
};
RS3D_CHECK_SIZE(_union_3_conflict1, 0x4);

struct _DDSURFACEDESC {
    DWORD dwSize;   /* 0x0 */
    DWORD dwFlags;   /* 0x4 */
    DWORD dwHeight;   /* 0x8 */
    DWORD dwWidth;   /* 0xc */
    _union_2_conflict7 field_0x10;   /* 0x10 */
    DWORD dwBackBufferCount;   /* 0x14 */
    _union_3_conflict1 field_0x18;   /* 0x18 */
    DWORD dwAlphaBitDepth;   /* 0x1c */
    DWORD dwReserved;   /* 0x20 */
    LPVOID lpSurface;   /* 0x24 */
    DDCOLORKEY ddckCKDestOverlay;   /* 0x28 */
    DDCOLORKEY ddckCKDestBlt;   /* 0x30 */
    DDCOLORKEY ddckCKSrcOverlay;   /* 0x38 */
    DDCOLORKEY ddckCKSrcBlt;   /* 0x40 */
    DDPIXELFORMAT ddpfPixelFormat;   /* 0x48 */
    DDSCAPS ddsCaps;   /* 0x68 */
};
RS3D_CHECK_SIZE(_DDSURFACEDESC, 0x6c);
RS3D_CHECK_OFFSET(_DDSURFACEDESC, dwSize, 0x0);
RS3D_CHECK_OFFSET(_DDSURFACEDESC, dwFlags, 0x4);
RS3D_CHECK_OFFSET(_DDSURFACEDESC, dwHeight, 0x8);
RS3D_CHECK_OFFSET(_DDSURFACEDESC, dwWidth, 0xc);
RS3D_CHECK_OFFSET(_DDSURFACEDESC, field_0x10, 0x10);
RS3D_CHECK_OFFSET(_DDSURFACEDESC, dwBackBufferCount, 0x14);
RS3D_CHECK_OFFSET(_DDSURFACEDESC, field_0x18, 0x18);
RS3D_CHECK_OFFSET(_DDSURFACEDESC, dwAlphaBitDepth, 0x1c);
RS3D_CHECK_OFFSET(_DDSURFACEDESC, dwReserved, 0x20);
RS3D_CHECK_OFFSET(_DDSURFACEDESC, lpSurface, 0x24);
RS3D_CHECK_OFFSET(_DDSURFACEDESC, ddckCKDestOverlay, 0x28);
RS3D_CHECK_OFFSET(_DDSURFACEDESC, ddckCKDestBlt, 0x30);
RS3D_CHECK_OFFSET(_DDSURFACEDESC, ddckCKSrcOverlay, 0x38);
RS3D_CHECK_OFFSET(_DDSURFACEDESC, ddckCKSrcBlt, 0x40);
RS3D_CHECK_OFFSET(_DDSURFACEDESC, ddpfPixelFormat, 0x48);
RS3D_CHECK_OFFSET(_DDSURFACEDESC, ddsCaps, 0x68);

union _union_3_conflict2 {   /* the database's `_union_3.conflict2` */
    DWORD dwBackBufferCount;
    DWORD dwDepth;
};
RS3D_CHECK_SIZE(_union_3_conflict2, 0x4);

union _union_4_conflict1 {   /* the database's `_union_4.conflict1` */
    DWORD dwMipMapCount;
    DWORD dwRefreshRate;
    DWORD dwSrcVBHandle;
};
RS3D_CHECK_SIZE(_union_4_conflict1, 0x4);

union _union_5 {
    DDCOLORKEY ddckCKDestOverlay;
    DWORD dwEmptyFaceColor;
};
RS3D_CHECK_SIZE(_union_5, 0x8);

union _union_6_conflict {   /* the database's `_union_6.conflict` */
    DDPIXELFORMAT ddpfPixelFormat;
    DWORD dwFVF;
};
RS3D_CHECK_SIZE(_union_6_conflict, 0x20);

struct _DDSURFACEDESC2 {
    DWORD dwSize;   /* 0x0 */
    DWORD dwFlags;   /* 0x4 */
    DWORD dwHeight;   /* 0x8 */
    DWORD dwWidth;   /* 0xc */
    _union_2_conflict7 field_0x10;   /* 0x10 */
    _union_3_conflict2 field_0x14;   /* 0x14 */
    _union_4_conflict1 field_0x18;   /* 0x18 */
    DWORD dwAlphaBitDepth;   /* 0x1c */
    DWORD dwReserved;   /* 0x20 */
    LPVOID lpSurface;   /* 0x24 */
    _union_5 field_0x28;   /* 0x28 */
    DDCOLORKEY ddckCKDestBlt;   /* 0x30 */
    DDCOLORKEY ddckCKSrcOverlay;   /* 0x38 */
    DDCOLORKEY ddckCKSrcBlt;   /* 0x40 */
    _union_6_conflict field_0x48;   /* 0x48 */
    DDSCAPS2 ddsCaps;   /* 0x68 */
    DWORD dwTextureStage;   /* 0x78 */
};
RS3D_CHECK_SIZE(_DDSURFACEDESC2, 0x7c);
RS3D_CHECK_OFFSET(_DDSURFACEDESC2, dwSize, 0x0);
RS3D_CHECK_OFFSET(_DDSURFACEDESC2, dwFlags, 0x4);
RS3D_CHECK_OFFSET(_DDSURFACEDESC2, dwHeight, 0x8);
RS3D_CHECK_OFFSET(_DDSURFACEDESC2, dwWidth, 0xc);
RS3D_CHECK_OFFSET(_DDSURFACEDESC2, field_0x10, 0x10);
RS3D_CHECK_OFFSET(_DDSURFACEDESC2, field_0x14, 0x14);
RS3D_CHECK_OFFSET(_DDSURFACEDESC2, field_0x18, 0x18);
RS3D_CHECK_OFFSET(_DDSURFACEDESC2, dwAlphaBitDepth, 0x1c);
RS3D_CHECK_OFFSET(_DDSURFACEDESC2, dwReserved, 0x20);
RS3D_CHECK_OFFSET(_DDSURFACEDESC2, lpSurface, 0x24);
RS3D_CHECK_OFFSET(_DDSURFACEDESC2, field_0x28, 0x28);
RS3D_CHECK_OFFSET(_DDSURFACEDESC2, ddckCKDestBlt, 0x30);
RS3D_CHECK_OFFSET(_DDSURFACEDESC2, ddckCKSrcOverlay, 0x38);
RS3D_CHECK_OFFSET(_DDSURFACEDESC2, ddckCKSrcBlt, 0x40);
RS3D_CHECK_OFFSET(_DDSURFACEDESC2, field_0x48, 0x48);
RS3D_CHECK_OFFSET(_DDSURFACEDESC2, ddsCaps, 0x68);
RS3D_CHECK_OFFSET(_DDSURFACEDESC2, dwTextureStage, 0x78);

struct _DIDATAFORMAT {
    DWORD dwSize;   /* 0x0 */
    DWORD dwObjSize;   /* 0x4 */
    DWORD dwFlags;   /* 0x8 */
    DWORD dwDataSize;   /* 0xc */
    DWORD dwNumObjs;   /* 0x10 */
    LPDIOBJECTDATAFORMAT rgodf;   /* 0x14 */
};
RS3D_CHECK_SIZE(_DIDATAFORMAT, 0x18);
RS3D_CHECK_OFFSET(_DIDATAFORMAT, dwSize, 0x0);
RS3D_CHECK_OFFSET(_DIDATAFORMAT, dwObjSize, 0x4);
RS3D_CHECK_OFFSET(_DIDATAFORMAT, dwFlags, 0x8);
RS3D_CHECK_OFFSET(_DIDATAFORMAT, dwDataSize, 0xc);
RS3D_CHECK_OFFSET(_DIDATAFORMAT, dwNumObjs, 0x10);
RS3D_CHECK_OFFSET(_DIDATAFORMAT, rgodf, 0x14);

struct _DIOBJECTDATAFORMAT {
    GUID *pguid;   /* 0x0 */
    DWORD dwOfs;   /* 0x4 */
    DWORD dwType;   /* 0x8 */
    DWORD dwFlags;   /* 0xc */
};
RS3D_CHECK_SIZE(_DIOBJECTDATAFORMAT, 0x10);
RS3D_CHECK_OFFSET(_DIOBJECTDATAFORMAT, pguid, 0x0);
RS3D_CHECK_OFFSET(_DIOBJECTDATAFORMAT, dwOfs, 0x4);
RS3D_CHECK_OFFSET(_DIOBJECTDATAFORMAT, dwType, 0x8);
RS3D_CHECK_OFFSET(_DIOBJECTDATAFORMAT, dwFlags, 0xc);

struct _FILETIME {
    DWORD dwLowDateTime;   /* 0x0 */
    DWORD dwHighDateTime;   /* 0x4 */
};
RS3D_CHECK_SIZE(_FILETIME, 0x8);
RS3D_CHECK_OFFSET(_FILETIME, dwLowDateTime, 0x0);
RS3D_CHECK_OFFSET(_FILETIME, dwHighDateTime, 0x4);

struct _GrState_s {
    char pad[312];   /* 0x0 */
};
RS3D_CHECK_SIZE(_GrState_s, 0x138);
RS3D_CHECK_OFFSET(_GrState_s, pad, 0x0);

struct _JMP_BUF {
    uint saved_ebp;   /* 0x0 */
    uint saved_ebx;   /* 0x4 */
    uint saved_edi;   /* 0x8 */
    uint saved_esi;   /* 0xc */
    uint saved_esp;   /* 0x10 */
    void *saved_return;   /* 0x14 */
    void *saved_xregistration;   /* 0x18 */
    int saved_trylevel;   /* 0x1c */
    uint version_cookie;   /* 0x20 */
    void *unwind_func;   /* 0x24 */
    uint unwind_data[6];   /* 0x28 */
};
RS3D_CHECK_SIZE(_JMP_BUF, 0x40);
RS3D_CHECK_OFFSET(_JMP_BUF, saved_ebp, 0x0);
RS3D_CHECK_OFFSET(_JMP_BUF, saved_ebx, 0x4);
RS3D_CHECK_OFFSET(_JMP_BUF, saved_edi, 0x8);
RS3D_CHECK_OFFSET(_JMP_BUF, saved_esi, 0xc);
RS3D_CHECK_OFFSET(_JMP_BUF, saved_esp, 0x10);
RS3D_CHECK_OFFSET(_JMP_BUF, saved_return, 0x14);
RS3D_CHECK_OFFSET(_JMP_BUF, saved_xregistration, 0x18);
RS3D_CHECK_OFFSET(_JMP_BUF, saved_trylevel, 0x1c);
RS3D_CHECK_OFFSET(_JMP_BUF, version_cookie, 0x20);
RS3D_CHECK_OFFSET(_JMP_BUF, unwind_func, 0x24);
RS3D_CHECK_OFFSET(_JMP_BUF, unwind_data, 0x28);

struct _struct_19 {
    DWORD LowPart;   /* 0x0 */
    LONG HighPart;   /* 0x4 */
};
RS3D_CHECK_SIZE(_struct_19, 0x8);
RS3D_CHECK_OFFSET(_struct_19, LowPart, 0x0);
RS3D_CHECK_OFFSET(_struct_19, HighPart, 0x4);

struct _struct_20 {
    DWORD LowPart;   /* 0x0 */
    LONG HighPart;   /* 0x4 */
};
RS3D_CHECK_SIZE(_struct_20, 0x8);
RS3D_CHECK_OFFSET(_struct_20, LowPart, 0x0);
RS3D_CHECK_OFFSET(_struct_20, HighPart, 0x4);

union _LARGE_INTEGER {
    _struct_19 s;
    _struct_20 u;
    LONGLONG QuadPart;
};
RS3D_CHECK_SIZE(_LARGE_INTEGER, 0x8);

struct _LIST_ENTRY {
    _LIST_ENTRY *Flink;   /* 0x0 */
    _LIST_ENTRY *Blink;   /* 0x4 */
};
RS3D_CHECK_SIZE(_LIST_ENTRY, 0x8);
RS3D_CHECK_OFFSET(_LIST_ENTRY, Flink, 0x0);
RS3D_CHECK_OFFSET(_LIST_ENTRY, Blink, 0x4);

struct _MEMORYSTATUS {
    DWORD dwLength;   /* 0x0 */
    DWORD dwMemoryLoad;   /* 0x4 */
    SIZE_T dwTotalPhys;   /* 0x8 */
    SIZE_T dwAvailPhys;   /* 0xc */
    SIZE_T dwTotalPageFile;   /* 0x10 */
    SIZE_T dwAvailPageFile;   /* 0x14 */
    SIZE_T dwTotalVirtual;   /* 0x18 */
    SIZE_T dwAvailVirtual;   /* 0x1c */
};
RS3D_CHECK_SIZE(_MEMORYSTATUS, 0x20);
RS3D_CHECK_OFFSET(_MEMORYSTATUS, dwLength, 0x0);
RS3D_CHECK_OFFSET(_MEMORYSTATUS, dwMemoryLoad, 0x4);
RS3D_CHECK_OFFSET(_MEMORYSTATUS, dwTotalPhys, 0x8);
RS3D_CHECK_OFFSET(_MEMORYSTATUS, dwAvailPhys, 0xc);
RS3D_CHECK_OFFSET(_MEMORYSTATUS, dwTotalPageFile, 0x10);
RS3D_CHECK_OFFSET(_MEMORYSTATUS, dwAvailPageFile, 0x14);
RS3D_CHECK_OFFSET(_MEMORYSTATUS, dwTotalVirtual, 0x18);
RS3D_CHECK_OFFSET(_MEMORYSTATUS, dwAvailVirtual, 0x1c);

struct _OSVERSIONINFOA {
    DWORD dwOSVersionInfoSize;   /* 0x0 */
    DWORD dwMajorVersion;   /* 0x4 */
    DWORD dwMinorVersion;   /* 0x8 */
    DWORD dwBuildNumber;   /* 0xc */
    DWORD dwPlatformId;   /* 0x10 */
    CHAR szCSDVersion[128];   /* 0x14 */
};
RS3D_CHECK_SIZE(_OSVERSIONINFOA, 0x94);
RS3D_CHECK_OFFSET(_OSVERSIONINFOA, dwOSVersionInfoSize, 0x0);
RS3D_CHECK_OFFSET(_OSVERSIONINFOA, dwMajorVersion, 0x4);
RS3D_CHECK_OFFSET(_OSVERSIONINFOA, dwMinorVersion, 0x8);
RS3D_CHECK_OFFSET(_OSVERSIONINFOA, dwBuildNumber, 0xc);
RS3D_CHECK_OFFSET(_OSVERSIONINFOA, dwPlatformId, 0x10);
RS3D_CHECK_OFFSET(_OSVERSIONINFOA, szCSDVersion, 0x14);

struct _struct_519 {
    DWORD Offset;   /* 0x0 */
    DWORD OffsetHigh;   /* 0x4 */
};
RS3D_CHECK_SIZE(_struct_519, 0x8);
RS3D_CHECK_OFFSET(_struct_519, Offset, 0x0);
RS3D_CHECK_OFFSET(_struct_519, OffsetHigh, 0x4);

union _union_518 {
    _struct_519 s;
    PVOID Pointer;
};
RS3D_CHECK_SIZE(_union_518, 0x8);

struct _OVERLAPPED {
    ULONG_PTR Internal;   /* 0x0 */
    ULONG_PTR InternalHigh;   /* 0x4 */
    _union_518 u;   /* 0x8 */
    HANDLE hEvent;   /* 0x10 */
};
RS3D_CHECK_SIZE(_OVERLAPPED, 0x14);
RS3D_CHECK_OFFSET(_OVERLAPPED, Internal, 0x0);
RS3D_CHECK_OFFSET(_OVERLAPPED, InternalHigh, 0x4);
RS3D_CHECK_OFFSET(_OVERLAPPED, u, 0x8);
RS3D_CHECK_OFFSET(_OVERLAPPED, hEvent, 0x10);

struct tagRECT {
    LONG left;   /* 0x0 */
    LONG top;   /* 0x4 */
    LONG right;   /* 0x8 */
    LONG bottom;   /* 0xc */
};
RS3D_CHECK_SIZE(tagRECT, 0x10);
RS3D_CHECK_OFFSET(tagRECT, left, 0x0);
RS3D_CHECK_OFFSET(tagRECT, top, 0x4);
RS3D_CHECK_OFFSET(tagRECT, right, 0x8);
RS3D_CHECK_OFFSET(tagRECT, bottom, 0xc);

struct _RGNDATAHEADER {
    DWORD dwSize;   /* 0x0 */
    DWORD iType;   /* 0x4 */
    DWORD nCount;   /* 0x8 */
    DWORD nRgnSize;   /* 0xc */
    RECT rcBound;   /* 0x10 */
};
RS3D_CHECK_SIZE(_RGNDATAHEADER, 0x20);
RS3D_CHECK_OFFSET(_RGNDATAHEADER, dwSize, 0x0);
RS3D_CHECK_OFFSET(_RGNDATAHEADER, iType, 0x4);
RS3D_CHECK_OFFSET(_RGNDATAHEADER, nCount, 0x8);
RS3D_CHECK_OFFSET(_RGNDATAHEADER, nRgnSize, 0xc);
RS3D_CHECK_OFFSET(_RGNDATAHEADER, rcBound, 0x10);

struct _RGNDATA {
    RGNDATAHEADER rdh;   /* 0x0 */
    char Buffer[1];   /* 0x20 */
    unsigned char _gap_0x21[3];
};
RS3D_CHECK_SIZE(_RGNDATA, 0x24);
RS3D_CHECK_OFFSET(_RGNDATA, rdh, 0x0);
RS3D_CHECK_OFFSET(_RGNDATA, Buffer, 0x20);

struct _RTL_CRITICAL_SECTION {
    PRTL_CRITICAL_SECTION_DEBUG DebugInfo;   /* 0x0 */
    LONG LockCount;   /* 0x4 */
    LONG RecursionCount;   /* 0x8 */
    HANDLE OwningThread;   /* 0xc */
    HANDLE LockSemaphore;   /* 0x10 */
    DWORD Reserved;   /* 0x14 */
};
RS3D_CHECK_SIZE(_RTL_CRITICAL_SECTION, 0x18);
RS3D_CHECK_OFFSET(_RTL_CRITICAL_SECTION, DebugInfo, 0x0);
RS3D_CHECK_OFFSET(_RTL_CRITICAL_SECTION, LockCount, 0x4);
RS3D_CHECK_OFFSET(_RTL_CRITICAL_SECTION, RecursionCount, 0x8);
RS3D_CHECK_OFFSET(_RTL_CRITICAL_SECTION, OwningThread, 0xc);
RS3D_CHECK_OFFSET(_RTL_CRITICAL_SECTION, LockSemaphore, 0x10);
RS3D_CHECK_OFFSET(_RTL_CRITICAL_SECTION, Reserved, 0x14);

struct _RTL_CRITICAL_SECTION_DEBUG {
    WORD Type;   /* 0x0 */
    WORD CreatorBackTraceIndex;   /* 0x2 */
    _winnt_h__RTL_CRITICAL_SECTION *CriticalSection;   /* 0x4 */
    LIST_ENTRY ProcessLocksList;   /* 0x8 */
    DWORD EntryCount;   /* 0x10 */
    DWORD ContentionCount;   /* 0x14 */
    DWORD Flags;   /* 0x18 */
    WORD CreatorBackTraceIndexHigh;   /* 0x1c */
    WORD SpareWORD;   /* 0x1e */
};
RS3D_CHECK_SIZE(_RTL_CRITICAL_SECTION_DEBUG, 0x20);
RS3D_CHECK_OFFSET(_RTL_CRITICAL_SECTION_DEBUG, Type, 0x0);
RS3D_CHECK_OFFSET(_RTL_CRITICAL_SECTION_DEBUG, CreatorBackTraceIndex, 0x2);
RS3D_CHECK_OFFSET(_RTL_CRITICAL_SECTION_DEBUG, CriticalSection, 0x4);
RS3D_CHECK_OFFSET(_RTL_CRITICAL_SECTION_DEBUG, ProcessLocksList, 0x8);
RS3D_CHECK_OFFSET(_RTL_CRITICAL_SECTION_DEBUG, EntryCount, 0x10);
RS3D_CHECK_OFFSET(_RTL_CRITICAL_SECTION_DEBUG, ContentionCount, 0x14);
RS3D_CHECK_OFFSET(_RTL_CRITICAL_SECTION_DEBUG, Flags, 0x18);
RS3D_CHECK_OFFSET(_RTL_CRITICAL_SECTION_DEBUG, CreatorBackTraceIndexHigh, 0x1c);
RS3D_CHECK_OFFSET(_RTL_CRITICAL_SECTION_DEBUG, SpareWORD, 0x1e);

struct _SECURITY_ATTRIBUTES {
    DWORD nLength;   /* 0x0 */
    LPVOID lpSecurityDescriptor;   /* 0x4 */
    BOOL bInheritHandle;   /* 0x8 */
};
RS3D_CHECK_SIZE(_SECURITY_ATTRIBUTES, 0xc);
RS3D_CHECK_OFFSET(_SECURITY_ATTRIBUTES, nLength, 0x0);
RS3D_CHECK_OFFSET(_SECURITY_ATTRIBUTES, lpSecurityDescriptor, 0x4);
RS3D_CHECK_OFFSET(_SECURITY_ATTRIBUTES, bInheritHandle, 0x8);

struct _SYSTEMTIME {
    WORD wYear;   /* 0x0 */
    WORD wMonth;   /* 0x2 */
    WORD wDayOfWeek;   /* 0x4 */
    WORD wDay;   /* 0x6 */
    WORD wHour;   /* 0x8 */
    WORD wMinute;   /* 0xa */
    WORD wSecond;   /* 0xc */
    WORD wMilliseconds;   /* 0xe */
};
RS3D_CHECK_SIZE(_SYSTEMTIME, 0x10);
RS3D_CHECK_OFFSET(_SYSTEMTIME, wYear, 0x0);
RS3D_CHECK_OFFSET(_SYSTEMTIME, wMonth, 0x2);
RS3D_CHECK_OFFSET(_SYSTEMTIME, wDayOfWeek, 0x4);
RS3D_CHECK_OFFSET(_SYSTEMTIME, wDay, 0x6);
RS3D_CHECK_OFFSET(_SYSTEMTIME, wHour, 0x8);
RS3D_CHECK_OFFSET(_SYSTEMTIME, wMinute, 0xa);
RS3D_CHECK_OFFSET(_SYSTEMTIME, wSecond, 0xc);
RS3D_CHECK_OFFSET(_SYSTEMTIME, wMilliseconds, 0xe);

struct _struct_531 {
    WORD wProcessorArchitecture;   /* 0x0 */
    WORD wReserved;   /* 0x2 */
};
RS3D_CHECK_SIZE(_struct_531, 0x4);
RS3D_CHECK_OFFSET(_struct_531, wProcessorArchitecture, 0x0);
RS3D_CHECK_OFFSET(_struct_531, wReserved, 0x2);

union _union_530 {
    DWORD dwOemId;
    _struct_531 s;
};
RS3D_CHECK_SIZE(_union_530, 0x4);

struct _SYSTEM_INFO {
    _union_530 u;   /* 0x0 */
    DWORD dwPageSize;   /* 0x4 */
    LPVOID lpMinimumApplicationAddress;   /* 0x8 */
    LPVOID lpMaximumApplicationAddress;   /* 0xc */
    DWORD_PTR dwActiveProcessorMask;   /* 0x10 */
    DWORD dwNumberOfProcessors;   /* 0x14 */
    DWORD dwProcessorType;   /* 0x18 */
    DWORD dwAllocationGranularity;   /* 0x1c */
    WORD wProcessorLevel;   /* 0x20 */
    WORD wProcessorRevision;   /* 0x22 */
};
RS3D_CHECK_SIZE(_SYSTEM_INFO, 0x24);
RS3D_CHECK_OFFSET(_SYSTEM_INFO, u, 0x0);
RS3D_CHECK_OFFSET(_SYSTEM_INFO, dwPageSize, 0x4);
RS3D_CHECK_OFFSET(_SYSTEM_INFO, lpMinimumApplicationAddress, 0x8);
RS3D_CHECK_OFFSET(_SYSTEM_INFO, lpMaximumApplicationAddress, 0xc);
RS3D_CHECK_OFFSET(_SYSTEM_INFO, dwActiveProcessorMask, 0x10);
RS3D_CHECK_OFFSET(_SYSTEM_INFO, dwNumberOfProcessors, 0x14);
RS3D_CHECK_OFFSET(_SYSTEM_INFO, dwProcessorType, 0x18);
RS3D_CHECK_OFFSET(_SYSTEM_INFO, dwAllocationGranularity, 0x1c);
RS3D_CHECK_OFFSET(_SYSTEM_INFO, wProcessorLevel, 0x20);
RS3D_CHECK_OFFSET(_SYSTEM_INFO, wProcessorRevision, 0x22);

typedef char _TSCHAR__ACCESS;

struct _WIN32_FIND_DATAA {
    DWORD dwFileAttributes;   /* 0x0 */
    FILETIME ftCreationTime;   /* 0x4 */
    FILETIME ftLastAccessTime;   /* 0xc */
    FILETIME ftLastWriteTime;   /* 0x14 */
    DWORD nFileSizeHigh;   /* 0x1c */
    DWORD nFileSizeLow;   /* 0x20 */
    DWORD dwReserved0;   /* 0x24 */
    DWORD dwReserved1;   /* 0x28 */
    CHAR cFileName[260];   /* 0x2c */
    CHAR cAlternateFileName[14];   /* 0x130 */
    unsigned char _gap_0x13e[2];
};
RS3D_CHECK_SIZE(_WIN32_FIND_DATAA, 0x140);
RS3D_CHECK_OFFSET(_WIN32_FIND_DATAA, dwFileAttributes, 0x0);
RS3D_CHECK_OFFSET(_WIN32_FIND_DATAA, ftCreationTime, 0x4);
RS3D_CHECK_OFFSET(_WIN32_FIND_DATAA, ftLastAccessTime, 0xc);
RS3D_CHECK_OFFSET(_WIN32_FIND_DATAA, ftLastWriteTime, 0x14);
RS3D_CHECK_OFFSET(_WIN32_FIND_DATAA, nFileSizeHigh, 0x1c);
RS3D_CHECK_OFFSET(_WIN32_FIND_DATAA, nFileSizeLow, 0x20);
RS3D_CHECK_OFFSET(_WIN32_FIND_DATAA, dwReserved0, 0x24);
RS3D_CHECK_OFFSET(_WIN32_FIND_DATAA, dwReserved1, 0x28);
RS3D_CHECK_OFFSET(_WIN32_FIND_DATAA, cFileName, 0x2c);
RS3D_CHECK_OFFSET(_WIN32_FIND_DATAA, cAlternateFileName, 0x130);

typedef jpeg_common_struct *j_common_ptr;

typedef void __cdecl _func_1(j_common_ptr cinfo);

typedef jpeg_decompress_struct *j_decompress_ptr;

typedef void __cdecl _func_1_conflict1(j_decompress_ptr cinfo);   /* the database's `_func_1.conflict1` */

typedef uint size_t;

typedef void * __cdecl _func_1_conflict2(j_common_ptr cinfo, int pool_id, size_t sizeofobject);   /* the database's `_func_1.conflict2` */

typedef int __cdecl _func_1_conflict5(j_decompress_ptr cinfo);   /* the database's `_func_1.conflict5` */

typedef void __cdecl _func_1_conflict6(j_decompress_ptr cinfo, J_BUF_MODE pass_mode);   /* the database's `_func_1.conflict6` */

typedef void __cdecl _func_1_conflict7(j_decompress_ptr cinfo, boolean is_pre_scan);   /* the database's `_func_1.conflict7` */

typedef backing_store_struct *backing_store_ptr;

typedef void __cdecl _func_1_conflict8(j_common_ptr cinfo, backing_store_ptr info, void *buffer_address, long file_offset, long byte_count);   /* the database's `_func_1.conflict8` */

typedef void __cdecl _func_10(j_common_ptr cinfo, int pool_id);

typedef void __cdecl _func_11(j_common_ptr cinfo);

typedef void __cdecl _func_2(j_common_ptr cinfo, int msg_level);

typedef boolean __cdecl _func_2_conflict1(j_decompress_ptr cinfo);   /* the database's `_func_2.conflict1` */

typedef void __cdecl _func_2_conflict11(j_decompress_ptr cinfo);   /* the database's `_func_2.conflict11` */

typedef void __cdecl _func_2_conflict12(j_decompress_ptr cinfo, JSAMPARRAY output_buf, JDIMENSION *out_row_ctr, JDIMENSION out_rows_avail);   /* the database's `_func_2.conflict12` */

typedef int __cdecl _func_2_conflict13(j_decompress_ptr cinfo);   /* the database's `_func_2.conflict13` */

typedef void __cdecl _func_2_conflict14(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION *in_row_group_ctr, JDIMENSION in_row_groups_avail, JSAMPARRAY output_buf, JDIMENSION *out_row_ctr, JDIMENSION out_rows_avail);   /* the database's `_func_2.conflict14` */

typedef boolean __cdecl _func_2_conflict15(j_decompress_ptr cinfo, JBLOCKROW *MCU_data);   /* the database's `_func_2.conflict15` */

typedef void __cdecl _func_2_conflict16(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION input_row, JSAMPARRAY output_buf, int num_rows);   /* the database's `_func_2.conflict16` */

typedef void __cdecl _func_2_conflict17(j_decompress_ptr cinfo, JSAMPARRAY input_buf, JSAMPARRAY output_buf, int num_rows);   /* the database's `_func_2.conflict17` */

typedef void __cdecl _func_2_conflict18(j_common_ptr cinfo, backing_store_ptr info, void *buffer_address, long file_offset, long byte_count);   /* the database's `_func_2.conflict18` */

typedef void * __cdecl _func_2_conflict2(j_common_ptr cinfo, int pool_id, size_t sizeofobject);   /* the database's `_func_2.conflict2` */

typedef void __cdecl _func_3(j_common_ptr cinfo);

typedef void __cdecl _func_3_conflict1(j_decompress_ptr cinfo, long num_bytes);   /* the database's `_func_3.conflict1` */

typedef JSAMPARRAY __cdecl _func_3_conflict2(j_common_ptr cinfo, int pool_id, JDIMENSION samplesperrow, JDIMENSION numrows);   /* the database's `_func_3.conflict2` */

typedef void __cdecl _func_3_conflict3(j_decompress_ptr cinfo);   /* the database's `_func_3.conflict3` */

typedef void __cdecl _func_3_conflict4(j_common_ptr cinfo, backing_store_ptr info);   /* the database's `_func_3.conflict4` */

typedef void __cdecl _func_4(j_common_ptr cinfo, char *buffer);

typedef boolean __cdecl _func_4_conflict(j_decompress_ptr cinfo, int desired);   /* the database's `_func_4.conflict` */

typedef JBLOCKARRAY __cdecl _func_4_conflict1(j_common_ptr cinfo, int pool_id, JDIMENSION blocksperrow, JDIMENSION numrows);   /* the database's `_func_4.conflict1` */

typedef void __cdecl _func_4_conflict3(j_decompress_ptr cinfo);   /* the database's `_func_4.conflict3` */

typedef int __cdecl _func_4_conflict4(j_decompress_ptr cinfo, JSAMPIMAGE output_buf);   /* the database's `_func_4.conflict4` */

typedef void __cdecl _func_5(j_common_ptr cinfo);

typedef void __cdecl _func_5_conflict(j_decompress_ptr cinfo);   /* the database's `_func_5.conflict` */

typedef jvirt_sarray_control *jvirt_sarray_ptr;

typedef jvirt_sarray_ptr __cdecl _func_5_conflict1(j_common_ptr cinfo, int pool_id, boolean pre_zero, JDIMENSION samplesperrow, JDIMENSION numrows, JDIMENSION maxaccess);   /* the database's `_func_5.conflict1` */

typedef jvirt_barray_control *jvirt_barray_ptr;

typedef jvirt_barray_ptr __cdecl _func_6(j_common_ptr cinfo, int pool_id, boolean pre_zero, JDIMENSION blocksperrow, JDIMENSION numrows, JDIMENSION maxaccess);

typedef void __cdecl _func_7(j_common_ptr cinfo);

typedef JSAMPARRAY __cdecl _func_8(j_common_ptr cinfo, jvirt_sarray_ptr ptr, JDIMENSION start_row, JDIMENSION num_rows, boolean writable);

typedef JBLOCKARRAY __cdecl _func_9(j_common_ptr cinfo, jvirt_barray_ptr ptr, JDIMENSION start_row, JDIMENSION num_rows, boolean writable);

struct _iobuf {
    char *_ptr;   /* 0x0 */
    int _cnt;   /* 0x4 */
    char *_base;   /* 0x8 */
    int _flag;   /* 0xc */
    int _file;   /* 0x10 */
    int _charbuf;   /* 0x14 */
    int _bufsiz;   /* 0x18 */
    char *_tmpfname;   /* 0x1c */
};
RS3D_CHECK_SIZE(_iobuf, 0x20);
RS3D_CHECK_OFFSET(_iobuf, _ptr, 0x0);
RS3D_CHECK_OFFSET(_iobuf, _cnt, 0x4);
RS3D_CHECK_OFFSET(_iobuf, _base, 0x8);
RS3D_CHECK_OFFSET(_iobuf, _flag, 0xc);
RS3D_CHECK_OFFSET(_iobuf, _file, 0x10);
RS3D_CHECK_OFFSET(_iobuf, _charbuf, 0x14);
RS3D_CHECK_OFFSET(_iobuf, _bufsiz, 0x18);
RS3D_CHECK_OFFSET(_iobuf, _tmpfname, 0x1c);

union _union_2_conflict {   /* the database's `_union_2.conflict` */
    ush freq;
    ush code;
};
RS3D_CHECK_SIZE(_union_2_conflict, 0x2);

union _union_2_conflict4 {   /* the database's `_union_2.conflict4` */
    int i[8];
    char s[80];
};
RS3D_CHECK_SIZE(_union_2_conflict4, 0x50);

union _union_3 {
    ush dad;
    ush len;
};
RS3D_CHECK_SIZE(_union_3, 0x2);

struct ai_destroy_event {
    int Flag;   /* 0x0 */
    int State;   /* 0x4 */
    int Counter;   /* 0x8 */
    int Amount;   /* 0xc */
    int Counter2;   /* 0x10 */
    int Amount2;   /* 0x14 */
};
RS3D_CHECK_SIZE(ai_destroy_event, 0x18);
RS3D_CHECK_OFFSET(ai_destroy_event, Flag, 0x0);
RS3D_CHECK_OFFSET(ai_destroy_event, State, 0x4);
RS3D_CHECK_OFFSET(ai_destroy_event, Counter, 0x8);
RS3D_CHECK_OFFSET(ai_destroy_event, Amount, 0xc);
RS3D_CHECK_OFFSET(ai_destroy_event, Counter2, 0x10);
RS3D_CHECK_OFFSET(ai_destroy_event, Amount2, 0x14);

typedef ai_fire_fn *ai_fire;

struct ai_sys_block {
    uchar num_free;   /* 0x0 */
    uchar unit_free[4];   /* 0x1 */
    uchar pad_0x5[3];   /* 0x5 */
    ai_sys_block *prev;   /* 0x8 */
    ai_sys_block *next;   /* 0xc */
    AI_VARS units[4];   /* 0x10 */
};
RS3D_CHECK_SIZE(ai_sys_block, 0x6c0);
RS3D_CHECK_OFFSET(ai_sys_block, num_free, 0x0);
RS3D_CHECK_OFFSET(ai_sys_block, unit_free, 0x1);
RS3D_CHECK_OFFSET(ai_sys_block, pad_0x5, 0x5);
RS3D_CHECK_OFFSET(ai_sys_block, prev, 0x8);
RS3D_CHECK_OFFSET(ai_sys_block, next, 0xc);
RS3D_CHECK_OFFSET(ai_sys_block, units, 0x10);

typedef void __cdecl ai_sys_init_fn_func(message_obj *obj, void *vars, void *data);   /* the database's `ai_sys_init_fn` */

typedef ai_sys_init_fn_func *ai_sys_init_fn;

typedef uint uInt;

typedef void *voidpf;

typedef voidpf __cdecl alloc_func_func(voidpf opaque, uInt items, uInt size);   /* the database's `alloc_func` */

typedef alloc_func_func *alloc_func;

struct anim_handle {
    hal_animset *asys_Handle;   /* 0x0 */
    char asys_Name[32];   /* 0x4 */
};
RS3D_CHECK_SIZE(anim_handle, 0x24);
RS3D_CHECK_OFFSET(anim_handle, asys_Handle, 0x0);
RS3D_CHECK_OFFSET(anim_handle, asys_Name, 0x4);

struct animframe_palette_block {
    unsigned char _gap_0x0[8];
    uint palette_flags;   /* 0x8 */
    short fade_steps;   /* 0xc */
    short first;   /* 0xe */
    short count;   /* 0x10 */
    unsigned char _gap_0x12[2];
    uint colors[1];   /* 0x14 */
};
RS3D_CHECK_SIZE(animframe_palette_block, 0x18);
RS3D_CHECK_OFFSET(animframe_palette_block, palette_flags, 0x8);
RS3D_CHECK_OFFSET(animframe_palette_block, fade_steps, 0xc);
RS3D_CHECK_OFFSET(animframe_palette_block, first, 0xe);
RS3D_CHECK_OFFSET(animframe_palette_block, count, 0x10);
RS3D_CHECK_OFFSET(animframe_palette_block, colors, 0x14);

typedef void __cdecl animframe_services_display_fn(bitmap *, bitmap_clip_rect *rect, int x, int y, uint *palette, uint blit_flags, uint palette_flags, uint flags);

typedef int __cdecl animframe_services_parse_blocks_fn(bitmap *, bitmap_clip_rect *clip, int x, int y, uint *palette, uint *blit_flags, uint *palette_flags, int play_flags, int param_9, int param_10, byte *block, int size);

typedef void __cdecl animframe_services_preload_fn(short *chunk, int size);

typedef void * __cdecl animframe_services_read_preload_fn(int size);

typedef void __cdecl animframe_services_reset_fn(void);

typedef int __cdecl animframe_services_setup_fn(byte *chunks, int size);

struct animframe_services {
    animframe_services_reset_fn *reset;   /* 0x0 */
    animframe_services_setup_fn *setup;   /* 0x4 */
    animframe_services_parse_blocks_fn *parse_blocks;   /* 0x8 */
    animframe_services_display_fn *display;   /* 0xc */
    animframe_services_preload_fn *preload;   /* 0x10 */
    animframe_services_read_preload_fn *read_preload;   /* 0x14 */
};
RS3D_CHECK_SIZE(animframe_services, 0x18);
RS3D_CHECK_OFFSET(animframe_services, reset, 0x0);
RS3D_CHECK_OFFSET(animframe_services, setup, 0x4);
RS3D_CHECK_OFFSET(animframe_services, parse_blocks, 0x8);
RS3D_CHECK_OFFSET(animframe_services, display, 0xc);
RS3D_CHECK_OFFSET(animframe_services, preload, 0x10);
RS3D_CHECK_OFFSET(animframe_services, read_preload, 0x14);

typedef int __cdecl animplay_frame_proc_fn(void *anim, bitmap *frame, uint *palette, uint blit_flags, uint palette_flags);

typedef animplay_frame_proc_fn *animplay_frame_proc;

struct animplay_player {
    int sync_timer;   /* 0x0 */
    int frame_timer;   /* 0x4 */
    uint open_flags;   /* 0x8 */
    uint play_flags;   /* 0xc */
    int stopped;   /* 0x10 */
    int sync_pending;   /* 0x14 */
    int sync_ticks;   /* 0x18 */
    int target_delay;   /* 0x1c */
    int frame_delay;   /* 0x20 */
    byte *block;   /* 0x24 */
    int frame;   /* 0x28 */
    int frame_count;   /* 0x2c */
    int block_size;   /* 0x30 */
    uint frame_header;   /* 0x34 */
    int load_pending;   /* 0x38 */
    uint load_flags;   /* 0x3c */
    int preload_pending;   /* 0x40 */
    int from_preload;   /* 0x44 */
    int seek_frame;   /* 0x48 */
    int range_start;   /* 0x4c */
    int range_frames;   /* 0x50 */
    int aborted;   /* 0x54 */
    int pause_state;   /* 0x58 */
    unsigned char _gap_0x5c[4];
    void *streamer;   /* 0x60 */
    int behind;   /* 0x64 */
    int state;   /* 0x68 */
    int count_ticks;   /* 0x6c */
};
RS3D_CHECK_SIZE(animplay_player, 0x70);
RS3D_CHECK_OFFSET(animplay_player, sync_timer, 0x0);
RS3D_CHECK_OFFSET(animplay_player, frame_timer, 0x4);
RS3D_CHECK_OFFSET(animplay_player, open_flags, 0x8);
RS3D_CHECK_OFFSET(animplay_player, play_flags, 0xc);
RS3D_CHECK_OFFSET(animplay_player, stopped, 0x10);
RS3D_CHECK_OFFSET(animplay_player, sync_pending, 0x14);
RS3D_CHECK_OFFSET(animplay_player, sync_ticks, 0x18);
RS3D_CHECK_OFFSET(animplay_player, target_delay, 0x1c);
RS3D_CHECK_OFFSET(animplay_player, frame_delay, 0x20);
RS3D_CHECK_OFFSET(animplay_player, block, 0x24);
RS3D_CHECK_OFFSET(animplay_player, frame, 0x28);
RS3D_CHECK_OFFSET(animplay_player, frame_count, 0x2c);
RS3D_CHECK_OFFSET(animplay_player, block_size, 0x30);
RS3D_CHECK_OFFSET(animplay_player, frame_header, 0x34);
RS3D_CHECK_OFFSET(animplay_player, load_pending, 0x38);
RS3D_CHECK_OFFSET(animplay_player, load_flags, 0x3c);
RS3D_CHECK_OFFSET(animplay_player, preload_pending, 0x40);
RS3D_CHECK_OFFSET(animplay_player, from_preload, 0x44);
RS3D_CHECK_OFFSET(animplay_player, seek_frame, 0x48);
RS3D_CHECK_OFFSET(animplay_player, range_start, 0x4c);
RS3D_CHECK_OFFSET(animplay_player, range_frames, 0x50);
RS3D_CHECK_OFFSET(animplay_player, aborted, 0x54);
RS3D_CHECK_OFFSET(animplay_player, pause_state, 0x58);
RS3D_CHECK_OFFSET(animplay_player, streamer, 0x60);
RS3D_CHECK_OFFSET(animplay_player, behind, 0x64);
RS3D_CHECK_OFFSET(animplay_player, state, 0x68);
RS3D_CHECK_OFFSET(animplay_player, count_ticks, 0x6c);

typedef void __cdecl animplay_services_close_fn(void **anim);

typedef void __cdecl animplay_services_display_fn(void *anim, bitmap *, bitmap_clip_rect *rect, int x, int y, uint *palette, uint blit_flags, uint palette_flags, uint flags);

typedef int __cdecl animplay_services_field_0x18_fn(animplay_player *anim);

typedef void __cdecl animplay_services_field_0x1c_fn(animplay_player *anim);

typedef int __cdecl animplay_services_get_frame_time_fn(void *anim);

typedef int __cdecl animplay_services_is_done_fn(void *anim);

typedef int __cdecl animplay_services_load_fn(animplay_player *anim, char *filename, int flags, int frames, int to_frame, int preload);

typedef int __cdecl animplay_services_next_frame_fn(void *anim, bitmap *, bitmap_clip_rect *clip, int x, int y, uint *palette, uint *blit_flags, uint *flags, int decode_arg1, int decode_arg2);

typedef int __cdecl animplay_services_open_fn(void **anim, char *filename, int rate, int buffer_size, int max_frame_size, int flags);

typedef int __cdecl animplay_services_play_fn(char *filename, int rate, int flags, int x, int y, int width, int height, int decode_arg1, int decode_arg2, animplay_frame_proc frame_proc, int loops, int buffer_size, int max_frame_size);

typedef void __cdecl animplay_services_reset_timer_fn(void *anim);

typedef void __cdecl animplay_services_set_rate_fn(void *anim, int rate);

typedef int __cdecl animplay_services_set_state_fn(animplay_player *anim, int state);

struct animplay_services {
    animplay_services_play_fn *play;   /* 0x0 */
    animplay_services_open_fn *open;   /* 0x4 */
    animplay_services_get_frame_time_fn *get_frame_time;   /* 0x8 */
    animplay_services_next_frame_fn *next_frame;   /* 0xc */
    animplay_services_display_fn *display;   /* 0x10 */
    animplay_services_close_fn *close;   /* 0x14 */
    animplay_services_field_0x18_fn *is_load_pending;   /* 0x18 */
    animplay_services_field_0x1c_fn *abort;   /* 0x1c */
    animplay_services_load_fn *load;   /* 0x20 */
    animplay_services_set_state_fn *set_state;   /* 0x24 */
    animplay_services_set_rate_fn *set_rate;   /* 0x28 */
    animplay_services_reset_timer_fn *reset_timer;   /* 0x2c */
    animplay_services_is_done_fn *frame_due;   /* 0x30 */
};
RS3D_CHECK_SIZE(animplay_services, 0x34);
RS3D_CHECK_OFFSET(animplay_services, play, 0x0);
RS3D_CHECK_OFFSET(animplay_services, open, 0x4);
RS3D_CHECK_OFFSET(animplay_services, get_frame_time, 0x8);
RS3D_CHECK_OFFSET(animplay_services, next_frame, 0xc);
RS3D_CHECK_OFFSET(animplay_services, display, 0x10);
RS3D_CHECK_OFFSET(animplay_services, close, 0x14);
RS3D_CHECK_OFFSET(animplay_services, is_load_pending, 0x18);
RS3D_CHECK_OFFSET(animplay_services, abort, 0x1c);
RS3D_CHECK_OFFSET(animplay_services, load, 0x20);
RS3D_CHECK_OFFSET(animplay_services, set_state, 0x24);
RS3D_CHECK_OFFSET(animplay_services, set_rate, 0x28);
RS3D_CHECK_OFFSET(animplay_services, reset_timer, 0x2c);
RS3D_CHECK_OFFSET(animplay_services, frame_due, 0x30);

typedef void __cdecl animres_services_close_fn(void **res);

typedef int __cdecl animres_services_draw_fn(void *res, bitmap *, bitmap_clip_rect *clip, int x, int y, uint color, int back_color, int index, uint flags, char *text_pos);

typedef int __cdecl animres_services_field_0x10_fn(void *res);

typedef int __cdecl animres_services_field_0xc_fn(void *res);

typedef int __cdecl animres_services_get_count_fn(void *res);

typedef int __cdecl animres_services_get_height_fn(void *res, int index);

typedef int __cdecl animres_services_get_width_fn(void *res, int index);

typedef int __cdecl animres_services_open_fn(void **res, char *name);

struct animres_services {
    animres_services_open_fn *open;   /* 0x0 */
    animres_services_close_fn *close;   /* 0x4 */
    animres_services_draw_fn *draw;   /* 0x8 */
    animres_services_field_0xc_fn *field_0xc;   /* 0xc */
    animres_services_field_0x10_fn *field_0x10;   /* 0x10 */
    animres_services_get_width_fn *get_width;   /* 0x14 */
    animres_services_get_height_fn *get_height;   /* 0x18 */
    animres_services_get_count_fn *get_count;   /* 0x1c */
};
RS3D_CHECK_SIZE(animres_services, 0x20);
RS3D_CHECK_OFFSET(animres_services, open, 0x0);
RS3D_CHECK_OFFSET(animres_services, close, 0x4);
RS3D_CHECK_OFFSET(animres_services, draw, 0x8);
RS3D_CHECK_OFFSET(animres_services, field_0xc, 0xc);
RS3D_CHECK_OFFSET(animres_services, field_0x10, 0x10);
RS3D_CHECK_OFFSET(animres_services, get_width, 0x14);
RS3D_CHECK_OFFSET(animres_services, get_height, 0x18);
RS3D_CHECK_OFFSET(animres_services, get_count, 0x1c);

struct audio_song {
    int song_id;   /* 0x0 */
    uchar *song_data;   /* 0x4 */
};
RS3D_CHECK_SIZE(audio_song, 0x8);
RS3D_CHECK_OFFSET(audio_song, song_id, 0x0);
RS3D_CHECK_OFFSET(audio_song, song_data, 0x4);

struct audio_song_name {
    int song_id;   /* 0x0 */
    char *name;   /* 0x4 */
};
RS3D_CHECK_SIZE(audio_song_name, 0x8);
RS3D_CHECK_OFFSET(audio_song_name, song_id, 0x0);
RS3D_CHECK_OFFSET(audio_song_name, name, 0x4);

typedef int axisfn;   /* enum, 4 bytes */
enum {
    AXISFN_PITCH = 0,
    AXISFN_TURN = 1,
    AXISFN_ACCEL = 2,
    AXISFN_PAN_CAM_VERT = 3,
    AXISFN_PAN_CAM_HORIZ = 4,
    AXISFN_MAX = 5
};

struct backdrop_shadow {
    layer *ShadowLayers[2];   /* 0x0 */
    layer *Layer;   /* 0x8 */
    float Size;   /* 0xc */
    ushort Width;   /* 0x10 */
    ushort Height;   /* 0x12 */
};
RS3D_CHECK_SIZE(backdrop_shadow, 0x14);
RS3D_CHECK_OFFSET(backdrop_shadow, ShadowLayers, 0x0);
RS3D_CHECK_OFFSET(backdrop_shadow, Layer, 0x8);
RS3D_CHECK_OFFSET(backdrop_shadow, Size, 0xc);
RS3D_CHECK_OFFSET(backdrop_shadow, Width, 0x10);
RS3D_CHECK_OFFSET(backdrop_shadow, Height, 0x12);

struct backdrop {
    ushort TileWidth;   /* 0x0 */
    ushort TileHeight;   /* 0x2 */
    ushort NibblesPerPixel;   /* 0x4 */
    ushort pad_0x6;   /* 0x6 */
    uint NumTiles;   /* 0x8 */
    layer *Layer;   /* 0xc */
    backdrop_image *Image;   /* 0x10 */
    ushort *MaterialIDs;   /* 0x14 */
    char Letter;   /* 0x18 */
    uchar pad_0x19[3];   /* 0x19 */
    uint Flags;   /* 0x1c */
    backdrop_shadow Shadow;   /* 0x20 */
    ushort ScaledWidth;   /* 0x34 */
    ushort ScaledHeight;   /* 0x36 */
};
RS3D_CHECK_SIZE(backdrop, 0x38);
RS3D_CHECK_OFFSET(backdrop, TileWidth, 0x0);
RS3D_CHECK_OFFSET(backdrop, TileHeight, 0x2);
RS3D_CHECK_OFFSET(backdrop, NibblesPerPixel, 0x4);
RS3D_CHECK_OFFSET(backdrop, pad_0x6, 0x6);
RS3D_CHECK_OFFSET(backdrop, NumTiles, 0x8);
RS3D_CHECK_OFFSET(backdrop, Layer, 0xc);
RS3D_CHECK_OFFSET(backdrop, Image, 0x10);
RS3D_CHECK_OFFSET(backdrop, MaterialIDs, 0x14);
RS3D_CHECK_OFFSET(backdrop, Letter, 0x18);
RS3D_CHECK_OFFSET(backdrop, pad_0x19, 0x19);
RS3D_CHECK_OFFSET(backdrop, Flags, 0x1c);
RS3D_CHECK_OFFSET(backdrop, Shadow, 0x20);
RS3D_CHECK_OFFSET(backdrop, ScaledWidth, 0x34);
RS3D_CHECK_OFFSET(backdrop, ScaledHeight, 0x36);

struct backdrop_image {
    ushort format;   /* 0x0 */
    ushort field_0x2;   /* 0x2 */
    ushort width;   /* 0x4 */
    ushort height;   /* 0x6 */
    hal_rgba colorkey;   /* 0x8 */
    uchar data[4];   /* 0xc */
};
RS3D_CHECK_SIZE(backdrop_image, 0x10);
RS3D_CHECK_OFFSET(backdrop_image, format, 0x0);
RS3D_CHECK_OFFSET(backdrop_image, field_0x2, 0x2);
RS3D_CHECK_OFFSET(backdrop_image, width, 0x4);
RS3D_CHECK_OFFSET(backdrop_image, height, 0x6);
RS3D_CHECK_OFFSET(backdrop_image, colorkey, 0x8);
RS3D_CHECK_OFFSET(backdrop_image, data, 0xc);

struct hal_material_desc {
    ushort flags;   /* 0x0 */
    ushort tex_id;   /* 0x2 */
    float ambient;   /* 0x4 */
    float diffuse;   /* 0x8 */
    float specular;   /* 0xc */
    byte spec_exponent;   /* 0x10 */
    unsigned char _gap_0x11[3];
    char name[16];   /* 0x14 */
};
RS3D_CHECK_SIZE(hal_material_desc, 0x24);
RS3D_CHECK_OFFSET(hal_material_desc, flags, 0x0);
RS3D_CHECK_OFFSET(hal_material_desc, tex_id, 0x2);
RS3D_CHECK_OFFSET(hal_material_desc, ambient, 0x4);
RS3D_CHECK_OFFSET(hal_material_desc, diffuse, 0x8);
RS3D_CHECK_OFFSET(hal_material_desc, specular, 0xc);
RS3D_CHECK_OFFSET(hal_material_desc, spec_exponent, 0x10);
RS3D_CHECK_OFFSET(hal_material_desc, name, 0x14);

struct hal_tex_info {
    void *data[9];   /* 0x0 */
    char *name;   /* 0x24 */
    short width;   /* 0x28 */
    short height;   /* 0x2a */
    uchar level;   /* 0x2c */
    uchar alpha_shift;   /* 0x2d */
    ushort format;   /* 0x2e */
    hal_rgba colorkey;   /* 0x30 */
};
RS3D_CHECK_SIZE(hal_tex_info, 0x34);
RS3D_CHECK_OFFSET(hal_tex_info, data, 0x0);
RS3D_CHECK_OFFSET(hal_tex_info, name, 0x24);
RS3D_CHECK_OFFSET(hal_tex_info, width, 0x28);
RS3D_CHECK_OFFSET(hal_tex_info, height, 0x2a);
RS3D_CHECK_OFFSET(hal_tex_info, level, 0x2c);
RS3D_CHECK_OFFSET(hal_tex_info, alpha_shift, 0x2d);
RS3D_CHECK_OFFSET(hal_tex_info, format, 0x2e);
RS3D_CHECK_OFFSET(hal_tex_info, colorkey, 0x30);

struct backdrop_reader {
    char mat_name[8];   /* 0x0 */
    char tex_name[8];   /* 0x8 */
    int curr_tile;   /* 0x10 */
    hal_material_desc mat_desc;   /* 0x14 */
    hal_tex_info tex_info;   /* 0x38 */
    jpeg_decoder *d;   /* 0x6c */
    jpeg_decoder *d_a;   /* 0x70 */
    unsigned char _gap_0x74[4];
};
RS3D_CHECK_SIZE(backdrop_reader, 0x78);
RS3D_CHECK_OFFSET(backdrop_reader, mat_name, 0x0);
RS3D_CHECK_OFFSET(backdrop_reader, tex_name, 0x8);
RS3D_CHECK_OFFSET(backdrop_reader, curr_tile, 0x10);
RS3D_CHECK_OFFSET(backdrop_reader, mat_desc, 0x14);
RS3D_CHECK_OFFSET(backdrop_reader, tex_info, 0x38);
RS3D_CHECK_OFFSET(backdrop_reader, d, 0x6c);
RS3D_CHECK_OFFSET(backdrop_reader, d_a, 0x70);

typedef backing_store_struct backing_store_info;

struct backing_store_struct {
    _func_1_conflict8 *read_backing_store;   /* 0x0 */
    _func_2_conflict18 *write_backing_store;   /* 0x4 */
    _func_3_conflict4 *close_backing_store;   /* 0x8 */
    FILE *temp_file;   /* 0xc */
    char temp_name[64];   /* 0x10 */
};
RS3D_CHECK_SIZE(backing_store_struct, 0x50);
RS3D_CHECK_OFFSET(backing_store_struct, read_backing_store, 0x0);
RS3D_CHECK_OFFSET(backing_store_struct, write_backing_store, 0x4);
RS3D_CHECK_OFFSET(backing_store_struct, close_backing_store, 0x8);
RS3D_CHECK_OFFSET(backing_store_struct, temp_file, 0xc);
RS3D_CHECK_OFFSET(backing_store_struct, temp_name, 0x10);

struct bitmap_palette_format {
    uint *colors;   /* 0x0 */
    int num_colors;   /* 0x4 */
};
RS3D_CHECK_SIZE(bitmap_palette_format, 0x8);
RS3D_CHECK_OFFSET(bitmap_palette_format, colors, 0x0);
RS3D_CHECK_OFFSET(bitmap_palette_format, num_colors, 0x4);

struct bitmap_rgb_format {
    int red_bits;   /* 0x0 */
    int green_bits;   /* 0x4 */
    int blue_bits;   /* 0x8 */
    int red_shift;   /* 0xc */
    int green_shift;   /* 0x10 */
    int blue_shift;   /* 0x14 */
    int red_loss;   /* 0x18 */
    int green_loss;   /* 0x1c */
    int blue_loss;   /* 0x20 */
};
RS3D_CHECK_SIZE(bitmap_rgb_format, 0x24);
RS3D_CHECK_OFFSET(bitmap_rgb_format, red_bits, 0x0);
RS3D_CHECK_OFFSET(bitmap_rgb_format, green_bits, 0x4);
RS3D_CHECK_OFFSET(bitmap_rgb_format, blue_bits, 0x8);
RS3D_CHECK_OFFSET(bitmap_rgb_format, red_shift, 0xc);
RS3D_CHECK_OFFSET(bitmap_rgb_format, green_shift, 0x10);
RS3D_CHECK_OFFSET(bitmap_rgb_format, blue_shift, 0x14);
RS3D_CHECK_OFFSET(bitmap_rgb_format, red_loss, 0x18);
RS3D_CHECK_OFFSET(bitmap_rgb_format, green_loss, 0x1c);
RS3D_CHECK_OFFSET(bitmap_rgb_format, blue_loss, 0x20);

struct bitmap_rgba_format {
    int red_bits;   /* 0x0 */
    int green_bits;   /* 0x4 */
    int blue_bits;   /* 0x8 */
    int red_shift;   /* 0xc */
    int green_shift;   /* 0x10 */
    int blue_shift;   /* 0x14 */
    int red_loss;   /* 0x18 */
    int green_loss;   /* 0x1c */
    int blue_loss;   /* 0x20 */
    int alpha_bits;   /* 0x24 */
    int alpha_shift;   /* 0x28 */
    int alpha_loss;   /* 0x2c */
};
RS3D_CHECK_SIZE(bitmap_rgba_format, 0x30);
RS3D_CHECK_OFFSET(bitmap_rgba_format, red_bits, 0x0);
RS3D_CHECK_OFFSET(bitmap_rgba_format, green_bits, 0x4);
RS3D_CHECK_OFFSET(bitmap_rgba_format, blue_bits, 0x8);
RS3D_CHECK_OFFSET(bitmap_rgba_format, red_shift, 0xc);
RS3D_CHECK_OFFSET(bitmap_rgba_format, green_shift, 0x10);
RS3D_CHECK_OFFSET(bitmap_rgba_format, blue_shift, 0x14);
RS3D_CHECK_OFFSET(bitmap_rgba_format, red_loss, 0x18);
RS3D_CHECK_OFFSET(bitmap_rgba_format, green_loss, 0x1c);
RS3D_CHECK_OFFSET(bitmap_rgba_format, blue_loss, 0x20);
RS3D_CHECK_OFFSET(bitmap_rgba_format, alpha_bits, 0x24);
RS3D_CHECK_OFFSET(bitmap_rgba_format, alpha_shift, 0x28);
RS3D_CHECK_OFFSET(bitmap_rgba_format, alpha_loss, 0x2c);

union bitmap_format_desc {
    bitmap_rgb_format rgb;
    bitmap_rgba_format rgba;
    bitmap_palette_format palette;
    int format7[3];
};
RS3D_CHECK_SIZE(bitmap_format_desc, 0x30);

struct bitmap {
    byte *data;   /* 0x0 */
    uint width;   /* 0x4 */
    uint height;   /* 0x8 */
    uint bytes_per_pixel;   /* 0xc */
    int bits_per_pixel;   /* 0x10 */
    int pitch;   /* 0x14 */
    undefined4 field_0x18;   /* 0x18 */
    undefined4 field_0x1c;   /* 0x1c */
    int format;   /* 0x20 */
    bitmap_format_desc desc;   /* 0x24 */
};
RS3D_CHECK_SIZE(bitmap, 0x54);
RS3D_CHECK_OFFSET(bitmap, data, 0x0);
RS3D_CHECK_OFFSET(bitmap, width, 0x4);
RS3D_CHECK_OFFSET(bitmap, height, 0x8);
RS3D_CHECK_OFFSET(bitmap, bytes_per_pixel, 0xc);
RS3D_CHECK_OFFSET(bitmap, bits_per_pixel, 0x10);
RS3D_CHECK_OFFSET(bitmap, pitch, 0x14);
RS3D_CHECK_OFFSET(bitmap, field_0x18, 0x18);
RS3D_CHECK_OFFSET(bitmap, field_0x1c, 0x1c);
RS3D_CHECK_OFFSET(bitmap, format, 0x20);
RS3D_CHECK_OFFSET(bitmap, desc, 0x24);

struct bitmap_clip_rect {
    int x;   /* 0x0 */
    int y;   /* 0x4 */
    int width;   /* 0x8 */
    int height;   /* 0xc */
};
RS3D_CHECK_SIZE(bitmap_clip_rect, 0x10);
RS3D_CHECK_OFFSET(bitmap_clip_rect, x, 0x0);
RS3D_CHECK_OFFSET(bitmap_clip_rect, y, 0x4);
RS3D_CHECK_OFFSET(bitmap_clip_rect, width, 0x8);
RS3D_CHECK_OFFSET(bitmap_clip_rect, height, 0xc);

struct bitmap_color_box {
    int min[3];   /* 0x0 */
    int max[3];   /* 0xc */
    int mean[3];   /* 0x18 */
    int count;   /* 0x24 */
    double var[3];   /* 0x28 */
};
RS3D_CHECK_SIZE(bitmap_color_box, 0x40);
RS3D_CHECK_OFFSET(bitmap_color_box, min, 0x0);
RS3D_CHECK_OFFSET(bitmap_color_box, max, 0xc);
RS3D_CHECK_OFFSET(bitmap_color_box, mean, 0x18);
RS3D_CHECK_OFFSET(bitmap_color_box, count, 0x24);
RS3D_CHECK_OFFSET(bitmap_color_box, var, 0x28);

struct bitmap_color_box_entry {
    byte min_r;   /* 0x0 */
    byte min_g;   /* 0x1 */
    byte min_b;   /* 0x2 */
    byte index;   /* 0x3 */
    byte max_r;   /* 0x4 */
    byte max_g;   /* 0x5 */
    byte max_b;   /* 0x6 */
    byte num_boxes;   /* 0x7 */
};
RS3D_CHECK_SIZE(bitmap_color_box_entry, 0x8);
RS3D_CHECK_OFFSET(bitmap_color_box_entry, min_r, 0x0);
RS3D_CHECK_OFFSET(bitmap_color_box_entry, min_g, 0x1);
RS3D_CHECK_OFFSET(bitmap_color_box_entry, min_b, 0x2);
RS3D_CHECK_OFFSET(bitmap_color_box_entry, index, 0x3);
RS3D_CHECK_OFFSET(bitmap_color_box_entry, max_r, 0x4);
RS3D_CHECK_OFFSET(bitmap_color_box_entry, max_g, 0x5);
RS3D_CHECK_OFFSET(bitmap_color_box_entry, max_b, 0x6);
RS3D_CHECK_OFFSET(bitmap_color_box_entry, num_boxes, 0x7);

typedef int __cdecl bitmap_services_alloc_fn(bitmap **, int width, int height, int type);

typedef int __cdecl bitmap_services_create_fn(bitmap **, int width, int height, int format, int pixel_size, int bits_per_pixel, bitmap_format_desc *format_desc);

typedef void __cdecl bitmap_services_free_fn(bitmap **);

struct bitmap_services {
    bitmap_services_alloc_fn *alloc;   /* 0x0 */
    bitmap_services_create_fn *create;   /* 0x4 */
    bitmap_services_free_fn *free;   /* 0x8 */
};
RS3D_CHECK_SIZE(bitmap_services, 0xc);
RS3D_CHECK_OFFSET(bitmap_services, alloc, 0x0);
RS3D_CHECK_OFFSET(bitmap_services, create, 0x4);
RS3D_CHECK_OFFSET(bitmap_services, free, 0x8);

typedef int enum_1_conflict;   /* enum, 4 bytes; the database's `enum_1.conflict` */
enum {
    need_more = 0,
    block_done = 1,
    finish_started = 2,
    finish_done = 3
};

typedef enum_1_conflict block_state;

typedef int __cdecl blocky16_blit_fn(bitmap *dst, bitmap_clip_rect *clip, int x, int y, bitmap *src, void *palette, void *table);

typedef blocky16_blit_fn *blocky16_blit;

struct blocky16_frame_header {
    short field_0x0;   /* 0x0 */
    unsigned char _gap_0x2[2];
    short field_0x4;   /* 0x4 */
    unsigned char _gap_0x6[2];
    short width;   /* 0x8 */
    unsigned char _gap_0xa[2];
    short height;   /* 0xc */
    unsigned char _gap_0xe[2];
    short number;   /* 0x10 */
    byte codec;   /* 0x12 */
    byte buffer_swap;   /* 0x13 */
    unsigned char _gap_0x14[4];
    short fill_colors[4];   /* 0x18 */
    byte background[4];   /* 0x20 */
    int unpacked_size;   /* 0x24 */
    ushort colors[256];   /* 0x28 */
    short bitmap_type;   /* 0x228 */
    unsigned char _gap_0x22a[6];
};
RS3D_CHECK_SIZE(blocky16_frame_header, 0x230);
RS3D_CHECK_OFFSET(blocky16_frame_header, field_0x0, 0x0);
RS3D_CHECK_OFFSET(blocky16_frame_header, field_0x4, 0x4);
RS3D_CHECK_OFFSET(blocky16_frame_header, width, 0x8);
RS3D_CHECK_OFFSET(blocky16_frame_header, height, 0xc);
RS3D_CHECK_OFFSET(blocky16_frame_header, number, 0x10);
RS3D_CHECK_OFFSET(blocky16_frame_header, codec, 0x12);
RS3D_CHECK_OFFSET(blocky16_frame_header, buffer_swap, 0x13);
RS3D_CHECK_OFFSET(blocky16_frame_header, fill_colors, 0x18);
RS3D_CHECK_OFFSET(blocky16_frame_header, background, 0x20);
RS3D_CHECK_OFFSET(blocky16_frame_header, unpacked_size, 0x24);
RS3D_CHECK_OFFSET(blocky16_frame_header, colors, 0x28);
RS3D_CHECK_OFFSET(blocky16_frame_header, bitmap_type, 0x228);

struct blocky16_glyph4 {
    ushort offsets_a[16];   /* 0x0 */
    ushort offsets_b[16];   /* 0x20 */
    byte pixels_a[16];   /* 0x40 */
    byte pixels_b[16];   /* 0x50 */
    byte count_a;   /* 0x60 */
    byte count_b;   /* 0x61 */
    unsigned char _gap_0x62[30];
};
RS3D_CHECK_SIZE(blocky16_glyph4, 0x80);
RS3D_CHECK_OFFSET(blocky16_glyph4, offsets_a, 0x0);
RS3D_CHECK_OFFSET(blocky16_glyph4, offsets_b, 0x20);
RS3D_CHECK_OFFSET(blocky16_glyph4, pixels_a, 0x40);
RS3D_CHECK_OFFSET(blocky16_glyph4, pixels_b, 0x50);
RS3D_CHECK_OFFSET(blocky16_glyph4, count_a, 0x60);
RS3D_CHECK_OFFSET(blocky16_glyph4, count_b, 0x61);

struct blocky16_glyph8 {
    ushort offsets_a[64];   /* 0x0 */
    ushort offsets_b[64];   /* 0x80 */
    byte pixels_a[64];   /* 0x100 */
    byte pixels_b[64];   /* 0x140 */
    byte count_a;   /* 0x180 */
    byte count_b;   /* 0x181 */
    unsigned char _gap_0x182[2];
};
RS3D_CHECK_SIZE(blocky16_glyph8, 0x184);
RS3D_CHECK_OFFSET(blocky16_glyph8, offsets_a, 0x0);
RS3D_CHECK_OFFSET(blocky16_glyph8, offsets_b, 0x80);
RS3D_CHECK_OFFSET(blocky16_glyph8, pixels_a, 0x100);
RS3D_CHECK_OFFSET(blocky16_glyph8, pixels_b, 0x140);
RS3D_CHECK_OFFSET(blocky16_glyph8, count_a, 0x180);
RS3D_CHECK_OFFSET(blocky16_glyph8, count_b, 0x181);

struct blocky16_motion_delta {
    short dx;   /* 0x0 */
    short dy;   /* 0x2 */
};
RS3D_CHECK_SIZE(blocky16_motion_delta, 0x4);
RS3D_CHECK_OFFSET(blocky16_motion_delta, dx, 0x0);
RS3D_CHECK_OFFSET(blocky16_motion_delta, dy, 0x2);

struct blocky16_setup_chunk {
    unsigned char _gap_0x0[2];
    short width;   /* 0x2 */
    short height;   /* 0x4 */
    short bitmap_type;   /* 0x6 */
};
RS3D_CHECK_SIZE(blocky16_setup_chunk, 0x8);
RS3D_CHECK_OFFSET(blocky16_setup_chunk, width, 0x2);
RS3D_CHECK_OFFSET(blocky16_setup_chunk, height, 0x4);
RS3D_CHECK_OFFSET(blocky16_setup_chunk, bitmap_type, 0x6);

struct boot_display_config {
    uchar driver;   /* 0x0 */
    uchar pad_1;   /* 0x1 */
    short width;   /* 0x2 */
    short height;   /* 0x4 */
    short depth;   /* 0x6 */
    uchar field8_0x8;   /* 0x8 */
    uchar field9_0x9;   /* 0x9 */
};
RS3D_CHECK_SIZE(boot_display_config, 0xa);
RS3D_CHECK_OFFSET(boot_display_config, driver, 0x0);
RS3D_CHECK_OFFSET(boot_display_config, pad_1, 0x1);
RS3D_CHECK_OFFSET(boot_display_config, width, 0x2);
RS3D_CHECK_OFFSET(boot_display_config, height, 0x4);
RS3D_CHECK_OFFSET(boot_display_config, depth, 0x6);
RS3D_CHECK_OFFSET(boot_display_config, field8_0x8, 0x8);
RS3D_CHECK_OFFSET(boot_display_config, field9_0x9, 0x9);

struct boot_hal_config {
    uint flags;   /* 0x0 */
    uint flags2;   /* 0x4 */
    ushort border_top;   /* 0x8 */
    ushort border_bottom;   /* 0xa */
    uchar device;   /* 0xc */
    uchar pad_d[3];   /* 0xd */
};
RS3D_CHECK_SIZE(boot_hal_config, 0x10);
RS3D_CHECK_OFFSET(boot_hal_config, flags, 0x0);
RS3D_CHECK_OFFSET(boot_hal_config, flags2, 0x4);
RS3D_CHECK_OFFSET(boot_hal_config, border_top, 0x8);
RS3D_CHECK_OFFSET(boot_hal_config, border_bottom, 0xa);
RS3D_CHECK_OFFSET(boot_hal_config, device, 0xc);
RS3D_CHECK_OFFSET(boot_hal_config, pad_d, 0xd);

typedef void __stdcall boot_select_device_fn_func(boot_device_list *devices);   /* the database's `boot_select_device_fn` */

typedef boot_select_device_fn_func *boot_select_device_fn;

struct boot_sound_config {
    uint frequency;   /* 0x0 */
    uchar voices;   /* 0x4 */
    uchar music;   /* 0x5 */
    uchar sfx;   /* 0x6 */
    uchar pad_7;   /* 0x7 */
    ushort maxdelay;   /* 0x8 */
    ushort pad_a;   /* 0xa */
    uint flags;   /* 0xc */
};
RS3D_CHECK_SIZE(boot_sound_config, 0x10);
RS3D_CHECK_OFFSET(boot_sound_config, frequency, 0x0);
RS3D_CHECK_OFFSET(boot_sound_config, voices, 0x4);
RS3D_CHECK_OFFSET(boot_sound_config, music, 0x5);
RS3D_CHECK_OFFSET(boot_sound_config, sfx, 0x6);
RS3D_CHECK_OFFSET(boot_sound_config, pad_7, 0x7);
RS3D_CHECK_OFFSET(boot_sound_config, maxdelay, 0x8);
RS3D_CHECK_OFFSET(boot_sound_config, pad_a, 0xa);
RS3D_CHECK_OFFSET(boot_sound_config, flags, 0xc);

typedef void __cdecl boot_timer_fn_func(void);   /* the database's `boot_timer_fn` */

typedef boot_timer_fn_func *boot_timer_fn;

struct boot_config {
    boot_select_device_fn select_device;   /* 0x0 */
    LPTHREAD_START_ROUTINE main;   /* 0x4 */
    boot_timer_fn timer;   /* 0x8 */
    uint timer_period;   /* 0xc */
    boot_display_config display;   /* 0x10 */
    uchar pad_1a[2];   /* 0x1a */
    boot_sound_config sound;   /* 0x1c */
    boot_hal_config hal;   /* 0x2c */
    char *data_dir;   /* 0x3c */
    char *resource_hdr;   /* 0x40 */
    char *resource_dat;   /* 0x44 */
    uint cache_size;   /* 0x48 */
};
RS3D_CHECK_SIZE(boot_config, 0x4c);
RS3D_CHECK_OFFSET(boot_config, select_device, 0x0);
RS3D_CHECK_OFFSET(boot_config, main, 0x4);
RS3D_CHECK_OFFSET(boot_config, timer, 0x8);
RS3D_CHECK_OFFSET(boot_config, timer_period, 0xc);
RS3D_CHECK_OFFSET(boot_config, display, 0x10);
RS3D_CHECK_OFFSET(boot_config, pad_1a, 0x1a);
RS3D_CHECK_OFFSET(boot_config, sound, 0x1c);
RS3D_CHECK_OFFSET(boot_config, hal, 0x2c);
RS3D_CHECK_OFFSET(boot_config, data_dir, 0x3c);
RS3D_CHECK_OFFSET(boot_config, resource_hdr, 0x40);
RS3D_CHECK_OFFSET(boot_config, resource_dat, 0x44);
RS3D_CHECK_OFFSET(boot_config, cache_size, 0x48);

struct boot_device_list {
    uchar count;   /* 0x0 */
    uchar driver[4];   /* 0x1 */
    uchar driver_index[4];   /* 0x5 */
    uchar mode_count[4];   /* 0x9 */
    uchar pad_d[3];   /* 0xd */
    boot_display_mode *modes[4];   /* 0x10 */
    char name[4][256];   /* 0x20 */
    GUID guid[4];   /* 0x420 */
};
RS3D_CHECK_SIZE(boot_device_list, 0x460);
RS3D_CHECK_OFFSET(boot_device_list, count, 0x0);
RS3D_CHECK_OFFSET(boot_device_list, driver, 0x1);
RS3D_CHECK_OFFSET(boot_device_list, driver_index, 0x5);
RS3D_CHECK_OFFSET(boot_device_list, mode_count, 0x9);
RS3D_CHECK_OFFSET(boot_device_list, pad_d, 0xd);
RS3D_CHECK_OFFSET(boot_device_list, modes, 0x10);
RS3D_CHECK_OFFSET(boot_device_list, name, 0x20);
RS3D_CHECK_OFFSET(boot_device_list, guid, 0x420);

struct boot_display_mode {
    ushort width;   /* 0x0 */
    ushort height;   /* 0x2 */
    byte depth;   /* 0x4 */
    byte pad_5;   /* 0x5 */
};
RS3D_CHECK_SIZE(boot_display_mode, 0x6);
RS3D_CHECK_OFFSET(boot_display_mode, width, 0x0);
RS3D_CHECK_OFFSET(boot_display_mode, height, 0x2);
RS3D_CHECK_OFFSET(boot_display_mode, depth, 0x4);
RS3D_CHECK_OFFSET(boot_display_mode, pad_5, 0x5);

struct bound_sphere {
    hal_vec3 center;   /* 0x0 */
    float radius2;   /* 0xc */
};
RS3D_CHECK_SIZE(bound_sphere, 0x10);
RS3D_CHECK_OFFSET(bound_sphere, center, 0x0);
RS3D_CHECK_OFFSET(bound_sphere, radius2, 0xc);

struct box {
    int c0min;   /* 0x0 */
    int c0max;   /* 0x4 */
    int c1min;   /* 0x8 */
    int c1max;   /* 0xc */
    int c2min;   /* 0x10 */
    int c2max;   /* 0x14 */
    INT32 volume;   /* 0x18 */
    long colorcount;   /* 0x1c */
};
RS3D_CHECK_SIZE(box, 0x20);
RS3D_CHECK_OFFSET(box, c0min, 0x0);
RS3D_CHECK_OFFSET(box, c0max, 0x4);
RS3D_CHECK_OFFSET(box, c1min, 0x8);
RS3D_CHECK_OFFSET(box, c1max, 0xc);
RS3D_CHECK_OFFSET(box, c2min, 0x10);
RS3D_CHECK_OFFSET(box, c2max, 0x14);
RS3D_CHECK_OFFSET(box, volume, 0x18);
RS3D_CHECK_OFFSET(box, colorcount, 0x1c);

struct bundle_dir_entry {
    char name[200];   /* 0x0 */
    int size;   /* 0xc8 */
    int offset;   /* 0xcc */
    unsigned char _gap_0xd0[44];
};
RS3D_CHECK_SIZE(bundle_dir_entry, 0xfc);
RS3D_CHECK_OFFSET(bundle_dir_entry, name, 0x0);
RS3D_CHECK_OFFSET(bundle_dir_entry, size, 0xc8);
RS3D_CHECK_OFFSET(bundle_dir_entry, offset, 0xcc);

#pragma pack(push, 1)
struct bundle_dir_header {
    byte version;   /* 0x0 */
    unsigned char _gap_0x1[5];
    int hash_size;   /* 0x6 */
    int count;   /* 0xa */
    char xor_key;   /* 0xe */
    unsigned char _gap_0xf[19];
};
#pragma pack(pop)
RS3D_CHECK_SIZE(bundle_dir_header, 0x22);
RS3D_CHECK_OFFSET(bundle_dir_header, version, 0x0);
RS3D_CHECK_OFFSET(bundle_dir_header, hash_size, 0x6);
RS3D_CHECK_OFFSET(bundle_dir_header, count, 0xa);
RS3D_CHECK_OFFSET(bundle_dir_header, xor_key, 0xe);

struct bundle_handle {
    void *file;   /* 0x0 */
    int pos;   /* 0x4 */
    bundle_node *bundle;   /* 0x8 */
    bundle_dir_entry *entry;   /* 0xc */
};
RS3D_CHECK_SIZE(bundle_handle, 0x10);
RS3D_CHECK_OFFSET(bundle_handle, file, 0x0);
RS3D_CHECK_OFFSET(bundle_handle, pos, 0x4);
RS3D_CHECK_OFFSET(bundle_handle, bundle, 0x8);
RS3D_CHECK_OFFSET(bundle_handle, entry, 0xc);

struct list_node {
    void *next;   /* 0x0 */
    void *prev;   /* 0x4 */
};
RS3D_CHECK_SIZE(list_node, 0x8);
RS3D_CHECK_OFFSET(list_node, next, 0x0);
RS3D_CHECK_OFFSET(list_node, prev, 0x4);

#pragma pack(push, 1)
struct bundle_node {
    list_node link;   /* 0x0 */
    char name[64];   /* 0x8 */
    int number;   /* 0x48 */
    bundle_dir_header *dir;   /* 0x4c */
    ushort *slots;   /* 0x50 */
    bundle_dir_entry *entries;   /* 0x54 */
    int data_offset;   /* 0x58 */
    ushort hash_mask;   /* 0x5c */
    void *file;   /* 0x5e */
    int file_pos;   /* 0x62 */
};
#pragma pack(pop)
RS3D_CHECK_SIZE(bundle_node, 0x66);
RS3D_CHECK_OFFSET(bundle_node, link, 0x0);
RS3D_CHECK_OFFSET(bundle_node, name, 0x8);
RS3D_CHECK_OFFSET(bundle_node, number, 0x48);
RS3D_CHECK_OFFSET(bundle_node, dir, 0x4c);
RS3D_CHECK_OFFSET(bundle_node, slots, 0x50);
RS3D_CHECK_OFFSET(bundle_node, entries, 0x54);
RS3D_CHECK_OFFSET(bundle_node, data_offset, 0x58);
RS3D_CHECK_OFFSET(bundle_node, hash_mask, 0x5c);
RS3D_CHECK_OFFSET(bundle_node, file, 0x5e);
RS3D_CHECK_OFFSET(bundle_node, file_pos, 0x62);

typedef int __cdecl bundle_prompt_cb_fn(int disk, int retry);

typedef bundle_prompt_cb_fn *bundle_prompt_cb;

struct cache_entry {
    list_node link;   /* 0x0 */
    char name[264];   /* 0x8 */
    int size;   /* 0x110 */
    int block_count;   /* 0x114 */
    char *data;   /* 0x118 */
    void *file;   /* 0x11c */
    int users;   /* 0x120 */
    int discard;   /* 0x124 */
    char loaded[1];   /* 0x128 */
    unsigned char _gap_0x129[3];
};
RS3D_CHECK_SIZE(cache_entry, 0x12c);
RS3D_CHECK_OFFSET(cache_entry, link, 0x0);
RS3D_CHECK_OFFSET(cache_entry, name, 0x8);
RS3D_CHECK_OFFSET(cache_entry, size, 0x110);
RS3D_CHECK_OFFSET(cache_entry, block_count, 0x114);
RS3D_CHECK_OFFSET(cache_entry, data, 0x118);
RS3D_CHECK_OFFSET(cache_entry, file, 0x11c);
RS3D_CHECK_OFFSET(cache_entry, users, 0x120);
RS3D_CHECK_OFFSET(cache_entry, discard, 0x124);
RS3D_CHECK_OFFSET(cache_entry, loaded, 0x128);

struct cache_handle {
    list_node link;   /* 0x0 */
    int cacheable;   /* 0x8 */
    cache_entry *entry;   /* 0xc */
    int pos;   /* 0x10 */
    void *file;   /* 0x14 */
};
RS3D_CHECK_SIZE(cache_handle, 0x18);
RS3D_CHECK_OFFSET(cache_handle, link, 0x0);
RS3D_CHECK_OFFSET(cache_handle, cacheable, 0x8);
RS3D_CHECK_OFFSET(cache_handle, entry, 0xc);
RS3D_CHECK_OFFSET(cache_handle, pos, 0x10);
RS3D_CHECK_OFFSET(cache_handle, file, 0x14);

struct camera {
    ushort flags;   /* 0x0 */
    ushort type;   /* 0x2 */
    ushort mode;   /* 0x4 */
    unsigned char _gap_0x6[2];
    int num;   /* 0x8 */
    int viewport;   /* 0xc */
    hal_vec3 pos;   /* 0x10 */
    hal_vec3 hpr;   /* 0x1c */
    hal_matrix matrix;   /* 0x28 */
    hal_vec3 offset;   /* 0x58 */
    hal_vec3 base_offset;   /* 0x64 */
    hal_matrix *src_matrix;   /* 0x70 */
    hal_matrix *target_matrix;   /* 0x74 */
    hal_vec3 target_offset;   /* 0x78 */
    hal_vec3 base_target_offset;   /* 0x84 */
    hal_vec3 *target_hpr;   /* 0x90 */
    float dist;   /* 0x94 */
    float speed;   /* 0x98 */
    float max_speed;   /* 0x9c */
    float base_speed;   /* 0xa0 */
    float last_dt;   /* 0xa4 */
    float blend;   /* 0xa8 */
    float roll_factor;   /* 0xac */
    float field_0xb0;   /* 0xb0 */
    float block_time;   /* 0xb4 */
    float clearance;   /* 0xb8 */
    camera *src;   /* 0xbc */
    camera *dst;   /* 0xc0 */
    float elapsed;   /* 0xc4 */
    float duration;   /* 0xc8 */
    float delay;   /* 0xcc */
    float pan;   /* 0xd0 */
    float max_pan;   /* 0xd4 */
    float pan_speed;   /* 0xd8 */
    float dist_speed;   /* 0xdc */
    float tilt;   /* 0xe0 */
    float min_tilt;   /* 0xe4 */
    float max_tilt;   /* 0xe8 */
    float timer;   /* 0xec */
    char *name;   /* 0xf0 */
    ushort target_group;   /* 0xf4 */
    unsigned char _gap_0xf6[2];
};
RS3D_CHECK_SIZE(camera, 0xf8);
RS3D_CHECK_OFFSET(camera, flags, 0x0);
RS3D_CHECK_OFFSET(camera, type, 0x2);
RS3D_CHECK_OFFSET(camera, mode, 0x4);
RS3D_CHECK_OFFSET(camera, num, 0x8);
RS3D_CHECK_OFFSET(camera, viewport, 0xc);
RS3D_CHECK_OFFSET(camera, pos, 0x10);
RS3D_CHECK_OFFSET(camera, hpr, 0x1c);
RS3D_CHECK_OFFSET(camera, matrix, 0x28);
RS3D_CHECK_OFFSET(camera, offset, 0x58);
RS3D_CHECK_OFFSET(camera, base_offset, 0x64);
RS3D_CHECK_OFFSET(camera, src_matrix, 0x70);
RS3D_CHECK_OFFSET(camera, target_matrix, 0x74);
RS3D_CHECK_OFFSET(camera, target_offset, 0x78);
RS3D_CHECK_OFFSET(camera, base_target_offset, 0x84);
RS3D_CHECK_OFFSET(camera, target_hpr, 0x90);
RS3D_CHECK_OFFSET(camera, dist, 0x94);
RS3D_CHECK_OFFSET(camera, speed, 0x98);
RS3D_CHECK_OFFSET(camera, max_speed, 0x9c);
RS3D_CHECK_OFFSET(camera, base_speed, 0xa0);
RS3D_CHECK_OFFSET(camera, last_dt, 0xa4);
RS3D_CHECK_OFFSET(camera, blend, 0xa8);
RS3D_CHECK_OFFSET(camera, roll_factor, 0xac);
RS3D_CHECK_OFFSET(camera, field_0xb0, 0xb0);
RS3D_CHECK_OFFSET(camera, block_time, 0xb4);
RS3D_CHECK_OFFSET(camera, clearance, 0xb8);
RS3D_CHECK_OFFSET(camera, src, 0xbc);
RS3D_CHECK_OFFSET(camera, dst, 0xc0);
RS3D_CHECK_OFFSET(camera, elapsed, 0xc4);
RS3D_CHECK_OFFSET(camera, duration, 0xc8);
RS3D_CHECK_OFFSET(camera, delay, 0xcc);
RS3D_CHECK_OFFSET(camera, pan, 0xd0);
RS3D_CHECK_OFFSET(camera, max_pan, 0xd4);
RS3D_CHECK_OFFSET(camera, pan_speed, 0xd8);
RS3D_CHECK_OFFSET(camera, dist_speed, 0xdc);
RS3D_CHECK_OFFSET(camera, tilt, 0xe0);
RS3D_CHECK_OFFSET(camera, min_tilt, 0xe4);
RS3D_CHECK_OFFSET(camera, max_tilt, 0xe8);
RS3D_CHECK_OFFSET(camera, timer, 0xec);
RS3D_CHECK_OFFSET(camera, name, 0xf0);
RS3D_CHECK_OFFSET(camera, target_group, 0xf4);

struct camera_desc {
    ushort mode;   /* 0x0 */
    ushort type;   /* 0x2 */
    ushort flags;   /* 0x4 */
    ushort pad_0x6;   /* 0x6 */
    float speed;   /* 0x8 */
    hal_vec3 pos;   /* 0xc */
    hal_vec3 hpr;   /* 0x18 */
    hal_vec3 offset;   /* 0x24 */
    hal_vec3 target_offset;   /* 0x30 */
};
RS3D_CHECK_SIZE(camera_desc, 0x3c);
RS3D_CHECK_OFFSET(camera_desc, mode, 0x0);
RS3D_CHECK_OFFSET(camera_desc, type, 0x2);
RS3D_CHECK_OFFSET(camera_desc, flags, 0x4);
RS3D_CHECK_OFFSET(camera_desc, pad_0x6, 0x6);
RS3D_CHECK_OFFSET(camera_desc, speed, 0x8);
RS3D_CHECK_OFFSET(camera_desc, pos, 0xc);
RS3D_CHECK_OFFSET(camera_desc, hpr, 0x18);
RS3D_CHECK_OFFSET(camera_desc, offset, 0x24);
RS3D_CHECK_OFFSET(camera_desc, target_offset, 0x30);

struct hal_rect {
    ushort x0;   /* 0x0 */
    ushort y0;   /* 0x2 */
    ushort x1;   /* 0x4 */
    ushort y1;   /* 0x6 */
};
RS3D_CHECK_SIZE(hal_rect, 0x8);
RS3D_CHECK_OFFSET(hal_rect, x0, 0x0);
RS3D_CHECK_OFFSET(hal_rect, y0, 0x2);
RS3D_CHECK_OFFSET(hal_rect, x1, 0x4);
RS3D_CHECK_OFFSET(hal_rect, y1, 0x6);

struct hal_rect_list {
    uint num;   /* 0x0 */
    hal_rect *rects;   /* 0x4 */
};
RS3D_CHECK_SIZE(hal_rect_list, 0x8);
RS3D_CHECK_OFFSET(hal_rect_list, num, 0x0);
RS3D_CHECK_OFFSET(hal_rect_list, rects, 0x4);

struct hal_view {
    hal_node *nodes;   /* 0x0 */
    hal_light *lights;   /* 0x4 */
    layer *front_layers;   /* 0x8 */
    layer *back_layers;   /* 0xc */
    int width;   /* 0x10 */
    int height;   /* 0x14 */
    int center_x;   /* 0x18 */
    int center_y;   /* 0x1c */
    float fov;   /* 0x20 */
    float near_clip;   /* 0x24 */
    float far_clip;   /* 0x28 */
    hal_matrix matrix;   /* 0x2c */
};
RS3D_CHECK_SIZE(hal_view, 0x5c);
RS3D_CHECK_OFFSET(hal_view, nodes, 0x0);
RS3D_CHECK_OFFSET(hal_view, lights, 0x4);
RS3D_CHECK_OFFSET(hal_view, front_layers, 0x8);
RS3D_CHECK_OFFSET(hal_view, back_layers, 0xc);
RS3D_CHECK_OFFSET(hal_view, width, 0x10);
RS3D_CHECK_OFFSET(hal_view, height, 0x14);
RS3D_CHECK_OFFSET(hal_view, center_x, 0x18);
RS3D_CHECK_OFFSET(hal_view, center_y, 0x1c);
RS3D_CHECK_OFFSET(hal_view, fov, 0x20);
RS3D_CHECK_OFFSET(hal_view, near_clip, 0x24);
RS3D_CHECK_OFFSET(hal_view, far_clip, 0x28);
RS3D_CHECK_OFFSET(hal_view, matrix, 0x2c);

struct camera_viewport {
    bool active;   /* 0x0 */
    unsigned char _gap_0x1[3];
    camera *cam;   /* 0x4 */
    hal_view view;   /* 0x8 */
    hal_node *lists[4];   /* 0x64 */
    hal_rect_list clear_rects;   /* 0x74 */
    hal_rect clear_rect_buf[4];   /* 0x7c */
    hal_node sprite_node;   /* 0x9c */
    hal_mesh sprite_mesh;   /* 0xe8 */
};
RS3D_CHECK_SIZE(camera_viewport, 0x12c);
RS3D_CHECK_OFFSET(camera_viewport, active, 0x0);
RS3D_CHECK_OFFSET(camera_viewport, cam, 0x4);
RS3D_CHECK_OFFSET(camera_viewport, view, 0x8);
RS3D_CHECK_OFFSET(camera_viewport, lists, 0x64);
RS3D_CHECK_OFFSET(camera_viewport, clear_rects, 0x74);
RS3D_CHECK_OFFSET(camera_viewport, clear_rect_buf, 0x7c);
RS3D_CHECK_OFFSET(camera_viewport, sprite_node, 0x9c);
RS3D_CHECK_OFFSET(camera_viewport, sprite_mesh, 0xe8);

struct cifr_effect {
    int num_effects;   /* 0x0 */
    IDirectInputEffect **effects;   /* 0x4 */
    DIEFFECT_DX5 eff;   /* 0x8 */
    long directions[32];   /* 0x3c */
    uint axes[32];   /* 0xbc */
    DIENVELOPE envelope;   /* 0x13c */
    void *type_params;   /* 0x150 */
    int name_index;   /* 0x154 */
    char name[24];   /* 0x158 */
    uint name_index_last;   /* 0x170 */
};
RS3D_CHECK_SIZE(cifr_effect, 0x174);
RS3D_CHECK_OFFSET(cifr_effect, num_effects, 0x0);
RS3D_CHECK_OFFSET(cifr_effect, effects, 0x4);
RS3D_CHECK_OFFSET(cifr_effect, eff, 0x8);
RS3D_CHECK_OFFSET(cifr_effect, directions, 0x3c);
RS3D_CHECK_OFFSET(cifr_effect, axes, 0xbc);
RS3D_CHECK_OFFSET(cifr_effect, envelope, 0x13c);
RS3D_CHECK_OFFSET(cifr_effect, type_params, 0x150);
RS3D_CHECK_OFFSET(cifr_effect, name_index, 0x154);
RS3D_CHECK_OFFSET(cifr_effect, name, 0x158);
RS3D_CHECK_OFFSET(cifr_effect, name_index_last, 0x170);

struct cifr_project {
    byte field_0x0;   /* 0x0 */
    unsigned char _gap_0x1[63];
    void *handle;   /* 0x40 */
    int field_0x44;   /* 0x44 */
    cifr_effect effects[6];   /* 0x48 */
};
RS3D_CHECK_SIZE(cifr_project, 0x900);
RS3D_CHECK_OFFSET(cifr_project, field_0x0, 0x0);
RS3D_CHECK_OFFSET(cifr_project, handle, 0x40);
RS3D_CHECK_OFFSET(cifr_project, field_0x44, 0x44);
RS3D_CHECK_OFFSET(cifr_project, effects, 0x48);

struct clami_code {
    int symtab;   /* 0x0 */
    int parent_symtab;   /* 0x4 */
    int compiled_start;   /* 0x8 */
    int compiled_end;   /* 0xc */
    uint flags;   /* 0x10 */
    int size;   /* 0x14 */
    short users;   /* 0x18 */
    char name[40];   /* 0x1a */
    char xcode_file[200];   /* 0x42 */
    char text[2];   /* 0x10a */
};
RS3D_CHECK_SIZE(clami_code, 0x10c);
RS3D_CHECK_OFFSET(clami_code, symtab, 0x0);
RS3D_CHECK_OFFSET(clami_code, parent_symtab, 0x4);
RS3D_CHECK_OFFSET(clami_code, compiled_start, 0x8);
RS3D_CHECK_OFFSET(clami_code, compiled_end, 0xc);
RS3D_CHECK_OFFSET(clami_code, flags, 0x10);
RS3D_CHECK_OFFSET(clami_code, size, 0x14);
RS3D_CHECK_OFFSET(clami_code, users, 0x18);
RS3D_CHECK_OFFSET(clami_code, name, 0x1a);
RS3D_CHECK_OFFSET(clami_code, xcode_file, 0x42);
RS3D_CHECK_OFFSET(clami_code, text, 0x10a);

struct clami_constant {
    char *name;   /* 0x0 */
    int value;   /* 0x4 */
};
RS3D_CHECK_SIZE(clami_constant, 0x8);
RS3D_CHECK_OFFSET(clami_constant, name, 0x0);
RS3D_CHECK_OFFSET(clami_constant, value, 0x4);

struct clami_operand {
    int name_pos;   /* 0x0 */
    int name_len;   /* 0x4 */
    int index;   /* 0x8 */
    int value;   /* 0xc */
    short level;   /* 0x10 */
    unsigned char _gap_0x12[2];
};
RS3D_CHECK_SIZE(clami_operand, 0x14);
RS3D_CHECK_OFFSET(clami_operand, name_pos, 0x0);
RS3D_CHECK_OFFSET(clami_operand, name_len, 0x4);
RS3D_CHECK_OFFSET(clami_operand, index, 0x8);
RS3D_CHECK_OFFSET(clami_operand, value, 0xc);
RS3D_CHECK_OFFSET(clami_operand, level, 0x10);

struct clami_eval_frame {
    clami_operand operands[15];   /* 0x0 */
    short operators[15];   /* 0x12c */
    short num_operands;   /* 0x14a */
    short num_operators;   /* 0x14c */
    short level;   /* 0x14e */
    unsigned char _gap_0x150[4];
    int args[16];   /* 0x154 */
    short argc;   /* 0x194 */
    short next_arg;   /* 0x196 */
};
RS3D_CHECK_SIZE(clami_eval_frame, 0x198);
RS3D_CHECK_OFFSET(clami_eval_frame, operands, 0x0);
RS3D_CHECK_OFFSET(clami_eval_frame, operators, 0x12c);
RS3D_CHECK_OFFSET(clami_eval_frame, num_operands, 0x14a);
RS3D_CHECK_OFFSET(clami_eval_frame, num_operators, 0x14c);
RS3D_CHECK_OFFSET(clami_eval_frame, level, 0x14e);
RS3D_CHECK_OFFSET(clami_eval_frame, args, 0x154);
RS3D_CHECK_OFFSET(clami_eval_frame, argc, 0x194);
RS3D_CHECK_OFFSET(clami_eval_frame, next_arg, 0x196);

union clami_nest_data {
    short level;
    short element;
    short jump_pos;
};
RS3D_CHECK_SIZE(clami_nest_data, 0x2);

struct clami_nest {
    int state;   /* 0x0 */
    short kind;   /* 0x4 */
    unsigned char _gap_0x6[2];
    int pos;   /* 0x8 */
    int len;   /* 0xc */
    clami_nest_data data;   /* 0x10 */
    short modifiers;   /* 0x12 */
    int flags;   /* 0x14 */
};
RS3D_CHECK_SIZE(clami_nest, 0x18);
RS3D_CHECK_OFFSET(clami_nest, state, 0x0);
RS3D_CHECK_OFFSET(clami_nest, kind, 0x4);
RS3D_CHECK_OFFSET(clami_nest, pos, 0x8);
RS3D_CHECK_OFFSET(clami_nest, len, 0xc);
RS3D_CHECK_OFFSET(clami_nest, data, 0x10);
RS3D_CHECK_OFFSET(clami_nest, modifiers, 0x12);
RS3D_CHECK_OFFSET(clami_nest, flags, 0x14);

struct clami_context {
    uchar *pc;   /* 0x0 */
    uchar *base;   /* 0x4 */
    uchar *end;   /* 0x8 */
    short status;   /* 0xc */
    short field4_0xe;   /* 0xe */
    int token;   /* 0x10 */
    int token_len;   /* 0x14 */
    int result;   /* 0x18 */
    clami_nest states[50];   /* 0x1c */
    clami_eval_frame frames[50];   /* 0x4cc */
    short depth;   /* 0x547c */
    short field11_0x547e;   /* 0x547e */
    wor_script_env *user;   /* 0x5480 */
    int field13_0x5484;   /* 0x5484 */
    int yield;   /* 0x5488 */
    short group;   /* 0x548c */
    short field16_0x548e;   /* 0x548e */
    int locals;   /* 0x5490 */
    int statics;   /* 0x5494 */
    int parent_symtab;   /* 0x5498 */
    int delay_start;   /* 0x549c */
    int call_again;   /* 0x54a0 */
    unsigned char _gap_0x54a4[8];
    int index;   /* 0x54ac */
    int is_root;   /* 0x54b0 */
    int owner;   /* 0x54b4 */
};
RS3D_CHECK_SIZE(clami_context, 0x54b8);
RS3D_CHECK_OFFSET(clami_context, pc, 0x0);
RS3D_CHECK_OFFSET(clami_context, base, 0x4);
RS3D_CHECK_OFFSET(clami_context, end, 0x8);
RS3D_CHECK_OFFSET(clami_context, status, 0xc);
RS3D_CHECK_OFFSET(clami_context, field4_0xe, 0xe);
RS3D_CHECK_OFFSET(clami_context, token, 0x10);
RS3D_CHECK_OFFSET(clami_context, token_len, 0x14);
RS3D_CHECK_OFFSET(clami_context, result, 0x18);
RS3D_CHECK_OFFSET(clami_context, states, 0x1c);
RS3D_CHECK_OFFSET(clami_context, frames, 0x4cc);
RS3D_CHECK_OFFSET(clami_context, depth, 0x547c);
RS3D_CHECK_OFFSET(clami_context, field11_0x547e, 0x547e);
RS3D_CHECK_OFFSET(clami_context, user, 0x5480);
RS3D_CHECK_OFFSET(clami_context, field13_0x5484, 0x5484);
RS3D_CHECK_OFFSET(clami_context, yield, 0x5488);
RS3D_CHECK_OFFSET(clami_context, group, 0x548c);
RS3D_CHECK_OFFSET(clami_context, field16_0x548e, 0x548e);
RS3D_CHECK_OFFSET(clami_context, locals, 0x5490);
RS3D_CHECK_OFFSET(clami_context, statics, 0x5494);
RS3D_CHECK_OFFSET(clami_context, parent_symtab, 0x5498);
RS3D_CHECK_OFFSET(clami_context, delay_start, 0x549c);
RS3D_CHECK_OFFSET(clami_context, call_again, 0x54a0);
RS3D_CHECK_OFFSET(clami_context, index, 0x54ac);
RS3D_CHECK_OFFSET(clami_context, is_root, 0x54b0);
RS3D_CHECK_OFFSET(clami_context, owner, 0x54b4);

struct clami_keyword {
    char *name;   /* 0x0 */
    int length;   /* 0x4 */
};
RS3D_CHECK_SIZE(clami_keyword, 0x8);
RS3D_CHECK_OFFSET(clami_keyword, name, 0x0);
RS3D_CHECK_OFFSET(clami_keyword, length, 0x4);

struct clami_native {
    char *name;   /* 0x0 */
    void *func;   /* 0x4 */
    int nargs;   /* 0x8 */
    uint flags;   /* 0xc */
    int reserved[2];   /* 0x10 */
};
RS3D_CHECK_SIZE(clami_native, 0x18);
RS3D_CHECK_OFFSET(clami_native, name, 0x0);
RS3D_CHECK_OFFSET(clami_native, func, 0x4);
RS3D_CHECK_OFFSET(clami_native, nargs, 0x8);
RS3D_CHECK_OFFSET(clami_native, flags, 0xc);
RS3D_CHECK_OFFSET(clami_native, reserved, 0x10);

struct clami_native_context {
    wor_script_env *user;   /* 0x0 */
    unsigned char _gap_0x4[4];
    int yield;   /* 0x8 */
    short group;   /* 0xc */
    unsigned char _gap_0xe[14];
    int delay_start;   /* 0x1c */
    int call_again;   /* 0x20 */
    unsigned char _gap_0x24[20];
};
RS3D_CHECK_SIZE(clami_native_context, 0x38);
RS3D_CHECK_OFFSET(clami_native_context, user, 0x0);
RS3D_CHECK_OFFSET(clami_native_context, yield, 0x8);
RS3D_CHECK_OFFSET(clami_native_context, group, 0xc);
RS3D_CHECK_OFFSET(clami_native_context, delay_start, 0x1c);
RS3D_CHECK_OFFSET(clami_native_context, call_again, 0x20);

typedef int __cdecl clami_script_services_code_create_fn_func(char *text, int symtab, char *name, int size, uint flags);   /* the database's `clami_script_services_code_create_fn` */

typedef clami_script_services_code_create_fn_func *clami_script_services_code_create_fn;

typedef void __cdecl clami_script_services_code_free_fn_func(int code);   /* the database's `clami_script_services_code_free_fn` */

typedef clami_script_services_code_free_fn_func *clami_script_services_code_free_fn;

typedef void __cdecl clami_script_services_code_freeall_fn_func(void);   /* the database's `clami_script_services_code_freeall_fn` */

typedef clami_script_services_code_freeall_fn_func *clami_script_services_code_freeall_fn;

typedef int __cdecl clami_script_services_code_get_constant_count_fn_func(void);   /* the database's `clami_script_services_code_get_constant_count_fn` */

typedef clami_script_services_code_get_constant_count_fn_func *clami_script_services_code_get_constant_count_fn;

typedef clami_constant * __cdecl clami_script_services_code_get_constant_fn_func(int index);   /* the database's `clami_script_services_code_get_constant_fn` */

typedef clami_script_services_code_get_constant_fn_func *clami_script_services_code_get_constant_fn;

typedef int __cdecl clami_script_services_code_get_native_count_fn_func(void);   /* the database's `clami_script_services_code_get_native_count_fn` */

typedef clami_script_services_code_get_native_count_fn_func *clami_script_services_code_get_native_count_fn;

typedef clami_native * __cdecl clami_script_services_code_get_native_fn_func(int index);   /* the database's `clami_script_services_code_get_native_fn` */

typedef clami_script_services_code_get_native_fn_func *clami_script_services_code_get_native_fn;

typedef char * __cdecl clami_script_services_code_get_source_fn_func(int code);   /* the database's `clami_script_services_code_get_source_fn` */

typedef clami_script_services_code_get_source_fn_func *clami_script_services_code_get_source_fn;

typedef int __cdecl clami_script_services_code_is_owner_running_fn_func(int owner);   /* the database's `clami_script_services_code_is_owner_running_fn` */

typedef clami_script_services_code_is_owner_running_fn_func *clami_script_services_code_is_owner_running_fn;

typedef int __cdecl clami_script_services_code_is_running_fn_func(int code);   /* the database's `clami_script_services_code_is_running_fn` */

typedef clami_script_services_code_is_running_fn_func *clami_script_services_code_is_running_fn;

typedef int __cdecl clami_script_services_code_load_fn_func(void *file, int symtab);   /* the database's `clami_script_services_code_load_fn` */

typedef clami_script_services_code_load_fn_func *clami_script_services_code_load_fn;

typedef int __cdecl clami_script_services_code_loadstate_fn_func(void *file);   /* the database's `clami_script_services_code_loadstate_fn` */

typedef clami_script_services_code_loadstate_fn_func *clami_script_services_code_loadstate_fn;

typedef void __cdecl clami_script_services_code_run_fn_func(int code, int owner);   /* the database's `clami_script_services_code_run_fn` */

typedef clami_script_services_code_run_fn_func *clami_script_services_code_run_fn;

typedef void __cdecl clami_script_services_code_run_threads_fn_func(wor_script_env *user, int group);   /* the database's `clami_script_services_code_run_threads_fn` */

typedef clami_script_services_code_run_threads_fn_func *clami_script_services_code_run_threads_fn;

typedef void __cdecl clami_script_services_code_save_fn_func(void *file, int code, int indent);   /* the database's `clami_script_services_code_save_fn` */

typedef clami_script_services_code_save_fn_func *clami_script_services_code_save_fn;

typedef int __cdecl clami_script_services_code_savestate_fn_func(void *file);   /* the database's `clami_script_services_code_savestate_fn` */

typedef clami_script_services_code_savestate_fn_func *clami_script_services_code_savestate_fn;

typedef void __cdecl clami_script_services_code_stop_owner_fn_func(int owner);   /* the database's `clami_script_services_code_stop_owner_fn` */

typedef clami_script_services_code_stop_owner_fn_func *clami_script_services_code_stop_owner_fn;

struct clami_script_services {
    clami_script_services_code_freeall_fn code_freeall;   /* 0x0 */
    clami_script_services_code_create_fn code_create;   /* 0x4 */
    clami_script_services_code_free_fn code_free;   /* 0x8 */
    clami_script_services_code_savestate_fn code_savestate;   /* 0xc */
    clami_script_services_code_loadstate_fn code_loadstate;   /* 0x10 */
    clami_script_services_code_load_fn code_load;   /* 0x14 */
    clami_script_services_code_save_fn code_save;   /* 0x18 */
    clami_script_services_code_get_source_fn code_get_source;   /* 0x1c */
    clami_script_services_code_is_running_fn code_is_running;   /* 0x20 */
    clami_script_services_code_run_fn code_run;   /* 0x24 */
    clami_script_services_code_stop_owner_fn code_stop_owner;   /* 0x28 */
    clami_script_services_code_is_owner_running_fn code_is_owner_running;   /* 0x2c */
    clami_script_services_code_run_threads_fn code_run_threads;   /* 0x30 */
    clami_script_services_code_get_native_count_fn code_get_native_count;   /* 0x34 */
    clami_script_services_code_get_native_fn code_get_native;   /* 0x38 */
    clami_script_services_code_get_constant_count_fn code_get_constant_count;   /* 0x3c */
    clami_script_services_code_get_constant_fn code_get_constant;   /* 0x40 */
};
RS3D_CHECK_SIZE(clami_script_services, 0x44);
RS3D_CHECK_OFFSET(clami_script_services, code_freeall, 0x0);
RS3D_CHECK_OFFSET(clami_script_services, code_create, 0x4);
RS3D_CHECK_OFFSET(clami_script_services, code_free, 0x8);
RS3D_CHECK_OFFSET(clami_script_services, code_savestate, 0xc);
RS3D_CHECK_OFFSET(clami_script_services, code_loadstate, 0x10);
RS3D_CHECK_OFFSET(clami_script_services, code_load, 0x14);
RS3D_CHECK_OFFSET(clami_script_services, code_save, 0x18);
RS3D_CHECK_OFFSET(clami_script_services, code_get_source, 0x1c);
RS3D_CHECK_OFFSET(clami_script_services, code_is_running, 0x20);
RS3D_CHECK_OFFSET(clami_script_services, code_run, 0x24);
RS3D_CHECK_OFFSET(clami_script_services, code_stop_owner, 0x28);
RS3D_CHECK_OFFSET(clami_script_services, code_is_owner_running, 0x2c);
RS3D_CHECK_OFFSET(clami_script_services, code_run_threads, 0x30);
RS3D_CHECK_OFFSET(clami_script_services, code_get_native_count, 0x34);
RS3D_CHECK_OFFSET(clami_script_services, code_get_native, 0x38);
RS3D_CHECK_OFFSET(clami_script_services, code_get_constant_count, 0x3c);
RS3D_CHECK_OFFSET(clami_script_services, code_get_constant, 0x40);

struct clami_string {
    int hash;   /* 0x0 */
    int len;   /* 0x4 */
    char text[1];   /* 0x8 */
    unsigned char _gap_0x9[3];
};
RS3D_CHECK_SIZE(clami_string, 0xc);
RS3D_CHECK_OFFSET(clami_string, hash, 0x0);
RS3D_CHECK_OFFSET(clami_string, len, 0x4);
RS3D_CHECK_OFFSET(clami_string, text, 0x8);

struct list_header {
    list_node tail;   /* 0x0 */
    list_node head;   /* 0x8 */
};
RS3D_CHECK_SIZE(list_header, 0x10);
RS3D_CHECK_OFFSET(list_header, tail, 0x0);
RS3D_CHECK_OFFSET(list_header, head, 0x8);

struct clami_symtable {
    int used;   /* 0x0 */
    int parent;   /* 0x4 */
    list_header variables;   /* 0x8 */
};
RS3D_CHECK_SIZE(clami_symtable, 0x18);
RS3D_CHECK_OFFSET(clami_symtable, used, 0x0);
RS3D_CHECK_OFFSET(clami_symtable, parent, 0x4);
RS3D_CHECK_OFFSET(clami_symtable, variables, 0x8);

typedef int __cdecl clami_symtable_services_symtable_create_fn_func(int parent);   /* the database's `clami_symtable_services_symtable_create_fn` */

typedef clami_symtable_services_symtable_create_fn_func *clami_symtable_services_symtable_create_fn;

typedef void __cdecl clami_symtable_services_symtable_dump_fn_func(char *title, int symtab);   /* the database's `clami_symtable_services_symtable_dump_fn` */

typedef clami_symtable_services_symtable_dump_fn_func *clami_symtable_services_symtable_dump_fn;

typedef void __cdecl clami_symtable_services_symtable_free_fn_func(int symtab);   /* the database's `clami_symtable_services_symtable_free_fn` */

typedef clami_symtable_services_symtable_free_fn_func *clami_symtable_services_symtable_free_fn;

typedef int __cdecl clami_symtable_services_symtable_loadstate_fn_func(void *file);   /* the database's `clami_symtable_services_symtable_loadstate_fn` */

typedef clami_symtable_services_symtable_loadstate_fn_func *clami_symtable_services_symtable_loadstate_fn;

typedef void __cdecl clami_symtable_services_symtable_reset_fn_func(void);   /* the database's `clami_symtable_services_symtable_reset_fn` */

typedef clami_symtable_services_symtable_reset_fn_func *clami_symtable_services_symtable_reset_fn;

typedef int __cdecl clami_symtable_services_symtable_savestate_fn_func(void *file);   /* the database's `clami_symtable_services_symtable_savestate_fn` */

typedef clami_symtable_services_symtable_savestate_fn_func *clami_symtable_services_symtable_savestate_fn;

typedef void * __cdecl clami_symtable_services_variable_alloc_fn_func(int symtab, char *name, int type, int count, int len);   /* the database's `clami_symtable_services_variable_alloc_fn` */

typedef clami_symtable_services_variable_alloc_fn_func *clami_symtable_services_variable_alloc_fn;

typedef void * __cdecl clami_symtable_services_variable_alloc_str_fn_func(int symtab, char *name, int type, int count);   /* the database's `clami_symtable_services_variable_alloc_str_fn` */

typedef clami_symtable_services_variable_alloc_str_fn_func *clami_symtable_services_variable_alloc_str_fn;

typedef void * __cdecl clami_symtable_services_variable_find_fn_func(int symtab, char *name, int *type, int *count, int len);   /* the database's `clami_symtable_services_variable_find_fn` */

typedef clami_symtable_services_variable_find_fn_func *clami_symtable_services_variable_find_fn;

typedef void * __cdecl clami_symtable_services_variable_find_str_fn_func(int symtab, char *name, int *type, int *count);   /* the database's `clami_symtable_services_variable_find_str_fn` */

typedef clami_symtable_services_variable_find_str_fn_func *clami_symtable_services_variable_find_str_fn;

typedef void __cdecl clami_symtable_services_variable_free_fn_func(void *var);   /* the database's `clami_symtable_services_variable_free_fn` */

typedef clami_symtable_services_variable_free_fn_func *clami_symtable_services_variable_free_fn;

typedef int __cdecl clami_symtable_services_variable_getval_fn_func(void *var, int index);   /* the database's `clami_symtable_services_variable_getval_fn` */

typedef clami_symtable_services_variable_getval_fn_func *clami_symtable_services_variable_getval_fn;

typedef int __cdecl clami_symtable_services_variable_rename_fn_func(int symtab, char *name, void *var);   /* the database's `clami_symtable_services_variable_rename_fn` */

typedef clami_symtable_services_variable_rename_fn_func *clami_symtable_services_variable_rename_fn;

typedef int __cdecl clami_symtable_services_variable_resize_fn_func(int symtab, int count, void **var);   /* the database's `clami_symtable_services_variable_resize_fn` */

typedef clami_symtable_services_variable_resize_fn_func *clami_symtable_services_variable_resize_fn;

typedef int __cdecl clami_symtable_services_variable_setval_fn_func(void *var, int index, int value);   /* the database's `clami_symtable_services_variable_setval_fn` */

typedef clami_symtable_services_variable_setval_fn_func *clami_symtable_services_variable_setval_fn;

struct clami_symtable_services {
    clami_symtable_services_symtable_reset_fn symtable_reset;   /* 0x0 */
    clami_symtable_services_symtable_create_fn symtable_create;   /* 0x4 */
    clami_symtable_services_symtable_free_fn symtable_free;   /* 0x8 */
    clami_symtable_services_symtable_savestate_fn symtable_savestate;   /* 0xc */
    clami_symtable_services_symtable_loadstate_fn symtable_loadstate;   /* 0x10 */
    clami_symtable_services_variable_alloc_str_fn variable_alloc_str;   /* 0x14 */
    clami_symtable_services_variable_alloc_fn variable_alloc;   /* 0x18 */
    clami_symtable_services_variable_free_fn variable_free;   /* 0x1c */
    clami_symtable_services_variable_find_str_fn variable_find_str;   /* 0x20 */
    clami_symtable_services_variable_find_fn variable_find;   /* 0x24 */
    clami_symtable_services_variable_getval_fn variable_getval;   /* 0x28 */
    clami_symtable_services_variable_setval_fn variable_setval;   /* 0x2c */
    clami_symtable_services_variable_rename_fn variable_rename;   /* 0x30 */
    clami_symtable_services_variable_resize_fn variable_resize;   /* 0x34 */
    clami_symtable_services_symtable_dump_fn symtable_dump;   /* 0x38 */
};
RS3D_CHECK_SIZE(clami_symtable_services, 0x3c);
RS3D_CHECK_OFFSET(clami_symtable_services, symtable_reset, 0x0);
RS3D_CHECK_OFFSET(clami_symtable_services, symtable_create, 0x4);
RS3D_CHECK_OFFSET(clami_symtable_services, symtable_free, 0x8);
RS3D_CHECK_OFFSET(clami_symtable_services, symtable_savestate, 0xc);
RS3D_CHECK_OFFSET(clami_symtable_services, symtable_loadstate, 0x10);
RS3D_CHECK_OFFSET(clami_symtable_services, variable_alloc_str, 0x14);
RS3D_CHECK_OFFSET(clami_symtable_services, variable_alloc, 0x18);
RS3D_CHECK_OFFSET(clami_symtable_services, variable_free, 0x1c);
RS3D_CHECK_OFFSET(clami_symtable_services, variable_find_str, 0x20);
RS3D_CHECK_OFFSET(clami_symtable_services, variable_find, 0x24);
RS3D_CHECK_OFFSET(clami_symtable_services, variable_getval, 0x28);
RS3D_CHECK_OFFSET(clami_symtable_services, variable_setval, 0x2c);
RS3D_CHECK_OFFSET(clami_symtable_services, variable_rename, 0x30);
RS3D_CHECK_OFFSET(clami_symtable_services, variable_resize, 0x34);
RS3D_CHECK_OFFSET(clami_symtable_services, symtable_dump, 0x38);

struct clami_thread {
    int child;   /* 0x0 */
    int parent;   /* 0x4 */
    int code;   /* 0x8 */
    clami_context ctx;   /* 0xc */
};
RS3D_CHECK_SIZE(clami_thread, 0x54c4);
RS3D_CHECK_OFFSET(clami_thread, child, 0x0);
RS3D_CHECK_OFFSET(clami_thread, parent, 0x4);
RS3D_CHECK_OFFSET(clami_thread, code, 0x8);
RS3D_CHECK_OFFSET(clami_thread, ctx, 0xc);

struct clami_variable {
    list_node links;   /* 0x0 */
    char name[40];   /* 0x8 */
    int type;   /* 0x30 */
    int count;   /* 0x34 */
    int size;   /* 0x38 */
};
RS3D_CHECK_SIZE(clami_variable, 0x3c);
RS3D_CHECK_OFFSET(clami_variable, links, 0x0);
RS3D_CHECK_OFFSET(clami_variable, name, 0x8);
RS3D_CHECK_OFFSET(clami_variable, type, 0x30);
RS3D_CHECK_OFFSET(clami_variable, count, 0x34);
RS3D_CHECK_OFFSET(clami_variable, size, 0x38);

typedef long clock_t;

struct ray_hit {
    hal_vec3 pos;   /* 0x0 */
    hal_vec3 normal;   /* 0xc */
    float t;   /* 0x18 */
    float dist;   /* 0x1c */
    float volume;   /* 0x20 */
    char *part_name;   /* 0x24 */
};
RS3D_CHECK_SIZE(ray_hit, 0x28);
RS3D_CHECK_OFFSET(ray_hit, pos, 0x0);
RS3D_CHECK_OFFSET(ray_hit, normal, 0xc);
RS3D_CHECK_OFFSET(ray_hit, t, 0x18);
RS3D_CHECK_OFFSET(ray_hit, dist, 0x1c);
RS3D_CHECK_OFFSET(ray_hit, volume, 0x20);
RS3D_CHECK_OFFSET(ray_hit, part_name, 0x24);

struct collide_hit {
    byte kind;   /* 0x0 */
    byte point;   /* 0x1 */
    ushort id;   /* 0x2 */
    ray_hit hit;   /* 0x4 */
};
RS3D_CHECK_SIZE(collide_hit, 0x2c);
RS3D_CHECK_OFFSET(collide_hit, kind, 0x0);
RS3D_CHECK_OFFSET(collide_hit, point, 0x1);
RS3D_CHECK_OFFSET(collide_hit, id, 0x2);
RS3D_CHECK_OFFSET(collide_hit, hit, 0x4);

typedef int __cdecl comp(void *, void *);

typedef int __cdecl compare(void *, void *);

typedef internal_state__deflate deflate_state;

typedef block_state __cdecl compress_func_func(deflate_state *s, int flush);   /* the database's `compress_func` */

typedef compress_func_func *compress_func;

typedef config_s config;

struct config_s {
    ush good_length;   /* 0x0 */
    ush max_lazy;   /* 0x2 */
    ush nice_length;   /* 0x4 */
    ush max_chain;   /* 0x6 */
    compress_func func;   /* 0x8 */
};
RS3D_CHECK_SIZE(config_s, 0xc);
RS3D_CHECK_OFFSET(config_s, good_length, 0x0);
RS3D_CHECK_OFFSET(config_s, max_lazy, 0x2);
RS3D_CHECK_OFFSET(config_s, nice_length, 0x4);
RS3D_CHECK_OFFSET(config_s, max_chain, 0x6);
RS3D_CHECK_OFFSET(config_s, func, 0x8);

typedef int control_device;   /* enum, 4 bytes */
enum {
    JOYSTICK = 0,
    MOUSE = 1,
    KEYBOARD_1 = 2,
    KEYBOARD_2 = 3,
    KEYBOARD_3 = 4,
    CONTROL_MAX = 5,
    TRACKBALL = 255
};

struct craft_ff_effect {
    ushort duration;   /* 0x0 */
    unsigned char _gap_0x2[10];
};
RS3D_CHECK_SIZE(craft_ff_effect, 0xc);
RS3D_CHECK_OFFSET(craft_ff_effect, duration, 0x0);

typedef ct_data_s ct_data;

struct ct_data_s {
    _union_2_conflict fc;   /* 0x0 */
    _union_3 dl;   /* 0x2 */
};
RS3D_CHECK_SIZE(ct_data_s, 0x4);
RS3D_CHECK_OFFSET(ct_data_s, fc, 0x0);
RS3D_CHECK_OFFSET(ct_data_s, dl, 0x2);

struct cutscene_camera {
    int Pos[3];   /* 0x0 */
    int Axis[3];   /* 0xc */
    int Angle;   /* 0x18 */
    int Fov;   /* 0x1c */
};
RS3D_CHECK_SIZE(cutscene_camera, 0x20);
RS3D_CHECK_OFFSET(cutscene_camera, Pos, 0x0);
RS3D_CHECK_OFFSET(cutscene_camera, Axis, 0xc);
RS3D_CHECK_OFFSET(cutscene_camera, Angle, 0x18);
RS3D_CHECK_OFFSET(cutscene_camera, Fov, 0x1c);

struct cutscene_event {
    int Type;   /* 0x0 */
    uint Frame;   /* 0x4 */
    uint Args[4];   /* 0x8 */
};
RS3D_CHECK_SIZE(cutscene_event, 0x18);
RS3D_CHECK_OFFSET(cutscene_event, Type, 0x0);
RS3D_CHECK_OFFSET(cutscene_event, Frame, 0x4);
RS3D_CHECK_OFFSET(cutscene_event, Args, 0x8);

struct cutscene_key {
    float Value;   /* 0x0 */
    float Slope;   /* 0x4 */
    float Time;   /* 0x8 */
};
RS3D_CHECK_SIZE(cutscene_key, 0xc);
RS3D_CHECK_OFFSET(cutscene_key, Value, 0x0);
RS3D_CHECK_OFFSET(cutscene_key, Slope, 0x4);
RS3D_CHECK_OFFSET(cutscene_key, Time, 0x8);

union cutscene_value {
    int Key;
    float Value;
};
RS3D_CHECK_SIZE(cutscene_value, 0x4);

struct cutscene_obj_def {
    char Name[31];   /* 0x0 */
    uchar Parent;   /* 0x1f */
    cutscene_value Pos[3];   /* 0x20 */
    cutscene_value Scale;   /* 0x2c */
    cutscene_value Axis[3];   /* 0x30 */
    cutscene_value Angle;   /* 0x3c */
    cutscene_value Pivot[3];   /* 0x40 */
};
RS3D_CHECK_SIZE(cutscene_obj_def, 0x4c);
RS3D_CHECK_OFFSET(cutscene_obj_def, Name, 0x0);
RS3D_CHECK_OFFSET(cutscene_obj_def, Parent, 0x1f);
RS3D_CHECK_OFFSET(cutscene_obj_def, Pos, 0x20);
RS3D_CHECK_OFFSET(cutscene_obj_def, Scale, 0x2c);
RS3D_CHECK_OFFSET(cutscene_obj_def, Axis, 0x30);
RS3D_CHECK_OFFSET(cutscene_obj_def, Angle, 0x3c);
RS3D_CHECK_OFFSET(cutscene_obj_def, Pivot, 0x40);

struct cutscene_data {
    unsigned char _gap_0x0[68];
    uint NumFrames;   /* 0x44 */
    unsigned char _gap_0x48[2];
    ushort NumObjects;   /* 0x4a */
    unsigned char _gap_0x4c[2];
    ushort NumEvents;   /* 0x4e */
    float Duration;   /* 0x50 */
    float FrameRate;   /* 0x54 */
    cutscene_event Events[200];   /* 0x58 */
    cutscene_camera Cameras[6];   /* 0x1318 */
    cutscene_obj_def Objects[60];   /* 0x13d8 */
    unsigned char _gap_0x25a8[4];
    cutscene_key Keys[1];   /* 0x25ac */
};
RS3D_CHECK_SIZE(cutscene_data, 0x25b8);
RS3D_CHECK_OFFSET(cutscene_data, NumFrames, 0x44);
RS3D_CHECK_OFFSET(cutscene_data, NumObjects, 0x4a);
RS3D_CHECK_OFFSET(cutscene_data, NumEvents, 0x4e);
RS3D_CHECK_OFFSET(cutscene_data, Duration, 0x50);
RS3D_CHECK_OFFSET(cutscene_data, FrameRate, 0x54);
RS3D_CHECK_OFFSET(cutscene_data, Events, 0x58);
RS3D_CHECK_OFFSET(cutscene_data, Cameras, 0x1318);
RS3D_CHECK_OFFSET(cutscene_data, Objects, 0x13d8);
RS3D_CHECK_OFFSET(cutscene_data, Keys, 0x25ac);

struct cutscene_effect {
    ushort Type;   /* 0x0 */
    ushort State;   /* 0x2 */
    hal_vec3 Pos;   /* 0x4 */
    hal_vec3 Spread;   /* 0x10 */
    float Size;   /* 0x1c */
    float SizeSpread;   /* 0x20 */
    float Life;   /* 0x24 */
    float Timer;   /* 0x28 */
    object_inst *Inst;   /* 0x2c */
};
RS3D_CHECK_SIZE(cutscene_effect, 0x30);
RS3D_CHECK_OFFSET(cutscene_effect, Type, 0x0);
RS3D_CHECK_OFFSET(cutscene_effect, State, 0x2);
RS3D_CHECK_OFFSET(cutscene_effect, Pos, 0x4);
RS3D_CHECK_OFFSET(cutscene_effect, Spread, 0x10);
RS3D_CHECK_OFFSET(cutscene_effect, Size, 0x1c);
RS3D_CHECK_OFFSET(cutscene_effect, SizeSpread, 0x20);
RS3D_CHECK_OFFSET(cutscene_effect, Life, 0x24);
RS3D_CHECK_OFFSET(cutscene_effect, Timer, 0x28);
RS3D_CHECK_OFFSET(cutscene_effect, Inst, 0x2c);

struct cutscene_obj {
    uchar Hidden;   /* 0x0 */
    uchar NameLen;   /* 0x1 */
    uchar Type;   /* 0x2 */
    uchar Flags;   /* 0x3 */
    hal_node Node;   /* 0x4 */
    object_inst *Instance;   /* 0x50 */
    object_simple_inst *SimpleInstance;   /* 0x54 */
    uint Anim;   /* 0x58 */
    uint AnimHandle;   /* 0x5c */
    CRAFT_FX_VARS *CraftFX;   /* 0x60 */
    float Scale;   /* 0x64 */
    float AnimRate;   /* 0x68 */
    shadow *Shadow;   /* 0x6c */
    hal_vec3 WorldPos;   /* 0x70 */
    hal_vec3 PrevPos;   /* 0x7c */
    hal_matrix WorldMatrix;   /* 0x88 */
    ushort ParticleGen;   /* 0xb8 */
    ushort pad_0xba;   /* 0xba */
    SND_EMITTER Sound;   /* 0xbc */
    uchar Volume;   /* 0x100 */
    uchar pad_0x101[3];   /* 0x101 */
    sfx_glow Sfx;   /* 0x104 */
};
RS3D_CHECK_SIZE(cutscene_obj, 0x13c);
RS3D_CHECK_OFFSET(cutscene_obj, Hidden, 0x0);
RS3D_CHECK_OFFSET(cutscene_obj, NameLen, 0x1);
RS3D_CHECK_OFFSET(cutscene_obj, Type, 0x2);
RS3D_CHECK_OFFSET(cutscene_obj, Flags, 0x3);
RS3D_CHECK_OFFSET(cutscene_obj, Node, 0x4);
RS3D_CHECK_OFFSET(cutscene_obj, Instance, 0x50);
RS3D_CHECK_OFFSET(cutscene_obj, SimpleInstance, 0x54);
RS3D_CHECK_OFFSET(cutscene_obj, Anim, 0x58);
RS3D_CHECK_OFFSET(cutscene_obj, AnimHandle, 0x5c);
RS3D_CHECK_OFFSET(cutscene_obj, CraftFX, 0x60);
RS3D_CHECK_OFFSET(cutscene_obj, Scale, 0x64);
RS3D_CHECK_OFFSET(cutscene_obj, AnimRate, 0x68);
RS3D_CHECK_OFFSET(cutscene_obj, Shadow, 0x6c);
RS3D_CHECK_OFFSET(cutscene_obj, WorldPos, 0x70);
RS3D_CHECK_OFFSET(cutscene_obj, PrevPos, 0x7c);
RS3D_CHECK_OFFSET(cutscene_obj, WorldMatrix, 0x88);
RS3D_CHECK_OFFSET(cutscene_obj, ParticleGen, 0xb8);
RS3D_CHECK_OFFSET(cutscene_obj, pad_0xba, 0xba);
RS3D_CHECK_OFFSET(cutscene_obj, Sound, 0xbc);
RS3D_CHECK_OFFSET(cutscene_obj, Volume, 0x100);
RS3D_CHECK_OFFSET(cutscene_obj, pad_0x101, 0x101);
RS3D_CHECK_OFFSET(cutscene_obj, Sfx, 0x104);

struct cutscene_shadow_desc {
    ushort Type;   /* 0x0 */
    unsigned char _gap_0x2[2];
    float SizeX;   /* 0x4 */
    float SizeZ;   /* 0x8 */
    float OffsetX;   /* 0xc */
    float OffsetZ;   /* 0x10 */
};
RS3D_CHECK_SIZE(cutscene_shadow_desc, 0x14);
RS3D_CHECK_OFFSET(cutscene_shadow_desc, Type, 0x0);
RS3D_CHECK_OFFSET(cutscene_shadow_desc, SizeX, 0x4);
RS3D_CHECK_OFFSET(cutscene_shadow_desc, SizeZ, 0x8);
RS3D_CHECK_OFFSET(cutscene_shadow_desc, OffsetX, 0xc);
RS3D_CHECK_OFFSET(cutscene_shadow_desc, OffsetZ, 0x10);

struct cutscene_song {
    ushort Song;   /* 0x0 */
    ushort Group;   /* 0x2 */
};
RS3D_CHECK_SIZE(cutscene_song, 0x4);
RS3D_CHECK_OFFSET(cutscene_song, Song, 0x0);
RS3D_CHECK_OFFSET(cutscene_song, Group, 0x2);

struct cutscene_type {
    char Path[32];   /* 0x0 */
    char Name[16];   /* 0x20 */
    float LodDist[3];   /* 0x30 */
    char AnimName[24];   /* 0x3c */
    float Scale;   /* 0x54 */
    uint Flags;   /* 0x58 */
};
RS3D_CHECK_SIZE(cutscene_type, 0x5c);
RS3D_CHECK_OFFSET(cutscene_type, Path, 0x0);
RS3D_CHECK_OFFSET(cutscene_type, Name, 0x20);
RS3D_CHECK_OFFSET(cutscene_type, LodDist, 0x30);
RS3D_CHECK_OFFSET(cutscene_type, AnimName, 0x3c);
RS3D_CHECK_OFFSET(cutscene_type, Scale, 0x54);
RS3D_CHECK_OFFSET(cutscene_type, Flags, 0x58);

struct cutscene_wing_rot {
    float Angle;   /* 0x0 */
    float Target;   /* 0x4 */
    float StartTime;   /* 0x8 */
    float EndTime;   /* 0xc */
    ushort Obj;   /* 0x10 */
    uchar Active;   /* 0x12 */
    unsigned char _gap_0x13[1];
};
RS3D_CHECK_SIZE(cutscene_wing_rot, 0x14);
RS3D_CHECK_OFFSET(cutscene_wing_rot, Angle, 0x0);
RS3D_CHECK_OFFSET(cutscene_wing_rot, Target, 0x4);
RS3D_CHECK_OFFSET(cutscene_wing_rot, StartTime, 0x8);
RS3D_CHECK_OFFSET(cutscene_wing_rot, EndTime, 0xc);
RS3D_CHECK_OFFSET(cutscene_wing_rot, Obj, 0x10);
RS3D_CHECK_OFFSET(cutscene_wing_rot, Active, 0x12);

typedef int __cdecl datacmp_fn(void *p1, void *p2);

typedef datacmp_fn *datacmp;

struct dbs_database {
    char path[268];   /* 0x0 */
    void *file;   /* 0x10c */
    int record;   /* 0x110 */
    int count;   /* 0x114 */
    int capacity;   /* 0x118 */
    int num_offsets;   /* 0x11c */
    int *offsets;   /* 0x120 */
};
RS3D_CHECK_SIZE(dbs_database, 0x124);
RS3D_CHECK_OFFSET(dbs_database, path, 0x0);
RS3D_CHECK_OFFSET(dbs_database, file, 0x10c);
RS3D_CHECK_OFFSET(dbs_database, record, 0x110);
RS3D_CHECK_OFFSET(dbs_database, count, 0x114);
RS3D_CHECK_OFFSET(dbs_database, capacity, 0x118);
RS3D_CHECK_OFFSET(dbs_database, num_offsets, 0x11c);
RS3D_CHECK_OFFSET(dbs_database, offsets, 0x120);

typedef uint __cdecl debug_services_getflags_fn(void);

typedef char * __cdecl debug_services_info_fn(int index);

typedef void __cdecl debug_services_setflags_fn(uint flags);

struct debug_services {
    debug_services_info_fn *info;   /* 0x0 */
    debug_services_setflags_fn *setflags;   /* 0x4 */
    debug_services_getflags_fn *getflags;   /* 0x8 */
};
RS3D_CHECK_SIZE(debug_services, 0xc);
RS3D_CHECK_OFFSET(debug_services, info, 0x0);
RS3D_CHECK_OFFSET(debug_services, setflags, 0x4);
RS3D_CHECK_OFFSET(debug_services, getflags, 0x8);

struct demo_frame {
    float dt;   /* 0x0 */
    ushort buttons;   /* 0x4 */
    short x;   /* 0x6 */
    short y;   /* 0x8 */
    unsigned char _gap_0xa[2];
};
RS3D_CHECK_SIZE(demo_frame, 0xc);
RS3D_CHECK_OFFSET(demo_frame, dt, 0x0);
RS3D_CHECK_OFFSET(demo_frame, buttons, 0x4);
RS3D_CHECK_OFFSET(demo_frame, x, 0x6);
RS3D_CHECK_OFFSET(demo_frame, y, 0x8);

typedef void __cdecl dialog_services_bar_close_fn(void *bar);

typedef void * __cdecl dialog_services_bar_open_fn(void *style, char *title, char *button, int key);

typedef int __cdecl dialog_services_bar_update_fn(void *bar, int value, int total, char *format, ...);

typedef int __cdecl dialog_services_form_fn(void *style, gui_form_desc *form);

typedef int __cdecl dialog_services_get_alnum_fn(void *style, char *title, int max_len, char *out, char *text);

typedef int __cdecl dialog_services_get_choice_fn(void *style, char *title, int count, char **labels, int *values);

typedef uint __cdecl dialog_services_get_edit_fn(void *style, char *title, int max_lines, char **text, char *initial);

typedef uint __cdecl dialog_services_get_file_fn(void *style, char *title, char *dir_out, char *name_out, gui_file_filter *filter, char *dir, char *name);

typedef char * __cdecl dialog_services_get_list_text_fn(int index);

typedef dialog_services_get_list_text_fn *dialog_services_get_list_text;

typedef uint __cdecl dialog_services_get_list_fn(void *style, char *title, int count, int row_lines, int *selection, dialog_services_get_list_text text_proc);

typedef int __cdecl dialog_services_get_number_fn(void *style, char *title, int max_len, char *out, char *text);

typedef int __cdecl dialog_services_get_string_fn(void *style, char *title, int max_len, char *out, char *text);

typedef uint __cdecl dialog_services_get_values_fn(void *style, char *title, int count, ...);

typedef int __cdecl dialog_services_request_fn(void *style, char *title, char *button1, char *button2, char *button3, int key1, int key2, int key3, char *format, ...);

struct dialog_services {
    dialog_services_get_file_fn *get_file;   /* 0x0 */
    dialog_services_get_values_fn *get_values;   /* 0x4 */
    dialog_services_get_choice_fn *get_choice;   /* 0x8 */
    dialog_services_request_fn *request;   /* 0xc */
    dialog_services_get_string_fn *get_string;   /* 0x10 */
    dialog_services_get_alnum_fn *get_alnum;   /* 0x14 */
    dialog_services_get_number_fn *get_number;   /* 0x18 */
    dialog_services_get_edit_fn *get_edit;   /* 0x1c */
    dialog_services_get_list_fn *get_list;   /* 0x20 */
    dialog_services_form_fn *form;   /* 0x24 */
    dialog_services_bar_open_fn *bar_open;   /* 0x28 */
    dialog_services_bar_update_fn *bar_update;   /* 0x2c */
    dialog_services_bar_close_fn *bar_close;   /* 0x30 */
};
RS3D_CHECK_SIZE(dialog_services, 0x34);
RS3D_CHECK_OFFSET(dialog_services, get_file, 0x0);
RS3D_CHECK_OFFSET(dialog_services, get_values, 0x4);
RS3D_CHECK_OFFSET(dialog_services, get_choice, 0x8);
RS3D_CHECK_OFFSET(dialog_services, request, 0xc);
RS3D_CHECK_OFFSET(dialog_services, get_string, 0x10);
RS3D_CHECK_OFFSET(dialog_services, get_alnum, 0x14);
RS3D_CHECK_OFFSET(dialog_services, get_number, 0x18);
RS3D_CHECK_OFFSET(dialog_services, get_edit, 0x1c);
RS3D_CHECK_OFFSET(dialog_services, get_list, 0x20);
RS3D_CHECK_OFFSET(dialog_services, form, 0x24);
RS3D_CHECK_OFFSET(dialog_services, bar_open, 0x28);
RS3D_CHECK_OFFSET(dialog_services, bar_update, 0x2c);
RS3D_CHECK_OFFSET(dialog_services, bar_close, 0x30);

typedef int __cdecl directory_services_exists_fn(char *name);

typedef int __cdecl directory_services_get_cwd_fn(char *buf, int maxlen);

typedef int __cdecl directory_services_get_drives_fn(char *drives, int max_drives, int param_3);

typedef int __cdecl directory_services_get_parent_fn(char *dest, char *path);

typedef int __cdecl directory_services_list_fn(char *dir, char *names, int max_names, char *pattern, uint flags);

typedef void __cdecl directory_services_make_dir_fn(char *name);

typedef void __cdecl directory_services_remove_fn(char *name);

typedef void __cdecl directory_services_rename_fn(char *old_name, char *new_name);

typedef int __cdecl directory_services_resolve_fn(char *dest, char *base, char *path, int maxlen);

struct directory_services {
    directory_services_list_fn *list;   /* 0x0 */
    directory_services_get_cwd_fn *get_cwd;   /* 0x4 */
    directory_services_get_parent_fn *get_parent;   /* 0x8 */
    directory_services_resolve_fn *resolve;   /* 0xc */
    directory_services_get_drives_fn *get_drives;   /* 0x10 */
    directory_services_exists_fn *exists;   /* 0x14 */
    directory_services_rename_fn *rename;   /* 0x18 */
    directory_services_remove_fn *remove;   /* 0x1c */
    directory_services_make_dir_fn *make_dir;   /* 0x20 */
};
RS3D_CHECK_SIZE(directory_services, 0x24);
RS3D_CHECK_OFFSET(directory_services, list, 0x0);
RS3D_CHECK_OFFSET(directory_services, get_cwd, 0x4);
RS3D_CHECK_OFFSET(directory_services, get_parent, 0x8);
RS3D_CHECK_OFFSET(directory_services, resolve, 0xc);
RS3D_CHECK_OFFSET(directory_services, get_drives, 0x10);
RS3D_CHECK_OFFSET(directory_services, exists, 0x14);
RS3D_CHECK_OFFSET(directory_services, rename, 0x18);
RS3D_CHECK_OFFSET(directory_services, remove, 0x1c);
RS3D_CHECK_OFFSET(directory_services, make_dir, 0x20);

typedef void __cdecl file_services_close_fn(void *file);

typedef int __cdecl file_services_eof_fn(void *file);

typedef void __cdecl file_services_flush_fn(void *file);

typedef int __cdecl file_services_getc_fn(void *file);

typedef char * __cdecl file_services_gets_fn(void *file, char *buf, int size);

typedef int __cdecl file_services_length_fn(void *file);

typedef void * __cdecl file_services_open_fn(char *name, char *mode);

typedef void __cdecl file_services_printf_fn(void *file, char *format, ...);

typedef int __cdecl file_services_putc_fn(void *file, int c);

typedef int __cdecl file_services_read_fn(void *file, void *buf, int count);

typedef void __cdecl file_services_seek_fn(void *file, int offset, int whence);

typedef int __cdecl file_services_tell_fn(void *file);

typedef int __cdecl file_services_write_fn(void *file, void *buf, int count);

struct file_services {
    file_services_open_fn *open;   /* 0x0 */
    file_services_close_fn *close;   /* 0x4 */
    file_services_read_fn *read;   /* 0x8 */
    file_services_write_fn *write;   /* 0xc */
    file_services_tell_fn *tell;   /* 0x10 */
    file_services_seek_fn *seek;   /* 0x14 */
    file_services_flush_fn *flush;   /* 0x18 */
    file_services_length_fn *length;   /* 0x1c */
    file_services_gets_fn *gets;   /* 0x20 */
    file_services_eof_fn *eof;   /* 0x24 */
    file_services_printf_fn *printf;   /* 0x28 */
    file_services_getc_fn *getc;   /* 0x2c */
    file_services_putc_fn *putc;   /* 0x30 */
};
RS3D_CHECK_SIZE(file_services, 0x34);
RS3D_CHECK_OFFSET(file_services, open, 0x0);
RS3D_CHECK_OFFSET(file_services, close, 0x4);
RS3D_CHECK_OFFSET(file_services, read, 0x8);
RS3D_CHECK_OFFSET(file_services, write, 0xc);
RS3D_CHECK_OFFSET(file_services, tell, 0x10);
RS3D_CHECK_OFFSET(file_services, seek, 0x14);
RS3D_CHECK_OFFSET(file_services, flush, 0x18);
RS3D_CHECK_OFFSET(file_services, length, 0x1c);
RS3D_CHECK_OFFSET(file_services, gets, 0x20);
RS3D_CHECK_OFFSET(file_services, eof, 0x24);
RS3D_CHECK_OFFSET(file_services, printf, 0x28);
RS3D_CHECK_OFFSET(file_services, getc, 0x2c);
RS3D_CHECK_OFFSET(file_services, putc, 0x30);

typedef void __cdecl filio_services_close_fn(void *file);

typedef void __cdecl filio_services_flush_fn(void *file);

typedef void * __cdecl filio_services_open_fn(char *name, char *mode);

typedef int __cdecl filio_services_read_fn(void *file, void *buf, int count);

typedef void __cdecl filio_services_seek_fn(void *file, int offset, int whence);

typedef int __cdecl filio_services_tell_fn(void *file);

typedef int __cdecl filio_services_write_fn(void *file, void *buf, int count);

struct filio_services {
    filio_services_open_fn *open;   /* 0x0 */
    filio_services_close_fn *close;   /* 0x4 */
    filio_services_read_fn *read;   /* 0x8 */
    filio_services_write_fn *write;   /* 0xc */
    filio_services_tell_fn *tell;   /* 0x10 */
    filio_services_seek_fn *seek;   /* 0x14 */
    filio_services_flush_fn *flush;   /* 0x18 */
};
RS3D_CHECK_SIZE(filio_services, 0x1c);
RS3D_CHECK_OFFSET(filio_services, open, 0x0);
RS3D_CHECK_OFFSET(filio_services, close, 0x4);
RS3D_CHECK_OFFSET(filio_services, read, 0x8);
RS3D_CHECK_OFFSET(filio_services, write, 0xc);
RS3D_CHECK_OFFSET(filio_services, tell, 0x10);
RS3D_CHECK_OFFSET(filio_services, seek, 0x14);
RS3D_CHECK_OFFSET(filio_services, flush, 0x18);

#pragma pack(push, 1)
struct fle_flic_chunk_header {
    int size;   /* 0x0 */
    short type;   /* 0x4 */
};
#pragma pack(pop)
RS3D_CHECK_SIZE(fle_flic_chunk_header, 0x6);
RS3D_CHECK_OFFSET(fle_flic_chunk_header, size, 0x0);
RS3D_CHECK_OFFSET(fle_flic_chunk_header, type, 0x4);

struct fle_flic_frame_header {
    int size;   /* 0x0 */
    short magic;   /* 0x4 */
    short chunks;   /* 0x6 */
    byte reserved[8];   /* 0x8 */
};
RS3D_CHECK_SIZE(fle_flic_frame_header, 0x10);
RS3D_CHECK_OFFSET(fle_flic_frame_header, size, 0x0);
RS3D_CHECK_OFFSET(fle_flic_frame_header, magic, 0x4);
RS3D_CHECK_OFFSET(fle_flic_frame_header, chunks, 0x6);
RS3D_CHECK_OFFSET(fle_flic_frame_header, reserved, 0x8);

#pragma pack(push, 1)
struct fle_flic_header {
    int size;   /* 0x0 */
    short magic;   /* 0x4 */
    short frames;   /* 0x6 */
    short width;   /* 0x8 */
    short height;   /* 0xa */
    short depth;   /* 0xc */
    short flags;   /* 0xe */
    int speed;   /* 0x10 */
    byte reserved1[2];   /* 0x14 */
    int created;   /* 0x16 */
    int creator;   /* 0x1a */
    int updated;   /* 0x1e */
    int updater;   /* 0x22 */
    short aspect_x;   /* 0x26 */
    short aspect_y;   /* 0x28 */
    byte reserved2[38];   /* 0x2a */
    int frame1_offset;   /* 0x50 */
    int frame2_offset;   /* 0x54 */
    byte reserved3[40];   /* 0x58 */
};
#pragma pack(pop)
RS3D_CHECK_SIZE(fle_flic_header, 0x80);
RS3D_CHECK_OFFSET(fle_flic_header, size, 0x0);
RS3D_CHECK_OFFSET(fle_flic_header, magic, 0x4);
RS3D_CHECK_OFFSET(fle_flic_header, frames, 0x6);
RS3D_CHECK_OFFSET(fle_flic_header, width, 0x8);
RS3D_CHECK_OFFSET(fle_flic_header, height, 0xa);
RS3D_CHECK_OFFSET(fle_flic_header, depth, 0xc);
RS3D_CHECK_OFFSET(fle_flic_header, flags, 0xe);
RS3D_CHECK_OFFSET(fle_flic_header, speed, 0x10);
RS3D_CHECK_OFFSET(fle_flic_header, reserved1, 0x14);
RS3D_CHECK_OFFSET(fle_flic_header, created, 0x16);
RS3D_CHECK_OFFSET(fle_flic_header, creator, 0x1a);
RS3D_CHECK_OFFSET(fle_flic_header, updated, 0x1e);
RS3D_CHECK_OFFSET(fle_flic_header, updater, 0x22);
RS3D_CHECK_OFFSET(fle_flic_header, aspect_x, 0x26);
RS3D_CHECK_OFFSET(fle_flic_header, aspect_y, 0x28);
RS3D_CHECK_OFFSET(fle_flic_header, reserved2, 0x2a);
RS3D_CHECK_OFFSET(fle_flic_header, frame1_offset, 0x50);
RS3D_CHECK_OFFSET(fle_flic_header, frame2_offset, 0x54);
RS3D_CHECK_OFFSET(fle_flic_header, reserved3, 0x58);

#pragma pack(push, 1)
struct fle_flic_handle {
    undefined4 field_0x0;   /* 0x0 */
    fle_flic_header header;   /* 0x4 */
    fle_flic_frame_header frame;   /* 0x84 */
    fle_flic_chunk_header chunk;   /* 0x94 */
    void *file;   /* 0x9a */
    int frame_index;   /* 0x9e */
    uint palette[256];   /* 0xa2 */
};
#pragma pack(pop)
RS3D_CHECK_SIZE(fle_flic_handle, 0x4a2);
RS3D_CHECK_OFFSET(fle_flic_handle, field_0x0, 0x0);
RS3D_CHECK_OFFSET(fle_flic_handle, header, 0x4);
RS3D_CHECK_OFFSET(fle_flic_handle, frame, 0x84);
RS3D_CHECK_OFFSET(fle_flic_handle, chunk, 0x94);
RS3D_CHECK_OFFSET(fle_flic_handle, file, 0x9a);
RS3D_CHECK_OFFSET(fle_flic_handle, frame_index, 0x9e);
RS3D_CHECK_OFFSET(fle_flic_handle, palette, 0xa2);

typedef int __cdecl flobdec_services_decode_fn(bitmap *dst, bitmap_clip_rect *clip, int x, int y, void *palette, void *frame, int size, int flags, int param_9, int param_10);

typedef int __cdecl flobdec_services_field_0x18_fn(void);

typedef int __cdecl flobdec_services_field_0x8_fn(void);

typedef uint __cdecl flobdec_services_get_id_fn(void);

typedef int __cdecl flobdec_services_get_info_fn(blocky16_frame_header *header, int what, int *p3, int *p4, int *width, int *height);

typedef char * __cdecl flobdec_services_info_fn(int what);

typedef void __cdecl flobdec_services_reset_fn(void);

typedef int __cdecl flobdec_services_setup_fn(void *chunk, int size);

struct flobdec_services {
    flobdec_services_info_fn *info;   /* 0x0 */
    flobdec_services_get_id_fn *get_id;   /* 0x4 */
    flobdec_services_field_0x8_fn *get_flags;   /* 0x8 */
    flobdec_services_reset_fn *reset;   /* 0xc */
    flobdec_services_setup_fn *setup;   /* 0x10 */
    flobdec_services_decode_fn *decode;   /* 0x14 */
    flobdec_services_field_0x18_fn *field_0x18;   /* 0x18 */
    flobdec_services_get_info_fn *get_info;   /* 0x1c */
};
RS3D_CHECK_SIZE(flobdec_services, 0x20);
RS3D_CHECK_OFFSET(flobdec_services, info, 0x0);
RS3D_CHECK_OFFSET(flobdec_services, get_id, 0x4);
RS3D_CHECK_OFFSET(flobdec_services, get_flags, 0x8);
RS3D_CHECK_OFFSET(flobdec_services, reset, 0xc);
RS3D_CHECK_OFFSET(flobdec_services, setup, 0x10);
RS3D_CHECK_OFFSET(flobdec_services, decode, 0x14);
RS3D_CHECK_OFFSET(flobdec_services, field_0x18, 0x18);
RS3D_CHECK_OFFSET(flobdec_services, get_info, 0x1c);

struct fly_obj {
    object_inst *Inst;   /* 0x0 */
    float Progress;   /* 0x4 */
    SND_EMITTER Sound;   /* 0x8 */
    uchar Volume;   /* 0x4c */
    unsigned char _gap_0x4d[3];
    hal_vec3 Pos;   /* 0x50 */
    hal_vec3 Rot;   /* 0x5c */
    hal_vec3 PrevPos;   /* 0x68 */
    hal_spline Route;   /* 0x74 */
    hal_vec3 RouteOffset;   /* 0x80 */
    CRAFT_FX_VARS *CraftFX;   /* 0x8c */
};
RS3D_CHECK_SIZE(fly_obj, 0x90);
RS3D_CHECK_OFFSET(fly_obj, Inst, 0x0);
RS3D_CHECK_OFFSET(fly_obj, Progress, 0x4);
RS3D_CHECK_OFFSET(fly_obj, Sound, 0x8);
RS3D_CHECK_OFFSET(fly_obj, Volume, 0x4c);
RS3D_CHECK_OFFSET(fly_obj, Pos, 0x50);
RS3D_CHECK_OFFSET(fly_obj, Rot, 0x5c);
RS3D_CHECK_OFFSET(fly_obj, PrevPos, 0x68);
RS3D_CHECK_OFFSET(fly_obj, Route, 0x74);
RS3D_CHECK_OFFSET(fly_obj, RouteOffset, 0x80);
RS3D_CHECK_OFFSET(fly_obj, CraftFX, 0x8c);

struct fonts_block {
    layer Layer;   /* 0x0 */
    ushort MatID;   /* 0x30 */
    ushort pad_32;   /* 0x32 */
};
RS3D_CHECK_SIZE(fonts_block, 0x34);
RS3D_CHECK_OFFSET(fonts_block, Layer, 0x0);
RS3D_CHECK_OFFSET(fonts_block, MatID, 0x30);
RS3D_CHECK_OFFSET(fonts_block, pad_32, 0x32);

struct fonts_fade {
    uchar Current;   /* 0x0 */
    char Dir;   /* 0x1 */
    ushort pad_2;   /* 0x2 */
    float Pos;   /* 0x4 */
    uchar FontID;   /* 0x8 */
    uchar LayerNum;   /* 0x9 */
    short X;   /* 0xa */
    short Y;   /* 0xc */
    uchar Speed;   /* 0xe */
    uchar pad_f;   /* 0xf */
    char *Text;   /* 0x10 */
    layer_pool *Pool;   /* 0x14 */
};
RS3D_CHECK_SIZE(fonts_fade, 0x18);
RS3D_CHECK_OFFSET(fonts_fade, Current, 0x0);
RS3D_CHECK_OFFSET(fonts_fade, Dir, 0x1);
RS3D_CHECK_OFFSET(fonts_fade, pad_2, 0x2);
RS3D_CHECK_OFFSET(fonts_fade, Pos, 0x4);
RS3D_CHECK_OFFSET(fonts_fade, FontID, 0x8);
RS3D_CHECK_OFFSET(fonts_fade, LayerNum, 0x9);
RS3D_CHECK_OFFSET(fonts_fade, X, 0xa);
RS3D_CHECK_OFFSET(fonts_fade, Y, 0xc);
RS3D_CHECK_OFFSET(fonts_fade, Speed, 0xe);
RS3D_CHECK_OFFSET(fonts_fade, pad_f, 0xf);
RS3D_CHECK_OFFSET(fonts_fade, Text, 0x10);
RS3D_CHECK_OFFSET(fonts_fade, Pool, 0x14);

struct layer_pos {
    short x;   /* 0x0 */
    short y;   /* 0x2 */
};
RS3D_CHECK_SIZE(layer_pos, 0x4);
RS3D_CHECK_OFFSET(layer_pos, x, 0x0);
RS3D_CHECK_OFFSET(layer_pos, y, 0x2);

struct fonts_font {
    ushort NumChars;   /* 0x0 */
    ushort CellWidth;   /* 0x2 */
    ushort CellHeight;   /* 0x4 */
    ushort Height;   /* 0x6 */
    short CharSpacing;   /* 0x8 */
    short LineSpacing;   /* 0xa */
    uchar *Chars;   /* 0xc */
    char *Name;   /* 0x10 */
    uchar FixedWidth;   /* 0x14 */
    uchar pad_15[3];   /* 0x15 */
    uchar *Widths;   /* 0x18 */
    char SpaceAdjust;   /* 0x1c */
    uchar NumMipmaps;   /* 0x1d */
    uchar HasAlpha;   /* 0x1e */
    uchar HasSolid;   /* 0x1f */
    uchar *Mapping;   /* 0x20 */
    ushort *MaterialIDs_ALPHA;   /* 0x24 */
    ushort *MaterialIDs_SOLID;   /* 0x28 */
    ushort MaxLayers;   /* 0x2c */
    ushort pad_2e;   /* 0x2e */
    uint PrintedLayers;   /* 0x30 */
    layer *Layers[20];   /* 0x34 */
    uchar LayerSolid[20];   /* 0x84 */
    layer_pos LayerPos[20];   /* 0x98 */
    ushort MaxLen;   /* 0xe8 */
    ushort pad_ea;   /* 0xea */
    layer_pos *OffsetPool;   /* 0xec */
    ushort *MaterialPool;   /* 0xf0 */
    layer_pool *Pool;   /* 0xf4 */
    char Letter;   /* 0xf8 */
    uchar pad_f9[3];   /* 0xf9 */
    ushort *TabStops;   /* 0xfc */
    short NumTabStops;   /* 0x100 */
    uchar UseSolid;   /* 0x102 */
    uchar pad_103;   /* 0x103 */
    uint field_104;   /* 0x104 */
};
RS3D_CHECK_SIZE(fonts_font, 0x108);
RS3D_CHECK_OFFSET(fonts_font, NumChars, 0x0);
RS3D_CHECK_OFFSET(fonts_font, CellWidth, 0x2);
RS3D_CHECK_OFFSET(fonts_font, CellHeight, 0x4);
RS3D_CHECK_OFFSET(fonts_font, Height, 0x6);
RS3D_CHECK_OFFSET(fonts_font, CharSpacing, 0x8);
RS3D_CHECK_OFFSET(fonts_font, LineSpacing, 0xa);
RS3D_CHECK_OFFSET(fonts_font, Chars, 0xc);
RS3D_CHECK_OFFSET(fonts_font, Name, 0x10);
RS3D_CHECK_OFFSET(fonts_font, FixedWidth, 0x14);
RS3D_CHECK_OFFSET(fonts_font, pad_15, 0x15);
RS3D_CHECK_OFFSET(fonts_font, Widths, 0x18);
RS3D_CHECK_OFFSET(fonts_font, SpaceAdjust, 0x1c);
RS3D_CHECK_OFFSET(fonts_font, NumMipmaps, 0x1d);
RS3D_CHECK_OFFSET(fonts_font, HasAlpha, 0x1e);
RS3D_CHECK_OFFSET(fonts_font, HasSolid, 0x1f);
RS3D_CHECK_OFFSET(fonts_font, Mapping, 0x20);
RS3D_CHECK_OFFSET(fonts_font, MaterialIDs_ALPHA, 0x24);
RS3D_CHECK_OFFSET(fonts_font, MaterialIDs_SOLID, 0x28);
RS3D_CHECK_OFFSET(fonts_font, MaxLayers, 0x2c);
RS3D_CHECK_OFFSET(fonts_font, pad_2e, 0x2e);
RS3D_CHECK_OFFSET(fonts_font, PrintedLayers, 0x30);
RS3D_CHECK_OFFSET(fonts_font, Layers, 0x34);
RS3D_CHECK_OFFSET(fonts_font, LayerSolid, 0x84);
RS3D_CHECK_OFFSET(fonts_font, LayerPos, 0x98);
RS3D_CHECK_OFFSET(fonts_font, MaxLen, 0xe8);
RS3D_CHECK_OFFSET(fonts_font, pad_ea, 0xea);
RS3D_CHECK_OFFSET(fonts_font, OffsetPool, 0xec);
RS3D_CHECK_OFFSET(fonts_font, MaterialPool, 0xf0);
RS3D_CHECK_OFFSET(fonts_font, Pool, 0xf4);
RS3D_CHECK_OFFSET(fonts_font, Letter, 0xf8);
RS3D_CHECK_OFFSET(fonts_font, pad_f9, 0xf9);
RS3D_CHECK_OFFSET(fonts_font, TabStops, 0xfc);
RS3D_CHECK_OFFSET(fonts_font, NumTabStops, 0x100);
RS3D_CHECK_OFFSET(fonts_font, UseSolid, 0x102);
RS3D_CHECK_OFFSET(fonts_font, pad_103, 0x103);
RS3D_CHECK_OFFSET(fonts_font, field_104, 0x104);

struct fonts_glow {
    layer Layer;   /* 0x0 */
    float Time;   /* 0x30 */
    float GlowTime;   /* 0x34 */
    float Scale;   /* 0x38 */
    uchar FontID;   /* 0x3c */
    uchar LayerNum;   /* 0x3d */
    ushort NumShown;   /* 0x3e */
    short X;   /* 0x40 */
    short Y;   /* 0x42 */
    short NumChars;   /* 0x44 */
    uchar Rate;   /* 0x46 */
    uchar GlowLen;   /* 0x47 */
    uchar Alpha;   /* 0x48 */
    uchar pad_49;   /* 0x49 */
    layer_pos Offsets[256];   /* 0x4a */
    ushort pad_44a;   /* 0x44a */
    fonts_block *Block;   /* 0x44c */
    layer_pool *Pool;   /* 0x450 */
    uchar Erasing;   /* 0x454 */
    uchar Typed;   /* 0x455 */
    uchar Active;   /* 0x456 */
    uchar pad_457;   /* 0x457 */
};
RS3D_CHECK_SIZE(fonts_glow, 0x458);
RS3D_CHECK_OFFSET(fonts_glow, Layer, 0x0);
RS3D_CHECK_OFFSET(fonts_glow, Time, 0x30);
RS3D_CHECK_OFFSET(fonts_glow, GlowTime, 0x34);
RS3D_CHECK_OFFSET(fonts_glow, Scale, 0x38);
RS3D_CHECK_OFFSET(fonts_glow, FontID, 0x3c);
RS3D_CHECK_OFFSET(fonts_glow, LayerNum, 0x3d);
RS3D_CHECK_OFFSET(fonts_glow, NumShown, 0x3e);
RS3D_CHECK_OFFSET(fonts_glow, X, 0x40);
RS3D_CHECK_OFFSET(fonts_glow, Y, 0x42);
RS3D_CHECK_OFFSET(fonts_glow, NumChars, 0x44);
RS3D_CHECK_OFFSET(fonts_glow, Rate, 0x46);
RS3D_CHECK_OFFSET(fonts_glow, GlowLen, 0x47);
RS3D_CHECK_OFFSET(fonts_glow, Alpha, 0x48);
RS3D_CHECK_OFFSET(fonts_glow, pad_49, 0x49);
RS3D_CHECK_OFFSET(fonts_glow, Offsets, 0x4a);
RS3D_CHECK_OFFSET(fonts_glow, pad_44a, 0x44a);
RS3D_CHECK_OFFSET(fonts_glow, Block, 0x44c);
RS3D_CHECK_OFFSET(fonts_glow, Pool, 0x450);
RS3D_CHECK_OFFSET(fonts_glow, Erasing, 0x454);
RS3D_CHECK_OFFSET(fonts_glow, Typed, 0x455);
RS3D_CHECK_OFFSET(fonts_glow, Active, 0x456);
RS3D_CHECK_OFFSET(fonts_glow, pad_457, 0x457);

typedef short __cdecl fonts_indent_fn_func(short y);   /* the database's `fonts_indent_fn` */

typedef fonts_indent_fn_func *fonts_indent_fn;

typedef void __cdecl free_func_func(voidpf opaque, voidpf address);   /* the database's `free_func` */

typedef free_func_func *free_func;

typedef void __cdecl game_event_callback_fn(void);

typedef game_event_callback_fn *game_event_callback;

struct game_event_cond {
    byte Flag;   /* 0x0 */
    byte State;   /* 0x1 */
    byte Counter;   /* 0x2 */
    byte CounterLT;   /* 0x3 */
};
RS3D_CHECK_SIZE(game_event_cond, 0x4);
RS3D_CHECK_OFFSET(game_event_cond, Flag, 0x0);
RS3D_CHECK_OFFSET(game_event_cond, State, 0x1);
RS3D_CHECK_OFFSET(game_event_cond, Counter, 0x2);
RS3D_CHECK_OFFSET(game_event_cond, CounterLT, 0x3);

union game_event_trigger {
    game_event_cond Cond;
    float Time;
};
RS3D_CHECK_SIZE(game_event_trigger, 0x4);

struct game_event {
    game_event_callback Func;   /* 0x0 */
    game_event_trigger Trigger;   /* 0x4 */
    int Value;   /* 0x8 */
    byte IsTimer;   /* 0xc */
    byte FuncType;   /* 0xd */
    byte InUse;   /* 0xe */
    unsigned char _gap_0xf[1];
};
RS3D_CHECK_SIZE(game_event, 0x10);
RS3D_CHECK_OFFSET(game_event, Func, 0x0);
RS3D_CHECK_OFFSET(game_event, Trigger, 0x4);
RS3D_CHECK_OFFSET(game_event, Value, 0x8);
RS3D_CHECK_OFFSET(game_event, IsTimer, 0xc);
RS3D_CHECK_OFFSET(game_event, FuncType, 0xd);
RS3D_CHECK_OFFSET(game_event, InUse, 0xe);

typedef int __cdecl game_loop_request_fn(int request, float dt);

typedef game_loop_request_fn *game_loop_request_handler;

struct game_loop_request {
    byte id;   /* 0x0 */
    byte pad_1[3];   /* 0x1 */
    game_loop_request_handler handler;   /* 0x4 */
};
RS3D_CHECK_SIZE(game_loop_request, 0x8);
RS3D_CHECK_OFFSET(game_loop_request, id, 0x0);
RS3D_CHECK_OFFSET(game_loop_request, pad_1, 0x1);
RS3D_CHECK_OFFSET(game_loop_request, handler, 0x4);

typedef int game_loop_state_id;   /* enum, 4 bytes */
enum {
    GAME_LOOP_PLAYING = 0,
    GAME_LOOP_RESTART = 1,
    GAME_LOOP_COMPLETE = 3,
    GAME_LOOP_FAILED = 4,
    GAME_LOOP_PAUSED = 5,
    GAME_LOOP_EXIT = 6,
    GAME_LOOP_CUT_SCENE = 7
};

struct game_progress {
    char lives[1];   /* 0x0 */
    uchar rank[1];   /* 0x1 */
    uchar scnd_type[1];   /* 0x2 */
    uchar scnd_ammo[1];   /* 0x3 */
    uchar outcome;   /* 0x4 */
    uchar objectives_complete;   /* 0x5 */
    uchar objectives_hidden;   /* 0x6 */
    uchar num_objectives;   /* 0x7 */
    uint upgrades;   /* 0x8 */
    uchar level_medals[19];   /* 0xc */
    uchar max_level;   /* 0x1f */
    uchar first_start;   /* 0x20 */
    uchar game_started;   /* 0x21 */
    uchar show_hiscores;   /* 0x22 */
    uchar field_0x23;   /* 0x23 */
    uchar slot_id;   /* 0x24 */
    uchar show_ending;   /* 0x25 */
    unsigned char _gap_0x26[2];
};
RS3D_CHECK_SIZE(game_progress, 0x28);
RS3D_CHECK_OFFSET(game_progress, lives, 0x0);
RS3D_CHECK_OFFSET(game_progress, rank, 0x1);
RS3D_CHECK_OFFSET(game_progress, scnd_type, 0x2);
RS3D_CHECK_OFFSET(game_progress, scnd_ammo, 0x3);
RS3D_CHECK_OFFSET(game_progress, outcome, 0x4);
RS3D_CHECK_OFFSET(game_progress, objectives_complete, 0x5);
RS3D_CHECK_OFFSET(game_progress, objectives_hidden, 0x6);
RS3D_CHECK_OFFSET(game_progress, num_objectives, 0x7);
RS3D_CHECK_OFFSET(game_progress, upgrades, 0x8);
RS3D_CHECK_OFFSET(game_progress, level_medals, 0xc);
RS3D_CHECK_OFFSET(game_progress, max_level, 0x1f);
RS3D_CHECK_OFFSET(game_progress, first_start, 0x20);
RS3D_CHECK_OFFSET(game_progress, game_started, 0x21);
RS3D_CHECK_OFFSET(game_progress, show_hiscores, 0x22);
RS3D_CHECK_OFFSET(game_progress, field_0x23, 0x23);
RS3D_CHECK_OFFSET(game_progress, slot_id, 0x24);
RS3D_CHECK_OFFSET(game_progress, show_ending, 0x25);

typedef int __cdecl game_services_ApplicationRun_fn(int argc, char **argv);

typedef int __cdecl game_services_GetGameData_fn(int kind, int p2, int p3, int p4, void *dst);

typedef int __cdecl game_services_GetHighScores_fn(void *p1);

typedef int __cdecl game_services_GetSavedGames_fn(void *p1);

typedef int __cdecl game_services_PauseGame_fn(void);

typedef int __cdecl game_services_SetGameData_fn(int kind, int p2, int p3, int p4, int value);

typedef int __cdecl game_services_SetHighScore_fn(int p1, int p2, int p3, int p4);

typedef int __cdecl game_services_SetSavedGame_fn(int p1, int p2, int p3);

typedef int __cdecl game_services_StartGame_fn(void);

typedef int __cdecl game_services_UpdateExplanationLine_fn(char *name);

typedef int __cdecl game_services_field_0x24_fn(void);

struct game_services {
    game_services_StartGame_fn *StartGame;   /* 0x0 */
    game_services_PauseGame_fn *PauseGame;   /* 0x4 */
    game_services_GetSavedGames_fn *GetSavedGames;   /* 0x8 */
    game_services_SetSavedGame_fn *SetSavedGame;   /* 0xc */
    game_services_GetHighScores_fn *GetHighScores;   /* 0x10 */
    game_services_SetHighScore_fn *SetHighScore;   /* 0x14 */
    game_services_GetGameData_fn *GetGameData;   /* 0x18 */
    game_services_SetGameData_fn *SetGameData;   /* 0x1c */
    game_services_ApplicationRun_fn *ApplicationRun;   /* 0x20 */
    game_services_field_0x24_fn *QuitGame;   /* 0x24 */
    game_services_UpdateExplanationLine_fn *UpdateExplanationLine;   /* 0x28 */
};
RS3D_CHECK_SIZE(game_services, 0x2c);
RS3D_CHECK_OFFSET(game_services, StartGame, 0x0);
RS3D_CHECK_OFFSET(game_services, PauseGame, 0x4);
RS3D_CHECK_OFFSET(game_services, GetSavedGames, 0x8);
RS3D_CHECK_OFFSET(game_services, SetSavedGame, 0xc);
RS3D_CHECK_OFFSET(game_services, GetHighScores, 0x10);
RS3D_CHECK_OFFSET(game_services, SetHighScore, 0x14);
RS3D_CHECK_OFFSET(game_services, GetGameData, 0x18);
RS3D_CHECK_OFFSET(game_services, SetGameData, 0x1c);
RS3D_CHECK_OFFSET(game_services, ApplicationRun, 0x20);
RS3D_CHECK_OFFSET(game_services, QuitGame, 0x24);
RS3D_CHECK_OFFSET(game_services, UpdateExplanationLine, 0x28);

struct game_state {
    uchar Level;   /* 0x0 */
    uchar Craft;   /* 0x1 */
    uchar Difficulty;   /* 0x2 */
    uchar Weapon;   /* 0x3 */
    uchar SlotId;   /* 0x4 */
    uchar ControlSet;   /* 0x5 */
    uchar Language;   /* 0x6 */
    char Name[21];   /* 0x7 */
    uint Options[1];   /* 0x1c */
    uint Flags;   /* 0x20 */
    uchar DemoId;   /* 0x24 */
    uchar DemoRound;   /* 0x25 */
    uchar NoController;   /* 0x26 */
    unsigned char _gap_0x27[1];
    uint Cheats[2];   /* 0x28 */
    uchar Volumes[3];   /* 0x30 */
    uchar expansion_pak;   /* 0x33 */
    uchar HighScorePlace;   /* 0x34 */
    unsigned char _gap_0x35[3];
    uint naboo_color_scale;   /* 0x38 */
    uchar field_0x3c;   /* 0x3c */
    uchar CutsceneType;   /* 0x3d */
    unsigned char _gap_0x3e[2];
};
RS3D_CHECK_SIZE(game_state, 0x40);
RS3D_CHECK_OFFSET(game_state, Level, 0x0);
RS3D_CHECK_OFFSET(game_state, Craft, 0x1);
RS3D_CHECK_OFFSET(game_state, Difficulty, 0x2);
RS3D_CHECK_OFFSET(game_state, Weapon, 0x3);
RS3D_CHECK_OFFSET(game_state, SlotId, 0x4);
RS3D_CHECK_OFFSET(game_state, ControlSet, 0x5);
RS3D_CHECK_OFFSET(game_state, Language, 0x6);
RS3D_CHECK_OFFSET(game_state, Name, 0x7);
RS3D_CHECK_OFFSET(game_state, Options, 0x1c);
RS3D_CHECK_OFFSET(game_state, Flags, 0x20);
RS3D_CHECK_OFFSET(game_state, DemoId, 0x24);
RS3D_CHECK_OFFSET(game_state, DemoRound, 0x25);
RS3D_CHECK_OFFSET(game_state, NoController, 0x26);
RS3D_CHECK_OFFSET(game_state, Cheats, 0x28);
RS3D_CHECK_OFFSET(game_state, Volumes, 0x30);
RS3D_CHECK_OFFSET(game_state, expansion_pak, 0x33);
RS3D_CHECK_OFFSET(game_state, HighScorePlace, 0x34);
RS3D_CHECK_OFFSET(game_state, naboo_color_scale, 0x38);
RS3D_CHECK_OFFSET(game_state, field_0x3c, 0x3c);
RS3D_CHECK_OFFSET(game_state, CutsceneType, 0x3d);

struct gsys_cache_block {
    gsys_cache_block *next;   /* 0x0 */
    gsys_cache_block *prev;   /* 0x4 */
    uint size;   /* 0x8 */
    void **owner;   /* 0xc */
};
RS3D_CHECK_SIZE(gsys_cache_block, 0x10);
RS3D_CHECK_OFFSET(gsys_cache_block, next, 0x0);
RS3D_CHECK_OFFSET(gsys_cache_block, prev, 0x4);
RS3D_CHECK_OFFSET(gsys_cache_block, size, 0x8);
RS3D_CHECK_OFFSET(gsys_cache_block, owner, 0xc);

struct gsys_cpuinfo {
    uint field_0x0;   /* 0x0 */
    ushort mhz;   /* 0x4 */
    byte cpu_type;   /* 0x6 */
    byte num_processors;   /* 0x7 */
};
RS3D_CHECK_SIZE(gsys_cpuinfo, 0x8);
RS3D_CHECK_OFFSET(gsys_cpuinfo, field_0x0, 0x0);
RS3D_CHECK_OFFSET(gsys_cpuinfo, mhz, 0x4);
RS3D_CHECK_OFFSET(gsys_cpuinfo, cpu_type, 0x6);
RS3D_CHECK_OFFSET(gsys_cpuinfo, num_processors, 0x7);

struct gsys_ffeffectinfo {
    uchar type;   /* 0x0 */
    uchar pad;   /* 0x1 */
    uchar flags;   /* 0x2 */
    uchar pad2;   /* 0x3 */
    GUID guid;   /* 0x4 */
    char name[256];   /* 0x14 */
};
RS3D_CHECK_SIZE(gsys_ffeffectinfo, 0x114);
RS3D_CHECK_OFFSET(gsys_ffeffectinfo, type, 0x0);
RS3D_CHECK_OFFSET(gsys_ffeffectinfo, pad, 0x1);
RS3D_CHECK_OFFSET(gsys_ffeffectinfo, flags, 0x2);
RS3D_CHECK_OFFSET(gsys_ffeffectinfo, pad2, 0x3);
RS3D_CHECK_OFFSET(gsys_ffeffectinfo, guid, 0x4);
RS3D_CHECK_OFFSET(gsys_ffeffectinfo, name, 0x14);

struct gsys_ffentry {
    int handle;   /* 0x0 */
    uchar field_0x4[8];   /* 0x4 */
};
RS3D_CHECK_SIZE(gsys_ffentry, 0xc);
RS3D_CHECK_OFFSET(gsys_ffentry, handle, 0x0);
RS3D_CHECK_OFFSET(gsys_ffentry, field_0x4, 0x4);

struct gsys_ffplay {
    craft_ff_effect *params;   /* 0x0 */
    LPDIRECTINPUTDEVICE2A device;   /* 0x4 */
    uchar joystick;   /* 0x8 */
    uchar pad[3];   /* 0x9 */
};
RS3D_CHECK_SIZE(gsys_ffplay, 0xc);
RS3D_CHECK_OFFSET(gsys_ffplay, params, 0x0);
RS3D_CHECK_OFFSET(gsys_ffplay, device, 0x4);
RS3D_CHECK_OFFSET(gsys_ffplay, joystick, 0x8);
RS3D_CHECK_OFFSET(gsys_ffplay, pad, 0x9);

struct gsys_ffslot {
    uchar field0_0x0;   /* 0x0 */
    uchar pad[3];   /* 0x1 */
    int handle;   /* 0x4 */
    gsys_ffplay *play;   /* 0x8 */
};
RS3D_CHECK_SIZE(gsys_ffslot, 0xc);
RS3D_CHECK_OFFSET(gsys_ffslot, field0_0x0, 0x0);
RS3D_CHECK_OFFSET(gsys_ffslot, pad, 0x1);
RS3D_CHECK_OFFSET(gsys_ffslot, handle, 0x4);
RS3D_CHECK_OFFSET(gsys_ffslot, play, 0x8);

struct gsys_file {
    char name[256];   /* 0x0 */
    HANDLE handle;   /* 0x100 */
    DWORD pos;   /* 0x104 */
    uchar used;   /* 0x108 */
    uchar open;   /* 0x109 */
    uchar read;   /* 0x10a */
    uchar write;   /* 0x10b */
    uchar binary;   /* 0x10c */
    uchar verbose;   /* 0x10d */
    uchar pad[2];   /* 0x10e */
};
RS3D_CHECK_SIZE(gsys_file, 0x110);
RS3D_CHECK_OFFSET(gsys_file, name, 0x0);
RS3D_CHECK_OFFSET(gsys_file, handle, 0x100);
RS3D_CHECK_OFFSET(gsys_file, pos, 0x104);
RS3D_CHECK_OFFSET(gsys_file, used, 0x108);
RS3D_CHECK_OFFSET(gsys_file, open, 0x109);
RS3D_CHECK_OFFSET(gsys_file, read, 0x10a);
RS3D_CHECK_OFFSET(gsys_file, write, 0x10b);
RS3D_CHECK_OFFSET(gsys_file, binary, 0x10c);
RS3D_CHECK_OFFSET(gsys_file, verbose, 0x10d);
RS3D_CHECK_OFFSET(gsys_file, pad, 0x10e);

struct gsys_joyinfo {
    uchar present;   /* 0x0 */
    uchar type;   /* 0x1 */
    ushort axes;   /* 0x2 */
    uchar buttons;   /* 0x4 */
    uchar povs;   /* 0x5 */
    uchar ff;   /* 0x6 */
    char name[256];   /* 0x7 */
    uchar pad;   /* 0x107 */
};
RS3D_CHECK_SIZE(gsys_joyinfo, 0x108);
RS3D_CHECK_OFFSET(gsys_joyinfo, present, 0x0);
RS3D_CHECK_OFFSET(gsys_joyinfo, type, 0x1);
RS3D_CHECK_OFFSET(gsys_joyinfo, axes, 0x2);
RS3D_CHECK_OFFSET(gsys_joyinfo, buttons, 0x4);
RS3D_CHECK_OFFSET(gsys_joyinfo, povs, 0x5);
RS3D_CHECK_OFFSET(gsys_joyinfo, ff, 0x6);
RS3D_CHECK_OFFSET(gsys_joyinfo, name, 0x7);
RS3D_CHECK_OFFSET(gsys_joyinfo, pad, 0x107);

struct gsys_keyinfo {
    uchar present;   /* 0x0 */
    uchar type;   /* 0x1 */
    char name[256];   /* 0x2 */
};
RS3D_CHECK_SIZE(gsys_keyinfo, 0x102);
RS3D_CHECK_OFFSET(gsys_keyinfo, present, 0x0);
RS3D_CHECK_OFFSET(gsys_keyinfo, type, 0x1);
RS3D_CHECK_OFFSET(gsys_keyinfo, name, 0x2);

struct gsys_mouseinfo {
    uchar present;   /* 0x0 */
    uchar type;   /* 0x1 */
    uchar buttons;   /* 0x2 */
    char name[256];   /* 0x3 */
};
RS3D_CHECK_SIZE(gsys_mouseinfo, 0x103);
RS3D_CHECK_OFFSET(gsys_mouseinfo, present, 0x0);
RS3D_CHECK_OFFSET(gsys_mouseinfo, type, 0x1);
RS3D_CHECK_OFFSET(gsys_mouseinfo, buttons, 0x2);
RS3D_CHECK_OFFSET(gsys_mouseinfo, name, 0x3);

struct gsys_inputinfo {
    gsys_mouseinfo mouse;   /* 0x0 */
    uchar pad;   /* 0x103 */
    gsys_joyinfo joy[4];   /* 0x104 */
    gsys_keyinfo key;   /* 0x524 */
};
RS3D_CHECK_SIZE(gsys_inputinfo, 0x626);
RS3D_CHECK_OFFSET(gsys_inputinfo, mouse, 0x0);
RS3D_CHECK_OFFSET(gsys_inputinfo, pad, 0x103);
RS3D_CHECK_OFFSET(gsys_inputinfo, joy, 0x104);
RS3D_CHECK_OFFSET(gsys_inputinfo, key, 0x524);

struct gsys_joyff {
    uint count;   /* 0x0 */
    gsys_ffeffectinfo effects[64];   /* 0x4 */
    uchar ok;   /* 0x4504 */
    uchar pad[3];   /* 0x4505 */
    LPDIRECTINPUTEFFECT effect;   /* 0x4508 */
};
RS3D_CHECK_SIZE(gsys_joyff, 0x450c);
RS3D_CHECK_OFFSET(gsys_joyff, count, 0x0);
RS3D_CHECK_OFFSET(gsys_joyff, effects, 0x4);
RS3D_CHECK_OFFSET(gsys_joyff, ok, 0x4504);
RS3D_CHECK_OFFSET(gsys_joyff, pad, 0x4505);
RS3D_CHECK_OFFSET(gsys_joyff, effect, 0x4508);

struct gsys_joystate {
    uint buttons;   /* 0x0 */
    short x;   /* 0x4 */
    short y;   /* 0x6 */
    short z;   /* 0x8 */
    short rx;   /* 0xa */
    short ry;   /* 0xc */
    short rz;   /* 0xe */
    ushort axes;   /* 0x10 */
    ushort pov[4];   /* 0x12 */
    uchar valid;   /* 0x1a */
    uchar pad;   /* 0x1b */
};
RS3D_CHECK_SIZE(gsys_joystate, 0x1c);
RS3D_CHECK_OFFSET(gsys_joystate, buttons, 0x0);
RS3D_CHECK_OFFSET(gsys_joystate, x, 0x4);
RS3D_CHECK_OFFSET(gsys_joystate, y, 0x6);
RS3D_CHECK_OFFSET(gsys_joystate, z, 0x8);
RS3D_CHECK_OFFSET(gsys_joystate, rx, 0xa);
RS3D_CHECK_OFFSET(gsys_joystate, ry, 0xc);
RS3D_CHECK_OFFSET(gsys_joystate, rz, 0xe);
RS3D_CHECK_OFFSET(gsys_joystate, axes, 0x10);
RS3D_CHECK_OFFSET(gsys_joystate, pov, 0x12);
RS3D_CHECK_OFFSET(gsys_joystate, valid, 0x1a);
RS3D_CHECK_OFFSET(gsys_joystate, pad, 0x1b);

struct gsys_joystick {
    LPDIRECTINPUTDEVICEA device;   /* 0x0 */
    LPDIRECTINPUTDEVICE2A device2;   /* 0x4 */
    DIDEVICEINSTANCE_DX3A info;   /* 0x8 */
    DIDEVCAPS caps;   /* 0x238 */
    gsys_joyff ff;   /* 0x264 */
    ushort axes;   /* 0x4770 */
    uchar need_acquire;   /* 0x4772 */
    uchar pad;   /* 0x4773 */
};
RS3D_CHECK_SIZE(gsys_joystick, 0x4774);
RS3D_CHECK_OFFSET(gsys_joystick, device, 0x0);
RS3D_CHECK_OFFSET(gsys_joystick, device2, 0x4);
RS3D_CHECK_OFFSET(gsys_joystick, info, 0x8);
RS3D_CHECK_OFFSET(gsys_joystick, caps, 0x238);
RS3D_CHECK_OFFSET(gsys_joystick, ff, 0x264);
RS3D_CHECK_OFFSET(gsys_joystick, axes, 0x4770);
RS3D_CHECK_OFFSET(gsys_joystick, need_acquire, 0x4772);
RS3D_CHECK_OFFSET(gsys_joystick, pad, 0x4773);

struct gsys_keyevent {
    uint vkey;   /* 0x0 */
    ushort scancode;   /* 0x4 */
    uchar down;   /* 0x6 */
    uchar pad;   /* 0x7 */
};
RS3D_CHECK_SIZE(gsys_keyevent, 0x8);
RS3D_CHECK_OFFSET(gsys_keyevent, vkey, 0x0);
RS3D_CHECK_OFFSET(gsys_keyevent, scancode, 0x4);
RS3D_CHECK_OFFSET(gsys_keyevent, down, 0x6);
RS3D_CHECK_OFFSET(gsys_keyevent, pad, 0x7);

struct gsys_keystroke {
    uint vkey;   /* 0x0 */
    ushort code;   /* 0x4 */
    ushort pad;   /* 0x6 */
};
RS3D_CHECK_SIZE(gsys_keystroke, 0x8);
RS3D_CHECK_OFFSET(gsys_keystroke, vkey, 0x0);
RS3D_CHECK_OFFSET(gsys_keystroke, code, 0x4);
RS3D_CHECK_OFFSET(gsys_keystroke, pad, 0x6);

struct gsys_keystate {
    uchar valid;   /* 0x0 */
    uchar keys[256];   /* 0x1 */
    uchar count;   /* 0x101 */
    uchar pad[2];   /* 0x102 */
    gsys_keystroke strokes[64];   /* 0x104 */
};
RS3D_CHECK_SIZE(gsys_keystate, 0x304);
RS3D_CHECK_OFFSET(gsys_keystate, valid, 0x0);
RS3D_CHECK_OFFSET(gsys_keystate, keys, 0x1);
RS3D_CHECK_OFFSET(gsys_keystate, count, 0x101);
RS3D_CHECK_OFFSET(gsys_keystate, pad, 0x102);
RS3D_CHECK_OFFSET(gsys_keystate, strokes, 0x104);

struct gsys_mem_desc {
    void *caller;   /* 0x0 */
    HGLOBAL hmem;   /* 0x4 */
    gsys_mem_header *block;   /* 0x8 */
    uint size;   /* 0xc */
    ushort flags;   /* 0x10 */
    ushort index;   /* 0x12 */
    ushort next_free;   /* 0x14 */
    ushort prev_free;   /* 0x16 */
};
RS3D_CHECK_SIZE(gsys_mem_desc, 0x18);
RS3D_CHECK_OFFSET(gsys_mem_desc, caller, 0x0);
RS3D_CHECK_OFFSET(gsys_mem_desc, hmem, 0x4);
RS3D_CHECK_OFFSET(gsys_mem_desc, block, 0x8);
RS3D_CHECK_OFFSET(gsys_mem_desc, size, 0xc);
RS3D_CHECK_OFFSET(gsys_mem_desc, flags, 0x10);
RS3D_CHECK_OFFSET(gsys_mem_desc, index, 0x12);
RS3D_CHECK_OFFSET(gsys_mem_desc, next_free, 0x14);
RS3D_CHECK_OFFSET(gsys_mem_desc, prev_free, 0x16);

struct gsys_mem_header {
    gsys_mem_table *table;   /* 0x0 */
    gsys_mem_desc *desc;   /* 0x4 */
    uint guard[2];   /* 0x8 */
};
RS3D_CHECK_SIZE(gsys_mem_header, 0x10);
RS3D_CHECK_OFFSET(gsys_mem_header, table, 0x0);
RS3D_CHECK_OFFSET(gsys_mem_header, desc, 0x4);
RS3D_CHECK_OFFSET(gsys_mem_header, guard, 0x8);

struct gsys_mem_table {
    gsys_mem_desc desc[256];   /* 0x0 */
    ushort nfree;   /* 0x1800 */
    ushort free_head;   /* 0x1802 */
    gsys_mem_table *next;   /* 0x1804 */
    gsys_mem_table *prev;   /* 0x1808 */
};
RS3D_CHECK_SIZE(gsys_mem_table, 0x180c);
RS3D_CHECK_OFFSET(gsys_mem_table, desc, 0x0);
RS3D_CHECK_OFFSET(gsys_mem_table, nfree, 0x1800);
RS3D_CHECK_OFFSET(gsys_mem_table, free_head, 0x1802);
RS3D_CHECK_OFFSET(gsys_mem_table, next, 0x1804);
RS3D_CHECK_OFFSET(gsys_mem_table, prev, 0x1808);

struct gsys_mousestate {
    int dx;   /* 0x0 */
    int dy;   /* 0x4 */
    int dz;   /* 0x8 */
    uchar buttons;   /* 0xc */
    uchar valid;   /* 0xd */
    ushort pad;   /* 0xe */
};
RS3D_CHECK_SIZE(gsys_mousestate, 0x10);
RS3D_CHECK_OFFSET(gsys_mousestate, dx, 0x0);
RS3D_CHECK_OFFSET(gsys_mousestate, dy, 0x4);
RS3D_CHECK_OFFSET(gsys_mousestate, dz, 0x8);
RS3D_CHECK_OFFSET(gsys_mousestate, buttons, 0xc);
RS3D_CHECK_OFFSET(gsys_mousestate, valid, 0xd);
RS3D_CHECK_OFFSET(gsys_mousestate, pad, 0xe);

struct gsys_msg {
    ushort id;   /* 0x0 */
    ushort serial;   /* 0x2 */
    uchar status;   /* 0x4 */
    uchar pad[3];   /* 0x5 */
    gsys_msgqueue *reply_queue;   /* 0x8 */
};
RS3D_CHECK_SIZE(gsys_msg, 0xc);
RS3D_CHECK_OFFSET(gsys_msg, id, 0x0);
RS3D_CHECK_OFFSET(gsys_msg, serial, 0x2);
RS3D_CHECK_OFFSET(gsys_msg, status, 0x4);
RS3D_CHECK_OFFSET(gsys_msg, pad, 0x5);
RS3D_CHECK_OFFSET(gsys_msg, reply_queue, 0x8);

struct gsys_msgqueue {
    int capacity;   /* 0x0 */
    int count;   /* 0x4 */
    int head;   /* 0x8 */
    int owner_id;   /* 0xc */
    void **slots;   /* 0x10 */
};
RS3D_CHECK_SIZE(gsys_msgqueue, 0x14);
RS3D_CHECK_OFFSET(gsys_msgqueue, capacity, 0x0);
RS3D_CHECK_OFFSET(gsys_msgqueue, count, 0x4);
RS3D_CHECK_OFFSET(gsys_msgqueue, head, 0x8);
RS3D_CHECK_OFFSET(gsys_msgqueue, owner_id, 0xc);
RS3D_CHECK_OFFSET(gsys_msgqueue, slots, 0x10);

struct gsys_reply {
    gsys_msg hdr;   /* 0x0 */
    int result;   /* 0xc */
    int field2_0x10;   /* 0x10 */
};
RS3D_CHECK_SIZE(gsys_reply, 0x14);
RS3D_CHECK_OFFSET(gsys_reply, hdr, 0x0);
RS3D_CHECK_OFFSET(gsys_reply, result, 0xc);
RS3D_CHECK_OFFSET(gsys_reply, field2_0x10, 0x10);

struct gsys_resget {
    int handle;   /* 0x0 */
    uint offset;   /* 0x4 */
    uint length;   /* 0x8 */
    void *buf;   /* 0xc */
};
RS3D_CHECK_SIZE(gsys_resget, 0x10);
RS3D_CHECK_OFFSET(gsys_resget, handle, 0x0);
RS3D_CHECK_OFFSET(gsys_resget, offset, 0x4);
RS3D_CHECK_OFFSET(gsys_resget, length, 0x8);
RS3D_CHECK_OFFSET(gsys_resget, buf, 0xc);

struct gsys_resload {
    gsys_resdirent *entry;   /* 0x0 */
    int file;   /* 0x4 */
    ushort flags;   /* 0x8 */
    ushort pad;   /* 0xa */
};
RS3D_CHECK_SIZE(gsys_resload, 0xc);
RS3D_CHECK_OFFSET(gsys_resload, entry, 0x0);
RS3D_CHECK_OFFSET(gsys_resload, file, 0x4);
RS3D_CHECK_OFFSET(gsys_resload, flags, 0x8);
RS3D_CHECK_OFFSET(gsys_resload, pad, 0xa);

union gsys_resargs {
    gsys_resget get;
    gsys_resload load;
};
RS3D_CHECK_SIZE(gsys_resargs, 0x10);

struct gsys_resdirent {
    uint offset;   /* 0x0 */
    uint length;   /* 0x4 */
    uint packed_length;   /* 0x8 */
    ushort flags;   /* 0xc */
    ushort span;   /* 0xe */
    char name[16];   /* 0x10 */
};
RS3D_CHECK_SIZE(gsys_resdirent, 0x20);
RS3D_CHECK_OFFSET(gsys_resdirent, offset, 0x0);
RS3D_CHECK_OFFSET(gsys_resdirent, length, 0x4);
RS3D_CHECK_OFFSET(gsys_resdirent, packed_length, 0x8);
RS3D_CHECK_OFFSET(gsys_resdirent, flags, 0xc);
RS3D_CHECK_OFFSET(gsys_resdirent, span, 0xe);
RS3D_CHECK_OFFSET(gsys_resdirent, name, 0x10);

#pragma pack(push, 1)
struct gsys_resfile {
    char field0_0x0[32];   /* 0x0 */
    char cwd[32];   /* 0x20 */
    gsys_resdirent *dir;   /* 0x40 */
    uint base;   /* 0x44 */
    uint count;   /* 0x48 */
    uchar used;   /* 0x4c */
};
#pragma pack(pop)
RS3D_CHECK_SIZE(gsys_resfile, 0x4d);
RS3D_CHECK_OFFSET(gsys_resfile, field0_0x0, 0x0);
RS3D_CHECK_OFFSET(gsys_resfile, cwd, 0x20);
RS3D_CHECK_OFFSET(gsys_resfile, dir, 0x40);
RS3D_CHECK_OFFSET(gsys_resfile, base, 0x44);
RS3D_CHECK_OFFSET(gsys_resfile, count, 0x48);
RS3D_CHECK_OFFSET(gsys_resfile, used, 0x4c);

struct gsys_reshandle {
    uchar used;   /* 0x0 */
    uchar pad[3];   /* 0x1 */
    gsys_resdirent *entry;   /* 0x4 */
    uint field2_0x8;   /* 0x8 */
    ushort flags;   /* 0xc */
    ushort pad2;   /* 0xe */
    int file;   /* 0x10 */
    void *cache;   /* 0x14 */
};
RS3D_CHECK_SIZE(gsys_reshandle, 0x18);
RS3D_CHECK_OFFSET(gsys_reshandle, used, 0x0);
RS3D_CHECK_OFFSET(gsys_reshandle, pad, 0x1);
RS3D_CHECK_OFFSET(gsys_reshandle, entry, 0x4);
RS3D_CHECK_OFFSET(gsys_reshandle, field2_0x8, 0x8);
RS3D_CHECK_OFFSET(gsys_reshandle, flags, 0xc);
RS3D_CHECK_OFFSET(gsys_reshandle, pad2, 0xe);
RS3D_CHECK_OFFSET(gsys_reshandle, file, 0x10);
RS3D_CHECK_OFFSET(gsys_reshandle, cache, 0x14);

struct gsys_resheader {
    uint dir_offset;   /* 0x0 */
    uint dir_size;   /* 0x4 */
};
RS3D_CHECK_SIZE(gsys_resheader, 0x8);
RS3D_CHECK_OFFSET(gsys_resheader, dir_offset, 0x0);
RS3D_CHECK_OFFSET(gsys_resheader, dir_size, 0x4);

struct gsys_resjob {
    uchar type;   /* 0x0 */
    uchar active;   /* 0x1 */
    ushort field2_0x2;   /* 0x2 */
    gsys_resmsg *msg;   /* 0x4 */
    ushort state;   /* 0x8 */
    ushort pad;   /* 0xa */
    uchar *src;   /* 0xc */
    uchar *dst;   /* 0x10 */
    uchar field_0x14[12];   /* 0x14 */
    uint chunk;   /* 0x20 */
    uchar field_0x24[12];   /* 0x24 */
    uint remaining;   /* 0x30 */
    uint field_0x34;   /* 0x34 */
};
RS3D_CHECK_SIZE(gsys_resjob, 0x38);
RS3D_CHECK_OFFSET(gsys_resjob, type, 0x0);
RS3D_CHECK_OFFSET(gsys_resjob, active, 0x1);
RS3D_CHECK_OFFSET(gsys_resjob, field2_0x2, 0x2);
RS3D_CHECK_OFFSET(gsys_resjob, msg, 0x4);
RS3D_CHECK_OFFSET(gsys_resjob, state, 0x8);
RS3D_CHECK_OFFSET(gsys_resjob, pad, 0xa);
RS3D_CHECK_OFFSET(gsys_resjob, src, 0xc);
RS3D_CHECK_OFFSET(gsys_resjob, dst, 0x10);
RS3D_CHECK_OFFSET(gsys_resjob, field_0x14, 0x14);
RS3D_CHECK_OFFSET(gsys_resjob, chunk, 0x20);
RS3D_CHECK_OFFSET(gsys_resjob, field_0x24, 0x24);
RS3D_CHECK_OFFSET(gsys_resjob, remaining, 0x30);
RS3D_CHECK_OFFSET(gsys_resjob, field_0x34, 0x34);

struct gsys_resmap {
    char name[28];   /* 0x0 */
    uint offset;   /* 0x1c */
};
RS3D_CHECK_SIZE(gsys_resmap, 0x20);
RS3D_CHECK_OFFSET(gsys_resmap, name, 0x0);
RS3D_CHECK_OFFSET(gsys_resmap, offset, 0x1c);

struct gsys_resmsg {
    gsys_msg hdr;   /* 0x0 */
    int field1_0xc;   /* 0xc */
    gsys_reply *reply;   /* 0x10 */
    int thread_id;   /* 0x14 */
    gsys_resargs args;   /* 0x18 */
};
RS3D_CHECK_SIZE(gsys_resmsg, 0x28);
RS3D_CHECK_OFFSET(gsys_resmsg, hdr, 0x0);
RS3D_CHECK_OFFSET(gsys_resmsg, field1_0xc, 0xc);
RS3D_CHECK_OFFSET(gsys_resmsg, reply, 0x10);
RS3D_CHECK_OFFSET(gsys_resmsg, thread_id, 0x14);
RS3D_CHECK_OFFSET(gsys_resmsg, args, 0x18);

struct gsys_thread {
    int id;   /* 0x0 */
    uchar priority;   /* 0x4 */
    uchar state;   /* 0x5 */
    ushort pad;   /* 0x6 */
    LPTHREAD_START_ROUTINE proc;   /* 0x8 */
    uint stack_size;   /* 0xc */
    gsys_thread *next;   /* 0x10 */
    gsys_msgqueue queue;   /* 0x14 */
    HANDLE access_sem;   /* 0x28 */
    HANDLE msg_sem;   /* 0x2c */
    char access_sem_name[12];   /* 0x30 */
    char msg_sem_name[12];   /* 0x3c */
    HANDLE handle;   /* 0x48 */
    DWORD win32_id;   /* 0x4c */
};
RS3D_CHECK_SIZE(gsys_thread, 0x50);
RS3D_CHECK_OFFSET(gsys_thread, id, 0x0);
RS3D_CHECK_OFFSET(gsys_thread, priority, 0x4);
RS3D_CHECK_OFFSET(gsys_thread, state, 0x5);
RS3D_CHECK_OFFSET(gsys_thread, pad, 0x6);
RS3D_CHECK_OFFSET(gsys_thread, proc, 0x8);
RS3D_CHECK_OFFSET(gsys_thread, stack_size, 0xc);
RS3D_CHECK_OFFSET(gsys_thread, next, 0x10);
RS3D_CHECK_OFFSET(gsys_thread, queue, 0x14);
RS3D_CHECK_OFFSET(gsys_thread, access_sem, 0x28);
RS3D_CHECK_OFFSET(gsys_thread, msg_sem, 0x2c);
RS3D_CHECK_OFFSET(gsys_thread, access_sem_name, 0x30);
RS3D_CHECK_OFFSET(gsys_thread, msg_sem_name, 0x3c);
RS3D_CHECK_OFFSET(gsys_thread, handle, 0x48);
RS3D_CHECK_OFFSET(gsys_thread, win32_id, 0x4c);

struct gui_bar {
    void *win;   /* 0x0 */
    byte *style;   /* 0x4 */
    unsigned char _gap_0x8[4];
    int cancelled;   /* 0xc */
};
RS3D_CHECK_SIZE(gui_bar, 0x10);
RS3D_CHECK_OFFSET(gui_bar, win, 0x0);
RS3D_CHECK_OFFSET(gui_bar, style, 0x4);
RS3D_CHECK_OFFSET(gui_bar, cancelled, 0xc);

typedef int __cdecl gui_proc_fn(void *win, int msg, int code, void *user, void *param_5, int param_6, int param_7, int param_8);

typedef gui_proc_fn *gui_proc;

struct gui_box {
    byte type;   /* 0x0 */
    unsigned char _gap_0x1[3];
    gui_proc callback;   /* 0x4 */
    uint flags;   /* 0x8 */
    void *user;   /* 0xc */
    byte *style;   /* 0x10 */
    unsigned char _gap_0x14[4];
    int hilite;   /* 0x18 */
    int face;   /* 0x1c */
    int shadow;   /* 0x20 */
};
RS3D_CHECK_SIZE(gui_box, 0x24);
RS3D_CHECK_OFFSET(gui_box, type, 0x0);
RS3D_CHECK_OFFSET(gui_box, callback, 0x4);
RS3D_CHECK_OFFSET(gui_box, flags, 0x8);
RS3D_CHECK_OFFSET(gui_box, user, 0xc);
RS3D_CHECK_OFFSET(gui_box, style, 0x10);
RS3D_CHECK_OFFSET(gui_box, hilite, 0x18);
RS3D_CHECK_OFFSET(gui_box, face, 0x1c);
RS3D_CHECK_OFFSET(gui_box, shadow, 0x20);

struct gui_button {
    byte type;   /* 0x0 */
    unsigned char _gap_0x1[3];
    gui_proc callback;   /* 0x4 */
    uint flags;   /* 0x8 */
    void *user;   /* 0xc */
    byte *style;   /* 0x10 */
    char *label;   /* 0x14 */
    int key;   /* 0x18 */
    int underline_x;   /* 0x1c */
    int underline_y;   /* 0x20 */
    int underline_width;   /* 0x24 */
};
RS3D_CHECK_SIZE(gui_button, 0x28);
RS3D_CHECK_OFFSET(gui_button, type, 0x0);
RS3D_CHECK_OFFSET(gui_button, callback, 0x4);
RS3D_CHECK_OFFSET(gui_button, flags, 0x8);
RS3D_CHECK_OFFSET(gui_button, user, 0xc);
RS3D_CHECK_OFFSET(gui_button, style, 0x10);
RS3D_CHECK_OFFSET(gui_button, label, 0x14);
RS3D_CHECK_OFFSET(gui_button, key, 0x18);
RS3D_CHECK_OFFSET(gui_button, underline_x, 0x1c);
RS3D_CHECK_OFFSET(gui_button, underline_y, 0x20);
RS3D_CHECK_OFFSET(gui_button, underline_width, 0x24);

struct gui_choice {
    byte type;   /* 0x0 */
    unsigned char _gap_0x1[3];
    gui_proc callback;   /* 0x4 */
    uint flags;   /* 0x8 */
    byte *style;   /* 0xc */
    void *user;   /* 0x10 */
    char *label;   /* 0x14 */
    char **choices;   /* 0x18 */
    int selected;   /* 0x1c */
    int count;   /* 0x20 */
    int *keys;   /* 0x24 */
    int key;   /* 0x28 */
    int label_height;   /* 0x2c */
    int top_height;   /* 0x30 */
    bitmap_clip_rect frame;   /* 0x34 */
    bitmap_clip_rect box;   /* 0x44 */
    int row_height;   /* 0x54 */
};
RS3D_CHECK_SIZE(gui_choice, 0x58);
RS3D_CHECK_OFFSET(gui_choice, type, 0x0);
RS3D_CHECK_OFFSET(gui_choice, callback, 0x4);
RS3D_CHECK_OFFSET(gui_choice, flags, 0x8);
RS3D_CHECK_OFFSET(gui_choice, style, 0xc);
RS3D_CHECK_OFFSET(gui_choice, user, 0x10);
RS3D_CHECK_OFFSET(gui_choice, label, 0x14);
RS3D_CHECK_OFFSET(gui_choice, choices, 0x18);
RS3D_CHECK_OFFSET(gui_choice, selected, 0x1c);
RS3D_CHECK_OFFSET(gui_choice, count, 0x20);
RS3D_CHECK_OFFSET(gui_choice, keys, 0x24);
RS3D_CHECK_OFFSET(gui_choice, key, 0x28);
RS3D_CHECK_OFFSET(gui_choice, label_height, 0x2c);
RS3D_CHECK_OFFSET(gui_choice, top_height, 0x30);
RS3D_CHECK_OFFSET(gui_choice, frame, 0x34);
RS3D_CHECK_OFFSET(gui_choice, box, 0x44);
RS3D_CHECK_OFFSET(gui_choice, row_height, 0x54);

struct gui_custom {
    byte type;   /* 0x0 */
    unsigned char _gap_0x1[3];
    gui_proc callback;   /* 0x4 */
    uint flags;   /* 0x8 */
    void *user;   /* 0xc */
};
RS3D_CHECK_SIZE(gui_custom, 0x10);
RS3D_CHECK_OFFSET(gui_custom, type, 0x0);
RS3D_CHECK_OFFSET(gui_custom, callback, 0x4);
RS3D_CHECK_OFFSET(gui_custom, flags, 0x8);
RS3D_CHECK_OFFSET(gui_custom, user, 0xc);

struct gui_edit {
    byte type;   /* 0x0 */
    unsigned char _gap_0x1[3];
    gui_proc callback;   /* 0x4 */
    uint flags;   /* 0x8 */
    byte *style;   /* 0xc */
    void *user;   /* 0x10 */
    void *scroll_bar;   /* 0x14 */
    void *menu;   /* 0x18 */
    int max_lines;   /* 0x1c */
    int num_lines;   /* 0x20 */
    int view_cols;   /* 0x24 */
    int view_lines;   /* 0x28 */
    int scroll_col;   /* 0x2c */
    int scroll_line;   /* 0x30 */
    int cursor_col;   /* 0x34 */
    int cursor_line;   /* 0x38 */
    int anchor_col;   /* 0x3c */
    int anchor_line;   /* 0x40 */
    int cursor_on_text;   /* 0x44 */
    int active;   /* 0x48 */
    int text_x;   /* 0x4c */
    int text_y;   /* 0x50 */
    int text_width;   /* 0x54 */
    int text_height;   /* 0x58 */
    char lines[4];   /* 0x5c */
};
RS3D_CHECK_SIZE(gui_edit, 0x60);
RS3D_CHECK_OFFSET(gui_edit, type, 0x0);
RS3D_CHECK_OFFSET(gui_edit, callback, 0x4);
RS3D_CHECK_OFFSET(gui_edit, flags, 0x8);
RS3D_CHECK_OFFSET(gui_edit, style, 0xc);
RS3D_CHECK_OFFSET(gui_edit, user, 0x10);
RS3D_CHECK_OFFSET(gui_edit, scroll_bar, 0x14);
RS3D_CHECK_OFFSET(gui_edit, menu, 0x18);
RS3D_CHECK_OFFSET(gui_edit, max_lines, 0x1c);
RS3D_CHECK_OFFSET(gui_edit, num_lines, 0x20);
RS3D_CHECK_OFFSET(gui_edit, view_cols, 0x24);
RS3D_CHECK_OFFSET(gui_edit, view_lines, 0x28);
RS3D_CHECK_OFFSET(gui_edit, scroll_col, 0x2c);
RS3D_CHECK_OFFSET(gui_edit, scroll_line, 0x30);
RS3D_CHECK_OFFSET(gui_edit, cursor_col, 0x34);
RS3D_CHECK_OFFSET(gui_edit, cursor_line, 0x38);
RS3D_CHECK_OFFSET(gui_edit, anchor_col, 0x3c);
RS3D_CHECK_OFFSET(gui_edit, anchor_line, 0x40);
RS3D_CHECK_OFFSET(gui_edit, cursor_on_text, 0x44);
RS3D_CHECK_OFFSET(gui_edit, active, 0x48);
RS3D_CHECK_OFFSET(gui_edit, text_x, 0x4c);
RS3D_CHECK_OFFSET(gui_edit, text_y, 0x50);
RS3D_CHECK_OFFSET(gui_edit, text_width, 0x54);
RS3D_CHECK_OFFSET(gui_edit, text_height, 0x58);
RS3D_CHECK_OFFSET(gui_edit, lines, 0x5c);

struct gui_file_filter {
    int current;   /* 0x0 */
    int count;   /* 0x4 */
    char *patterns[20];   /* 0x8 */
};
RS3D_CHECK_SIZE(gui_file_filter, 0x58);
RS3D_CHECK_OFFSET(gui_file_filter, current, 0x0);
RS3D_CHECK_OFFSET(gui_file_filter, count, 0x4);
RS3D_CHECK_OFFSET(gui_file_filter, patterns, 0x8);

struct gui_file_list {
    byte type;   /* 0x0 */
    unsigned char _gap_0x1[3];
    gui_proc callback;   /* 0x4 */
    uint flags;   /* 0x8 */
    void *user;   /* 0xc */
    byte *style;   /* 0x10 */
    void *scroll_bar;   /* 0x14 */
    void *drives_button;   /* 0x18 */
    void *goto_button;   /* 0x1c */
    void *filter_menu;   /* 0x20 */
    int active;   /* 0x24 */
    gui_file_filter *filter;   /* 0x28 */
    int click_entry;   /* 0x2c */
    int click_time;   /* 0x30 */
    char drives[26][30];   /* 0x34 */
    int num_drives;   /* 0x340 */
    bitmap_clip_rect grid;   /* 0x344 */
    char path[200];   /* 0x354 */
    char files[500][64];   /* 0x41c */
    int first_dir;   /* 0x811c */
    int first_file;   /* 0x8120 */
    int num_entries;   /* 0x8124 */
    int top_entry;   /* 0x8128 */
    int selected;   /* 0x812c */
    int num_columns;   /* 0x8130 */
    int num_rows;   /* 0x8134 */
    int cell_height;   /* 0x8138 */
    int cell_width;   /* 0x813c */
    int loaded;   /* 0x8140 */
};
RS3D_CHECK_SIZE(gui_file_list, 0x8144);
RS3D_CHECK_OFFSET(gui_file_list, type, 0x0);
RS3D_CHECK_OFFSET(gui_file_list, callback, 0x4);
RS3D_CHECK_OFFSET(gui_file_list, flags, 0x8);
RS3D_CHECK_OFFSET(gui_file_list, user, 0xc);
RS3D_CHECK_OFFSET(gui_file_list, style, 0x10);
RS3D_CHECK_OFFSET(gui_file_list, scroll_bar, 0x14);
RS3D_CHECK_OFFSET(gui_file_list, drives_button, 0x18);
RS3D_CHECK_OFFSET(gui_file_list, goto_button, 0x1c);
RS3D_CHECK_OFFSET(gui_file_list, filter_menu, 0x20);
RS3D_CHECK_OFFSET(gui_file_list, active, 0x24);
RS3D_CHECK_OFFSET(gui_file_list, filter, 0x28);
RS3D_CHECK_OFFSET(gui_file_list, click_entry, 0x2c);
RS3D_CHECK_OFFSET(gui_file_list, click_time, 0x30);
RS3D_CHECK_OFFSET(gui_file_list, drives, 0x34);
RS3D_CHECK_OFFSET(gui_file_list, num_drives, 0x340);
RS3D_CHECK_OFFSET(gui_file_list, grid, 0x344);
RS3D_CHECK_OFFSET(gui_file_list, path, 0x354);
RS3D_CHECK_OFFSET(gui_file_list, files, 0x41c);
RS3D_CHECK_OFFSET(gui_file_list, first_dir, 0x811c);
RS3D_CHECK_OFFSET(gui_file_list, first_file, 0x8120);
RS3D_CHECK_OFFSET(gui_file_list, num_entries, 0x8124);
RS3D_CHECK_OFFSET(gui_file_list, top_entry, 0x8128);
RS3D_CHECK_OFFSET(gui_file_list, selected, 0x812c);
RS3D_CHECK_OFFSET(gui_file_list, num_columns, 0x8130);
RS3D_CHECK_OFFSET(gui_file_list, num_rows, 0x8134);
RS3D_CHECK_OFFSET(gui_file_list, cell_height, 0x8138);
RS3D_CHECK_OFFSET(gui_file_list, cell_width, 0x813c);
RS3D_CHECK_OFFSET(gui_file_list, loaded, 0x8140);

typedef int __cdecl gui_form_proc_fn(bitmap *, bitmap_clip_rect *rect, int item);

typedef gui_form_proc_fn *gui_form_proc;

struct gui_form_desc {
    unsigned char _gap_0x0[8];
    int x;   /* 0x8 */
    int y;   /* 0xc */
    int width;   /* 0x10 */
    int height;   /* 0x14 */
    char *title;   /* 0x18 */
    gui_form_proc proc;   /* 0x1c */
    int num_items;   /* 0x20 */
    gui_form_item *items;   /* 0x24 */
    winobj *win;   /* 0x28 */
    int result;   /* 0x2c */
};
RS3D_CHECK_SIZE(gui_form_desc, 0x30);
RS3D_CHECK_OFFSET(gui_form_desc, x, 0x8);
RS3D_CHECK_OFFSET(gui_form_desc, y, 0xc);
RS3D_CHECK_OFFSET(gui_form_desc, width, 0x10);
RS3D_CHECK_OFFSET(gui_form_desc, height, 0x14);
RS3D_CHECK_OFFSET(gui_form_desc, title, 0x18);
RS3D_CHECK_OFFSET(gui_form_desc, proc, 0x1c);
RS3D_CHECK_OFFSET(gui_form_desc, num_items, 0x20);
RS3D_CHECK_OFFSET(gui_form_desc, items, 0x24);
RS3D_CHECK_OFFSET(gui_form_desc, win, 0x28);
RS3D_CHECK_OFFSET(gui_form_desc, result, 0x2c);

struct gui_form_item {
    byte kind;   /* 0x0 */
    unsigned char _gap_0x1[3];
    void *value;   /* 0x4 */
    char *label;   /* 0x8 */
    int label_x;   /* 0xc */
    int label_y;   /* 0x10 */
    int x;   /* 0x14 */
    int y;   /* 0x18 */
    int width;   /* 0x1c */
    int height;   /* 0x20 */
    int min;   /* 0x24 */
    int max;   /* 0x28 */
    unsigned char _gap_0x2c[8];
    uint flags;   /* 0x34 */
    char **choices;   /* 0x38 */
    int num_choices;   /* 0x3c */
    int *keys;   /* 0x40 */
    int key;   /* 0x44 */
    void *widget;   /* 0x48 */
    void *label_widget;   /* 0x4c */
    gui_form_desc *form;   /* 0x50 */
    void *style;   /* 0x54 */
    unsigned char _gap_0x58[4];
};
RS3D_CHECK_SIZE(gui_form_item, 0x5c);
RS3D_CHECK_OFFSET(gui_form_item, kind, 0x0);
RS3D_CHECK_OFFSET(gui_form_item, value, 0x4);
RS3D_CHECK_OFFSET(gui_form_item, label, 0x8);
RS3D_CHECK_OFFSET(gui_form_item, label_x, 0xc);
RS3D_CHECK_OFFSET(gui_form_item, label_y, 0x10);
RS3D_CHECK_OFFSET(gui_form_item, x, 0x14);
RS3D_CHECK_OFFSET(gui_form_item, y, 0x18);
RS3D_CHECK_OFFSET(gui_form_item, width, 0x1c);
RS3D_CHECK_OFFSET(gui_form_item, height, 0x20);
RS3D_CHECK_OFFSET(gui_form_item, min, 0x24);
RS3D_CHECK_OFFSET(gui_form_item, max, 0x28);
RS3D_CHECK_OFFSET(gui_form_item, flags, 0x34);
RS3D_CHECK_OFFSET(gui_form_item, choices, 0x38);
RS3D_CHECK_OFFSET(gui_form_item, num_choices, 0x3c);
RS3D_CHECK_OFFSET(gui_form_item, keys, 0x40);
RS3D_CHECK_OFFSET(gui_form_item, key, 0x44);
RS3D_CHECK_OFFSET(gui_form_item, widget, 0x48);
RS3D_CHECK_OFFSET(gui_form_item, label_widget, 0x4c);
RS3D_CHECK_OFFSET(gui_form_item, form, 0x50);
RS3D_CHECK_OFFSET(gui_form_item, style, 0x54);

struct gui_get_list_dialog {
    int selected;   /* 0x0 */
    int top;   /* 0x4 */
    int visible;   /* 0x8 */
    int count;   /* 0xc */
    int row_height;   /* 0x10 */
    dialog_services_get_list_text text_proc;   /* 0x14 */
    byte *style;   /* 0x18 */
    void *rows_widget;   /* 0x1c */
};
RS3D_CHECK_SIZE(gui_get_list_dialog, 0x20);
RS3D_CHECK_OFFSET(gui_get_list_dialog, selected, 0x0);
RS3D_CHECK_OFFSET(gui_get_list_dialog, top, 0x4);
RS3D_CHECK_OFFSET(gui_get_list_dialog, visible, 0x8);
RS3D_CHECK_OFFSET(gui_get_list_dialog, count, 0xc);
RS3D_CHECK_OFFSET(gui_get_list_dialog, row_height, 0x10);
RS3D_CHECK_OFFSET(gui_get_list_dialog, text_proc, 0x14);
RS3D_CHECK_OFFSET(gui_get_list_dialog, style, 0x18);
RS3D_CHECK_OFFSET(gui_get_list_dialog, rows_widget, 0x1c);

struct gui_get_values_row {
    char *label;   /* 0x0 */
    int *value_ptr;   /* 0x4 */
    int value;   /* 0x8 */
    int low;   /* 0xc */
    int high;   /* 0x10 */
    void *scroll_bar;   /* 0x14 */
    void *string_field;   /* 0x18 */
    int label_height;   /* 0x1c */
    int height;   /* 0x20 */
    void *next_field;   /* 0x24 */
};
RS3D_CHECK_SIZE(gui_get_values_row, 0x28);
RS3D_CHECK_OFFSET(gui_get_values_row, label, 0x0);
RS3D_CHECK_OFFSET(gui_get_values_row, value_ptr, 0x4);
RS3D_CHECK_OFFSET(gui_get_values_row, value, 0x8);
RS3D_CHECK_OFFSET(gui_get_values_row, low, 0xc);
RS3D_CHECK_OFFSET(gui_get_values_row, high, 0x10);
RS3D_CHECK_OFFSET(gui_get_values_row, scroll_bar, 0x14);
RS3D_CHECK_OFFSET(gui_get_values_row, string_field, 0x18);
RS3D_CHECK_OFFSET(gui_get_values_row, label_height, 0x1c);
RS3D_CHECK_OFFSET(gui_get_values_row, height, 0x20);
RS3D_CHECK_OFFSET(gui_get_values_row, next_field, 0x24);

struct gui_label {
    byte type;   /* 0x0 */
    unsigned char _gap_0x1[7];
    uint flags;   /* 0x8 */
    unsigned char _gap_0xc[4];
    byte *style;   /* 0x10 */
    char *label;   /* 0x14 */
    int color;   /* 0x18 */
    int back_color;   /* 0x1c */
    uint align;   /* 0x20 */
    int x;   /* 0x24 */
    int y;   /* 0x28 */
};
RS3D_CHECK_SIZE(gui_label, 0x2c);
RS3D_CHECK_OFFSET(gui_label, type, 0x0);
RS3D_CHECK_OFFSET(gui_label, flags, 0x8);
RS3D_CHECK_OFFSET(gui_label, style, 0x10);
RS3D_CHECK_OFFSET(gui_label, label, 0x14);
RS3D_CHECK_OFFSET(gui_label, color, 0x18);
RS3D_CHECK_OFFSET(gui_label, back_color, 0x1c);
RS3D_CHECK_OFFSET(gui_label, align, 0x20);
RS3D_CHECK_OFFSET(gui_label, x, 0x24);
RS3D_CHECK_OFFSET(gui_label, y, 0x28);

struct gui_menu {
    byte type;   /* 0x0 */
    unsigned char _gap_0x1[3];
    gui_proc callback;   /* 0x4 */
    uint flags;   /* 0x8 */
    void *user;   /* 0xc */
    byte *style;   /* 0x10 */
    int count;   /* 0x14 */
    char **items;   /* 0x18 */
    int *keys;   /* 0x1c */
    int row_height;   /* 0x20 */
    void *button;   /* 0x24 */
    int selected;   /* 0x28 */
    int button_width;   /* 0x2c */
};
RS3D_CHECK_SIZE(gui_menu, 0x30);
RS3D_CHECK_OFFSET(gui_menu, type, 0x0);
RS3D_CHECK_OFFSET(gui_menu, callback, 0x4);
RS3D_CHECK_OFFSET(gui_menu, flags, 0x8);
RS3D_CHECK_OFFSET(gui_menu, user, 0xc);
RS3D_CHECK_OFFSET(gui_menu, style, 0x10);
RS3D_CHECK_OFFSET(gui_menu, count, 0x14);
RS3D_CHECK_OFFSET(gui_menu, items, 0x18);
RS3D_CHECK_OFFSET(gui_menu, keys, 0x1c);
RS3D_CHECK_OFFSET(gui_menu, row_height, 0x20);
RS3D_CHECK_OFFSET(gui_menu, button, 0x24);
RS3D_CHECK_OFFSET(gui_menu, selected, 0x28);
RS3D_CHECK_OFFSET(gui_menu, button_width, 0x2c);

struct gui_palette_grid {
    byte type;   /* 0x0 */
    unsigned char _gap_0x1[3];
    gui_proc callback;   /* 0x4 */
    uint flags;   /* 0x8 */
    void *user;   /* 0xc */
    byte *style;   /* 0x10 */
    byte *selected;   /* 0x14 */
    byte own_selected[256];   /* 0x18 */
    int first;   /* 0x118 */
    int count;   /* 0x11c */
    int max_selected;   /* 0x120 */
    int grid_x;   /* 0x124 */
    int grid_y;   /* 0x128 */
    int cell_width;   /* 0x12c */
    int cell_height;   /* 0x130 */
};
RS3D_CHECK_SIZE(gui_palette_grid, 0x134);
RS3D_CHECK_OFFSET(gui_palette_grid, type, 0x0);
RS3D_CHECK_OFFSET(gui_palette_grid, callback, 0x4);
RS3D_CHECK_OFFSET(gui_palette_grid, flags, 0x8);
RS3D_CHECK_OFFSET(gui_palette_grid, user, 0xc);
RS3D_CHECK_OFFSET(gui_palette_grid, style, 0x10);
RS3D_CHECK_OFFSET(gui_palette_grid, selected, 0x14);
RS3D_CHECK_OFFSET(gui_palette_grid, own_selected, 0x18);
RS3D_CHECK_OFFSET(gui_palette_grid, first, 0x118);
RS3D_CHECK_OFFSET(gui_palette_grid, count, 0x11c);
RS3D_CHECK_OFFSET(gui_palette_grid, max_selected, 0x120);
RS3D_CHECK_OFFSET(gui_palette_grid, grid_x, 0x124);
RS3D_CHECK_OFFSET(gui_palette_grid, grid_y, 0x128);
RS3D_CHECK_OFFSET(gui_palette_grid, cell_width, 0x12c);
RS3D_CHECK_OFFSET(gui_palette_grid, cell_height, 0x130);

struct gui_scroll {
    byte type;   /* 0x0 */
    unsigned char _gap_0x1[3];
    gui_proc callback;   /* 0x4 */
    uint flags;   /* 0x8 */
    byte *style;   /* 0xc */
    void *user;   /* 0x10 */
    int value;   /* 0x14 */
    int max;   /* 0x18 */
    int page;   /* 0x1c */
    int total;   /* 0x20 */
    int step;   /* 0x24 */
    bitmap_clip_rect thumb;   /* 0x28 */
    bitmap_clip_rect trough;   /* 0x38 */
    bitmap_clip_rect dec_arrow;   /* 0x48 */
    bitmap_clip_rect inc_arrow;   /* 0x58 */
    int thumb_pressed;   /* 0x68 */
    int inc_pressed;   /* 0x6c */
    int dec_pressed;   /* 0x70 */
};
RS3D_CHECK_SIZE(gui_scroll, 0x74);
RS3D_CHECK_OFFSET(gui_scroll, type, 0x0);
RS3D_CHECK_OFFSET(gui_scroll, callback, 0x4);
RS3D_CHECK_OFFSET(gui_scroll, flags, 0x8);
RS3D_CHECK_OFFSET(gui_scroll, style, 0xc);
RS3D_CHECK_OFFSET(gui_scroll, user, 0x10);
RS3D_CHECK_OFFSET(gui_scroll, value, 0x14);
RS3D_CHECK_OFFSET(gui_scroll, max, 0x18);
RS3D_CHECK_OFFSET(gui_scroll, page, 0x1c);
RS3D_CHECK_OFFSET(gui_scroll, total, 0x20);
RS3D_CHECK_OFFSET(gui_scroll, step, 0x24);
RS3D_CHECK_OFFSET(gui_scroll, thumb, 0x28);
RS3D_CHECK_OFFSET(gui_scroll, trough, 0x38);
RS3D_CHECK_OFFSET(gui_scroll, dec_arrow, 0x48);
RS3D_CHECK_OFFSET(gui_scroll, inc_arrow, 0x58);
RS3D_CHECK_OFFSET(gui_scroll, thumb_pressed, 0x68);
RS3D_CHECK_OFFSET(gui_scroll, inc_pressed, 0x6c);
RS3D_CHECK_OFFSET(gui_scroll, dec_pressed, 0x70);

typedef int __cdecl gui_services_create_box_fn(void **win, int type, void *parent, int x, int y, int width, int height, gui_proc callback, void *user, uint flags, void *style, int hilite, int face, int);

typedef int __cdecl gui_services_create_button_fn(void **win, int type, void *parent, int x, int y, int width, int height, gui_proc callback, void *user, uint flags, void *style, char *label, int key);

typedef int __cdecl gui_services_create_choice_fn(void **win, int type, void *parent, int x, int y, int width, int height, gui_proc callback, void *user, uint flags, void *style, char *label, int key, char **choices, int count, int *keys, int value);

typedef int __cdecl gui_services_create_custom_fn(void **win, int type, void *parent, int x, int y, int width, int height, gui_proc callback, void *user, uint flags);

typedef int __cdecl gui_services_create_edit_fn(void **win, int type, void *parent, int x, int y, int width, int height, gui_proc callback, void *user, uint flags, void *style, char *text, int max_lines);

typedef int __cdecl gui_services_create_file_list_fn(void **win, int type, void *parent, int x, int y, int width, int height, gui_proc callback, void *user, uint flags, void *style, gui_file_filter *filter);

typedef int __cdecl gui_services_create_label_fn(void **win, int type, void *parent, int x, int y, int width, int height, gui_proc callback, void *user, uint flags, void *style, char *label, int color, int back_color, uint align);

typedef int __cdecl gui_services_create_menu_fn(void **win, int type, void *parent, int x, int y, int width, int height, gui_proc callback, void *user, uint flags, void *style, char *title, int key, char **items, int count, int *keys);

typedef int __cdecl gui_services_create_palette_fn(void **win, int type, void *parent, int x, int y, int width, int height, gui_proc callback, void *user, uint flags, byte *style, int first, int count, int max_selected, byte *selected);

typedef int __cdecl gui_services_create_scroll_fn(void **win, int type, void *parent, int x, int y, int width, int height, gui_proc callback, void *user, uint flags, void *style, int value, int max, int page, int total, int step);

typedef int __cdecl gui_services_create_string_fn(void **win, int type, void *parent, int x, int y, int width, int height, gui_proc callback, void *user, uint flags, void *style, char *text, int max_len);

typedef int __cdecl gui_services_create_window_fn(void **win, int type, void *parent, int x, int y, int width, int height, gui_proc callback, void *user, uint flags, void *style, bitmap *, char *title);

typedef void __cdecl gui_services_field_0x10_fn(void);

typedef int __cdecl gui_services_field_0x14_fn(void);

typedef void * __cdecl gui_services_get_font_fn(void);

typedef void __cdecl gui_services_poll_fn(void);

typedef int __cdecl gui_services_process_input_fn(int x, int y, uint buttons, int key);

typedef void __cdecl gui_services_set_font_fn(void *font);

typedef int __cdecl gui_services_winobj_activate_fn(void *win);

typedef int __cdecl winobj_proc_fn(void *win, int msg, int code, void *user, void *param_5, int param_6, int param_7, int param_8);

typedef winobj_proc_fn *winobj_proc;

typedef int __cdecl gui_services_winobj_alloc_fn(void **win, winobj *parent, int x, int y, int width, int height, winobj_proc callback, void *user, int flags, bitmap *, int extra_bytes);

typedef void __cdecl gui_services_winobj_draw_fn(void *win, bitmap_clip_rect *rect, int flags);

typedef void __cdecl gui_services_winobj_free_fn(void **win);

typedef void * __cdecl gui_services_winobj_get_active_fn(void);

typedef void __cdecl gui_services_winobj_move_fn(void *win, int x, int y, uint flags);

typedef void __cdecl gui_services_winobj_purge_fn(void);

typedef void __cdecl gui_services_winobj_refresh_fn(void *win, bitmap_clip_rect *rect, int flags);

typedef void __cdecl gui_services_winobj_resize_fn(void *win, int width, int height, int unused);

typedef void __cdecl gui_services_winobj_resolve_rect_fn(int *x, int *y, int *width, int *height, winobj *win, uint flags);

typedef void __cdecl gui_services_winobj_set_margins_fn(void *win, int top, int bottom, int left, int right);

struct gui_services {
    gui_services_poll_fn *poll;   /* 0x0 */
    gui_services_process_input_fn *process_input;   /* 0x4 */
    gui_services_set_font_fn *set_font;   /* 0x8 */
    gui_services_get_font_fn *get_font;   /* 0xc */
    gui_services_field_0x10_fn *field_0x10;   /* 0x10 */
    gui_services_field_0x14_fn *field_0x14;   /* 0x14 */
    gui_services_winobj_alloc_fn *winobj_alloc;   /* 0x18 */
    gui_services_winobj_free_fn *winobj_free;   /* 0x1c */
    gui_services_winobj_purge_fn *winobj_purge;   /* 0x20 */
    gui_services_winobj_resolve_rect_fn *winobj_resolve_rect;   /* 0x24 */
    gui_services_winobj_set_margins_fn *winobj_set_margins;   /* 0x28 */
    gui_services_winobj_get_active_fn *winobj_get_active;   /* 0x2c */
    gui_services_winobj_activate_fn *winobj_activate;   /* 0x30 */
    gui_services_winobj_move_fn *winobj_move;   /* 0x34 */
    gui_services_winobj_resize_fn *winobj_resize;   /* 0x38 */
    gui_services_winobj_draw_fn *winobj_draw;   /* 0x3c */
    gui_services_winobj_refresh_fn *winobj_refresh;   /* 0x40 */
    gui_services_create_window_fn *create_window;   /* 0x44 */
    gui_services_create_custom_fn *create_custom;   /* 0x48 */
    gui_services_create_button_fn *create_button;   /* 0x4c */
    gui_services_create_label_fn *create_label;   /* 0x50 */
    gui_services_create_box_fn *create_box;   /* 0x54 */
    gui_services_create_choice_fn *create_choice;   /* 0x58 */
    gui_services_create_palette_fn *create_palette;   /* 0x5c */
    gui_services_create_menu_fn *create_menu;   /* 0x60 */
    gui_services_create_string_fn *create_string;   /* 0x64 */
    gui_services_create_edit_fn *create_edit;   /* 0x68 */
    gui_services_create_scroll_fn *create_scroll;   /* 0x6c */
    gui_services_create_file_list_fn *create_file_list;   /* 0x70 */
    dialog_services dialog;   /* 0x74 */
};
RS3D_CHECK_SIZE(gui_services, 0xa8);
RS3D_CHECK_OFFSET(gui_services, poll, 0x0);
RS3D_CHECK_OFFSET(gui_services, process_input, 0x4);
RS3D_CHECK_OFFSET(gui_services, set_font, 0x8);
RS3D_CHECK_OFFSET(gui_services, get_font, 0xc);
RS3D_CHECK_OFFSET(gui_services, field_0x10, 0x10);
RS3D_CHECK_OFFSET(gui_services, field_0x14, 0x14);
RS3D_CHECK_OFFSET(gui_services, winobj_alloc, 0x18);
RS3D_CHECK_OFFSET(gui_services, winobj_free, 0x1c);
RS3D_CHECK_OFFSET(gui_services, winobj_purge, 0x20);
RS3D_CHECK_OFFSET(gui_services, winobj_resolve_rect, 0x24);
RS3D_CHECK_OFFSET(gui_services, winobj_set_margins, 0x28);
RS3D_CHECK_OFFSET(gui_services, winobj_get_active, 0x2c);
RS3D_CHECK_OFFSET(gui_services, winobj_activate, 0x30);
RS3D_CHECK_OFFSET(gui_services, winobj_move, 0x34);
RS3D_CHECK_OFFSET(gui_services, winobj_resize, 0x38);
RS3D_CHECK_OFFSET(gui_services, winobj_draw, 0x3c);
RS3D_CHECK_OFFSET(gui_services, winobj_refresh, 0x40);
RS3D_CHECK_OFFSET(gui_services, create_window, 0x44);
RS3D_CHECK_OFFSET(gui_services, create_custom, 0x48);
RS3D_CHECK_OFFSET(gui_services, create_button, 0x4c);
RS3D_CHECK_OFFSET(gui_services, create_label, 0x50);
RS3D_CHECK_OFFSET(gui_services, create_box, 0x54);
RS3D_CHECK_OFFSET(gui_services, create_choice, 0x58);
RS3D_CHECK_OFFSET(gui_services, create_palette, 0x5c);
RS3D_CHECK_OFFSET(gui_services, create_menu, 0x60);
RS3D_CHECK_OFFSET(gui_services, create_string, 0x64);
RS3D_CHECK_OFFSET(gui_services, create_edit, 0x68);
RS3D_CHECK_OFFSET(gui_services, create_scroll, 0x6c);
RS3D_CHECK_OFFSET(gui_services, create_file_list, 0x70);
RS3D_CHECK_OFFSET(gui_services, dialog, 0x74);

struct gui_string {
    byte type;   /* 0x0 */
    unsigned char _gap_0x1[3];
    gui_proc callback;   /* 0x4 */
    uint flags;   /* 0x8 */
    void *user;   /* 0xc */
    byte *style;   /* 0x10 */
    int max_len;   /* 0x14 */
    int cursor;   /* 0x18 */
    int text_x;   /* 0x1c */
    int active;   /* 0x20 */
    char text[4];   /* 0x24 */
};
RS3D_CHECK_SIZE(gui_string, 0x28);
RS3D_CHECK_OFFSET(gui_string, type, 0x0);
RS3D_CHECK_OFFSET(gui_string, callback, 0x4);
RS3D_CHECK_OFFSET(gui_string, flags, 0x8);
RS3D_CHECK_OFFSET(gui_string, user, 0xc);
RS3D_CHECK_OFFSET(gui_string, style, 0x10);
RS3D_CHECK_OFFSET(gui_string, max_len, 0x14);
RS3D_CHECK_OFFSET(gui_string, cursor, 0x18);
RS3D_CHECK_OFFSET(gui_string, text_x, 0x1c);
RS3D_CHECK_OFFSET(gui_string, active, 0x20);
RS3D_CHECK_OFFSET(gui_string, text, 0x24);

struct gui_window {
    byte type;   /* 0x0 */
    unsigned char _gap_0x1[3];
    gui_proc callback;   /* 0x4 */
    uint flags;   /* 0x8 */
    void *user;   /* 0xc */
    byte *style;   /* 0x10 */
    char *title;   /* 0x14 */
    int title_height;   /* 0x18 */
    int frame_top;   /* 0x1c */
    int frame_bottom;   /* 0x20 */
    int frame_left;   /* 0x24 */
    int frame_right;   /* 0x28 */
    void *close_button;   /* 0x2c */
};
RS3D_CHECK_SIZE(gui_window, 0x30);
RS3D_CHECK_OFFSET(gui_window, type, 0x0);
RS3D_CHECK_OFFSET(gui_window, callback, 0x4);
RS3D_CHECK_OFFSET(gui_window, flags, 0x8);
RS3D_CHECK_OFFSET(gui_window, user, 0xc);
RS3D_CHECK_OFFSET(gui_window, style, 0x10);
RS3D_CHECK_OFFSET(gui_window, title, 0x14);
RS3D_CHECK_OFFSET(gui_window, title_height, 0x18);
RS3D_CHECK_OFFSET(gui_window, frame_top, 0x1c);
RS3D_CHECK_OFFSET(gui_window, frame_bottom, 0x20);
RS3D_CHECK_OFFSET(gui_window, frame_left, 0x24);
RS3D_CHECK_OFFSET(gui_window, frame_right, 0x28);
RS3D_CHECK_OFFSET(gui_window, close_button, 0x2c);

typedef void *voidp;

typedef voidp gzFile;

typedef ulong uLong;

typedef z_stream_s z_stream;

struct z_stream_s {
    Bytef *next_in;   /* 0x0 */
    uInt avail_in;   /* 0x4 */
    uLong total_in;   /* 0x8 */
    Bytef *next_out;   /* 0xc */
    uInt avail_out;   /* 0x10 */
    uLong total_out;   /* 0x14 */
    char *msg;   /* 0x18 */
    internal_state *state;   /* 0x1c */
    alloc_func zalloc;   /* 0x20 */
    free_func zfree;   /* 0x24 */
    voidpf opaque;   /* 0x28 */
    int data_type;   /* 0x2c */
    uLong adler;   /* 0x30 */
    uLong reserved;   /* 0x34 */
};
RS3D_CHECK_SIZE(z_stream_s, 0x38);
RS3D_CHECK_OFFSET(z_stream_s, next_in, 0x0);
RS3D_CHECK_OFFSET(z_stream_s, avail_in, 0x4);
RS3D_CHECK_OFFSET(z_stream_s, total_in, 0x8);
RS3D_CHECK_OFFSET(z_stream_s, next_out, 0xc);
RS3D_CHECK_OFFSET(z_stream_s, avail_out, 0x10);
RS3D_CHECK_OFFSET(z_stream_s, total_out, 0x14);
RS3D_CHECK_OFFSET(z_stream_s, msg, 0x18);
RS3D_CHECK_OFFSET(z_stream_s, state, 0x1c);
RS3D_CHECK_OFFSET(z_stream_s, zalloc, 0x20);
RS3D_CHECK_OFFSET(z_stream_s, zfree, 0x24);
RS3D_CHECK_OFFSET(z_stream_s, opaque, 0x28);
RS3D_CHECK_OFFSET(z_stream_s, data_type, 0x2c);
RS3D_CHECK_OFFSET(z_stream_s, adler, 0x30);
RS3D_CHECK_OFFSET(z_stream_s, reserved, 0x34);

struct gz_stream {
    z_stream stream;   /* 0x0 */
    int z_err;   /* 0x38 */
    int z_eof;   /* 0x3c */
    FILE *file;   /* 0x40 */
    Byte *inbuf;   /* 0x44 */
    Byte *outbuf;   /* 0x48 */
    uLong crc;   /* 0x4c */
    char *msg;   /* 0x50 */
    char *path;   /* 0x54 */
    int transparent;   /* 0x58 */
    char mode;   /* 0x5c */
    unsigned char _gap_0x5d[3];
    long startpos;   /* 0x60 */
};
RS3D_CHECK_SIZE(gz_stream, 0x64);
RS3D_CHECK_OFFSET(gz_stream, stream, 0x0);
RS3D_CHECK_OFFSET(gz_stream, z_err, 0x38);
RS3D_CHECK_OFFSET(gz_stream, z_eof, 0x3c);
RS3D_CHECK_OFFSET(gz_stream, file, 0x40);
RS3D_CHECK_OFFSET(gz_stream, inbuf, 0x44);
RS3D_CHECK_OFFSET(gz_stream, outbuf, 0x48);
RS3D_CHECK_OFFSET(gz_stream, crc, 0x4c);
RS3D_CHECK_OFFSET(gz_stream, msg, 0x50);
RS3D_CHECK_OFFSET(gz_stream, path, 0x54);
RS3D_CHECK_OFFSET(gz_stream, transparent, 0x58);
RS3D_CHECK_OFFSET(gz_stream, mode, 0x5c);
RS3D_CHECK_OFFSET(gz_stream, startpos, 0x60);

struct hal_alpha_src {
    uchar *map;   /* 0x0 */
    uint shift;   /* 0x4 */
};
RS3D_CHECK_SIZE(hal_alpha_src, 0x8);
RS3D_CHECK_OFFSET(hal_alpha_src, map, 0x0);
RS3D_CHECK_OFFSET(hal_alpha_src, shift, 0x4);

struct hal_anim_desc {
    hal_anim_track *tracks;   /* 0x0 */
    unsigned char _gap_0x4[10];
    ushort num_tracks;   /* 0xe */
};
RS3D_CHECK_SIZE(hal_anim_desc, 0x10);
RS3D_CHECK_OFFSET(hal_anim_desc, tracks, 0x0);
RS3D_CHECK_OFFSET(hal_anim_desc, num_tracks, 0xe);

struct hal_anim_key {
    int key;   /* 0x0 */
    float frac;   /* 0x4 */
};
RS3D_CHECK_SIZE(hal_anim_key, 0x8);
RS3D_CHECK_OFFSET(hal_anim_key, key, 0x0);
RS3D_CHECK_OFFSET(hal_anim_key, frac, 0x4);

struct hal_anim_slot {
    hal_matrix **nodes;   /* 0x0 */
    uint num_nodes;   /* 0x4 */
    hal_animset *animset;   /* 0x8 */
    hal_anim_state *states;   /* 0xc */
    uchar used;   /* 0x10 */
    uchar owns_nodes;   /* 0x11 */
    uchar pad_0x12[2];   /* 0x12 */
};
RS3D_CHECK_SIZE(hal_anim_slot, 0x14);
RS3D_CHECK_OFFSET(hal_anim_slot, nodes, 0x0);
RS3D_CHECK_OFFSET(hal_anim_slot, num_nodes, 0x4);
RS3D_CHECK_OFFSET(hal_anim_slot, animset, 0x8);
RS3D_CHECK_OFFSET(hal_anim_slot, states, 0xc);
RS3D_CHECK_OFFSET(hal_anim_slot, used, 0x10);
RS3D_CHECK_OFFSET(hal_anim_slot, owns_nodes, 0x11);
RS3D_CHECK_OFFSET(hal_anim_slot, pad_0x12, 0x12);

struct hal_anim_state {
    float time;   /* 0x0 */
    float duration;   /* 0x4 */
    uchar flags;   /* 0x8 */
    uchar pad_0x9[3];   /* 0x9 */
    hal_anim_key *keys;   /* 0xc */
};
RS3D_CHECK_SIZE(hal_anim_state, 0x10);
RS3D_CHECK_OFFSET(hal_anim_state, time, 0x0);
RS3D_CHECK_OFFSET(hal_anim_state, duration, 0x4);
RS3D_CHECK_OFFSET(hal_anim_state, flags, 0x8);
RS3D_CHECK_OFFSET(hal_anim_state, pad_0x9, 0x9);
RS3D_CHECK_OFFSET(hal_anim_state, keys, 0xc);

struct hal_anim_track {
    int num_keys;   /* 0x0 */
    uchar channels;   /* 0x4 */
    unsigned char _gap_0x5[3];
    short *key_times;   /* 0x8 */
    short *pivot;   /* 0xc */
    short *scale;   /* 0x10 */
    short *rot;   /* 0x14 */
    short *pos;   /* 0x18 */
};
RS3D_CHECK_SIZE(hal_anim_track, 0x1c);
RS3D_CHECK_OFFSET(hal_anim_track, num_keys, 0x0);
RS3D_CHECK_OFFSET(hal_anim_track, channels, 0x4);
RS3D_CHECK_OFFSET(hal_anim_track, key_times, 0x8);
RS3D_CHECK_OFFSET(hal_anim_track, pivot, 0xc);
RS3D_CHECK_OFFSET(hal_anim_track, scale, 0x10);
RS3D_CHECK_OFFSET(hal_anim_track, rot, 0x14);
RS3D_CHECK_OFFSET(hal_anim_track, pos, 0x18);

struct hal_animset {
    uint num_anims;   /* 0x0 */
    hal_anim_desc *anims;   /* 0x4 */
};
RS3D_CHECK_SIZE(hal_animset, 0x8);
RS3D_CHECK_OFFSET(hal_animset, num_anims, 0x0);
RS3D_CHECK_OFFSET(hal_animset, anims, 0x4);

struct hal_color {
    float r;   /* 0x0 */
    float g;   /* 0x4 */
    float b;   /* 0x8 */
    float a;   /* 0xc */
};
RS3D_CHECK_SIZE(hal_color, 0x10);
RS3D_CHECK_OFFSET(hal_color, r, 0x0);
RS3D_CHECK_OFFSET(hal_color, g, 0x4);
RS3D_CHECK_OFFSET(hal_color, b, 0x8);
RS3D_CHECK_OFFSET(hal_color, a, 0xc);

struct hal_d3d_card_mode {
    uint vendor_id;   /* 0x0 */
    uint device_id;   /* 0x4 */
    uchar texcoord_mode;   /* 0x8 */
    unsigned char _gap_0x9[3];
};
RS3D_CHECK_SIZE(hal_d3d_card_mode, 0xc);
RS3D_CHECK_OFFSET(hal_d3d_card_mode, vendor_id, 0x0);
RS3D_CHECK_OFFSET(hal_d3d_card_mode, device_id, 0x4);
RS3D_CHECK_OFFSET(hal_d3d_card_mode, texcoord_mode, 0x8);

struct hal_d3d_palette {
    hal_rgb *rgb;   /* 0x0 */
    LPDIRECTDRAWPALETTE ddpal;   /* 0x4 */
    ushort count;   /* 0x8 */
    uchar pad_0xa[2];   /* 0xa */
};
RS3D_CHECK_SIZE(hal_d3d_palette, 0xc);
RS3D_CHECK_OFFSET(hal_d3d_palette, rgb, 0x0);
RS3D_CHECK_OFFSET(hal_d3d_palette, ddpal, 0x4);
RS3D_CHECK_OFFSET(hal_d3d_palette, count, 0x8);
RS3D_CHECK_OFFSET(hal_d3d_palette, pad_0xa, 0xa);

struct hal_d3d_sorttri {
    short next;   /* 0x0 */
    short prev;   /* 0x2 */
    uint v0;   /* 0x4 */
    uint v1;   /* 0x8 */
    uint v2;   /* 0xc */
    float depth;   /* 0x10 */
    byte nocull;   /* 0x14 */
    byte pad_0x15[3];   /* 0x15 */
};
RS3D_CHECK_SIZE(hal_d3d_sorttri, 0x18);
RS3D_CHECK_OFFSET(hal_d3d_sorttri, next, 0x0);
RS3D_CHECK_OFFSET(hal_d3d_sorttri, prev, 0x2);
RS3D_CHECK_OFFSET(hal_d3d_sorttri, v0, 0x4);
RS3D_CHECK_OFFSET(hal_d3d_sorttri, v1, 0x8);
RS3D_CHECK_OFFSET(hal_d3d_sorttri, v2, 0xc);
RS3D_CHECK_OFFSET(hal_d3d_sorttri, depth, 0x10);
RS3D_CHECK_OFFSET(hal_d3d_sorttri, nocull, 0x14);
RS3D_CHECK_OFFSET(hal_d3d_sorttri, pad_0x15, 0x15);

typedef int hal_d3d_stateflags;   /* enum, 4 bytes */
enum {
    HAL_D3D_FIXED_DEPTH = 1,
    HAL_D3D_VSYNC = 2,
    HAL_D3D_CULL = 4,
    HAL_D3D_FOG = 8,
    HAL_D3D_ITERATED_COLOR = 16,
    HAL_D3D_ALPHA_BLEND = 32,
    HAL_D3D_BILINEAR = 64,
    HAL_D3D_MATCH_ZDEPTH = 128
};

struct hal_d3d_texformat {
    ushort flags;   /* 0x0 */
    uchar r_shift;   /* 0x2 */
    uchar r_bits;   /* 0x3 */
    uchar g_shift;   /* 0x4 */
    uchar g_bits;   /* 0x5 */
    uchar b_shift;   /* 0x6 */
    uchar b_bits;   /* 0x7 */
    uchar a_shift;   /* 0x8 */
    uchar a_bits;   /* 0x9 */
    unsigned char _gap_0xa[2];
    DDPIXELFORMAT ddpf;   /* 0xc */
};
RS3D_CHECK_SIZE(hal_d3d_texformat, 0x2c);
RS3D_CHECK_OFFSET(hal_d3d_texformat, flags, 0x0);
RS3D_CHECK_OFFSET(hal_d3d_texformat, r_shift, 0x2);
RS3D_CHECK_OFFSET(hal_d3d_texformat, r_bits, 0x3);
RS3D_CHECK_OFFSET(hal_d3d_texformat, g_shift, 0x4);
RS3D_CHECK_OFFSET(hal_d3d_texformat, g_bits, 0x5);
RS3D_CHECK_OFFSET(hal_d3d_texformat, b_shift, 0x6);
RS3D_CHECK_OFFSET(hal_d3d_texformat, b_bits, 0x7);
RS3D_CHECK_OFFSET(hal_d3d_texformat, a_shift, 0x8);
RS3D_CHECK_OFFSET(hal_d3d_texformat, a_bits, 0x9);
RS3D_CHECK_OFFSET(hal_d3d_texformat, ddpf, 0xc);

struct hal_d3d_texture {
    ushort format;   /* 0x0 */
    ushort palette;   /* 0x2 */
    ushort width;   /* 0x4 */
    ushort height;   /* 0x6 */
    ushort surf_width;   /* 0x8 */
    ushort surf_height;   /* 0xa */
    float u_scale[2];   /* 0xc */
    float v_scale[2];   /* 0x14 */
    float u_bias[2];   /* 0x1c */
    float v_bias[2];   /* 0x24 */
    hal_rgba colorkey;   /* 0x2c */
    uint data_size;   /* 0x30 */
    LPDIRECTDRAWSURFACE4 surface;   /* 0x34 */
    LPDIRECT3DTEXTURE2 texture;   /* 0x38 */
    DDPIXELFORMAT *pixel_format;   /* 0x3c */
    uchar num_mipmaps;   /* 0x40 */
    char name[32];   /* 0x41 */
    uchar pad_0x61[3];   /* 0x61 */
};
RS3D_CHECK_SIZE(hal_d3d_texture, 0x64);
RS3D_CHECK_OFFSET(hal_d3d_texture, format, 0x0);
RS3D_CHECK_OFFSET(hal_d3d_texture, palette, 0x2);
RS3D_CHECK_OFFSET(hal_d3d_texture, width, 0x4);
RS3D_CHECK_OFFSET(hal_d3d_texture, height, 0x6);
RS3D_CHECK_OFFSET(hal_d3d_texture, surf_width, 0x8);
RS3D_CHECK_OFFSET(hal_d3d_texture, surf_height, 0xa);
RS3D_CHECK_OFFSET(hal_d3d_texture, u_scale, 0xc);
RS3D_CHECK_OFFSET(hal_d3d_texture, v_scale, 0x14);
RS3D_CHECK_OFFSET(hal_d3d_texture, u_bias, 0x1c);
RS3D_CHECK_OFFSET(hal_d3d_texture, v_bias, 0x24);
RS3D_CHECK_OFFSET(hal_d3d_texture, colorkey, 0x2c);
RS3D_CHECK_OFFSET(hal_d3d_texture, data_size, 0x30);
RS3D_CHECK_OFFSET(hal_d3d_texture, surface, 0x34);
RS3D_CHECK_OFFSET(hal_d3d_texture, texture, 0x38);
RS3D_CHECK_OFFSET(hal_d3d_texture, pixel_format, 0x3c);
RS3D_CHECK_OFFSET(hal_d3d_texture, num_mipmaps, 0x40);
RS3D_CHECK_OFFSET(hal_d3d_texture, name, 0x41);
RS3D_CHECK_OFFSET(hal_d3d_texture, pad_0x61, 0x61);

struct hal_d3d_vars {
    short width;   /* 0x0 */
    short view_height;   /* 0x2 */
    short height;   /* 0x4 */
    byte depth;   /* 0x6 */
    unsigned char _gap_0x7[1];
    uint z_depth;   /* 0x8 */
    short border_top;   /* 0xc */
    short border_bottom;   /* 0xe */
    byte has_zbuffer;   /* 0x10 */
    byte lighting;   /* 0x11 */
    unsigned char _gap_0x12[2];
    LPDIRECTDRAWSURFACE4 primary;   /* 0x14 */
    LPDIRECTDRAWSURFACE4 backbuffer;   /* 0x18 */
    LPDIRECTDRAWSURFACE4 zbuffer;   /* 0x1c */
    LPDIRECT3D3 direct3d;   /* 0x20 */
    LPDIRECT3DDEVICE3 device;   /* 0x24 */
    D3DDEVICEDESC hal_caps;   /* 0x28 */
    D3DDEVICEDESC hel_caps;   /* 0x124 */
    LPDIRECT3DVIEWPORT3 viewport;   /* 0x220 */
    hal_d3d_stateflags state;   /* 0x224 */
    hal_xvertex *xverts;   /* 0x228 */
    D3DTLVERTEX *verts;   /* 0x22c */
    float far_z;   /* 0x230 */
    float near_z;   /* 0x234 */
    float fixed_rhw;   /* 0x238 */
    float fixed_z;   /* 0x23c */
    float fog_start;   /* 0x240 */
    float fog_end;   /* 0x244 */
    float fog_start_z;   /* 0x248 */
    float fog_end_z;   /* 0x24c */
    float fog_scale;   /* 0x250 */
    uint const_color;   /* 0x254 */
    uint vtx_num;   /* 0x258 */
    hal_material_desc *cur_material;   /* 0x25c */
    hal_d3d_texture *cur_texture;   /* 0x260 */
    float u_bias;   /* 0x264 */
    float v_bias;   /* 0x268 */
    float u_scale;   /* 0x26c */
    float v_scale;   /* 0x270 */
    float center_x;   /* 0x274 */
    float center_y;   /* 0x278 */
    float scale_x;   /* 0x27c */
    float scale_y;   /* 0x280 */
    byte invert_alpha;   /* 0x284 */
    byte no_blend_factors;   /* 0x285 */
    bool has_alpha_test;   /* 0x286 */
    byte vertex_fog;   /* 0x287 */
};
RS3D_CHECK_SIZE(hal_d3d_vars, 0x288);
RS3D_CHECK_OFFSET(hal_d3d_vars, width, 0x0);
RS3D_CHECK_OFFSET(hal_d3d_vars, view_height, 0x2);
RS3D_CHECK_OFFSET(hal_d3d_vars, height, 0x4);
RS3D_CHECK_OFFSET(hal_d3d_vars, depth, 0x6);
RS3D_CHECK_OFFSET(hal_d3d_vars, z_depth, 0x8);
RS3D_CHECK_OFFSET(hal_d3d_vars, border_top, 0xc);
RS3D_CHECK_OFFSET(hal_d3d_vars, border_bottom, 0xe);
RS3D_CHECK_OFFSET(hal_d3d_vars, has_zbuffer, 0x10);
RS3D_CHECK_OFFSET(hal_d3d_vars, lighting, 0x11);
RS3D_CHECK_OFFSET(hal_d3d_vars, primary, 0x14);
RS3D_CHECK_OFFSET(hal_d3d_vars, backbuffer, 0x18);
RS3D_CHECK_OFFSET(hal_d3d_vars, zbuffer, 0x1c);
RS3D_CHECK_OFFSET(hal_d3d_vars, direct3d, 0x20);
RS3D_CHECK_OFFSET(hal_d3d_vars, device, 0x24);
RS3D_CHECK_OFFSET(hal_d3d_vars, hal_caps, 0x28);
RS3D_CHECK_OFFSET(hal_d3d_vars, hel_caps, 0x124);
RS3D_CHECK_OFFSET(hal_d3d_vars, viewport, 0x220);
RS3D_CHECK_OFFSET(hal_d3d_vars, state, 0x224);
RS3D_CHECK_OFFSET(hal_d3d_vars, xverts, 0x228);
RS3D_CHECK_OFFSET(hal_d3d_vars, verts, 0x22c);
RS3D_CHECK_OFFSET(hal_d3d_vars, far_z, 0x230);
RS3D_CHECK_OFFSET(hal_d3d_vars, near_z, 0x234);
RS3D_CHECK_OFFSET(hal_d3d_vars, fixed_rhw, 0x238);
RS3D_CHECK_OFFSET(hal_d3d_vars, fixed_z, 0x23c);
RS3D_CHECK_OFFSET(hal_d3d_vars, fog_start, 0x240);
RS3D_CHECK_OFFSET(hal_d3d_vars, fog_end, 0x244);
RS3D_CHECK_OFFSET(hal_d3d_vars, fog_start_z, 0x248);
RS3D_CHECK_OFFSET(hal_d3d_vars, fog_end_z, 0x24c);
RS3D_CHECK_OFFSET(hal_d3d_vars, fog_scale, 0x250);
RS3D_CHECK_OFFSET(hal_d3d_vars, const_color, 0x254);
RS3D_CHECK_OFFSET(hal_d3d_vars, vtx_num, 0x258);
RS3D_CHECK_OFFSET(hal_d3d_vars, cur_material, 0x25c);
RS3D_CHECK_OFFSET(hal_d3d_vars, cur_texture, 0x260);
RS3D_CHECK_OFFSET(hal_d3d_vars, u_bias, 0x264);
RS3D_CHECK_OFFSET(hal_d3d_vars, v_bias, 0x268);
RS3D_CHECK_OFFSET(hal_d3d_vars, u_scale, 0x26c);
RS3D_CHECK_OFFSET(hal_d3d_vars, v_scale, 0x270);
RS3D_CHECK_OFFSET(hal_d3d_vars, center_x, 0x274);
RS3D_CHECK_OFFSET(hal_d3d_vars, center_y, 0x278);
RS3D_CHECK_OFFSET(hal_d3d_vars, scale_x, 0x27c);
RS3D_CHECK_OFFSET(hal_d3d_vars, scale_y, 0x280);
RS3D_CHECK_OFFSET(hal_d3d_vars, invert_alpha, 0x284);
RS3D_CHECK_OFFSET(hal_d3d_vars, no_blend_factors, 0x285);
RS3D_CHECK_OFFSET(hal_d3d_vars, has_alpha_test, 0x286);
RS3D_CHECK_OFFSET(hal_d3d_vars, vertex_fog, 0x287);

struct hal_dbg_char {
    short x;   /* 0x0 */
    short y;   /* 0x2 */
    char ch;   /* 0x4 */
    unsigned char _gap_0x5[1];
};
RS3D_CHECK_SIZE(hal_dbg_char, 0x6);
RS3D_CHECK_OFFSET(hal_dbg_char, x, 0x0);
RS3D_CHECK_OFFSET(hal_dbg_char, y, 0x2);
RS3D_CHECK_OFFSET(hal_dbg_char, ch, 0x4);

struct hal_rgb {
    uchar r;   /* 0x0 */
    uchar g;   /* 0x1 */
    uchar b;   /* 0x2 */
};
RS3D_CHECK_SIZE(hal_rgb, 0x3);
RS3D_CHECK_OFFSET(hal_rgb, r, 0x0);
RS3D_CHECK_OFFSET(hal_rgb, g, 0x1);
RS3D_CHECK_OFFSET(hal_rgb, b, 0x2);

struct hal_dbg_font {
    uchar format;   /* 0x0 */
    unsigned char _gap_0x1[3];
    ushort width;   /* 0x4 */
    ushort height;   /* 0x6 */
    unsigned char _gap_0x8[4];
    hal_rgb palette[16];   /* 0xc */
};
RS3D_CHECK_SIZE(hal_dbg_font, 0x3c);
RS3D_CHECK_OFFSET(hal_dbg_font, format, 0x0);
RS3D_CHECK_OFFSET(hal_dbg_font, width, 0x4);
RS3D_CHECK_OFFSET(hal_dbg_font, height, 0x6);
RS3D_CHECK_OFFSET(hal_dbg_font, palette, 0xc);

struct hal_dl_chunk {
    hal_dl_chunk *next;   /* 0x0 */
    hal_dl_chunk *prev;   /* 0x4 */
    uchar data[4096];   /* 0x8 */
};
RS3D_CHECK_SIZE(hal_dl_chunk, 0x1008);
RS3D_CHECK_OFFSET(hal_dl_chunk, next, 0x0);
RS3D_CHECK_OFFSET(hal_dl_chunk, prev, 0x4);
RS3D_CHECK_OFFSET(hal_dl_chunk, data, 0x8);

struct hal_dl_flatquad {
    uchar op;   /* 0x0 */
    unsigned char _gap_0x1[1];
    ushort normal;   /* 0x2 */
    uint flags;   /* 0x4 */
    ushort verts[4];   /* 0x8 */
    hal_rgba color;   /* 0x10 */
};
RS3D_CHECK_SIZE(hal_dl_flatquad, 0x14);
RS3D_CHECK_OFFSET(hal_dl_flatquad, op, 0x0);
RS3D_CHECK_OFFSET(hal_dl_flatquad, normal, 0x2);
RS3D_CHECK_OFFSET(hal_dl_flatquad, flags, 0x4);
RS3D_CHECK_OFFSET(hal_dl_flatquad, verts, 0x8);
RS3D_CHECK_OFFSET(hal_dl_flatquad, color, 0x10);

struct hal_dl_flattexquad {
    uchar op;   /* 0x0 */
    unsigned char _gap_0x1[1];
    ushort normal;   /* 0x2 */
    uint flags;   /* 0x4 */
    ushort verts[4];   /* 0x8 */
    hal_rgba color;   /* 0x10 */
    float uvs[8];   /* 0x14 */
};
RS3D_CHECK_SIZE(hal_dl_flattexquad, 0x34);
RS3D_CHECK_OFFSET(hal_dl_flattexquad, op, 0x0);
RS3D_CHECK_OFFSET(hal_dl_flattexquad, normal, 0x2);
RS3D_CHECK_OFFSET(hal_dl_flattexquad, flags, 0x4);
RS3D_CHECK_OFFSET(hal_dl_flattexquad, verts, 0x8);
RS3D_CHECK_OFFSET(hal_dl_flattexquad, color, 0x10);
RS3D_CHECK_OFFSET(hal_dl_flattexquad, uvs, 0x14);

struct hal_dl_flattexrect {
    uchar op;   /* 0x0 */
    unsigned char _gap_0x1[3];
    float x1;   /* 0x4 */
    float y1;   /* 0x8 */
    float x2;   /* 0xc */
    float y2;   /* 0x10 */
    float u0;   /* 0x14 */
    float v0;   /* 0x18 */
    float u1;   /* 0x1c */
    float v1;   /* 0x20 */
    hal_rgba color;   /* 0x24 */
};
RS3D_CHECK_SIZE(hal_dl_flattexrect, 0x28);
RS3D_CHECK_OFFSET(hal_dl_flattexrect, op, 0x0);
RS3D_CHECK_OFFSET(hal_dl_flattexrect, x1, 0x4);
RS3D_CHECK_OFFSET(hal_dl_flattexrect, y1, 0x8);
RS3D_CHECK_OFFSET(hal_dl_flattexrect, x2, 0xc);
RS3D_CHECK_OFFSET(hal_dl_flattexrect, y2, 0x10);
RS3D_CHECK_OFFSET(hal_dl_flattexrect, u0, 0x14);
RS3D_CHECK_OFFSET(hal_dl_flattexrect, v0, 0x18);
RS3D_CHECK_OFFSET(hal_dl_flattexrect, u1, 0x1c);
RS3D_CHECK_OFFSET(hal_dl_flattexrect, v1, 0x20);
RS3D_CHECK_OFFSET(hal_dl_flattexrect, color, 0x24);

struct hal_dl_flattextri {
    uchar op;   /* 0x0 */
    unsigned char _gap_0x1[3];
    uint flags;   /* 0x4 */
    ushort verts[3];   /* 0x8 */
    ushort normal;   /* 0xe */
    hal_rgba color;   /* 0x10 */
    float uvs[6];   /* 0x14 */
};
RS3D_CHECK_SIZE(hal_dl_flattextri, 0x2c);
RS3D_CHECK_OFFSET(hal_dl_flattextri, op, 0x0);
RS3D_CHECK_OFFSET(hal_dl_flattextri, flags, 0x4);
RS3D_CHECK_OFFSET(hal_dl_flattextri, verts, 0x8);
RS3D_CHECK_OFFSET(hal_dl_flattextri, normal, 0xe);
RS3D_CHECK_OFFSET(hal_dl_flattextri, color, 0x10);
RS3D_CHECK_OFFSET(hal_dl_flattextri, uvs, 0x14);

struct hal_dl_flattri {
    uchar op;   /* 0x0 */
    unsigned char _gap_0x1[3];
    uint flags;   /* 0x4 */
    ushort verts[3];   /* 0x8 */
    ushort normal;   /* 0xe */
    hal_rgba color;   /* 0x10 */
};
RS3D_CHECK_SIZE(hal_dl_flattri, 0x14);
RS3D_CHECK_OFFSET(hal_dl_flattri, op, 0x0);
RS3D_CHECK_OFFSET(hal_dl_flattri, flags, 0x4);
RS3D_CHECK_OFFSET(hal_dl_flattri, verts, 0x8);
RS3D_CHECK_OFFSET(hal_dl_flattri, normal, 0xe);
RS3D_CHECK_OFFSET(hal_dl_flattri, color, 0x10);

struct hal_hmtile {
    hal_hmtile *next;   /* 0x0 */
    hal_hmtile *prev;   /* 0x4 */
    short x;   /* 0x8 */
    short y;   /* 0xa */
    short z;   /* 0xc */
    unsigned char _gap_0xe[2];
    uchar lods[5];   /* 0x10 */
    uchar color_shift;   /* 0x15 */
    ushort blends[5];   /* 0x16 */
    ushort size;   /* 0x20 */
    short step;   /* 0x22 */
    sbyte *heights;   /* 0x24 */
    hal_rgba *colors;   /* 0x28 */
    ushort mat_id;   /* 0x2c */
    ushort flags;   /* 0x2e */
};
RS3D_CHECK_SIZE(hal_hmtile, 0x30);
RS3D_CHECK_OFFSET(hal_hmtile, next, 0x0);
RS3D_CHECK_OFFSET(hal_hmtile, prev, 0x4);
RS3D_CHECK_OFFSET(hal_hmtile, x, 0x8);
RS3D_CHECK_OFFSET(hal_hmtile, y, 0xa);
RS3D_CHECK_OFFSET(hal_hmtile, z, 0xc);
RS3D_CHECK_OFFSET(hal_hmtile, lods, 0x10);
RS3D_CHECK_OFFSET(hal_hmtile, color_shift, 0x15);
RS3D_CHECK_OFFSET(hal_hmtile, blends, 0x16);
RS3D_CHECK_OFFSET(hal_hmtile, size, 0x20);
RS3D_CHECK_OFFSET(hal_hmtile, step, 0x22);
RS3D_CHECK_OFFSET(hal_hmtile, heights, 0x24);
RS3D_CHECK_OFFSET(hal_hmtile, colors, 0x28);
RS3D_CHECK_OFFSET(hal_hmtile, mat_id, 0x2c);
RS3D_CHECK_OFFSET(hal_hmtile, flags, 0x2e);

struct hal_dl_hmtile {
    uchar op;   /* 0x0 */
    uchar textured;   /* 0x1 */
    unsigned char _gap_0x2[2];
    hal_hmtile tile;   /* 0x4 */
};
RS3D_CHECK_SIZE(hal_dl_hmtile, 0x34);
RS3D_CHECK_OFFSET(hal_dl_hmtile, op, 0x0);
RS3D_CHECK_OFFSET(hal_dl_hmtile, textured, 0x1);
RS3D_CHECK_OFFSET(hal_dl_hmtile, tile, 0x4);

struct hal_light {
    hal_light *next;   /* 0x0 */
    hal_light *prev;   /* 0x4 */
    byte type;   /* 0x8 */
    unsigned char _gap_0x9[3];
    hal_vec3 pos;   /* 0xc */
    hal_vec3 dir;   /* 0x18 */
    float color[3];   /* 0x24 */
    float radius;   /* 0x30 */
    float angle;   /* 0x34 */
    hal_vec3 model_pos;   /* 0x38 */
    hal_vec3 model_dir;   /* 0x44 */
    float model_radius;   /* 0x50 */
    float cos_half_angle;   /* 0x54 */
};
RS3D_CHECK_SIZE(hal_light, 0x58);
RS3D_CHECK_OFFSET(hal_light, next, 0x0);
RS3D_CHECK_OFFSET(hal_light, prev, 0x4);
RS3D_CHECK_OFFSET(hal_light, type, 0x8);
RS3D_CHECK_OFFSET(hal_light, pos, 0xc);
RS3D_CHECK_OFFSET(hal_light, dir, 0x18);
RS3D_CHECK_OFFSET(hal_light, color, 0x24);
RS3D_CHECK_OFFSET(hal_light, radius, 0x30);
RS3D_CHECK_OFFSET(hal_light, angle, 0x34);
RS3D_CHECK_OFFSET(hal_light, model_pos, 0x38);
RS3D_CHECK_OFFSET(hal_light, model_dir, 0x44);
RS3D_CHECK_OFFSET(hal_light, model_radius, 0x50);
RS3D_CHECK_OFFSET(hal_light, cos_half_angle, 0x54);

struct hal_dl_light {
    uchar op;   /* 0x0 */
    uchar view_light;   /* 0x1 */
    unsigned char _gap_0x2[2];
    hal_light light;   /* 0x4 */
};
RS3D_CHECK_SIZE(hal_dl_light, 0x5c);
RS3D_CHECK_OFFSET(hal_dl_light, op, 0x0);
RS3D_CHECK_OFFSET(hal_dl_light, view_light, 0x1);
RS3D_CHECK_OFFSET(hal_dl_light, light, 0x4);

struct hal_dl_projection {
    uchar op;   /* 0x0 */
    unsigned char _gap_0x1[3];
    float *matrix;   /* 0x4 */
};
RS3D_CHECK_SIZE(hal_dl_projection, 0x8);
RS3D_CHECK_OFFSET(hal_dl_projection, op, 0x0);
RS3D_CHECK_OFFSET(hal_dl_projection, matrix, 0x4);

struct hal_dl_quad {
    uchar op;   /* 0x0 */
    unsigned char _gap_0x1[3];
    uint flags;   /* 0x4 */
    ushort verts[4];   /* 0x8 */
    ushort normals[4];   /* 0x10 */
    hal_rgba colors[4];   /* 0x18 */
};
RS3D_CHECK_SIZE(hal_dl_quad, 0x28);
RS3D_CHECK_OFFSET(hal_dl_quad, op, 0x0);
RS3D_CHECK_OFFSET(hal_dl_quad, flags, 0x4);
RS3D_CHECK_OFFSET(hal_dl_quad, verts, 0x8);
RS3D_CHECK_OFFSET(hal_dl_quad, normals, 0x10);
RS3D_CHECK_OFFSET(hal_dl_quad, colors, 0x18);

struct hal_dl_renderstate {
    uchar op;   /* 0x0 */
    uchar dither;   /* 0x1 */
    ushort flags;   /* 0x2 */
    float fixed_z;   /* 0x4 */
    float fixed_scale;   /* 0x8 */
    float near_clip;   /* 0xc */
    float far_clip;   /* 0x10 */
};
RS3D_CHECK_SIZE(hal_dl_renderstate, 0x14);
RS3D_CHECK_OFFSET(hal_dl_renderstate, op, 0x0);
RS3D_CHECK_OFFSET(hal_dl_renderstate, dither, 0x1);
RS3D_CHECK_OFFSET(hal_dl_renderstate, flags, 0x2);
RS3D_CHECK_OFFSET(hal_dl_renderstate, fixed_z, 0x4);
RS3D_CHECK_OFFSET(hal_dl_renderstate, fixed_scale, 0x8);
RS3D_CHECK_OFFSET(hal_dl_renderstate, near_clip, 0xc);
RS3D_CHECK_OFFSET(hal_dl_renderstate, far_clip, 0x10);

struct hal_dl_texquad {
    uchar op;   /* 0x0 */
    unsigned char _gap_0x1[3];
    uint flags;   /* 0x4 */
    ushort verts[4];   /* 0x8 */
    ushort normals[4];   /* 0x10 */
    hal_rgba colors[4];   /* 0x18 */
    float uvs[8];   /* 0x28 */
};
RS3D_CHECK_SIZE(hal_dl_texquad, 0x48);
RS3D_CHECK_OFFSET(hal_dl_texquad, op, 0x0);
RS3D_CHECK_OFFSET(hal_dl_texquad, flags, 0x4);
RS3D_CHECK_OFFSET(hal_dl_texquad, verts, 0x8);
RS3D_CHECK_OFFSET(hal_dl_texquad, normals, 0x10);
RS3D_CHECK_OFFSET(hal_dl_texquad, colors, 0x18);
RS3D_CHECK_OFFSET(hal_dl_texquad, uvs, 0x28);

struct hal_dl_textri {
    uchar op;   /* 0x0 */
    unsigned char _gap_0x1[3];
    uint flags;   /* 0x4 */
    ushort verts[3];   /* 0x8 */
    ushort normals[3];   /* 0xe */
    hal_rgba colors[3];   /* 0x14 */
    float uvs[6];   /* 0x20 */
};
RS3D_CHECK_SIZE(hal_dl_textri, 0x38);
RS3D_CHECK_OFFSET(hal_dl_textri, op, 0x0);
RS3D_CHECK_OFFSET(hal_dl_textri, flags, 0x4);
RS3D_CHECK_OFFSET(hal_dl_textri, verts, 0x8);
RS3D_CHECK_OFFSET(hal_dl_textri, normals, 0xe);
RS3D_CHECK_OFFSET(hal_dl_textri, colors, 0x14);
RS3D_CHECK_OFFSET(hal_dl_textri, uvs, 0x20);

struct hal_dl_tri {
    uchar op;   /* 0x0 */
    unsigned char _gap_0x1[3];
    uint flags;   /* 0x4 */
    ushort verts[3];   /* 0x8 */
    ushort normals[3];   /* 0xe */
    hal_rgba colors[3];   /* 0x14 */
};
RS3D_CHECK_SIZE(hal_dl_tri, 0x20);
RS3D_CHECK_OFFSET(hal_dl_tri, op, 0x0);
RS3D_CHECK_OFFSET(hal_dl_tri, flags, 0x4);
RS3D_CHECK_OFFSET(hal_dl_tri, verts, 0x8);
RS3D_CHECK_OFFSET(hal_dl_tri, normals, 0xe);
RS3D_CHECK_OFFSET(hal_dl_tri, colors, 0x14);

struct hal_dl_vertices {
    uchar op;   /* 0x0 */
    uchar float_vertices;   /* 0x1 */
    uchar float_normals;   /* 0x2 */
    unsigned char _gap_0x3[1];
    void *vertices;   /* 0x4 */
    void *normals;   /* 0x8 */
    uint vertex_num;   /* 0xc */
    uint num_normals;   /* 0x10 */
};
RS3D_CHECK_SIZE(hal_dl_vertices, 0x14);
RS3D_CHECK_OFFSET(hal_dl_vertices, op, 0x0);
RS3D_CHECK_OFFSET(hal_dl_vertices, float_vertices, 0x1);
RS3D_CHECK_OFFSET(hal_dl_vertices, float_normals, 0x2);
RS3D_CHECK_OFFSET(hal_dl_vertices, vertices, 0x4);
RS3D_CHECK_OFFSET(hal_dl_vertices, normals, 0x8);
RS3D_CHECK_OFFSET(hal_dl_vertices, vertex_num, 0xc);
RS3D_CHECK_OFFSET(hal_dl_vertices, num_normals, 0x10);

struct hal_dl_viewbox {
    uchar op;   /* 0x0 */
    unsigned char _gap_0x1[3];
    float center_x;   /* 0x4 */
    float center_y;   /* 0x8 */
    float width;   /* 0xc */
    float height;   /* 0x10 */
};
RS3D_CHECK_SIZE(hal_dl_viewbox, 0x14);
RS3D_CHECK_OFFSET(hal_dl_viewbox, op, 0x0);
RS3D_CHECK_OFFSET(hal_dl_viewbox, center_x, 0x4);
RS3D_CHECK_OFFSET(hal_dl_viewbox, center_y, 0x8);
RS3D_CHECK_OFFSET(hal_dl_viewbox, width, 0xc);
RS3D_CHECK_OFFSET(hal_dl_viewbox, height, 0x10);

struct hal_dl_viewport {
    uchar op;   /* 0x0 */
    unsigned char _gap_0x1[3];
    ushort x0;   /* 0x4 */
    ushort y0;   /* 0x6 */
    ushort x1;   /* 0x8 */
    ushort y1;   /* 0xa */
    float near_clip;   /* 0xc */
    float far_clip;   /* 0x10 */
};
RS3D_CHECK_SIZE(hal_dl_viewport, 0x14);
RS3D_CHECK_OFFSET(hal_dl_viewport, op, 0x0);
RS3D_CHECK_OFFSET(hal_dl_viewport, x0, 0x4);
RS3D_CHECK_OFFSET(hal_dl_viewport, y0, 0x6);
RS3D_CHECK_OFFSET(hal_dl_viewport, x1, 0x8);
RS3D_CHECK_OFFSET(hal_dl_viewport, y1, 0xa);
RS3D_CHECK_OFFSET(hal_dl_viewport, near_clip, 0xc);
RS3D_CHECK_OFFSET(hal_dl_viewport, far_clip, 0x10);

struct hal_frame_stats {
    uint field_0x0;   /* 0x0 */
    uint field_0x4;   /* 0x4 */
    uint field_0x8;   /* 0x8 */
    float build_time;   /* 0xc */
    float render_time;   /* 0x10 */
    float avg_build_time;   /* 0x14 */
    float avg_render_time;   /* 0x18 */
    float display_period;   /* 0x1c */
    float frame_time;   /* 0x20 */
    float elapsed;   /* 0x24 */
};
RS3D_CHECK_SIZE(hal_frame_stats, 0x28);
RS3D_CHECK_OFFSET(hal_frame_stats, field_0x0, 0x0);
RS3D_CHECK_OFFSET(hal_frame_stats, field_0x4, 0x4);
RS3D_CHECK_OFFSET(hal_frame_stats, field_0x8, 0x8);
RS3D_CHECK_OFFSET(hal_frame_stats, build_time, 0xc);
RS3D_CHECK_OFFSET(hal_frame_stats, render_time, 0x10);
RS3D_CHECK_OFFSET(hal_frame_stats, avg_build_time, 0x14);
RS3D_CHECK_OFFSET(hal_frame_stats, avg_render_time, 0x18);
RS3D_CHECK_OFFSET(hal_frame_stats, display_period, 0x1c);
RS3D_CHECK_OFFSET(hal_frame_stats, frame_time, 0x20);
RS3D_CHECK_OFFSET(hal_frame_stats, elapsed, 0x24);

struct hal_glide_palette {
    FxU32 *data;   /* 0x0 */
    ushort format;   /* 0x4 */
    uchar pad_0x6[2];   /* 0x6 */
};
RS3D_CHECK_SIZE(hal_glide_palette, 0x8);
RS3D_CHECK_OFFSET(hal_glide_palette, data, 0x0);
RS3D_CHECK_OFFSET(hal_glide_palette, format, 0x4);
RS3D_CHECK_OFFSET(hal_glide_palette, pad_0x6, 0x6);

struct hal_glide_resolution {
    GrScreenResolution_t res;   /* 0x0 */
    ushort width;   /* 0x4 */
    ushort height;   /* 0x6 */
};
RS3D_CHECK_SIZE(hal_glide_resolution, 0x8);
RS3D_CHECK_OFFSET(hal_glide_resolution, res, 0x0);
RS3D_CHECK_OFFSET(hal_glide_resolution, width, 0x4);
RS3D_CHECK_OFFSET(hal_glide_resolution, height, 0x6);

struct hal_glide_sorttri {
    short next;   /* 0x0 */
    short prev;   /* 0x2 */
    uint v0;   /* 0x4 */
    uint v1;   /* 0x8 */
    uint v2;   /* 0xc */
    float depth;   /* 0x10 */
    byte nocull;   /* 0x14 */
    byte pad_0x15[3];   /* 0x15 */
};
RS3D_CHECK_SIZE(hal_glide_sorttri, 0x18);
RS3D_CHECK_OFFSET(hal_glide_sorttri, next, 0x0);
RS3D_CHECK_OFFSET(hal_glide_sorttri, prev, 0x2);
RS3D_CHECK_OFFSET(hal_glide_sorttri, v0, 0x4);
RS3D_CHECK_OFFSET(hal_glide_sorttri, v1, 0x8);
RS3D_CHECK_OFFSET(hal_glide_sorttri, v2, 0xc);
RS3D_CHECK_OFFSET(hal_glide_sorttri, depth, 0x10);
RS3D_CHECK_OFFSET(hal_glide_sorttri, nocull, 0x14);
RS3D_CHECK_OFFSET(hal_glide_sorttri, pad_0x15, 0x15);

typedef int hal_glide_stateflags;   /* enum, 4 bytes */
enum {
    HAL_GLIDE_SWAP_PENDING = -2147483647 - 1,
    HAL_GLIDE_FIXED_DEPTH = 1,
    HAL_GLIDE_ITERATED_COLOR = 2,
    HAL_GLIDE_CULL = 4,
    HAL_GLIDE_VSYNC = 8,
    HAL_GLIDE_FOG = 16,
    HAL_GLIDE_GAMMA = 65536
};

struct hal_glide_texture {
    ushort format;   /* 0x0 */
    ushort palette;   /* 0x2 */
    void *data;   /* 0x4 */
    FxU32 data_size;   /* 0x8 */
    hal_glide_tmublock *block[2];   /* 0xc */
    ushort width;   /* 0x14 */
    ushort height;   /* 0x16 */
    ushort tex_width;   /* 0x18 */
    ushort tex_height;   /* 0x1a */
    float s_scale;   /* 0x1c */
    float t_scale;   /* 0x20 */
    float s_bias;   /* 0x24 */
    float t_bias;   /* 0x28 */
    hal_rgba colorkey;   /* 0x2c */
    GrTexInfo info;   /* 0x30 */
    GrTexInfo info2;   /* 0x44 */
    uchar dual_tmu;   /* 0x58 */
    uchar num_mipmaps;   /* 0x59 */
    char name[32];   /* 0x5a */
    uchar pad_0x7a[2];   /* 0x7a */
};
RS3D_CHECK_SIZE(hal_glide_texture, 0x7c);
RS3D_CHECK_OFFSET(hal_glide_texture, format, 0x0);
RS3D_CHECK_OFFSET(hal_glide_texture, palette, 0x2);
RS3D_CHECK_OFFSET(hal_glide_texture, data, 0x4);
RS3D_CHECK_OFFSET(hal_glide_texture, data_size, 0x8);
RS3D_CHECK_OFFSET(hal_glide_texture, block, 0xc);
RS3D_CHECK_OFFSET(hal_glide_texture, width, 0x14);
RS3D_CHECK_OFFSET(hal_glide_texture, height, 0x16);
RS3D_CHECK_OFFSET(hal_glide_texture, tex_width, 0x18);
RS3D_CHECK_OFFSET(hal_glide_texture, tex_height, 0x1a);
RS3D_CHECK_OFFSET(hal_glide_texture, s_scale, 0x1c);
RS3D_CHECK_OFFSET(hal_glide_texture, t_scale, 0x20);
RS3D_CHECK_OFFSET(hal_glide_texture, s_bias, 0x24);
RS3D_CHECK_OFFSET(hal_glide_texture, t_bias, 0x28);
RS3D_CHECK_OFFSET(hal_glide_texture, colorkey, 0x2c);
RS3D_CHECK_OFFSET(hal_glide_texture, info, 0x30);
RS3D_CHECK_OFFSET(hal_glide_texture, info2, 0x44);
RS3D_CHECK_OFFSET(hal_glide_texture, dual_tmu, 0x58);
RS3D_CHECK_OFFSET(hal_glide_texture, num_mipmaps, 0x59);
RS3D_CHECK_OFFSET(hal_glide_texture, name, 0x5a);
RS3D_CHECK_OFFSET(hal_glide_texture, pad_0x7a, 0x7a);

struct hal_glide_tmublock {
    hal_glide_tmublock *next;   /* 0x0 */
    hal_glide_tmublock *prev;   /* 0x4 */
    FxU32 start;   /* 0x8 */
    FxU32 size;   /* 0xc */
    uint last_frame;   /* 0x10 */
    hal_glide_texture *owner;   /* 0x14 */
    uchar tmu;   /* 0x18 */
    uchar pad_0x19[3];   /* 0x19 */
};
RS3D_CHECK_SIZE(hal_glide_tmublock, 0x1c);
RS3D_CHECK_OFFSET(hal_glide_tmublock, next, 0x0);
RS3D_CHECK_OFFSET(hal_glide_tmublock, prev, 0x4);
RS3D_CHECK_OFFSET(hal_glide_tmublock, start, 0x8);
RS3D_CHECK_OFFSET(hal_glide_tmublock, size, 0xc);
RS3D_CHECK_OFFSET(hal_glide_tmublock, last_frame, 0x10);
RS3D_CHECK_OFFSET(hal_glide_tmublock, owner, 0x14);
RS3D_CHECK_OFFSET(hal_glide_tmublock, tmu, 0x18);
RS3D_CHECK_OFFSET(hal_glide_tmublock, pad_0x19, 0x19);

struct hal_helper_image {
    uint size;   /* 0x0 */
    hal_tex_info info;   /* 0x4 */
};
RS3D_CHECK_SIZE(hal_helper_image, 0x38);
RS3D_CHECK_OFFSET(hal_helper_image, size, 0x0);
RS3D_CHECK_OFFSET(hal_helper_image, info, 0x4);

typedef void __cdecl hal_hook_fn(void);

typedef hal_hook_fn *hal_hook;

struct hal_layernode {
    hal_layernode *next;   /* 0x0 */
    uchar *dl;   /* 0x4 */
};
RS3D_CHECK_SIZE(hal_layernode, 0x8);
RS3D_CHECK_OFFSET(hal_layernode, next, 0x0);
RS3D_CHECK_OFFSET(hal_layernode, dl, 0x4);

struct hal_light_cache_entry {
    float ambient[3];   /* 0x0 */
    float diffuse[3];   /* 0xc */
    float specular[3];   /* 0x18 */
    float spec_exponent;   /* 0x24 */
    ushort normal_index;   /* 0x28 */
    unsigned char _gap_0x2a[2];
};
RS3D_CHECK_SIZE(hal_light_cache_entry, 0x2c);
RS3D_CHECK_OFFSET(hal_light_cache_entry, ambient, 0x0);
RS3D_CHECK_OFFSET(hal_light_cache_entry, diffuse, 0xc);
RS3D_CHECK_OFFSET(hal_light_cache_entry, specular, 0x18);
RS3D_CHECK_OFFSET(hal_light_cache_entry, spec_exponent, 0x24);
RS3D_CHECK_OFFSET(hal_light_cache_entry, normal_index, 0x28);

struct hal_texform {
    int flags;   /* 0x0 */
    uchar bpp;   /* 0x4 */
    uchar r_shift;   /* 0x5 */
    uchar r_bits;   /* 0x6 */
    uchar g_shift;   /* 0x7 */
    uchar g_bits;   /* 0x8 */
    uchar b_shift;   /* 0x9 */
    uchar b_bits;   /* 0xa */
    uchar a_shift;   /* 0xb */
    uchar a_bits;   /* 0xc */
    unsigned char _gap_0xd[3];
};
RS3D_CHECK_SIZE(hal_texform, 0x10);
RS3D_CHECK_OFFSET(hal_texform, flags, 0x0);
RS3D_CHECK_OFFSET(hal_texform, bpp, 0x4);
RS3D_CHECK_OFFSET(hal_texform, r_shift, 0x5);
RS3D_CHECK_OFFSET(hal_texform, r_bits, 0x6);
RS3D_CHECK_OFFSET(hal_texform, g_shift, 0x7);
RS3D_CHECK_OFFSET(hal_texform, g_bits, 0x8);
RS3D_CHECK_OFFSET(hal_texform, b_shift, 0x9);
RS3D_CHECK_OFFSET(hal_texform, b_bits, 0xa);
RS3D_CHECK_OFFSET(hal_texform, a_shift, 0xb);
RS3D_CHECK_OFFSET(hal_texform, a_bits, 0xc);

struct hal_lock_info {
    byte *base;   /* 0x0 */
    ushort width;   /* 0x4 */
    ushort height;   /* 0x6 */
    int pitch;   /* 0x8 */
    hal_texform format;   /* 0xc */
};
RS3D_CHECK_SIZE(hal_lock_info, 0x1c);
RS3D_CHECK_OFFSET(hal_lock_info, base, 0x0);
RS3D_CHECK_OFFSET(hal_lock_info, width, 0x4);
RS3D_CHECK_OFFSET(hal_lock_info, height, 0x6);
RS3D_CHECK_OFFSET(hal_lock_info, pitch, 0x8);
RS3D_CHECK_OFFSET(hal_lock_info, format, 0xc);

struct hal_matrix_pair {
    hal_matrix world;   /* 0x0 */
    hal_matrix inverse;   /* 0x30 */
};
RS3D_CHECK_SIZE(hal_matrix_pair, 0x60);
RS3D_CHECK_OFFSET(hal_matrix_pair, world, 0x0);
RS3D_CHECK_OFFSET(hal_matrix_pair, inverse, 0x30);

struct hal_quad_flat {
    uint flags;   /* 0x0 */
    uint mode;   /* 0x4 */
    uint material;   /* 0x8 */
    ushort verts[4];   /* 0xc */
    hal_rgba color;   /* 0x14 */
};
RS3D_CHECK_SIZE(hal_quad_flat, 0x18);
RS3D_CHECK_OFFSET(hal_quad_flat, flags, 0x0);
RS3D_CHECK_OFFSET(hal_quad_flat, mode, 0x4);
RS3D_CHECK_OFFSET(hal_quad_flat, material, 0x8);
RS3D_CHECK_OFFSET(hal_quad_flat, verts, 0xc);
RS3D_CHECK_OFFSET(hal_quad_flat, color, 0x14);

struct hal_solidlist {
    uchar *dl;   /* 0x0 */
    hal_matrix_pair *matrices;   /* 0x4 */
    hal_matrix *inverse;   /* 0x8 */
    hal_mesh *mesh;   /* 0xc */
};
RS3D_CHECK_SIZE(hal_solidlist, 0x10);
RS3D_CHECK_OFFSET(hal_solidlist, dl, 0x0);
RS3D_CHECK_OFFSET(hal_solidlist, matrices, 0x4);
RS3D_CHECK_OFFSET(hal_solidlist, inverse, 0x8);
RS3D_CHECK_OFFSET(hal_solidlist, mesh, 0xc);

struct hal_sortnode {
    hal_sortnode *next;   /* 0x0 */
    void *item;   /* 0x4 */
};
RS3D_CHECK_SIZE(hal_sortnode, 0x8);
RS3D_CHECK_OFFSET(hal_sortnode, next, 0x0);
RS3D_CHECK_OFFSET(hal_sortnode, item, 0x4);

struct hal_texanim_info {
    ushort material;   /* 0x0 */
    uchar allocated;   /* 0x2 */
    uchar pad_0x3;   /* 0x3 */
    ushort format;   /* 0x4 */
    hal_rgba colorkey;   /* 0x6 */
    uchar pad_0xa[2];   /* 0xa */
    uint size;   /* 0xc */
    uint handle;   /* 0x10 */
};
RS3D_CHECK_SIZE(hal_texanim_info, 0x14);
RS3D_CHECK_OFFSET(hal_texanim_info, material, 0x0);
RS3D_CHECK_OFFSET(hal_texanim_info, allocated, 0x2);
RS3D_CHECK_OFFSET(hal_texanim_info, pad_0x3, 0x3);
RS3D_CHECK_OFFSET(hal_texanim_info, format, 0x4);
RS3D_CHECK_OFFSET(hal_texanim_info, colorkey, 0x6);
RS3D_CHECK_OFFSET(hal_texanim_info, pad_0xa, 0xa);
RS3D_CHECK_OFFSET(hal_texanim_info, size, 0xc);
RS3D_CHECK_OFFSET(hal_texanim_info, handle, 0x10);

struct hal_translist {
    hal_translist *next;   /* 0x0 */
    uchar *dl;   /* 0x4 */
    hal_matrix_pair *matrices;   /* 0x8 */
    hal_matrix *inverse;   /* 0xc */
    hal_mesh *mesh;   /* 0x10 */
    uchar trans_only;   /* 0x14 */
    unsigned char _gap_0x15[3];
};
RS3D_CHECK_SIZE(hal_translist, 0x18);
RS3D_CHECK_OFFSET(hal_translist, next, 0x0);
RS3D_CHECK_OFFSET(hal_translist, dl, 0x4);
RS3D_CHECK_OFFSET(hal_translist, matrices, 0x8);
RS3D_CHECK_OFFSET(hal_translist, inverse, 0xc);
RS3D_CHECK_OFFSET(hal_translist, mesh, 0x10);
RS3D_CHECK_OFFSET(hal_translist, trans_only, 0x14);

struct hal_tri {
    uint flags;   /* 0x0 */
    uint mode;   /* 0x4 */
    uint material;   /* 0x8 */
    ushort verts[3];   /* 0xc */
    unsigned char _gap_0x12[2];
    short uv[6];   /* 0x14 */
    hal_rgba color;   /* 0x20 */
};
RS3D_CHECK_SIZE(hal_tri, 0x24);
RS3D_CHECK_OFFSET(hal_tri, flags, 0x0);
RS3D_CHECK_OFFSET(hal_tri, mode, 0x4);
RS3D_CHECK_OFFSET(hal_tri, material, 0x8);
RS3D_CHECK_OFFSET(hal_tri, verts, 0xc);
RS3D_CHECK_OFFSET(hal_tri, uv, 0x14);
RS3D_CHECK_OFFSET(hal_tri, color, 0x20);

struct hal_viewbuckets {
    hal_translist *trans[64];   /* 0x0 */
    hal_layernode *layers[32];   /* 0x100 */
};
RS3D_CHECK_SIZE(hal_viewbuckets, 0x180);
RS3D_CHECK_OFFSET(hal_viewbuckets, trans, 0x0);
RS3D_CHECK_OFFSET(hal_viewbuckets, layers, 0x100);

struct hal_viewlist {
    uint first_solid;   /* 0x0 */
    uint end_solid;   /* 0x4 */
    ushort first_front;   /* 0x8 */
    ushort end_front;   /* 0xa */
    ushort first_back;   /* 0xc */
    ushort end_back;   /* 0xe */
};
RS3D_CHECK_SIZE(hal_viewlist, 0x10);
RS3D_CHECK_OFFSET(hal_viewlist, first_solid, 0x0);
RS3D_CHECK_OFFSET(hal_viewlist, end_solid, 0x4);
RS3D_CHECK_OFFSET(hal_viewlist, first_front, 0x8);
RS3D_CHECK_OFFSET(hal_viewlist, end_front, 0xa);
RS3D_CHECK_OFFSET(hal_viewlist, first_back, 0xc);
RS3D_CHECK_OFFSET(hal_viewlist, end_back, 0xe);

struct hal_xvertex {
    float x;   /* 0x0 */
    float y;   /* 0x4 */
    float z;   /* 0x8 */
    float w;   /* 0xc */
    float s;   /* 0x10 */
    float t;   /* 0x14 */
    float px;   /* 0x18 */
    float py;   /* 0x1c */
    float oow;   /* 0x20 */
    uchar clip;   /* 0x24 */
    uchar pad_0x25[3];   /* 0x25 */
};
RS3D_CHECK_SIZE(hal_xvertex, 0x28);
RS3D_CHECK_OFFSET(hal_xvertex, x, 0x0);
RS3D_CHECK_OFFSET(hal_xvertex, y, 0x4);
RS3D_CHECK_OFFSET(hal_xvertex, z, 0x8);
RS3D_CHECK_OFFSET(hal_xvertex, w, 0xc);
RS3D_CHECK_OFFSET(hal_xvertex, s, 0x10);
RS3D_CHECK_OFFSET(hal_xvertex, t, 0x14);
RS3D_CHECK_OFFSET(hal_xvertex, px, 0x18);
RS3D_CHECK_OFFSET(hal_xvertex, py, 0x1c);
RS3D_CHECK_OFFSET(hal_xvertex, oow, 0x20);
RS3D_CHECK_OFFSET(hal_xvertex, clip, 0x24);
RS3D_CHECK_OFFSET(hal_xvertex, pad_0x25, 0x25);

struct hangar_camroute {
    hal_spline Route;   /* 0x0 */
    hal_vec3 *Pos;   /* 0xc */
    hal_vec3 Start;   /* 0x10 */
    int EndReached_ModCount;   /* 0x1c */
    int EndReached_ModAmount;   /* 0x20 */
};
RS3D_CHECK_SIZE(hangar_camroute, 0x24);
RS3D_CHECK_OFFSET(hangar_camroute, Route, 0x0);
RS3D_CHECK_OFFSET(hangar_camroute, Pos, 0xc);
RS3D_CHECK_OFFSET(hangar_camroute, Start, 0x10);
RS3D_CHECK_OFFSET(hangar_camroute, EndReached_ModCount, 0x1c);
RS3D_CHECK_OFFSET(hangar_camroute, EndReached_ModAmount, 0x20);

struct hangar_shadow {
    hal_node Node;   /* 0x0 */
    hal_mesh Mesh;   /* 0x4c */
    hal_prim_group Group;   /* 0x90 */
    hal_vec3 Verts[9];   /* 0xa0 */
    hal_quad Quads[4];   /* 0x10c */
};
RS3D_CHECK_SIZE(hangar_shadow, 0x1ac);
RS3D_CHECK_OFFSET(hangar_shadow, Node, 0x0);
RS3D_CHECK_OFFSET(hangar_shadow, Mesh, 0x4c);
RS3D_CHECK_OFFSET(hangar_shadow, Group, 0x90);
RS3D_CHECK_OFFSET(hangar_shadow, Verts, 0xa0);
RS3D_CHECK_OFFSET(hangar_shadow, Quads, 0x10c);

struct hangar_obj {
    char *Name;   /* 0x0 */
    object_inst *Inst;   /* 0x4 */
    l3d_object *LevelNode;   /* 0x8 */
    hal_vec3 Pos;   /* 0xc */
    hal_vec3 Rot;   /* 0x18 */
    hal_vec3 Vel;   /* 0x24 */
    hal_vec3 PrevPos;   /* 0x30 */
    float Scale;   /* 0x3c */
    ushort Flags;   /* 0x40 */
    ushort pad_0x42;   /* 0x42 */
    uint field_0x44;   /* 0x44 */
    hangar_shadow Shadow;   /* 0x48 */
    CRAFT_FX_VARS *CraftFX;   /* 0x1f4 */
    hal_spline Route;   /* 0x1f8 */
    float RouteTime;   /* 0x204 */
    float RouteDuration;   /* 0x208 */
    float RouteBank;   /* 0x20c */
    SND_EMITTER Sound;   /* 0x210 */
    ushort PitchBend;   /* 0x254 */
    ushort MovesBack;   /* 0x256 */
    uchar IsCopy;   /* 0x258 */
    uchar InRenderList;   /* 0x259 */
    uchar field_0x25a;   /* 0x25a */
    uchar Volume;   /* 0x25b */
    uchar MasterId;   /* 0x25c */
    unsigned char _gap_0x25d[3];
};
RS3D_CHECK_SIZE(hangar_obj, 0x260);
RS3D_CHECK_OFFSET(hangar_obj, Name, 0x0);
RS3D_CHECK_OFFSET(hangar_obj, Inst, 0x4);
RS3D_CHECK_OFFSET(hangar_obj, LevelNode, 0x8);
RS3D_CHECK_OFFSET(hangar_obj, Pos, 0xc);
RS3D_CHECK_OFFSET(hangar_obj, Rot, 0x18);
RS3D_CHECK_OFFSET(hangar_obj, Vel, 0x24);
RS3D_CHECK_OFFSET(hangar_obj, PrevPos, 0x30);
RS3D_CHECK_OFFSET(hangar_obj, Scale, 0x3c);
RS3D_CHECK_OFFSET(hangar_obj, Flags, 0x40);
RS3D_CHECK_OFFSET(hangar_obj, pad_0x42, 0x42);
RS3D_CHECK_OFFSET(hangar_obj, field_0x44, 0x44);
RS3D_CHECK_OFFSET(hangar_obj, Shadow, 0x48);
RS3D_CHECK_OFFSET(hangar_obj, CraftFX, 0x1f4);
RS3D_CHECK_OFFSET(hangar_obj, Route, 0x1f8);
RS3D_CHECK_OFFSET(hangar_obj, RouteTime, 0x204);
RS3D_CHECK_OFFSET(hangar_obj, RouteDuration, 0x208);
RS3D_CHECK_OFFSET(hangar_obj, RouteBank, 0x20c);
RS3D_CHECK_OFFSET(hangar_obj, Sound, 0x210);
RS3D_CHECK_OFFSET(hangar_obj, PitchBend, 0x254);
RS3D_CHECK_OFFSET(hangar_obj, MovesBack, 0x256);
RS3D_CHECK_OFFSET(hangar_obj, IsCopy, 0x258);
RS3D_CHECK_OFFSET(hangar_obj, InRenderList, 0x259);
RS3D_CHECK_OFFSET(hangar_obj, field_0x25a, 0x25a);
RS3D_CHECK_OFFSET(hangar_obj, Volume, 0x25b);
RS3D_CHECK_OFFSET(hangar_obj, MasterId, 0x25c);

struct high_score {
    char Name[20];   /* 0x0 */
    uchar Level;   /* 0x14 */
    unsigned char _gap_0x15[1];
    ushort Medals;   /* 0x16 */
    uchar SlotId;   /* 0x18 */
    unsigned char _gap_0x19[1];
};
RS3D_CHECK_SIZE(high_score, 0x1a);
RS3D_CHECK_OFFSET(high_score, Name, 0x0);
RS3D_CHECK_OFFSET(high_score, Level, 0x14);
RS3D_CHECK_OFFSET(high_score, Medals, 0x16);
RS3D_CHECK_OFFSET(high_score, SlotId, 0x18);

struct hmp_file {
    float origin_x;   /* 0x0 */
    float origin_y;   /* 0x4 */
    float origin_z;   /* 0x8 */
    float field_0xc;   /* 0xc */
    float height_scale;   /* 0x10 */
    uint field_0x14;   /* 0x14 */
    ushort tile_count;   /* 0x18 */
    ushort texture_count;   /* 0x1a */
    hmp_tile *tiles;   /* 0x1c */
    hmp_lights *lights;   /* 0x20 */
    ushort width;   /* 0x24 */
    ushort height;   /* 0x26 */
};
RS3D_CHECK_SIZE(hmp_file, 0x28);
RS3D_CHECK_OFFSET(hmp_file, origin_x, 0x0);
RS3D_CHECK_OFFSET(hmp_file, origin_y, 0x4);
RS3D_CHECK_OFFSET(hmp_file, origin_z, 0x8);
RS3D_CHECK_OFFSET(hmp_file, field_0xc, 0xc);
RS3D_CHECK_OFFSET(hmp_file, height_scale, 0x10);
RS3D_CHECK_OFFSET(hmp_file, field_0x14, 0x14);
RS3D_CHECK_OFFSET(hmp_file, tile_count, 0x18);
RS3D_CHECK_OFFSET(hmp_file, texture_count, 0x1a);
RS3D_CHECK_OFFSET(hmp_file, tiles, 0x1c);
RS3D_CHECK_OFFSET(hmp_file, lights, 0x20);
RS3D_CHECK_OFFSET(hmp_file, width, 0x24);
RS3D_CHECK_OFFSET(hmp_file, height, 0x26);

struct hmp_light {
    float color[3];   /* 0x0 */
    uchar type;   /* 0xc */
    uchar flip;   /* 0xd */
    uchar square;   /* 0xe */
    uchar skip;   /* 0xf */
    hal_vec3 dir;   /* 0x10 */
    float radius;   /* 0x1c */
};
RS3D_CHECK_SIZE(hmp_light, 0x20);
RS3D_CHECK_OFFSET(hmp_light, color, 0x0);
RS3D_CHECK_OFFSET(hmp_light, type, 0xc);
RS3D_CHECK_OFFSET(hmp_light, flip, 0xd);
RS3D_CHECK_OFFSET(hmp_light, square, 0xe);
RS3D_CHECK_OFFSET(hmp_light, skip, 0xf);
RS3D_CHECK_OFFSET(hmp_light, dir, 0x10);
RS3D_CHECK_OFFSET(hmp_light, radius, 0x1c);

struct hmp_lights {
    int count;   /* 0x0 */
    uchar ambient[4];   /* 0x4 */
    uchar object_light[4];   /* 0x8 */
    hmp_light lights[1];   /* 0xc */
};
RS3D_CHECK_SIZE(hmp_lights, 0x2c);
RS3D_CHECK_OFFSET(hmp_lights, count, 0x0);
RS3D_CHECK_OFFSET(hmp_lights, ambient, 0x4);
RS3D_CHECK_OFFSET(hmp_lights, object_light, 0x8);
RS3D_CHECK_OFFSET(hmp_lights, lights, 0xc);

struct hmp_tile {
    ushort tcache_index;   /* 0x0 */
    uchar flags;   /* 0x2 */
    sbyte min_height;   /* 0x3 */
    sbyte max_height;   /* 0x4 */
    sbyte heights[25];   /* 0x5 */
};
RS3D_CHECK_SIZE(hmp_tile, 0x1e);
RS3D_CHECK_OFFSET(hmp_tile, tcache_index, 0x0);
RS3D_CHECK_OFFSET(hmp_tile, flags, 0x2);
RS3D_CHECK_OFFSET(hmp_tile, min_height, 0x3);
RS3D_CHECK_OFFSET(hmp_tile, max_height, 0x4);
RS3D_CHECK_OFFSET(hmp_tile, heights, 0x5);

struct hmt_file {
    ushort material_count;   /* 0x0 */
    ushort pad_0x2;   /* 0x2 */
    hmt_textures *textures;   /* 0x4 */
    hal_material_desc materials[1];   /* 0x8 */
};
RS3D_CHECK_SIZE(hmt_file, 0x2c);
RS3D_CHECK_OFFSET(hmt_file, material_count, 0x0);
RS3D_CHECK_OFFSET(hmt_file, pad_0x2, 0x2);
RS3D_CHECK_OFFSET(hmt_file, textures, 0x4);
RS3D_CHECK_OFFSET(hmt_file, materials, 0x8);

struct hmt_textures {
    ushort count;   /* 0x0 */
    ushort pad_0x2;   /* 0x2 */
    hal_tex_info tex[1];   /* 0x4 */
};
RS3D_CHECK_SIZE(hmt_textures, 0x38);
RS3D_CHECK_OFFSET(hmt_textures, count, 0x0);
RS3D_CHECK_OFFSET(hmt_textures, pad_0x2, 0x2);
RS3D_CHECK_OFFSET(hmt_textures, tex, 0x4);

struct hob_collide_shape {
    byte kind;   /* 0x0 */
    byte part;   /* 0x1 */
    BYTE field_0x2[2];   /* 0x2 */
    hal_vec3 lo;   /* 0x4 */
    hal_vec3 hi;   /* 0x10 */
};
RS3D_CHECK_SIZE(hob_collide_shape, 0x1c);
RS3D_CHECK_OFFSET(hob_collide_shape, kind, 0x0);
RS3D_CHECK_OFFSET(hob_collide_shape, part, 0x1);
RS3D_CHECK_OFFSET(hob_collide_shape, field_0x2, 0x2);
RS3D_CHECK_OFFSET(hob_collide_shape, lo, 0x4);
RS3D_CHECK_OFFSET(hob_collide_shape, hi, 0x10);

struct hob_object {
    char name[16];   /* 0x0 */
    hal_node *root;   /* 0x10 */
    hob_part_table *part_table;   /* 0x14 */
    hob_mesh_list *mesh_lists[4];   /* 0x18 */
    hob_part_name *part_names;   /* 0x28 */
    hob_snode *snodes;   /* 0x2c */
    hob_point_group *points;   /* 0x30 */
    float scale;   /* 0x34 */
    ushort flags;   /* 0x38 */
    ushort ref_count;   /* 0x3a */
    uint format_frame;   /* 0x3c */
    uint field_0x40;   /* 0x40 */
    float radius;   /* 0x44 */
    float bound_radius2;   /* 0x48 */
    hal_vec3 bound_center;   /* 0x4c */
    hob_collide_shape *collide_shapes;   /* 0x58 */
    hal_vec3 bound_min;   /* 0x5c */
    hal_vec3 bound_max;   /* 0x68 */
};
RS3D_CHECK_SIZE(hob_object, 0x74);
RS3D_CHECK_OFFSET(hob_object, name, 0x0);
RS3D_CHECK_OFFSET(hob_object, root, 0x10);
RS3D_CHECK_OFFSET(hob_object, part_table, 0x14);
RS3D_CHECK_OFFSET(hob_object, mesh_lists, 0x18);
RS3D_CHECK_OFFSET(hob_object, part_names, 0x28);
RS3D_CHECK_OFFSET(hob_object, snodes, 0x2c);
RS3D_CHECK_OFFSET(hob_object, points, 0x30);
RS3D_CHECK_OFFSET(hob_object, scale, 0x34);
RS3D_CHECK_OFFSET(hob_object, flags, 0x38);
RS3D_CHECK_OFFSET(hob_object, ref_count, 0x3a);
RS3D_CHECK_OFFSET(hob_object, format_frame, 0x3c);
RS3D_CHECK_OFFSET(hob_object, field_0x40, 0x40);
RS3D_CHECK_OFFSET(hob_object, radius, 0x44);
RS3D_CHECK_OFFSET(hob_object, bound_radius2, 0x48);
RS3D_CHECK_OFFSET(hob_object, bound_center, 0x4c);
RS3D_CHECK_OFFSET(hob_object, collide_shapes, 0x58);
RS3D_CHECK_OFFSET(hob_object, bound_min, 0x5c);
RS3D_CHECK_OFFSET(hob_object, bound_max, 0x68);

struct hob_file {
    ushort object_count;   /* 0x0 */
    ushort pad_0x2;   /* 0x2 */
    uint mesh_data_offset;   /* 0x4 */
    hob_object objects[1];   /* 0x8 */
};
RS3D_CHECK_SIZE(hob_file, 0x7c);
RS3D_CHECK_OFFSET(hob_file, object_count, 0x0);
RS3D_CHECK_OFFSET(hob_file, pad_0x2, 0x2);
RS3D_CHECK_OFFSET(hob_file, mesh_data_offset, 0x4);
RS3D_CHECK_OFFSET(hob_file, objects, 0x8);

struct hob_mesh_list {
    ushort part_count;   /* 0x0 */
    ushort mesh_count;   /* 0x2 */
    hal_mesh *meshes[1];   /* 0x4 */
};
RS3D_CHECK_SIZE(hob_mesh_list, 0x8);
RS3D_CHECK_OFFSET(hob_mesh_list, part_count, 0x0);
RS3D_CHECK_OFFSET(hob_mesh_list, mesh_count, 0x2);
RS3D_CHECK_OFFSET(hob_mesh_list, meshes, 0x4);

struct hob_part_name {
    char name[9];   /* 0x0 */
    uchar index;   /* 0x9 */
};
RS3D_CHECK_SIZE(hob_part_name, 0xa);
RS3D_CHECK_OFFSET(hob_part_name, name, 0x0);
RS3D_CHECK_OFFSET(hob_part_name, index, 0x9);

struct hob_part_ref {
    uint links;   /* 0x0 */
    hob_tnode *part;   /* 0x4 */
};
RS3D_CHECK_SIZE(hob_part_ref, 0x8);
RS3D_CHECK_OFFSET(hob_part_ref, links, 0x0);
RS3D_CHECK_OFFSET(hob_part_ref, part, 0x4);

struct hob_part_table {
    ushort part_count;   /* 0x0 */
    ushort mesh_count;   /* 0x2 */
    hob_part_ref parts[1];   /* 0x4 */
};
RS3D_CHECK_SIZE(hob_part_table, 0xc);
RS3D_CHECK_OFFSET(hob_part_table, part_count, 0x0);
RS3D_CHECK_OFFSET(hob_part_table, mesh_count, 0x2);
RS3D_CHECK_OFFSET(hob_part_table, parts, 0x4);

struct hob_point {
    hal_vec3 pos;   /* 0x0 */
    hal_vec3 dir;   /* 0xc */
    hal_vec3 down;   /* 0x18 */
};
RS3D_CHECK_SIZE(hob_point, 0x24);
RS3D_CHECK_OFFSET(hob_point, pos, 0x0);
RS3D_CHECK_OFFSET(hob_point, dir, 0xc);
RS3D_CHECK_OFFSET(hob_point, down, 0x18);

struct hob_point_group {
    char name[6];   /* 0x0 */
    byte part;   /* 0x6 */
    byte count;   /* 0x7 */
    hob_point points[1];   /* 0x8 */
};
RS3D_CHECK_SIZE(hob_point_group, 0x2c);
RS3D_CHECK_OFFSET(hob_point_group, name, 0x0);
RS3D_CHECK_OFFSET(hob_point_group, part, 0x6);
RS3D_CHECK_OFFSET(hob_point_group, count, 0x7);
RS3D_CHECK_OFFSET(hob_point_group, points, 0x8);

struct hob_snode {
    hal_mesh *fn;   /* 0x0 */
    char name[8];   /* 0x4 */
};
RS3D_CHECK_SIZE(hob_snode, 0xc);
RS3D_CHECK_OFFSET(hob_snode, fn, 0x0);
RS3D_CHECK_OFFSET(hob_snode, name, 0x4);

struct hob_tnode {
    hal_node node;   /* 0x0 */
    uint flags;   /* 0x4c */
    hal_vec3 pivot;   /* 0x50 */
    hal_vec3 scale;   /* 0x5c */
    hal_quat rot;   /* 0x68 */
    hal_vec3 offset;   /* 0x78 */
};
RS3D_CHECK_SIZE(hob_tnode, 0x84);
RS3D_CHECK_OFFSET(hob_tnode, node, 0x0);
RS3D_CHECK_OFFSET(hob_tnode, flags, 0x4c);
RS3D_CHECK_OFFSET(hob_tnode, pivot, 0x50);
RS3D_CHECK_OFFSET(hob_tnode, scale, 0x5c);
RS3D_CHECK_OFFSET(hob_tnode, rot, 0x68);
RS3D_CHECK_OFFSET(hob_tnode, offset, 0x78);

struct imagebank {
    int capacity;   /* 0x0 */
    int count;   /* 0x4 */
    int cache_count;   /* 0x8 */
    undefined4 field_0xc;   /* 0xc */
    int format;   /* 0x10 */
    uint flags;   /* 0x14 */
    imagebank_slot *slots;   /* 0x18 */
    imagebank_entry *entries;   /* 0x1c */
    byte storage[4];   /* 0x20 */
};
RS3D_CHECK_SIZE(imagebank, 0x24);
RS3D_CHECK_OFFSET(imagebank, capacity, 0x0);
RS3D_CHECK_OFFSET(imagebank, count, 0x4);
RS3D_CHECK_OFFSET(imagebank, cache_count, 0x8);
RS3D_CHECK_OFFSET(imagebank, field_0xc, 0xc);
RS3D_CHECK_OFFSET(imagebank, format, 0x10);
RS3D_CHECK_OFFSET(imagebank, flags, 0x14);
RS3D_CHECK_OFFSET(imagebank, slots, 0x18);
RS3D_CHECK_OFFSET(imagebank, entries, 0x1c);
RS3D_CHECK_OFFSET(imagebank, storage, 0x20);

struct imagebank_entry {
    int width;   /* 0x0 */
    int height;   /* 0x4 */
    int storage;   /* 0x8 */
    int data_size;   /* 0xc */
    byte *data;   /* 0x10 */
};
RS3D_CHECK_SIZE(imagebank_entry, 0x14);
RS3D_CHECK_OFFSET(imagebank_entry, width, 0x0);
RS3D_CHECK_OFFSET(imagebank_entry, height, 0x4);
RS3D_CHECK_OFFSET(imagebank_entry, storage, 0x8);
RS3D_CHECK_OFFSET(imagebank_entry, data_size, 0xc);
RS3D_CHECK_OFFSET(imagebank_entry, data, 0x10);

typedef int __cdecl imagebank_services_create_fn(void **bank, int width, int height, int count, int cache_count, int format, uint flags);

typedef void __cdecl imagebank_services_free_fn(void **bank);

typedef bitmap * __cdecl imagebank_services_get_bitmap_fn(void *bank, int index, uint flags);

typedef int __cdecl imagebank_services_get_count_fn(void *bank);

typedef int __cdecl imagebank_services_get_height_fn(void *bank, int index);

typedef int __cdecl imagebank_services_get_width_fn(void *bank, int index);

typedef int __cdecl imagebank_services_insert_fn(void **bank, int index, int count, int width, int height);

typedef int __cdecl imagebank_services_remove_fn(void **bank, int index, int count);

struct imagebank_services {
    imagebank_services_create_fn *create;   /* 0x0 */
    imagebank_services_free_fn *free;   /* 0x4 */
    imagebank_services_insert_fn *insert;   /* 0x8 */
    imagebank_services_remove_fn *remove;   /* 0xc */
    imagebank_services_get_width_fn *get_width;   /* 0x10 */
    imagebank_services_get_height_fn *get_height;   /* 0x14 */
    imagebank_services_get_count_fn *get_count;   /* 0x18 */
    imagebank_services_get_bitmap_fn *get_bitmap;   /* 0x1c */
};
RS3D_CHECK_SIZE(imagebank_services, 0x20);
RS3D_CHECK_OFFSET(imagebank_services, create, 0x0);
RS3D_CHECK_OFFSET(imagebank_services, free, 0x4);
RS3D_CHECK_OFFSET(imagebank_services, insert, 0x8);
RS3D_CHECK_OFFSET(imagebank_services, remove, 0xc);
RS3D_CHECK_OFFSET(imagebank_services, get_width, 0x10);
RS3D_CHECK_OFFSET(imagebank_services, get_height, 0x14);
RS3D_CHECK_OFFSET(imagebank_services, get_count, 0x18);
RS3D_CHECK_OFFSET(imagebank_services, get_bitmap, 0x1c);

struct imagebank_slot {
    bitmap *image;   /* 0x0 */
    int index;   /* 0x4 */
    uint flags;   /* 0x8 */
    int age;   /* 0xc */
};
RS3D_CHECK_SIZE(imagebank_slot, 0x10);
RS3D_CHECK_OFFSET(imagebank_slot, image, 0x0);
RS3D_CHECK_OFFSET(imagebank_slot, index, 0x4);
RS3D_CHECK_OFFSET(imagebank_slot, flags, 0x8);
RS3D_CHECK_OFFSET(imagebank_slot, age, 0xc);

struct img_readauto_handle {
    readanim_services *reader;   /* 0x0 */
    void *reader_handle;   /* 0x4 */
};
RS3D_CHECK_SIZE(img_readauto_handle, 0x8);
RS3D_CHECK_OFFSET(img_readauto_handle, reader, 0x0);
RS3D_CHECK_OFFSET(img_readauto_handle, reader_handle, 0x4);

struct img_readbm_header {
    byte magic[4];   /* 0x0 */
    int field_0x4;   /* 0x4 */
    int compression;   /* 0x8 */
    int palette_type;   /* 0xc */
    uint num_images;   /* 0x10 */
    int field_0x14;   /* 0x14 */
    int field_0x18;   /* 0x18 */
    int field_0x1c;   /* 0x1c */
    int color_mode;   /* 0x20 */
    uint bits_per_pixel;   /* 0x24 */
    int red_bits;   /* 0x28 */
    int green_bits;   /* 0x2c */
    int blue_bits;   /* 0x30 */
    int red_shift;   /* 0x34 */
    int green_shift;   /* 0x38 */
    int blue_shift;   /* 0x3c */
    int red_loss;   /* 0x40 */
    int green_loss;   /* 0x44 */
    int blue_loss;   /* 0x48 */
    int alpha_bits;   /* 0x4c */
    int alpha_shift;   /* 0x50 */
    int alpha_loss;   /* 0x54 */
    byte field_0x58[40];   /* 0x58 */
};
RS3D_CHECK_SIZE(img_readbm_header, 0x80);
RS3D_CHECK_OFFSET(img_readbm_header, magic, 0x0);
RS3D_CHECK_OFFSET(img_readbm_header, field_0x4, 0x4);
RS3D_CHECK_OFFSET(img_readbm_header, compression, 0x8);
RS3D_CHECK_OFFSET(img_readbm_header, palette_type, 0xc);
RS3D_CHECK_OFFSET(img_readbm_header, num_images, 0x10);
RS3D_CHECK_OFFSET(img_readbm_header, field_0x14, 0x14);
RS3D_CHECK_OFFSET(img_readbm_header, field_0x18, 0x18);
RS3D_CHECK_OFFSET(img_readbm_header, field_0x1c, 0x1c);
RS3D_CHECK_OFFSET(img_readbm_header, color_mode, 0x20);
RS3D_CHECK_OFFSET(img_readbm_header, bits_per_pixel, 0x24);
RS3D_CHECK_OFFSET(img_readbm_header, red_bits, 0x28);
RS3D_CHECK_OFFSET(img_readbm_header, green_bits, 0x2c);
RS3D_CHECK_OFFSET(img_readbm_header, blue_bits, 0x30);
RS3D_CHECK_OFFSET(img_readbm_header, red_shift, 0x34);
RS3D_CHECK_OFFSET(img_readbm_header, green_shift, 0x38);
RS3D_CHECK_OFFSET(img_readbm_header, blue_shift, 0x3c);
RS3D_CHECK_OFFSET(img_readbm_header, red_loss, 0x40);
RS3D_CHECK_OFFSET(img_readbm_header, green_loss, 0x44);
RS3D_CHECK_OFFSET(img_readbm_header, blue_loss, 0x48);
RS3D_CHECK_OFFSET(img_readbm_header, alpha_bits, 0x4c);
RS3D_CHECK_OFFSET(img_readbm_header, alpha_shift, 0x50);
RS3D_CHECK_OFFSET(img_readbm_header, alpha_loss, 0x54);
RS3D_CHECK_OFFSET(img_readbm_header, field_0x58, 0x58);

struct img_readbm_image {
    int width;   /* 0x0 */
    int height;   /* 0x4 */
};
RS3D_CHECK_SIZE(img_readbm_image, 0x8);
RS3D_CHECK_OFFSET(img_readbm_image, width, 0x0);
RS3D_CHECK_OFFSET(img_readbm_image, height, 0x4);

struct img_readbm_handle {
    img_readbm_header header;   /* 0x0 */
    img_readbm_image image;   /* 0x80 */
    void *file;   /* 0x88 */
    uint frame_index;   /* 0x8c */
};
RS3D_CHECK_SIZE(img_readbm_handle, 0x90);
RS3D_CHECK_OFFSET(img_readbm_handle, header, 0x0);
RS3D_CHECK_OFFSET(img_readbm_handle, image, 0x80);
RS3D_CHECK_OFFSET(img_readbm_handle, file, 0x88);
RS3D_CHECK_OFFSET(img_readbm_handle, frame_index, 0x8c);

#pragma pack(push, 1)
struct img_readgif_image {
    short left;   /* 0x0 */
    short top;   /* 0x2 */
    short width;   /* 0x4 */
    short height;   /* 0x6 */
    byte flags;   /* 0x8 */
};
#pragma pack(pop)
RS3D_CHECK_SIZE(img_readgif_image, 0x9);
RS3D_CHECK_OFFSET(img_readgif_image, left, 0x0);
RS3D_CHECK_OFFSET(img_readgif_image, top, 0x2);
RS3D_CHECK_OFFSET(img_readgif_image, width, 0x4);
RS3D_CHECK_OFFSET(img_readgif_image, height, 0x6);
RS3D_CHECK_OFFSET(img_readgif_image, flags, 0x8);

#pragma pack(push, 1)
struct img_readgif_screen {
    short width;   /* 0x0 */
    short height;   /* 0x2 */
    byte flags;   /* 0x4 */
    byte background_color;   /* 0x5 */
    byte aspect;   /* 0x6 */
};
#pragma pack(pop)
RS3D_CHECK_SIZE(img_readgif_screen, 0x7);
RS3D_CHECK_OFFSET(img_readgif_screen, width, 0x0);
RS3D_CHECK_OFFSET(img_readgif_screen, height, 0x2);
RS3D_CHECK_OFFSET(img_readgif_screen, flags, 0x4);
RS3D_CHECK_OFFSET(img_readgif_screen, background_color, 0x5);
RS3D_CHECK_OFFSET(img_readgif_screen, aspect, 0x6);

struct img_readgif_handle {
    img_readgif_screen screen;   /* 0x0 */
    img_readgif_image image;   /* 0x7 */
    void *file;   /* 0x10 */
    int data_pos;   /* 0x14 */
    int frame_index;   /* 0x18 */
    int num_frames;   /* 0x1c */
    char filename[200];   /* 0x20 */
    char next_filename[200];   /* 0xe8 */
};
RS3D_CHECK_SIZE(img_readgif_handle, 0x1b0);
RS3D_CHECK_OFFSET(img_readgif_handle, screen, 0x0);
RS3D_CHECK_OFFSET(img_readgif_handle, image, 0x7);
RS3D_CHECK_OFFSET(img_readgif_handle, file, 0x10);
RS3D_CHECK_OFFSET(img_readgif_handle, data_pos, 0x14);
RS3D_CHECK_OFFSET(img_readgif_handle, frame_index, 0x18);
RS3D_CHECK_OFFSET(img_readgif_handle, num_frames, 0x1c);
RS3D_CHECK_OFFSET(img_readgif_handle, filename, 0x20);
RS3D_CHECK_OFFSET(img_readgif_handle, next_filename, 0xe8);

struct img_readgif_interlace_pass {
    int first_row;   /* 0x0 */
    int row_step;   /* 0x4 */
};
RS3D_CHECK_SIZE(img_readgif_interlace_pass, 0x8);
RS3D_CHECK_OFFSET(img_readgif_interlace_pass, first_row, 0x0);
RS3D_CHECK_OFFSET(img_readgif_interlace_pass, row_step, 0x4);

struct img_readilbm_bmhd {
    short width;   /* 0x0 */
    short height;   /* 0x2 */
    short x;   /* 0x4 */
    short y;   /* 0x6 */
    byte num_planes;   /* 0x8 */
    byte masking;   /* 0x9 */
    byte compression;   /* 0xa */
    byte pad;   /* 0xb */
    short transparent_color;   /* 0xc */
    byte x_aspect;   /* 0xe */
    byte y_aspect;   /* 0xf */
    short page_width;   /* 0x10 */
    short page_height;   /* 0x12 */
};
RS3D_CHECK_SIZE(img_readilbm_bmhd, 0x14);
RS3D_CHECK_OFFSET(img_readilbm_bmhd, width, 0x0);
RS3D_CHECK_OFFSET(img_readilbm_bmhd, height, 0x2);
RS3D_CHECK_OFFSET(img_readilbm_bmhd, x, 0x4);
RS3D_CHECK_OFFSET(img_readilbm_bmhd, y, 0x6);
RS3D_CHECK_OFFSET(img_readilbm_bmhd, num_planes, 0x8);
RS3D_CHECK_OFFSET(img_readilbm_bmhd, masking, 0x9);
RS3D_CHECK_OFFSET(img_readilbm_bmhd, compression, 0xa);
RS3D_CHECK_OFFSET(img_readilbm_bmhd, pad, 0xb);
RS3D_CHECK_OFFSET(img_readilbm_bmhd, transparent_color, 0xc);
RS3D_CHECK_OFFSET(img_readilbm_bmhd, x_aspect, 0xe);
RS3D_CHECK_OFFSET(img_readilbm_bmhd, y_aspect, 0xf);
RS3D_CHECK_OFFSET(img_readilbm_bmhd, page_width, 0x10);
RS3D_CHECK_OFFSET(img_readilbm_bmhd, page_height, 0x12);

struct img_readilbm_chunk {
    int id;   /* 0x0 */
    int size;   /* 0x4 */
};
RS3D_CHECK_SIZE(img_readilbm_chunk, 0x8);
RS3D_CHECK_OFFSET(img_readilbm_chunk, id, 0x0);
RS3D_CHECK_OFFSET(img_readilbm_chunk, size, 0x4);

struct img_readilbm_handle {
    undefined4 field_0x0;   /* 0x0 */
    img_readilbm_bmhd bmhd;   /* 0x4 */
    img_readilbm_chunk chunk;   /* 0x18 */
    void *file;   /* 0x20 */
    int form_type;   /* 0x24 */
    int frame_index;   /* 0x28 */
    int num_frames;   /* 0x2c */
    char filename[200];   /* 0x30 */
    char next_filename[200];   /* 0xf8 */
};
RS3D_CHECK_SIZE(img_readilbm_handle, 0x1c0);
RS3D_CHECK_OFFSET(img_readilbm_handle, field_0x0, 0x0);
RS3D_CHECK_OFFSET(img_readilbm_handle, bmhd, 0x4);
RS3D_CHECK_OFFSET(img_readilbm_handle, chunk, 0x18);
RS3D_CHECK_OFFSET(img_readilbm_handle, file, 0x20);
RS3D_CHECK_OFFSET(img_readilbm_handle, form_type, 0x24);
RS3D_CHECK_OFFSET(img_readilbm_handle, frame_index, 0x28);
RS3D_CHECK_OFFSET(img_readilbm_handle, num_frames, 0x2c);
RS3D_CHECK_OFFSET(img_readilbm_handle, filename, 0x30);
RS3D_CHECK_OFFSET(img_readilbm_handle, next_filename, 0xf8);

typedef int int_array_64[64];

typedef jpeg_marker_struct *jpeg_saved_marker_ptr;

struct jpeg_decompress_struct {
    jpeg_error_mgr *err;   /* 0x0 */
    jpeg_memory_mgr *mem;   /* 0x4 */
    jpeg_progress_mgr *progress;   /* 0x8 */
    void *client_data;   /* 0xc */
    boolean is_decompressor;   /* 0x10 */
    int global_state;   /* 0x14 */
    jpeg_source_mgr *src;   /* 0x18 */
    JDIMENSION image_width;   /* 0x1c */
    JDIMENSION image_height;   /* 0x20 */
    int num_components;   /* 0x24 */
    J_COLOR_SPACE jpeg_color_space;   /* 0x28 */
    J_COLOR_SPACE out_color_space;   /* 0x2c */
    uint scale_num;   /* 0x30 */
    uint scale_denom;   /* 0x34 */
    double output_gamma;   /* 0x38 */
    boolean buffered_image;   /* 0x40 */
    boolean raw_data_out;   /* 0x44 */
    J_DCT_METHOD dct_method;   /* 0x48 */
    boolean do_fancy_upsampling;   /* 0x4c */
    boolean do_block_smoothing;   /* 0x50 */
    boolean quantize_colors;   /* 0x54 */
    J_DITHER_MODE dither_mode;   /* 0x58 */
    boolean two_pass_quantize;   /* 0x5c */
    int desired_number_of_colors;   /* 0x60 */
    boolean enable_1pass_quant;   /* 0x64 */
    boolean enable_external_quant;   /* 0x68 */
    boolean enable_2pass_quant;   /* 0x6c */
    JDIMENSION output_width;   /* 0x70 */
    JDIMENSION output_height;   /* 0x74 */
    int out_color_components;   /* 0x78 */
    int output_components;   /* 0x7c */
    int rec_outbuf_height;   /* 0x80 */
    int actual_number_of_colors;   /* 0x84 */
    JSAMPARRAY colormap;   /* 0x88 */
    JDIMENSION output_scanline;   /* 0x8c */
    int input_scan_number;   /* 0x90 */
    JDIMENSION input_iMCU_row;   /* 0x94 */
    int output_scan_number;   /* 0x98 */
    JDIMENSION output_iMCU_row;   /* 0x9c */
    int_array_64 *coef_bits;   /* 0xa0 */
    JQUANT_TBL *quant_tbl_ptrs[4];   /* 0xa4 */
    JHUFF_TBL *dc_huff_tbl_ptrs[4];   /* 0xb4 */
    JHUFF_TBL *ac_huff_tbl_ptrs[4];   /* 0xc4 */
    int data_precision;   /* 0xd4 */
    jpeg_component_info *comp_info;   /* 0xd8 */
    boolean progressive_mode;   /* 0xdc */
    boolean arith_code;   /* 0xe0 */
    UINT8 arith_dc_L[16];   /* 0xe4 */
    UINT8 arith_dc_U[16];   /* 0xf4 */
    UINT8 arith_ac_K[16];   /* 0x104 */
    uint restart_interval;   /* 0x114 */
    boolean saw_JFIF_marker;   /* 0x118 */
    UINT8 JFIF_major_version;   /* 0x11c */
    UINT8 JFIF_minor_version;   /* 0x11d */
    UINT8 density_unit;   /* 0x11e */
    unsigned char _gap_0x11f[1];
    UINT16 X_density;   /* 0x120 */
    UINT16 Y_density;   /* 0x122 */
    boolean saw_Adobe_marker;   /* 0x124 */
    UINT8 Adobe_transform;   /* 0x128 */
    unsigned char _gap_0x129[3];
    boolean CCIR601_sampling;   /* 0x12c */
    jpeg_saved_marker_ptr marker_list;   /* 0x130 */
    int max_h_samp_factor;   /* 0x134 */
    int max_v_samp_factor;   /* 0x138 */
    int min_DCT_scaled_size;   /* 0x13c */
    JDIMENSION total_iMCU_rows;   /* 0x140 */
    JSAMPLE *sample_range_limit;   /* 0x144 */
    int comps_in_scan;   /* 0x148 */
    jpeg_component_info *cur_comp_info[4];   /* 0x14c */
    JDIMENSION MCUs_per_row;   /* 0x15c */
    JDIMENSION MCU_rows_in_scan;   /* 0x160 */
    int blocks_in_MCU;   /* 0x164 */
    int MCU_membership[10];   /* 0x168 */
    int Ss;   /* 0x190 */
    int Se;   /* 0x194 */
    int Ah;   /* 0x198 */
    int Al;   /* 0x19c */
    int unread_marker;   /* 0x1a0 */
    jpeg_decomp_master *master;   /* 0x1a4 */
    jpeg_d_main_controller *main;   /* 0x1a8 */
    jpeg_d_coef_controller *coef;   /* 0x1ac */
    jpeg_d_post_controller *post;   /* 0x1b0 */
    jpeg_input_controller *inputctl;   /* 0x1b4 */
    jpeg_marker_reader *marker;   /* 0x1b8 */
    jpeg_entropy_decoder *entropy;   /* 0x1bc */
    jpeg_inverse_dct *idct;   /* 0x1c0 */
    jpeg_upsampler *upsample;   /* 0x1c4 */
    jpeg_color_deconverter *cconvert;   /* 0x1c8 */
    jpeg_color_quantizer *cquantize;   /* 0x1cc */
};
RS3D_CHECK_SIZE(jpeg_decompress_struct, 0x1d0);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, err, 0x0);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, mem, 0x4);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, progress, 0x8);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, client_data, 0xc);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, is_decompressor, 0x10);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, global_state, 0x14);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, src, 0x18);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, image_width, 0x1c);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, image_height, 0x20);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, num_components, 0x24);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, jpeg_color_space, 0x28);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, out_color_space, 0x2c);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, scale_num, 0x30);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, scale_denom, 0x34);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, output_gamma, 0x38);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, buffered_image, 0x40);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, raw_data_out, 0x44);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, dct_method, 0x48);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, do_fancy_upsampling, 0x4c);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, do_block_smoothing, 0x50);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, quantize_colors, 0x54);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, dither_mode, 0x58);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, two_pass_quantize, 0x5c);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, desired_number_of_colors, 0x60);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, enable_1pass_quant, 0x64);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, enable_external_quant, 0x68);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, enable_2pass_quant, 0x6c);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, output_width, 0x70);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, output_height, 0x74);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, out_color_components, 0x78);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, output_components, 0x7c);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, rec_outbuf_height, 0x80);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, actual_number_of_colors, 0x84);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, colormap, 0x88);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, output_scanline, 0x8c);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, input_scan_number, 0x90);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, input_iMCU_row, 0x94);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, output_scan_number, 0x98);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, output_iMCU_row, 0x9c);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, coef_bits, 0xa0);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, quant_tbl_ptrs, 0xa4);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, dc_huff_tbl_ptrs, 0xb4);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, ac_huff_tbl_ptrs, 0xc4);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, data_precision, 0xd4);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, comp_info, 0xd8);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, progressive_mode, 0xdc);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, arith_code, 0xe0);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, arith_dc_L, 0xe4);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, arith_dc_U, 0xf4);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, arith_ac_K, 0x104);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, restart_interval, 0x114);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, saw_JFIF_marker, 0x118);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, JFIF_major_version, 0x11c);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, JFIF_minor_version, 0x11d);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, density_unit, 0x11e);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, X_density, 0x120);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, Y_density, 0x122);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, saw_Adobe_marker, 0x124);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, Adobe_transform, 0x128);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, CCIR601_sampling, 0x12c);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, marker_list, 0x130);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, max_h_samp_factor, 0x134);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, max_v_samp_factor, 0x138);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, min_DCT_scaled_size, 0x13c);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, total_iMCU_rows, 0x140);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, sample_range_limit, 0x144);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, comps_in_scan, 0x148);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, cur_comp_info, 0x14c);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, MCUs_per_row, 0x15c);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, MCU_rows_in_scan, 0x160);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, blocks_in_MCU, 0x164);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, MCU_membership, 0x168);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, Ss, 0x190);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, Se, 0x194);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, Ah, 0x198);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, Al, 0x19c);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, unread_marker, 0x1a0);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, master, 0x1a4);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, main, 0x1a8);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, coef, 0x1ac);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, post, 0x1b0);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, inputctl, 0x1b4);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, marker, 0x1b8);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, entropy, 0x1bc);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, idct, 0x1c0);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, upsample, 0x1c4);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, cconvert, 0x1c8);
RS3D_CHECK_OFFSET(jpeg_decompress_struct, cquantize, 0x1cc);

struct img_readjpeg_handle {
    jpeg_decompress_struct cinfo;   /* 0x0 */
    void *file;   /* 0x1d0 */
    int frame_index;   /* 0x1d4 */
    int num_frames;   /* 0x1d8 */
    char filename[200];   /* 0x1dc */
    char next_filename[200];   /* 0x2a4 */
    unsigned char _gap_0x36c[4];
};
RS3D_CHECK_SIZE(img_readjpeg_handle, 0x370);
RS3D_CHECK_OFFSET(img_readjpeg_handle, cinfo, 0x0);
RS3D_CHECK_OFFSET(img_readjpeg_handle, file, 0x1d0);
RS3D_CHECK_OFFSET(img_readjpeg_handle, frame_index, 0x1d4);
RS3D_CHECK_OFFSET(img_readjpeg_handle, num_frames, 0x1d8);
RS3D_CHECK_OFFSET(img_readjpeg_handle, filename, 0x1dc);
RS3D_CHECK_OFFSET(img_readjpeg_handle, next_filename, 0x2a4);

struct img_readpcx_header {
    byte manufacturer;   /* 0x0 */
    byte version;   /* 0x1 */
    byte encoding;   /* 0x2 */
    byte bits_per_pixel;   /* 0x3 */
    short xmin;   /* 0x4 */
    short ymin;   /* 0x6 */
    short xmax;   /* 0x8 */
    short ymax;   /* 0xa */
    short hdpi;   /* 0xc */
    short vdpi;   /* 0xe */
    byte colormap[48];   /* 0x10 */
    byte reserved;   /* 0x40 */
    byte num_planes;   /* 0x41 */
    short bytes_per_line;   /* 0x42 */
    short palette_info;   /* 0x44 */
    short hscreen_size;   /* 0x46 */
    short vscreen_size;   /* 0x48 */
    byte filler[54];   /* 0x4a */
};
RS3D_CHECK_SIZE(img_readpcx_header, 0x80);
RS3D_CHECK_OFFSET(img_readpcx_header, manufacturer, 0x0);
RS3D_CHECK_OFFSET(img_readpcx_header, version, 0x1);
RS3D_CHECK_OFFSET(img_readpcx_header, encoding, 0x2);
RS3D_CHECK_OFFSET(img_readpcx_header, bits_per_pixel, 0x3);
RS3D_CHECK_OFFSET(img_readpcx_header, xmin, 0x4);
RS3D_CHECK_OFFSET(img_readpcx_header, ymin, 0x6);
RS3D_CHECK_OFFSET(img_readpcx_header, xmax, 0x8);
RS3D_CHECK_OFFSET(img_readpcx_header, ymax, 0xa);
RS3D_CHECK_OFFSET(img_readpcx_header, hdpi, 0xc);
RS3D_CHECK_OFFSET(img_readpcx_header, vdpi, 0xe);
RS3D_CHECK_OFFSET(img_readpcx_header, colormap, 0x10);
RS3D_CHECK_OFFSET(img_readpcx_header, reserved, 0x40);
RS3D_CHECK_OFFSET(img_readpcx_header, num_planes, 0x41);
RS3D_CHECK_OFFSET(img_readpcx_header, bytes_per_line, 0x42);
RS3D_CHECK_OFFSET(img_readpcx_header, palette_info, 0x44);
RS3D_CHECK_OFFSET(img_readpcx_header, hscreen_size, 0x46);
RS3D_CHECK_OFFSET(img_readpcx_header, vscreen_size, 0x48);
RS3D_CHECK_OFFSET(img_readpcx_header, filler, 0x4a);

struct img_readpcx_handle {
    img_readpcx_header header;   /* 0x0 */
    void *file;   /* 0x80 */
    int frame_index;   /* 0x84 */
    int num_frames;   /* 0x88 */
    char filename[200];   /* 0x8c */
    char next_filename[200];   /* 0x154 */
};
RS3D_CHECK_SIZE(img_readpcx_handle, 0x21c);
RS3D_CHECK_OFFSET(img_readpcx_handle, header, 0x0);
RS3D_CHECK_OFFSET(img_readpcx_handle, file, 0x80);
RS3D_CHECK_OFFSET(img_readpcx_handle, frame_index, 0x84);
RS3D_CHECK_OFFSET(img_readpcx_handle, num_frames, 0x88);
RS3D_CHECK_OFFSET(img_readpcx_handle, filename, 0x8c);
RS3D_CHECK_OFFSET(img_readpcx_handle, next_filename, 0x154);

#pragma pack(push, 1)
struct img_tga_header {
    byte id_length;   /* 0x0 */
    byte color_map_type;   /* 0x1 */
    byte image_type;   /* 0x2 */
    ushort color_map_first;   /* 0x3 */
    ushort color_map_length;   /* 0x5 */
    byte color_map_entry_size;   /* 0x7 */
    ushort x_origin;   /* 0x8 */
    ushort y_origin;   /* 0xa */
    ushort width;   /* 0xc */
    ushort height;   /* 0xe */
    byte pixel_depth;   /* 0x10 */
    byte descriptor;   /* 0x11 */
};
#pragma pack(pop)
RS3D_CHECK_SIZE(img_tga_header, 0x12);
RS3D_CHECK_OFFSET(img_tga_header, id_length, 0x0);
RS3D_CHECK_OFFSET(img_tga_header, color_map_type, 0x1);
RS3D_CHECK_OFFSET(img_tga_header, image_type, 0x2);
RS3D_CHECK_OFFSET(img_tga_header, color_map_first, 0x3);
RS3D_CHECK_OFFSET(img_tga_header, color_map_length, 0x5);
RS3D_CHECK_OFFSET(img_tga_header, color_map_entry_size, 0x7);
RS3D_CHECK_OFFSET(img_tga_header, x_origin, 0x8);
RS3D_CHECK_OFFSET(img_tga_header, y_origin, 0xa);
RS3D_CHECK_OFFSET(img_tga_header, width, 0xc);
RS3D_CHECK_OFFSET(img_tga_header, height, 0xe);
RS3D_CHECK_OFFSET(img_tga_header, pixel_depth, 0x10);
RS3D_CHECK_OFFSET(img_tga_header, descriptor, 0x11);

#pragma pack(push, 1)
struct img_readtga_handle {
    img_tga_header header;   /* 0x0 */
    void *file;   /* 0x12 */
    int frame_index;   /* 0x16 */
    int num_frames;   /* 0x1a */
    char filename[200];   /* 0x1e */
    char next_filename[200];   /* 0xe6 */
};
#pragma pack(pop)
RS3D_CHECK_SIZE(img_readtga_handle, 0x1ae);
RS3D_CHECK_OFFSET(img_readtga_handle, header, 0x0);
RS3D_CHECK_OFFSET(img_readtga_handle, file, 0x12);
RS3D_CHECK_OFFSET(img_readtga_handle, frame_index, 0x16);
RS3D_CHECK_OFFSET(img_readtga_handle, num_frames, 0x1a);
RS3D_CHECK_OFFSET(img_readtga_handle, filename, 0x1e);
RS3D_CHECK_OFFSET(img_readtga_handle, next_filename, 0xe6);

struct img_writeauto_chain {
    writeanim_services *writer;   /* 0x0 */
    void *handle;   /* 0x4 */
};
RS3D_CHECK_SIZE(img_writeauto_chain, 0x8);
RS3D_CHECK_OFFSET(img_writeauto_chain, writer, 0x0);
RS3D_CHECK_OFFSET(img_writeauto_chain, handle, 0x4);

#pragma pack(push, 1)
struct img_writetga_handle {
    img_tga_header header;   /* 0x0 */
    void *file;   /* 0x12 */
    int frame_index;   /* 0x16 */
    unsigned char _gap_0x1a[4];
    char filename[200];   /* 0x1e */
    char next_filename[200];   /* 0xe6 */
};
#pragma pack(pop)
RS3D_CHECK_SIZE(img_writetga_handle, 0x1ae);
RS3D_CHECK_OFFSET(img_writetga_handle, header, 0x0);
RS3D_CHECK_OFFSET(img_writetga_handle, file, 0x12);
RS3D_CHECK_OFFSET(img_writetga_handle, frame_index, 0x16);
RS3D_CHECK_OFFSET(img_writetga_handle, filename, 0x1e);
RS3D_CHECK_OFFSET(img_writetga_handle, next_filename, 0xe6);

struct index_entry {
    index_entry *next;   /* 0x0 */
    index_entry *prev;   /* 0x4 */
    char *keyword;   /* 0x8 */
    char *target;   /* 0xc */
    uint keyword_len;   /* 0x10 */
    uint target_len;   /* 0x14 */
    int link_owner;   /* 0x18 */
    swe_object *object;   /* 0x1c */
};
RS3D_CHECK_SIZE(index_entry, 0x20);
RS3D_CHECK_OFFSET(index_entry, next, 0x0);
RS3D_CHECK_OFFSET(index_entry, prev, 0x4);
RS3D_CHECK_OFFSET(index_entry, keyword, 0x8);
RS3D_CHECK_OFFSET(index_entry, target, 0xc);
RS3D_CHECK_OFFSET(index_entry, keyword_len, 0x10);
RS3D_CHECK_OFFSET(index_entry, target_len, 0x14);
RS3D_CHECK_OFFSET(index_entry, link_owner, 0x18);
RS3D_CHECK_OFFSET(index_entry, object, 0x1c);

typedef void __cdecl insane_timer_callback_fn(int timer, void *user);

typedef insane_timer_callback_fn *insane_timer_callback;

/* struct internal_state: no members and no size in the database: declared only */
typedef static_tree_desc_s static_tree_desc;

struct tree_desc_s {
    ct_data *dyn_tree;   /* 0x0 */
    int max_code;   /* 0x4 */
    static_tree_desc *stat_desc;   /* 0x8 */
};
RS3D_CHECK_SIZE(tree_desc_s, 0xc);
RS3D_CHECK_OFFSET(tree_desc_s, dyn_tree, 0x0);
RS3D_CHECK_OFFSET(tree_desc_s, max_code, 0x4);
RS3D_CHECK_OFFSET(tree_desc_s, stat_desc, 0x8);

typedef uchar uch;

typedef uch uchf;

typedef ulong ulg;

typedef ush ushf;

typedef z_stream *z_streamp;

struct internal_state__deflate {
    z_streamp strm;   /* 0x0 */
    int status;   /* 0x4 */
    Bytef *pending_buf;   /* 0x8 */
    ulg pending_buf_size;   /* 0xc */
    Bytef *pending_out;   /* 0x10 */
    int pending;   /* 0x14 */
    int noheader;   /* 0x18 */
    Byte data_type;   /* 0x1c */
    Byte method;   /* 0x1d */
    unsigned char _gap_0x1e[2];
    int last_flush;   /* 0x20 */
    uInt w_size;   /* 0x24 */
    uInt w_bits;   /* 0x28 */
    uInt w_mask;   /* 0x2c */
    Bytef *window;   /* 0x30 */
    ulg window_size;   /* 0x34 */
    Posf *prev;   /* 0x38 */
    Posf *head;   /* 0x3c */
    uInt ins_h;   /* 0x40 */
    uInt hash_size;   /* 0x44 */
    uInt hash_bits;   /* 0x48 */
    uInt hash_mask;   /* 0x4c */
    uInt hash_shift;   /* 0x50 */
    long block_start;   /* 0x54 */
    uInt match_length;   /* 0x58 */
    IPos prev_match;   /* 0x5c */
    int match_available;   /* 0x60 */
    uInt strstart;   /* 0x64 */
    uInt match_start;   /* 0x68 */
    uInt lookahead;   /* 0x6c */
    uInt prev_length;   /* 0x70 */
    uInt max_chain_length;   /* 0x74 */
    uInt max_lazy_match;   /* 0x78 */
    int level;   /* 0x7c */
    int strategy;   /* 0x80 */
    uInt good_match;   /* 0x84 */
    int nice_match;   /* 0x88 */
    ct_data_s dyn_ltree[573];   /* 0x8c */
    ct_data_s dyn_dtree[61];   /* 0x980 */
    ct_data_s bl_tree[39];   /* 0xa74 */
    tree_desc_s l_desc;   /* 0xb10 */
    tree_desc_s d_desc;   /* 0xb1c */
    tree_desc_s bl_desc;   /* 0xb28 */
    ush bl_count[16];   /* 0xb34 */
    int heap[573];   /* 0xb54 */
    int heap_len;   /* 0x1448 */
    int heap_max;   /* 0x144c */
    uch depth[573];   /* 0x1450 */
    unsigned char _gap_0x168d[3];
    uchf *l_buf;   /* 0x1690 */
    uInt lit_bufsize;   /* 0x1694 */
    uInt last_lit;   /* 0x1698 */
    ushf *d_buf;   /* 0x169c */
    ulg opt_len;   /* 0x16a0 */
    ulg static_len;   /* 0x16a4 */
    ulg compressed_len;   /* 0x16a8 */
    uInt matches;   /* 0x16ac */
    int last_eob_len;   /* 0x16b0 */
    ush bi_buf;   /* 0x16b4 */
    unsigned char _gap_0x16b6[2];
    int bi_valid;   /* 0x16b8 */
};
RS3D_CHECK_SIZE(internal_state__deflate, 0x16bc);
RS3D_CHECK_OFFSET(internal_state__deflate, strm, 0x0);
RS3D_CHECK_OFFSET(internal_state__deflate, status, 0x4);
RS3D_CHECK_OFFSET(internal_state__deflate, pending_buf, 0x8);
RS3D_CHECK_OFFSET(internal_state__deflate, pending_buf_size, 0xc);
RS3D_CHECK_OFFSET(internal_state__deflate, pending_out, 0x10);
RS3D_CHECK_OFFSET(internal_state__deflate, pending, 0x14);
RS3D_CHECK_OFFSET(internal_state__deflate, noheader, 0x18);
RS3D_CHECK_OFFSET(internal_state__deflate, data_type, 0x1c);
RS3D_CHECK_OFFSET(internal_state__deflate, method, 0x1d);
RS3D_CHECK_OFFSET(internal_state__deflate, last_flush, 0x20);
RS3D_CHECK_OFFSET(internal_state__deflate, w_size, 0x24);
RS3D_CHECK_OFFSET(internal_state__deflate, w_bits, 0x28);
RS3D_CHECK_OFFSET(internal_state__deflate, w_mask, 0x2c);
RS3D_CHECK_OFFSET(internal_state__deflate, window, 0x30);
RS3D_CHECK_OFFSET(internal_state__deflate, window_size, 0x34);
RS3D_CHECK_OFFSET(internal_state__deflate, prev, 0x38);
RS3D_CHECK_OFFSET(internal_state__deflate, head, 0x3c);
RS3D_CHECK_OFFSET(internal_state__deflate, ins_h, 0x40);
RS3D_CHECK_OFFSET(internal_state__deflate, hash_size, 0x44);
RS3D_CHECK_OFFSET(internal_state__deflate, hash_bits, 0x48);
RS3D_CHECK_OFFSET(internal_state__deflate, hash_mask, 0x4c);
RS3D_CHECK_OFFSET(internal_state__deflate, hash_shift, 0x50);
RS3D_CHECK_OFFSET(internal_state__deflate, block_start, 0x54);
RS3D_CHECK_OFFSET(internal_state__deflate, match_length, 0x58);
RS3D_CHECK_OFFSET(internal_state__deflate, prev_match, 0x5c);
RS3D_CHECK_OFFSET(internal_state__deflate, match_available, 0x60);
RS3D_CHECK_OFFSET(internal_state__deflate, strstart, 0x64);
RS3D_CHECK_OFFSET(internal_state__deflate, match_start, 0x68);
RS3D_CHECK_OFFSET(internal_state__deflate, lookahead, 0x6c);
RS3D_CHECK_OFFSET(internal_state__deflate, prev_length, 0x70);
RS3D_CHECK_OFFSET(internal_state__deflate, max_chain_length, 0x74);
RS3D_CHECK_OFFSET(internal_state__deflate, max_lazy_match, 0x78);
RS3D_CHECK_OFFSET(internal_state__deflate, level, 0x7c);
RS3D_CHECK_OFFSET(internal_state__deflate, strategy, 0x80);
RS3D_CHECK_OFFSET(internal_state__deflate, good_match, 0x84);
RS3D_CHECK_OFFSET(internal_state__deflate, nice_match, 0x88);
RS3D_CHECK_OFFSET(internal_state__deflate, dyn_ltree, 0x8c);
RS3D_CHECK_OFFSET(internal_state__deflate, dyn_dtree, 0x980);
RS3D_CHECK_OFFSET(internal_state__deflate, bl_tree, 0xa74);
RS3D_CHECK_OFFSET(internal_state__deflate, l_desc, 0xb10);
RS3D_CHECK_OFFSET(internal_state__deflate, d_desc, 0xb1c);
RS3D_CHECK_OFFSET(internal_state__deflate, bl_desc, 0xb28);
RS3D_CHECK_OFFSET(internal_state__deflate, bl_count, 0xb34);
RS3D_CHECK_OFFSET(internal_state__deflate, heap, 0xb54);
RS3D_CHECK_OFFSET(internal_state__deflate, heap_len, 0x1448);
RS3D_CHECK_OFFSET(internal_state__deflate, heap_max, 0x144c);
RS3D_CHECK_OFFSET(internal_state__deflate, depth, 0x1450);
RS3D_CHECK_OFFSET(internal_state__deflate, l_buf, 0x1690);
RS3D_CHECK_OFFSET(internal_state__deflate, lit_bufsize, 0x1694);
RS3D_CHECK_OFFSET(internal_state__deflate, last_lit, 0x1698);
RS3D_CHECK_OFFSET(internal_state__deflate, d_buf, 0x169c);
RS3D_CHECK_OFFSET(internal_state__deflate, opt_len, 0x16a0);
RS3D_CHECK_OFFSET(internal_state__deflate, static_len, 0x16a4);
RS3D_CHECK_OFFSET(internal_state__deflate, compressed_len, 0x16a8);
RS3D_CHECK_OFFSET(internal_state__deflate, matches, 0x16ac);
RS3D_CHECK_OFFSET(internal_state__deflate, last_eob_len, 0x16b0);
RS3D_CHECK_OFFSET(internal_state__deflate, bi_buf, 0x16b4);
RS3D_CHECK_OFFSET(internal_state__deflate, bi_valid, 0x16b8);

typedef int intf;

typedef void __cdecl inverse_DCT_method_ptr_func(j_decompress_ptr cinfo, jpeg_component_info *compptr, JCOEFPTR coef_block, JSAMPARRAY output_buf, JDIMENSION output_col);   /* the database's `inverse_DCT_method_ptr` */

typedef inverse_DCT_method_ptr_func *inverse_DCT_method_ptr;

typedef int __cdecl joystick_services_Read_fn(int *x, int *y, int *buttons, int mask);

typedef void __cdecl joystick_services_WaitButton_fn(int pressed);

typedef void __cdecl joystick_services_field_0x4_fn(void);

typedef int __cdecl joystick_services_field_0x8_fn(void);

typedef void __cdecl joystick_services_field_0xc_fn(void);

struct joystick_services {
    joystick_services_Read_fn *Read;   /* 0x0 */
    joystick_services_field_0x4_fn *field_0x4;   /* 0x4 */
    joystick_services_field_0x8_fn *field_0x8;   /* 0x8 */
    joystick_services_field_0xc_fn *field_0xc;   /* 0xc */
    joystick_services_WaitButton_fn *WaitButton;   /* 0x10 */
};
RS3D_CHECK_SIZE(joystick_services, 0x14);
RS3D_CHECK_OFFSET(joystick_services, Read, 0x0);
RS3D_CHECK_OFFSET(joystick_services, field_0x4, 0x4);
RS3D_CHECK_OFFSET(joystick_services, field_0x8, 0x8);
RS3D_CHECK_OFFSET(joystick_services, field_0xc, 0xc);
RS3D_CHECK_OFFSET(joystick_services, WaitButton, 0x10);

struct jpeg_color_deconverter {
    _func_1_conflict1 *start_pass;   /* 0x0 */
    _func_2_conflict16 *color_convert;   /* 0x4 */
};
RS3D_CHECK_SIZE(jpeg_color_deconverter, 0x8);
RS3D_CHECK_OFFSET(jpeg_color_deconverter, start_pass, 0x0);
RS3D_CHECK_OFFSET(jpeg_color_deconverter, color_convert, 0x4);

struct jpeg_color_quantizer {
    _func_1_conflict7 *start_pass;   /* 0x0 */
    _func_2_conflict17 *color_quantize;   /* 0x4 */
    _func_3_conflict3 *finish_pass;   /* 0x8 */
    _func_4_conflict3 *new_color_map;   /* 0xc */
};
RS3D_CHECK_SIZE(jpeg_color_quantizer, 0x10);
RS3D_CHECK_OFFSET(jpeg_color_quantizer, start_pass, 0x0);
RS3D_CHECK_OFFSET(jpeg_color_quantizer, color_quantize, 0x4);
RS3D_CHECK_OFFSET(jpeg_color_quantizer, finish_pass, 0x8);
RS3D_CHECK_OFFSET(jpeg_color_quantizer, new_color_map, 0xc);

struct jpeg_common_struct {
    jpeg_error_mgr *err;   /* 0x0 */
    jpeg_memory_mgr *mem;   /* 0x4 */
    jpeg_progress_mgr *progress;   /* 0x8 */
    void *client_data;   /* 0xc */
    boolean is_decompressor;   /* 0x10 */
    int global_state;   /* 0x14 */
};
RS3D_CHECK_SIZE(jpeg_common_struct, 0x18);
RS3D_CHECK_OFFSET(jpeg_common_struct, err, 0x0);
RS3D_CHECK_OFFSET(jpeg_common_struct, mem, 0x4);
RS3D_CHECK_OFFSET(jpeg_common_struct, progress, 0x8);
RS3D_CHECK_OFFSET(jpeg_common_struct, client_data, 0xc);
RS3D_CHECK_OFFSET(jpeg_common_struct, is_decompressor, 0x10);
RS3D_CHECK_OFFSET(jpeg_common_struct, global_state, 0x14);

struct jpeg_component_info {
    int component_id;   /* 0x0 */
    int component_index;   /* 0x4 */
    int h_samp_factor;   /* 0x8 */
    int v_samp_factor;   /* 0xc */
    int quant_tbl_no;   /* 0x10 */
    int dc_tbl_no;   /* 0x14 */
    int ac_tbl_no;   /* 0x18 */
    JDIMENSION width_in_blocks;   /* 0x1c */
    JDIMENSION height_in_blocks;   /* 0x20 */
    int DCT_scaled_size;   /* 0x24 */
    JDIMENSION downsampled_width;   /* 0x28 */
    JDIMENSION downsampled_height;   /* 0x2c */
    boolean component_needed;   /* 0x30 */
    int MCU_width;   /* 0x34 */
    int MCU_height;   /* 0x38 */
    int MCU_blocks;   /* 0x3c */
    int MCU_sample_width;   /* 0x40 */
    int last_col_width;   /* 0x44 */
    int last_row_height;   /* 0x48 */
    JQUANT_TBL *quant_table;   /* 0x4c */
    void *dct_table;   /* 0x50 */
};
RS3D_CHECK_SIZE(jpeg_component_info, 0x54);
RS3D_CHECK_OFFSET(jpeg_component_info, component_id, 0x0);
RS3D_CHECK_OFFSET(jpeg_component_info, component_index, 0x4);
RS3D_CHECK_OFFSET(jpeg_component_info, h_samp_factor, 0x8);
RS3D_CHECK_OFFSET(jpeg_component_info, v_samp_factor, 0xc);
RS3D_CHECK_OFFSET(jpeg_component_info, quant_tbl_no, 0x10);
RS3D_CHECK_OFFSET(jpeg_component_info, dc_tbl_no, 0x14);
RS3D_CHECK_OFFSET(jpeg_component_info, ac_tbl_no, 0x18);
RS3D_CHECK_OFFSET(jpeg_component_info, width_in_blocks, 0x1c);
RS3D_CHECK_OFFSET(jpeg_component_info, height_in_blocks, 0x20);
RS3D_CHECK_OFFSET(jpeg_component_info, DCT_scaled_size, 0x24);
RS3D_CHECK_OFFSET(jpeg_component_info, downsampled_width, 0x28);
RS3D_CHECK_OFFSET(jpeg_component_info, downsampled_height, 0x2c);
RS3D_CHECK_OFFSET(jpeg_component_info, component_needed, 0x30);
RS3D_CHECK_OFFSET(jpeg_component_info, MCU_width, 0x34);
RS3D_CHECK_OFFSET(jpeg_component_info, MCU_height, 0x38);
RS3D_CHECK_OFFSET(jpeg_component_info, MCU_blocks, 0x3c);
RS3D_CHECK_OFFSET(jpeg_component_info, MCU_sample_width, 0x40);
RS3D_CHECK_OFFSET(jpeg_component_info, last_col_width, 0x44);
RS3D_CHECK_OFFSET(jpeg_component_info, last_row_height, 0x48);
RS3D_CHECK_OFFSET(jpeg_component_info, quant_table, 0x4c);
RS3D_CHECK_OFFSET(jpeg_component_info, dct_table, 0x50);

struct jpeg_d_coef_controller {
    _func_1_conflict1 *start_input_pass;   /* 0x0 */
    _func_2_conflict13 *consume_data;   /* 0x4 */
    _func_3_conflict3 *start_output_pass;   /* 0x8 */
    _func_4_conflict4 *decompress_data;   /* 0xc */
    jvirt_barray_ptr *coef_arrays;   /* 0x10 */
};
RS3D_CHECK_SIZE(jpeg_d_coef_controller, 0x14);
RS3D_CHECK_OFFSET(jpeg_d_coef_controller, start_input_pass, 0x0);
RS3D_CHECK_OFFSET(jpeg_d_coef_controller, consume_data, 0x4);
RS3D_CHECK_OFFSET(jpeg_d_coef_controller, start_output_pass, 0x8);
RS3D_CHECK_OFFSET(jpeg_d_coef_controller, decompress_data, 0xc);
RS3D_CHECK_OFFSET(jpeg_d_coef_controller, coef_arrays, 0x10);

struct jpeg_d_main_controller {
    _func_1_conflict6 *start_pass;   /* 0x0 */
    _func_2_conflict12 *process_data;   /* 0x4 */
};
RS3D_CHECK_SIZE(jpeg_d_main_controller, 0x8);
RS3D_CHECK_OFFSET(jpeg_d_main_controller, start_pass, 0x0);
RS3D_CHECK_OFFSET(jpeg_d_main_controller, process_data, 0x4);

struct jpeg_d_post_controller {
    _func_1_conflict6 *start_pass;   /* 0x0 */
    _func_2_conflict14 *post_process_data;   /* 0x4 */
};
RS3D_CHECK_SIZE(jpeg_d_post_controller, 0x8);
RS3D_CHECK_OFFSET(jpeg_d_post_controller, start_pass, 0x0);
RS3D_CHECK_OFFSET(jpeg_d_post_controller, post_process_data, 0x4);

struct jpeg_dec_comp {
    uchar id;   /* 0x0 */
    uchar h_samp;   /* 0x1 */
    uchar v_samp;   /* 0x2 */
    uchar quant_tbl;   /* 0x3 */
    uchar dc_tbl;   /* 0x4 */
    uchar ac_tbl;   /* 0x5 */
    short dc_pred;   /* 0x6 */
    int width;   /* 0x8 */
    int height;   /* 0xc */
    uchar *Image;   /* 0x10 */
    int mcu_h;   /* 0x14 */
    int mcu_v;   /* 0x18 */
    int mcu_blocks;   /* 0x1c */
    int mcu_width;   /* 0x20 */
    int block_rows;   /* 0x24 */
    int block_cols;   /* 0x28 */
};
RS3D_CHECK_SIZE(jpeg_dec_comp, 0x2c);
RS3D_CHECK_OFFSET(jpeg_dec_comp, id, 0x0);
RS3D_CHECK_OFFSET(jpeg_dec_comp, h_samp, 0x1);
RS3D_CHECK_OFFSET(jpeg_dec_comp, v_samp, 0x2);
RS3D_CHECK_OFFSET(jpeg_dec_comp, quant_tbl, 0x3);
RS3D_CHECK_OFFSET(jpeg_dec_comp, dc_tbl, 0x4);
RS3D_CHECK_OFFSET(jpeg_dec_comp, ac_tbl, 0x5);
RS3D_CHECK_OFFSET(jpeg_dec_comp, dc_pred, 0x6);
RS3D_CHECK_OFFSET(jpeg_dec_comp, width, 0x8);
RS3D_CHECK_OFFSET(jpeg_dec_comp, height, 0xc);
RS3D_CHECK_OFFSET(jpeg_dec_comp, Image, 0x10);
RS3D_CHECK_OFFSET(jpeg_dec_comp, mcu_h, 0x14);
RS3D_CHECK_OFFSET(jpeg_dec_comp, mcu_v, 0x18);
RS3D_CHECK_OFFSET(jpeg_dec_comp, mcu_blocks, 0x1c);
RS3D_CHECK_OFFSET(jpeg_dec_comp, mcu_width, 0x20);
RS3D_CHECK_OFFSET(jpeg_dec_comp, block_rows, 0x24);
RS3D_CHECK_OFFSET(jpeg_dec_comp, block_cols, 0x28);

struct jpeg_dec_huff {
    uchar *bits;   /* 0x0 */
    char *huffsize;   /* 0x4 */
    int *huffcode;   /* 0x8 */
    ushort num_values;   /* 0xc */
    uchar pad_0xe[2];   /* 0xe */
    uchar *huffval;   /* 0x10 */
    int maxcode[18];   /* 0x14 */
    int valoffset[17];   /* 0x5c */
    int field_0xa0;   /* 0xa0 */
    int lastk;   /* 0xa4 */
};
RS3D_CHECK_SIZE(jpeg_dec_huff, 0xa8);
RS3D_CHECK_OFFSET(jpeg_dec_huff, bits, 0x0);
RS3D_CHECK_OFFSET(jpeg_dec_huff, huffsize, 0x4);
RS3D_CHECK_OFFSET(jpeg_dec_huff, huffcode, 0x8);
RS3D_CHECK_OFFSET(jpeg_dec_huff, num_values, 0xc);
RS3D_CHECK_OFFSET(jpeg_dec_huff, pad_0xe, 0xe);
RS3D_CHECK_OFFSET(jpeg_dec_huff, huffval, 0x10);
RS3D_CHECK_OFFSET(jpeg_dec_huff, maxcode, 0x14);
RS3D_CHECK_OFFSET(jpeg_dec_huff, valoffset, 0x5c);
RS3D_CHECK_OFFSET(jpeg_dec_huff, field_0xa0, 0xa0);
RS3D_CHECK_OFFSET(jpeg_dec_huff, lastk, 0xa4);

struct jpeg_dec_params {
    ushort tile_width;   /* 0x0 */
    ushort tile_height;   /* 0x2 */
    ushort flags;   /* 0x4 */
    uchar pad_0x6[2];   /* 0x6 */
    int format;   /* 0x8 */
    uint malloc_flags;   /* 0xc */
    short adjust[3];   /* 0x10 */
    uchar pad_0x16[2];   /* 0x16 */
    float cc_coef[4];   /* 0x18 */
    ushort ref_width;   /* 0x28 */
    ushort ref_height;   /* 0x2a */
    int field_0x2c;   /* 0x2c */
};
RS3D_CHECK_SIZE(jpeg_dec_params, 0x30);
RS3D_CHECK_OFFSET(jpeg_dec_params, tile_width, 0x0);
RS3D_CHECK_OFFSET(jpeg_dec_params, tile_height, 0x2);
RS3D_CHECK_OFFSET(jpeg_dec_params, flags, 0x4);
RS3D_CHECK_OFFSET(jpeg_dec_params, pad_0x6, 0x6);
RS3D_CHECK_OFFSET(jpeg_dec_params, format, 0x8);
RS3D_CHECK_OFFSET(jpeg_dec_params, malloc_flags, 0xc);
RS3D_CHECK_OFFSET(jpeg_dec_params, adjust, 0x10);
RS3D_CHECK_OFFSET(jpeg_dec_params, pad_0x16, 0x16);
RS3D_CHECK_OFFSET(jpeg_dec_params, cc_coef, 0x18);
RS3D_CHECK_OFFSET(jpeg_dec_params, ref_width, 0x28);
RS3D_CHECK_OFFSET(jpeg_dec_params, ref_height, 0x2a);
RS3D_CHECK_OFFSET(jpeg_dec_params, field_0x2c, 0x2c);

struct jpeg_decoder {
    jpeg_dec_params params;   /* 0x0 */
    uchar *data;   /* 0x30 */
    uchar *pos;   /* 0x34 */
    uchar *scan_start;   /* 0x38 */
    ushort width;   /* 0x3c */
    ushort height;   /* 0x3e */
    ushort src_tile_width;   /* 0x40 */
    ushort src_tile_height;   /* 0x42 */
    ushort bit_buf;   /* 0x44 */
    ushort bits_left;   /* 0x46 */
    uchar huff_mask;   /* 0x48 */
    uchar quant_mask;   /* 0x49 */
    uchar max_h_samp;   /* 0x4a */
    uchar max_v_samp;   /* 0x4b */
    uchar num_components;   /* 0x4c */
    uchar at_eoi;   /* 0x4d */
    uchar pad_0x4e[2];   /* 0x4e */
    uchar *range_limit;   /* 0x50 */
    uchar *ColorRangeLimitTab;   /* 0x54 */
    jpeg_dec_huff huff[4];   /* 0x58 */
    float quant[4][64];   /* 0x2f8 */
    jpeg_dec_comp Components[3];   /* 0x6f8 */
    short *blocks[16];   /* 0x77c */
    byte mcu_block_comp[16];   /* 0x7bc */
    ushort mcu_cols;   /* 0x7cc */
    ushort mcu_num_blocks;   /* 0x7ce */
    ushort mcu_rows;   /* 0x7d0 */
    ushort mcu_row;   /* 0x7d2 */
    ushort mcu_row_height;   /* 0x7d4 */
    uchar pad_0x7d6[2];   /* 0x7d6 */
    int *Cr_r_tab;   /* 0x7d8 */
    int *Cb_b_tab;   /* 0x7dc */
    int *Cr_g_tab;   /* 0x7e0 */
    int *Cb_g_tab;   /* 0x7e4 */
    ushort tile_x;   /* 0x7e8 */
    ushort tile_y;   /* 0x7ea */
    ushort plane_row;   /* 0x7ec */
    ushort rows_decoded;   /* 0x7ee */
};
RS3D_CHECK_SIZE(jpeg_decoder, 0x7f0);
RS3D_CHECK_OFFSET(jpeg_decoder, params, 0x0);
RS3D_CHECK_OFFSET(jpeg_decoder, data, 0x30);
RS3D_CHECK_OFFSET(jpeg_decoder, pos, 0x34);
RS3D_CHECK_OFFSET(jpeg_decoder, scan_start, 0x38);
RS3D_CHECK_OFFSET(jpeg_decoder, width, 0x3c);
RS3D_CHECK_OFFSET(jpeg_decoder, height, 0x3e);
RS3D_CHECK_OFFSET(jpeg_decoder, src_tile_width, 0x40);
RS3D_CHECK_OFFSET(jpeg_decoder, src_tile_height, 0x42);
RS3D_CHECK_OFFSET(jpeg_decoder, bit_buf, 0x44);
RS3D_CHECK_OFFSET(jpeg_decoder, bits_left, 0x46);
RS3D_CHECK_OFFSET(jpeg_decoder, huff_mask, 0x48);
RS3D_CHECK_OFFSET(jpeg_decoder, quant_mask, 0x49);
RS3D_CHECK_OFFSET(jpeg_decoder, max_h_samp, 0x4a);
RS3D_CHECK_OFFSET(jpeg_decoder, max_v_samp, 0x4b);
RS3D_CHECK_OFFSET(jpeg_decoder, num_components, 0x4c);
RS3D_CHECK_OFFSET(jpeg_decoder, at_eoi, 0x4d);
RS3D_CHECK_OFFSET(jpeg_decoder, pad_0x4e, 0x4e);
RS3D_CHECK_OFFSET(jpeg_decoder, range_limit, 0x50);
RS3D_CHECK_OFFSET(jpeg_decoder, ColorRangeLimitTab, 0x54);
RS3D_CHECK_OFFSET(jpeg_decoder, huff, 0x58);
RS3D_CHECK_OFFSET(jpeg_decoder, quant, 0x2f8);
RS3D_CHECK_OFFSET(jpeg_decoder, Components, 0x6f8);
RS3D_CHECK_OFFSET(jpeg_decoder, blocks, 0x77c);
RS3D_CHECK_OFFSET(jpeg_decoder, mcu_block_comp, 0x7bc);
RS3D_CHECK_OFFSET(jpeg_decoder, mcu_cols, 0x7cc);
RS3D_CHECK_OFFSET(jpeg_decoder, mcu_num_blocks, 0x7ce);
RS3D_CHECK_OFFSET(jpeg_decoder, mcu_rows, 0x7d0);
RS3D_CHECK_OFFSET(jpeg_decoder, mcu_row, 0x7d2);
RS3D_CHECK_OFFSET(jpeg_decoder, mcu_row_height, 0x7d4);
RS3D_CHECK_OFFSET(jpeg_decoder, pad_0x7d6, 0x7d6);
RS3D_CHECK_OFFSET(jpeg_decoder, Cr_r_tab, 0x7d8);
RS3D_CHECK_OFFSET(jpeg_decoder, Cb_b_tab, 0x7dc);
RS3D_CHECK_OFFSET(jpeg_decoder, Cr_g_tab, 0x7e0);
RS3D_CHECK_OFFSET(jpeg_decoder, Cb_g_tab, 0x7e4);
RS3D_CHECK_OFFSET(jpeg_decoder, tile_x, 0x7e8);
RS3D_CHECK_OFFSET(jpeg_decoder, tile_y, 0x7ea);
RS3D_CHECK_OFFSET(jpeg_decoder, plane_row, 0x7ec);
RS3D_CHECK_OFFSET(jpeg_decoder, rows_decoded, 0x7ee);

struct jpeg_decomp_master {
    _func_1_conflict1 *prepare_for_output_pass;   /* 0x0 */
    _func_2_conflict11 *finish_output_pass;   /* 0x4 */
    boolean is_dummy_pass;   /* 0x8 */
};
RS3D_CHECK_SIZE(jpeg_decomp_master, 0xc);
RS3D_CHECK_OFFSET(jpeg_decomp_master, prepare_for_output_pass, 0x0);
RS3D_CHECK_OFFSET(jpeg_decomp_master, finish_output_pass, 0x4);
RS3D_CHECK_OFFSET(jpeg_decomp_master, is_dummy_pass, 0x8);

struct jpeg_entropy_decoder {
    _func_1_conflict1 *start_pass;   /* 0x0 */
    _func_2_conflict15 *decode_mcu;   /* 0x4 */
    boolean insufficient_data;   /* 0x8 */
};
RS3D_CHECK_SIZE(jpeg_entropy_decoder, 0xc);
RS3D_CHECK_OFFSET(jpeg_entropy_decoder, start_pass, 0x0);
RS3D_CHECK_OFFSET(jpeg_entropy_decoder, decode_mcu, 0x4);
RS3D_CHECK_OFFSET(jpeg_entropy_decoder, insufficient_data, 0x8);

struct jpeg_error_mgr {
    _func_1 *error_exit;   /* 0x0 */
    _func_2 *emit_message;   /* 0x4 */
    _func_3 *output_message;   /* 0x8 */
    _func_4 *format_message;   /* 0xc */
    _func_5 *reset_error_mgr;   /* 0x10 */
    int msg_code;   /* 0x14 */
    _union_2_conflict4 msg_parm;   /* 0x18 */
    int trace_level;   /* 0x68 */
    long num_warnings;   /* 0x6c */
    char **jpeg_message_table;   /* 0x70 */
    int last_jpeg_message;   /* 0x74 */
    char **addon_message_table;   /* 0x78 */
    int first_addon_message;   /* 0x7c */
    int last_addon_message;   /* 0x80 */
};
RS3D_CHECK_SIZE(jpeg_error_mgr, 0x84);
RS3D_CHECK_OFFSET(jpeg_error_mgr, error_exit, 0x0);
RS3D_CHECK_OFFSET(jpeg_error_mgr, emit_message, 0x4);
RS3D_CHECK_OFFSET(jpeg_error_mgr, output_message, 0x8);
RS3D_CHECK_OFFSET(jpeg_error_mgr, format_message, 0xc);
RS3D_CHECK_OFFSET(jpeg_error_mgr, reset_error_mgr, 0x10);
RS3D_CHECK_OFFSET(jpeg_error_mgr, msg_code, 0x14);
RS3D_CHECK_OFFSET(jpeg_error_mgr, msg_parm, 0x18);
RS3D_CHECK_OFFSET(jpeg_error_mgr, trace_level, 0x68);
RS3D_CHECK_OFFSET(jpeg_error_mgr, num_warnings, 0x6c);
RS3D_CHECK_OFFSET(jpeg_error_mgr, jpeg_message_table, 0x70);
RS3D_CHECK_OFFSET(jpeg_error_mgr, last_jpeg_message, 0x74);
RS3D_CHECK_OFFSET(jpeg_error_mgr, addon_message_table, 0x78);
RS3D_CHECK_OFFSET(jpeg_error_mgr, first_addon_message, 0x7c);
RS3D_CHECK_OFFSET(jpeg_error_mgr, last_addon_message, 0x80);

struct jpeg_input_controller {
    _func_1_conflict5 *consume_input;   /* 0x0 */
    _func_2_conflict11 *reset_input_controller;   /* 0x4 */
    _func_3_conflict3 *start_input_pass;   /* 0x8 */
    _func_4_conflict3 *finish_input_pass;   /* 0xc */
    boolean has_multiple_scans;   /* 0x10 */
    boolean eoi_reached;   /* 0x14 */
};
RS3D_CHECK_SIZE(jpeg_input_controller, 0x18);
RS3D_CHECK_OFFSET(jpeg_input_controller, consume_input, 0x0);
RS3D_CHECK_OFFSET(jpeg_input_controller, reset_input_controller, 0x4);
RS3D_CHECK_OFFSET(jpeg_input_controller, start_input_pass, 0x8);
RS3D_CHECK_OFFSET(jpeg_input_controller, finish_input_pass, 0xc);
RS3D_CHECK_OFFSET(jpeg_input_controller, has_multiple_scans, 0x10);
RS3D_CHECK_OFFSET(jpeg_input_controller, eoi_reached, 0x14);

struct jpeg_inverse_dct {
    _func_1_conflict1 *start_pass;   /* 0x0 */
    inverse_DCT_method_ptr inverse_DCT[10];   /* 0x4 */
};
RS3D_CHECK_SIZE(jpeg_inverse_dct, 0x2c);
RS3D_CHECK_OFFSET(jpeg_inverse_dct, start_pass, 0x0);
RS3D_CHECK_OFFSET(jpeg_inverse_dct, inverse_DCT, 0x4);

typedef boolean __cdecl jpeg_marker_parser_method_func(j_decompress_ptr cinfo);   /* the database's `jpeg_marker_parser_method` */

typedef jpeg_marker_parser_method_func *jpeg_marker_parser_method;

struct jpeg_marker_reader {
    _func_1_conflict1 *reset_marker_reader;   /* 0x0 */
    _func_2_conflict13 *read_markers;   /* 0x4 */
    jpeg_marker_parser_method read_restart_marker;   /* 0x8 */
    boolean saw_SOI;   /* 0xc */
    boolean saw_SOF;   /* 0x10 */
    int next_restart_num;   /* 0x14 */
    uint discarded_bytes;   /* 0x18 */
};
RS3D_CHECK_SIZE(jpeg_marker_reader, 0x1c);
RS3D_CHECK_OFFSET(jpeg_marker_reader, reset_marker_reader, 0x0);
RS3D_CHECK_OFFSET(jpeg_marker_reader, read_markers, 0x4);
RS3D_CHECK_OFFSET(jpeg_marker_reader, read_restart_marker, 0x8);
RS3D_CHECK_OFFSET(jpeg_marker_reader, saw_SOI, 0xc);
RS3D_CHECK_OFFSET(jpeg_marker_reader, saw_SOF, 0x10);
RS3D_CHECK_OFFSET(jpeg_marker_reader, next_restart_num, 0x14);
RS3D_CHECK_OFFSET(jpeg_marker_reader, discarded_bytes, 0x18);

struct jpeg_marker_struct {
    jpeg_saved_marker_ptr next;   /* 0x0 */
    UINT8 marker;   /* 0x4 */
    unsigned char _gap_0x5[3];
    uint original_length;   /* 0x8 */
    uint data_length;   /* 0xc */
    JOCTET *data;   /* 0x10 */
};
RS3D_CHECK_SIZE(jpeg_marker_struct, 0x14);
RS3D_CHECK_OFFSET(jpeg_marker_struct, next, 0x0);
RS3D_CHECK_OFFSET(jpeg_marker_struct, marker, 0x4);
RS3D_CHECK_OFFSET(jpeg_marker_struct, original_length, 0x8);
RS3D_CHECK_OFFSET(jpeg_marker_struct, data_length, 0xc);
RS3D_CHECK_OFFSET(jpeg_marker_struct, data, 0x10);

struct jpeg_memory_mgr {
    _func_1_conflict2 *alloc_small;   /* 0x0 */
    _func_2_conflict2 *alloc_large;   /* 0x4 */
    _func_3_conflict2 *alloc_sarray;   /* 0x8 */
    _func_4_conflict1 *alloc_barray;   /* 0xc */
    _func_5_conflict1 *request_virt_sarray;   /* 0x10 */
    _func_6 *request_virt_barray;   /* 0x14 */
    _func_7 *realize_virt_arrays;   /* 0x18 */
    _func_8 *access_virt_sarray;   /* 0x1c */
    _func_9 *access_virt_barray;   /* 0x20 */
    _func_10 *free_pool;   /* 0x24 */
    _func_11 *self_destruct;   /* 0x28 */
    long max_memory_to_use;   /* 0x2c */
    long max_alloc_chunk;   /* 0x30 */
};
RS3D_CHECK_SIZE(jpeg_memory_mgr, 0x34);
RS3D_CHECK_OFFSET(jpeg_memory_mgr, alloc_small, 0x0);
RS3D_CHECK_OFFSET(jpeg_memory_mgr, alloc_large, 0x4);
RS3D_CHECK_OFFSET(jpeg_memory_mgr, alloc_sarray, 0x8);
RS3D_CHECK_OFFSET(jpeg_memory_mgr, alloc_barray, 0xc);
RS3D_CHECK_OFFSET(jpeg_memory_mgr, request_virt_sarray, 0x10);
RS3D_CHECK_OFFSET(jpeg_memory_mgr, request_virt_barray, 0x14);
RS3D_CHECK_OFFSET(jpeg_memory_mgr, realize_virt_arrays, 0x18);
RS3D_CHECK_OFFSET(jpeg_memory_mgr, access_virt_sarray, 0x1c);
RS3D_CHECK_OFFSET(jpeg_memory_mgr, access_virt_barray, 0x20);
RS3D_CHECK_OFFSET(jpeg_memory_mgr, free_pool, 0x24);
RS3D_CHECK_OFFSET(jpeg_memory_mgr, self_destruct, 0x28);
RS3D_CHECK_OFFSET(jpeg_memory_mgr, max_memory_to_use, 0x2c);
RS3D_CHECK_OFFSET(jpeg_memory_mgr, max_alloc_chunk, 0x30);

struct jpeg_progress_mgr {
    _func_1 *progress_monitor;   /* 0x0 */
    long pass_counter;   /* 0x4 */
    long pass_limit;   /* 0x8 */
    int completed_passes;   /* 0xc */
    int total_passes;   /* 0x10 */
};
RS3D_CHECK_SIZE(jpeg_progress_mgr, 0x14);
RS3D_CHECK_OFFSET(jpeg_progress_mgr, progress_monitor, 0x0);
RS3D_CHECK_OFFSET(jpeg_progress_mgr, pass_counter, 0x4);
RS3D_CHECK_OFFSET(jpeg_progress_mgr, pass_limit, 0x8);
RS3D_CHECK_OFFSET(jpeg_progress_mgr, completed_passes, 0xc);
RS3D_CHECK_OFFSET(jpeg_progress_mgr, total_passes, 0x10);

struct jpeg_source_mgr {
    JOCTET *next_input_byte;   /* 0x0 */
    size_t bytes_in_buffer;   /* 0x4 */
    _func_1_conflict1 *init_source;   /* 0x8 */
    _func_2_conflict1 *fill_input_buffer;   /* 0xc */
    _func_3_conflict1 *skip_input_data;   /* 0x10 */
    _func_4_conflict *resync_to_restart;   /* 0x14 */
    _func_5_conflict *term_source;   /* 0x18 */
};
RS3D_CHECK_SIZE(jpeg_source_mgr, 0x1c);
RS3D_CHECK_OFFSET(jpeg_source_mgr, next_input_byte, 0x0);
RS3D_CHECK_OFFSET(jpeg_source_mgr, bytes_in_buffer, 0x4);
RS3D_CHECK_OFFSET(jpeg_source_mgr, init_source, 0x8);
RS3D_CHECK_OFFSET(jpeg_source_mgr, fill_input_buffer, 0xc);
RS3D_CHECK_OFFSET(jpeg_source_mgr, skip_input_data, 0x10);
RS3D_CHECK_OFFSET(jpeg_source_mgr, resync_to_restart, 0x14);
RS3D_CHECK_OFFSET(jpeg_source_mgr, term_source, 0x18);

struct jpeg_upsampler {
    _func_1_conflict1 *start_pass;   /* 0x0 */
    _func_2_conflict14 *upsample;   /* 0x4 */
    boolean need_context_rows;   /* 0x8 */
};
RS3D_CHECK_SIZE(jpeg_upsampler, 0xc);
RS3D_CHECK_OFFSET(jpeg_upsampler, start_pass, 0x0);
RS3D_CHECK_OFFSET(jpeg_upsampler, upsample, 0x4);
RS3D_CHECK_OFFSET(jpeg_upsampler, need_context_rows, 0x8);

struct jvirt_barray_control {
    JBLOCKARRAY mem_buffer;   /* 0x0 */
    JDIMENSION rows_in_array;   /* 0x4 */
    JDIMENSION blocksperrow;   /* 0x8 */
    JDIMENSION maxaccess;   /* 0xc */
    JDIMENSION rows_in_mem;   /* 0x10 */
    JDIMENSION rowsperchunk;   /* 0x14 */
    JDIMENSION cur_start_row;   /* 0x18 */
    JDIMENSION first_undef_row;   /* 0x1c */
    boolean pre_zero;   /* 0x20 */
    boolean dirty;   /* 0x24 */
    boolean b_s_open;   /* 0x28 */
    jvirt_barray_ptr next;   /* 0x2c */
    backing_store_info b_s_info;   /* 0x30 */
};
RS3D_CHECK_SIZE(jvirt_barray_control, 0x80);
RS3D_CHECK_OFFSET(jvirt_barray_control, mem_buffer, 0x0);
RS3D_CHECK_OFFSET(jvirt_barray_control, rows_in_array, 0x4);
RS3D_CHECK_OFFSET(jvirt_barray_control, blocksperrow, 0x8);
RS3D_CHECK_OFFSET(jvirt_barray_control, maxaccess, 0xc);
RS3D_CHECK_OFFSET(jvirt_barray_control, rows_in_mem, 0x10);
RS3D_CHECK_OFFSET(jvirt_barray_control, rowsperchunk, 0x14);
RS3D_CHECK_OFFSET(jvirt_barray_control, cur_start_row, 0x18);
RS3D_CHECK_OFFSET(jvirt_barray_control, first_undef_row, 0x1c);
RS3D_CHECK_OFFSET(jvirt_barray_control, pre_zero, 0x20);
RS3D_CHECK_OFFSET(jvirt_barray_control, dirty, 0x24);
RS3D_CHECK_OFFSET(jvirt_barray_control, b_s_open, 0x28);
RS3D_CHECK_OFFSET(jvirt_barray_control, next, 0x2c);
RS3D_CHECK_OFFSET(jvirt_barray_control, b_s_info, 0x30);

struct jvirt_sarray_control {
    JSAMPARRAY mem_buffer;   /* 0x0 */
    JDIMENSION rows_in_array;   /* 0x4 */
    JDIMENSION samplesperrow;   /* 0x8 */
    JDIMENSION maxaccess;   /* 0xc */
    JDIMENSION rows_in_mem;   /* 0x10 */
    JDIMENSION rowsperchunk;   /* 0x14 */
    JDIMENSION cur_start_row;   /* 0x18 */
    JDIMENSION first_undef_row;   /* 0x1c */
    boolean pre_zero;   /* 0x20 */
    boolean dirty;   /* 0x24 */
    boolean b_s_open;   /* 0x28 */
    jvirt_sarray_ptr next;   /* 0x2c */
    backing_store_info b_s_info;   /* 0x30 */
};
RS3D_CHECK_SIZE(jvirt_sarray_control, 0x80);
RS3D_CHECK_OFFSET(jvirt_sarray_control, mem_buffer, 0x0);
RS3D_CHECK_OFFSET(jvirt_sarray_control, rows_in_array, 0x4);
RS3D_CHECK_OFFSET(jvirt_sarray_control, samplesperrow, 0x8);
RS3D_CHECK_OFFSET(jvirt_sarray_control, maxaccess, 0xc);
RS3D_CHECK_OFFSET(jvirt_sarray_control, rows_in_mem, 0x10);
RS3D_CHECK_OFFSET(jvirt_sarray_control, rowsperchunk, 0x14);
RS3D_CHECK_OFFSET(jvirt_sarray_control, cur_start_row, 0x18);
RS3D_CHECK_OFFSET(jvirt_sarray_control, first_undef_row, 0x1c);
RS3D_CHECK_OFFSET(jvirt_sarray_control, pre_zero, 0x20);
RS3D_CHECK_OFFSET(jvirt_sarray_control, dirty, 0x24);
RS3D_CHECK_OFFSET(jvirt_sarray_control, b_s_open, 0x28);
RS3D_CHECK_OFFSET(jvirt_sarray_control, next, 0x2c);
RS3D_CHECK_OFFSET(jvirt_sarray_control, b_s_info, 0x30);

typedef void __cdecl keyboard_services_Flush_fn(void);

typedef int __cdecl keyboard_services_Query_fn(int key);

typedef int __cdecl keyboard_services_Read_fn(int remove);

struct keyboard_services {
    keyboard_services_Read_fn *Read;   /* 0x0 */
    keyboard_services_Query_fn *Query;   /* 0x4 */
    keyboard_services_Flush_fn *Flush;   /* 0x8 */
};
RS3D_CHECK_SIZE(keyboard_services, 0xc);
RS3D_CHECK_OFFSET(keyboard_services, Read, 0x0);
RS3D_CHECK_OFFSET(keyboard_services, Query, 0x4);
RS3D_CHECK_OFFSET(keyboard_services, Flush, 0x8);

typedef int keyfn;   /* enum, 4 bytes */
enum {
    KEYFN_PAUSE = 0,
    KEYFN_CAMERA_CYCLE = 1,
    KEYFN_CAMERA_DROP = 2,
    KEYFN_CAMERA_ROTATE = 3,
    KEYFN_CAMERA_0 = 4,
    KEYFN_CAMERA_1 = 5,
    KEYFN_CAMERA_2 = 6,
    KEYFN_UP = 7,
    KEYFN_DOWN = 8,
    KEYFN_BRAKES = 9,
    KEYFN_LEFT_BRAKE = 10,
    KEYFN_RIGHT_BRAKE = 11,
    KEYFN_THRUST = 12,
    KEYFN_FIRE_MAIN = 13,
    KEYFN_FIRE_SECONDARY = 14,
    KEYFN_FIRE_MODE = 15,
    KEYFN_ROLL = 16,
    KEYFN_SPECIAL = 17,
    KEYFN_YAW_LEFT = 18,
    KEYFN_YAW_RIGHT = 19,
    KEYFN_PITCH_UP = 20,
    KEYFN_PITCH_DOWN = 21,
    KEYFN_PAN_CAM_LEFT = 22,
    KEYFN_PAN_CAM_RIGHT = 23,
    KEYFN_PAN_CAM_UP = 24,
    KEYFN_PAN_CAM_DOWN = 25,
    KEYFN_PRESET_PITCAM_LEFT = 26,
    KEYFN_PRESET_PITCAM_RIGHT = 27,
    KEYFN_PRESET_PITCAM_FRONT = 28,
    KEYFN_PRESET_PITCAM_BACK = 29,
    KEYFN_30 = 30,
    KEYFN_31 = 31,
    KEYFN_32 = 32,
    KEYFN_33 = 33,
    KEYFN_MAX = 34
};

struct l3d_modify {
    int ModCount;   /* 0x0 */
    int ModAmount;   /* 0x4 */
    int SetFlag;   /* 0x8 */
    int SetFlag_to;   /* 0xc */
};
RS3D_CHECK_SIZE(l3d_modify, 0x10);
RS3D_CHECK_OFFSET(l3d_modify, ModCount, 0x0);
RS3D_CHECK_OFFSET(l3d_modify, ModAmount, 0x4);
RS3D_CHECK_OFFSET(l3d_modify, SetFlag, 0x8);
RS3D_CHECK_OFFSET(l3d_modify, SetFlag_to, 0xc);

struct l3d_acraft {
    ushort BaseType;   /* 0x0 */
    uchar Cat;   /* 0x2 */
    unsigned char _gap_0x3[1];
    ushort Index;   /* 0x4 */
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[4];
    char *Name;   /* 0xc */
    hal_vec3 position;   /* 0x10 */
    hal_vec3 rotation;   /* 0x1c */
    hal_vec3 scaling;   /* 0x28 */
    ushort Spheres[12];   /* 0x34 */
    uint Flags;   /* 0x4c */
    unsigned char _gap_0x50[4];
    int MaxHealth;   /* 0x54 */
    unsigned char _gap_0x58[4];
    char *ModelName;   /* 0x5c */
    int ValidateFlag;   /* 0x60 */
    int ValidateCounter;   /* 0x64 */
    int ValidateCount;   /* 0x68 */
    int Health[1];   /* 0x6c */
    l3d_modify DestroyEvent;   /* 0x70 */
    int DestroyEvent_ModCount2;   /* 0x80 */
    int DestroyEvent_ModAmount2;   /* 0x84 */
    int OnMapGrid;   /* 0x88 */
    int SplineNameOffset;   /* 0x8c */
    float SplineSpeed;   /* 0x90 */
    float SplineOffset;   /* 0x94 */
    float SplineOffsetAngle;   /* 0x98 */
    float SplineStartTime;   /* 0x9c */
    float SplineHeight;   /* 0xa0 */
    float BobHeight;   /* 0xa4 */
    int Side;   /* 0xa8 */
    int Class5Target;   /* 0xac */
    int TargetClass;   /* 0xb0 */
    int TargetClass2;   /* 0xb4 */
    float ViewAngle[1];   /* 0xb8 */
    float ViewRange[1];   /* 0xbc */
    float TrackingSpeed[1];   /* 0xc0 */
    float FireAngle[1];   /* 0xc4 */
    float FireRange[1];   /* 0xc8 */
    float BurstTime;   /* 0xcc */
    float PauseTime;   /* 0xd0 */
    float Shots;   /* 0xd4 */
    float Jitter;   /* 0xd8 */
    float MaxTurn[1];   /* 0xdc */
};
RS3D_CHECK_SIZE(l3d_acraft, 0xe0);
RS3D_CHECK_OFFSET(l3d_acraft, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_acraft, Cat, 0x2);
RS3D_CHECK_OFFSET(l3d_acraft, Index, 0x4);
RS3D_CHECK_OFFSET(l3d_acraft, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_acraft, Name, 0xc);
RS3D_CHECK_OFFSET(l3d_acraft, position, 0x10);
RS3D_CHECK_OFFSET(l3d_acraft, rotation, 0x1c);
RS3D_CHECK_OFFSET(l3d_acraft, scaling, 0x28);
RS3D_CHECK_OFFSET(l3d_acraft, Spheres, 0x34);
RS3D_CHECK_OFFSET(l3d_acraft, Flags, 0x4c);
RS3D_CHECK_OFFSET(l3d_acraft, MaxHealth, 0x54);
RS3D_CHECK_OFFSET(l3d_acraft, ModelName, 0x5c);
RS3D_CHECK_OFFSET(l3d_acraft, ValidateFlag, 0x60);
RS3D_CHECK_OFFSET(l3d_acraft, ValidateCounter, 0x64);
RS3D_CHECK_OFFSET(l3d_acraft, ValidateCount, 0x68);
RS3D_CHECK_OFFSET(l3d_acraft, Health, 0x6c);
RS3D_CHECK_OFFSET(l3d_acraft, DestroyEvent, 0x70);
RS3D_CHECK_OFFSET(l3d_acraft, DestroyEvent_ModCount2, 0x80);
RS3D_CHECK_OFFSET(l3d_acraft, DestroyEvent_ModAmount2, 0x84);
RS3D_CHECK_OFFSET(l3d_acraft, OnMapGrid, 0x88);
RS3D_CHECK_OFFSET(l3d_acraft, SplineNameOffset, 0x8c);
RS3D_CHECK_OFFSET(l3d_acraft, SplineSpeed, 0x90);
RS3D_CHECK_OFFSET(l3d_acraft, SplineOffset, 0x94);
RS3D_CHECK_OFFSET(l3d_acraft, SplineOffsetAngle, 0x98);
RS3D_CHECK_OFFSET(l3d_acraft, SplineStartTime, 0x9c);
RS3D_CHECK_OFFSET(l3d_acraft, SplineHeight, 0xa0);
RS3D_CHECK_OFFSET(l3d_acraft, BobHeight, 0xa4);
RS3D_CHECK_OFFSET(l3d_acraft, Side, 0xa8);
RS3D_CHECK_OFFSET(l3d_acraft, Class5Target, 0xac);
RS3D_CHECK_OFFSET(l3d_acraft, TargetClass, 0xb0);
RS3D_CHECK_OFFSET(l3d_acraft, TargetClass2, 0xb4);
RS3D_CHECK_OFFSET(l3d_acraft, ViewAngle, 0xb8);
RS3D_CHECK_OFFSET(l3d_acraft, ViewRange, 0xbc);
RS3D_CHECK_OFFSET(l3d_acraft, TrackingSpeed, 0xc0);
RS3D_CHECK_OFFSET(l3d_acraft, FireAngle, 0xc4);
RS3D_CHECK_OFFSET(l3d_acraft, FireRange, 0xc8);
RS3D_CHECK_OFFSET(l3d_acraft, BurstTime, 0xcc);
RS3D_CHECK_OFFSET(l3d_acraft, PauseTime, 0xd0);
RS3D_CHECK_OFFSET(l3d_acraft, Shots, 0xd4);
RS3D_CHECK_OFFSET(l3d_acraft, Jitter, 0xd8);
RS3D_CHECK_OFFSET(l3d_acraft, MaxTurn, 0xdc);

struct l3d_atat {
    ushort BaseType;   /* 0x0 */
    uchar Cat;   /* 0x2 */
    unsigned char _gap_0x3[3];
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[4];
    char *Name;   /* 0xc */
    hal_vec3 position;   /* 0x10 */
    hal_vec3 rotation;   /* 0x1c */
    hal_vec3 scaling;   /* 0x28 */
    ushort Spheres[12];   /* 0x34 */
    uint Flags;   /* 0x4c */
    unsigned char _gap_0x50[4];
    int MaxHealth;   /* 0x54 */
    unsigned char _gap_0x58[4];
    char *ModelName;   /* 0x5c */
    int ValidateFlag;   /* 0x60 */
    int ValidateCounter;   /* 0x64 */
    int ValidateCount;   /* 0x68 */
    int Health[1];   /* 0x6c */
    l3d_modify DestroyEvent;   /* 0x70 */
    int DestroyEvent_ModCount2;   /* 0x80 */
    int DestroyEvent_ModAmount2;   /* 0x84 */
    int OnMapGrid;   /* 0x88 */
    int SplineNameOffset;   /* 0x8c */
    float SplineSpeed;   /* 0x90 */
    float SplineOffset;   /* 0x94 */
    float SplineOffsetAngle;   /* 0x98 */
    float SplineStartTime;   /* 0x9c */
    int Side;   /* 0xa0 */
    int Class5Target;   /* 0xa4 */
    int TargetClass;   /* 0xa8 */
    int TargetClass2;   /* 0xac */
    float ViewAngle[1];   /* 0xb0 */
    float ViewRange[1];   /* 0xb4 */
    float TrackingSpeed[1];   /* 0xb8 */
    float FireAngle[1];   /* 0xbc */
    float FireRange[1];   /* 0xc0 */
    float BurstTime;   /* 0xc4 */
    float PauseTime;   /* 0xc8 */
    float Shots;   /* 0xcc */
    float Jitter;   /* 0xd0 */
    unsigned char _gap_0xd4[4];
    float WeaponPower;   /* 0xd8 */
    float FallDamage;   /* 0xdc */
    unsigned char _gap_0xe0[8];
};
RS3D_CHECK_SIZE(l3d_atat, 0xe8);
RS3D_CHECK_OFFSET(l3d_atat, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_atat, Cat, 0x2);
RS3D_CHECK_OFFSET(l3d_atat, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_atat, Name, 0xc);
RS3D_CHECK_OFFSET(l3d_atat, position, 0x10);
RS3D_CHECK_OFFSET(l3d_atat, rotation, 0x1c);
RS3D_CHECK_OFFSET(l3d_atat, scaling, 0x28);
RS3D_CHECK_OFFSET(l3d_atat, Spheres, 0x34);
RS3D_CHECK_OFFSET(l3d_atat, Flags, 0x4c);
RS3D_CHECK_OFFSET(l3d_atat, MaxHealth, 0x54);
RS3D_CHECK_OFFSET(l3d_atat, ModelName, 0x5c);
RS3D_CHECK_OFFSET(l3d_atat, ValidateFlag, 0x60);
RS3D_CHECK_OFFSET(l3d_atat, ValidateCounter, 0x64);
RS3D_CHECK_OFFSET(l3d_atat, ValidateCount, 0x68);
RS3D_CHECK_OFFSET(l3d_atat, Health, 0x6c);
RS3D_CHECK_OFFSET(l3d_atat, DestroyEvent, 0x70);
RS3D_CHECK_OFFSET(l3d_atat, DestroyEvent_ModCount2, 0x80);
RS3D_CHECK_OFFSET(l3d_atat, DestroyEvent_ModAmount2, 0x84);
RS3D_CHECK_OFFSET(l3d_atat, OnMapGrid, 0x88);
RS3D_CHECK_OFFSET(l3d_atat, SplineNameOffset, 0x8c);
RS3D_CHECK_OFFSET(l3d_atat, SplineSpeed, 0x90);
RS3D_CHECK_OFFSET(l3d_atat, SplineOffset, 0x94);
RS3D_CHECK_OFFSET(l3d_atat, SplineOffsetAngle, 0x98);
RS3D_CHECK_OFFSET(l3d_atat, SplineStartTime, 0x9c);
RS3D_CHECK_OFFSET(l3d_atat, Side, 0xa0);
RS3D_CHECK_OFFSET(l3d_atat, Class5Target, 0xa4);
RS3D_CHECK_OFFSET(l3d_atat, TargetClass, 0xa8);
RS3D_CHECK_OFFSET(l3d_atat, TargetClass2, 0xac);
RS3D_CHECK_OFFSET(l3d_atat, ViewAngle, 0xb0);
RS3D_CHECK_OFFSET(l3d_atat, ViewRange, 0xb4);
RS3D_CHECK_OFFSET(l3d_atat, TrackingSpeed, 0xb8);
RS3D_CHECK_OFFSET(l3d_atat, FireAngle, 0xbc);
RS3D_CHECK_OFFSET(l3d_atat, FireRange, 0xc0);
RS3D_CHECK_OFFSET(l3d_atat, BurstTime, 0xc4);
RS3D_CHECK_OFFSET(l3d_atat, PauseTime, 0xc8);
RS3D_CHECK_OFFSET(l3d_atat, Shots, 0xcc);
RS3D_CHECK_OFFSET(l3d_atat, Jitter, 0xd0);
RS3D_CHECK_OFFSET(l3d_atat, WeaponPower, 0xd8);
RS3D_CHECK_OFFSET(l3d_atat, FallDamage, 0xdc);

struct l3d_atpt {
    ushort BaseType;   /* 0x0 */
    uchar Cat;   /* 0x2 */
    unsigned char _gap_0x3[3];
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[4];
    char *Name;   /* 0xc */
    hal_vec3 position;   /* 0x10 */
    hal_vec3 rotation;   /* 0x1c */
    hal_vec3 scaling;   /* 0x28 */
    ushort Spheres[12];   /* 0x34 */
    uint Flags;   /* 0x4c */
    unsigned char _gap_0x50[4];
    int MaxHealth;   /* 0x54 */
    unsigned char _gap_0x58[4];
    char *ModelName;   /* 0x5c */
    int ValidateFlag;   /* 0x60 */
    int ValidateCounter;   /* 0x64 */
    int ValidateCount;   /* 0x68 */
    int Health[1];   /* 0x6c */
    l3d_modify DestroyEvent;   /* 0x70 */
    int DestroyEvent_ModCount2;   /* 0x80 */
    int DestroyEvent_ModAmount2;   /* 0x84 */
    int OnMapGrid;   /* 0x88 */
    int SplineNameOffset;   /* 0x8c */
    float SplineSpeed;   /* 0x90 */
    float SplineOffset;   /* 0x94 */
    float SplineOffsetAngle;   /* 0x98 */
    float SplineStartTime;   /* 0x9c */
    int Side;   /* 0xa0 */
    int field_0xa4;   /* 0xa4 */
    int Class5Target;   /* 0xa8 */
    int TargetClass;   /* 0xac */
    int TargetClass2;   /* 0xb0 */
    float ViewAngle[1];   /* 0xb4 */
    float ViewRange[1];   /* 0xb8 */
    float TrackingSpeed[1];   /* 0xbc */
    float FireAngle[1];   /* 0xc0 */
    float FireRange[1];   /* 0xc4 */
    float BurstTime;   /* 0xc8 */
    float PauseTime;   /* 0xcc */
    float Shots;   /* 0xd0 */
    float Jitter;   /* 0xd4 */
    float TurnRate[1];   /* 0xd8 */
};
RS3D_CHECK_SIZE(l3d_atpt, 0xdc);
RS3D_CHECK_OFFSET(l3d_atpt, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_atpt, Cat, 0x2);
RS3D_CHECK_OFFSET(l3d_atpt, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_atpt, Name, 0xc);
RS3D_CHECK_OFFSET(l3d_atpt, position, 0x10);
RS3D_CHECK_OFFSET(l3d_atpt, rotation, 0x1c);
RS3D_CHECK_OFFSET(l3d_atpt, scaling, 0x28);
RS3D_CHECK_OFFSET(l3d_atpt, Spheres, 0x34);
RS3D_CHECK_OFFSET(l3d_atpt, Flags, 0x4c);
RS3D_CHECK_OFFSET(l3d_atpt, MaxHealth, 0x54);
RS3D_CHECK_OFFSET(l3d_atpt, ModelName, 0x5c);
RS3D_CHECK_OFFSET(l3d_atpt, ValidateFlag, 0x60);
RS3D_CHECK_OFFSET(l3d_atpt, ValidateCounter, 0x64);
RS3D_CHECK_OFFSET(l3d_atpt, ValidateCount, 0x68);
RS3D_CHECK_OFFSET(l3d_atpt, Health, 0x6c);
RS3D_CHECK_OFFSET(l3d_atpt, DestroyEvent, 0x70);
RS3D_CHECK_OFFSET(l3d_atpt, DestroyEvent_ModCount2, 0x80);
RS3D_CHECK_OFFSET(l3d_atpt, DestroyEvent_ModAmount2, 0x84);
RS3D_CHECK_OFFSET(l3d_atpt, OnMapGrid, 0x88);
RS3D_CHECK_OFFSET(l3d_atpt, SplineNameOffset, 0x8c);
RS3D_CHECK_OFFSET(l3d_atpt, SplineSpeed, 0x90);
RS3D_CHECK_OFFSET(l3d_atpt, SplineOffset, 0x94);
RS3D_CHECK_OFFSET(l3d_atpt, SplineOffsetAngle, 0x98);
RS3D_CHECK_OFFSET(l3d_atpt, SplineStartTime, 0x9c);
RS3D_CHECK_OFFSET(l3d_atpt, Side, 0xa0);
RS3D_CHECK_OFFSET(l3d_atpt, field_0xa4, 0xa4);
RS3D_CHECK_OFFSET(l3d_atpt, Class5Target, 0xa8);
RS3D_CHECK_OFFSET(l3d_atpt, TargetClass, 0xac);
RS3D_CHECK_OFFSET(l3d_atpt, TargetClass2, 0xb0);
RS3D_CHECK_OFFSET(l3d_atpt, ViewAngle, 0xb4);
RS3D_CHECK_OFFSET(l3d_atpt, ViewRange, 0xb8);
RS3D_CHECK_OFFSET(l3d_atpt, TrackingSpeed, 0xbc);
RS3D_CHECK_OFFSET(l3d_atpt, FireAngle, 0xc0);
RS3D_CHECK_OFFSET(l3d_atpt, FireRange, 0xc4);
RS3D_CHECK_OFFSET(l3d_atpt, BurstTime, 0xc8);
RS3D_CHECK_OFFSET(l3d_atpt, PauseTime, 0xcc);
RS3D_CHECK_OFFSET(l3d_atpt, Shots, 0xd0);
RS3D_CHECK_OFFSET(l3d_atpt, Jitter, 0xd4);
RS3D_CHECK_OFFSET(l3d_atpt, TurnRate, 0xd8);

struct l3d_atst {
    ushort BaseType;   /* 0x0 */
    uchar Cat;   /* 0x2 */
    unsigned char _gap_0x3[3];
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[4];
    char *Name;   /* 0xc */
    hal_vec3 position;   /* 0x10 */
    hal_vec3 rotation;   /* 0x1c */
    hal_vec3 scaling;   /* 0x28 */
    ushort Spheres[12];   /* 0x34 */
    uint Flags;   /* 0x4c */
    unsigned char _gap_0x50[4];
    int MaxHealth;   /* 0x54 */
    unsigned char _gap_0x58[4];
    char *ModelName;   /* 0x5c */
    int ValidateFlag;   /* 0x60 */
    int ValidateCounter;   /* 0x64 */
    int ValidateCount;   /* 0x68 */
    int Health[1];   /* 0x6c */
    l3d_modify DestroyEvent;   /* 0x70 */
    int DestroyEvent_ModCount2;   /* 0x80 */
    int DestroyEvent_ModAmount2;   /* 0x84 */
    int OnMapGrid;   /* 0x88 */
    int SplineNameOffset;   /* 0x8c */
    float SplineSpeed;   /* 0x90 */
    float SplineOffset;   /* 0x94 */
    float SplineOffsetAngle;   /* 0x98 */
    float SplineStartTime;   /* 0x9c */
    int Side;   /* 0xa0 */
    int Class5Target;   /* 0xa4 */
    int RemoveOnDeath;   /* 0xa8 */
    int TargetClass;   /* 0xac */
    int TargetClass2;   /* 0xb0 */
    float ViewAngle[1];   /* 0xb4 */
    float ViewRange[1];   /* 0xb8 */
    float TrackingSpeed[1];   /* 0xbc */
    float FireAngle[1];   /* 0xc0 */
    float FireRange[1];   /* 0xc4 */
    float BurstTime;   /* 0xc8 */
    float PauseTime;   /* 0xcc */
    float Shots;   /* 0xd0 */
    float Jitter;   /* 0xd4 */
    float MaxTurn[1];   /* 0xd8 */
    unsigned char _gap_0xdc[4];
};
RS3D_CHECK_SIZE(l3d_atst, 0xe0);
RS3D_CHECK_OFFSET(l3d_atst, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_atst, Cat, 0x2);
RS3D_CHECK_OFFSET(l3d_atst, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_atst, Name, 0xc);
RS3D_CHECK_OFFSET(l3d_atst, position, 0x10);
RS3D_CHECK_OFFSET(l3d_atst, rotation, 0x1c);
RS3D_CHECK_OFFSET(l3d_atst, scaling, 0x28);
RS3D_CHECK_OFFSET(l3d_atst, Spheres, 0x34);
RS3D_CHECK_OFFSET(l3d_atst, Flags, 0x4c);
RS3D_CHECK_OFFSET(l3d_atst, MaxHealth, 0x54);
RS3D_CHECK_OFFSET(l3d_atst, ModelName, 0x5c);
RS3D_CHECK_OFFSET(l3d_atst, ValidateFlag, 0x60);
RS3D_CHECK_OFFSET(l3d_atst, ValidateCounter, 0x64);
RS3D_CHECK_OFFSET(l3d_atst, ValidateCount, 0x68);
RS3D_CHECK_OFFSET(l3d_atst, Health, 0x6c);
RS3D_CHECK_OFFSET(l3d_atst, DestroyEvent, 0x70);
RS3D_CHECK_OFFSET(l3d_atst, DestroyEvent_ModCount2, 0x80);
RS3D_CHECK_OFFSET(l3d_atst, DestroyEvent_ModAmount2, 0x84);
RS3D_CHECK_OFFSET(l3d_atst, OnMapGrid, 0x88);
RS3D_CHECK_OFFSET(l3d_atst, SplineNameOffset, 0x8c);
RS3D_CHECK_OFFSET(l3d_atst, SplineSpeed, 0x90);
RS3D_CHECK_OFFSET(l3d_atst, SplineOffset, 0x94);
RS3D_CHECK_OFFSET(l3d_atst, SplineOffsetAngle, 0x98);
RS3D_CHECK_OFFSET(l3d_atst, SplineStartTime, 0x9c);
RS3D_CHECK_OFFSET(l3d_atst, Side, 0xa0);
RS3D_CHECK_OFFSET(l3d_atst, Class5Target, 0xa4);
RS3D_CHECK_OFFSET(l3d_atst, RemoveOnDeath, 0xa8);
RS3D_CHECK_OFFSET(l3d_atst, TargetClass, 0xac);
RS3D_CHECK_OFFSET(l3d_atst, TargetClass2, 0xb0);
RS3D_CHECK_OFFSET(l3d_atst, ViewAngle, 0xb4);
RS3D_CHECK_OFFSET(l3d_atst, ViewRange, 0xb8);
RS3D_CHECK_OFFSET(l3d_atst, TrackingSpeed, 0xbc);
RS3D_CHECK_OFFSET(l3d_atst, FireAngle, 0xc0);
RS3D_CHECK_OFFSET(l3d_atst, FireRange, 0xc4);
RS3D_CHECK_OFFSET(l3d_atst, BurstTime, 0xc8);
RS3D_CHECK_OFFSET(l3d_atst, PauseTime, 0xcc);
RS3D_CHECK_OFFSET(l3d_atst, Shots, 0xd0);
RS3D_CHECK_OFFSET(l3d_atst, Jitter, 0xd4);
RS3D_CHECK_OFFSET(l3d_atst, MaxTurn, 0xd8);

struct l3d_camera {
    ushort BaseType;   /* 0x0 */
    unsigned char _gap_0x2[14];
    hal_vec3 position;   /* 0x10 */
    hal_vec3 rotation;   /* 0x1c */
    unsigned char _gap_0x28[56];
    float Duration;   /* 0x60 */
    int TargetNameOffset;   /* 0x64 */
    int NextNameOffset;   /* 0x68 */
};
RS3D_CHECK_SIZE(l3d_camera, 0x6c);
RS3D_CHECK_OFFSET(l3d_camera, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_camera, position, 0x10);
RS3D_CHECK_OFFSET(l3d_camera, rotation, 0x1c);
RS3D_CHECK_OFFSET(l3d_camera, Duration, 0x60);
RS3D_CHECK_OFFSET(l3d_camera, TargetNameOffset, 0x64);
RS3D_CHECK_OFFSET(l3d_camera, NextNameOffset, 0x68);

struct l3d_command {
    int TextOffset;   /* 0x0 */
};
RS3D_CHECK_SIZE(l3d_command, 0x4);
RS3D_CHECK_OFFSET(l3d_command, TextOffset, 0x0);

struct l3d_convoy {
    ushort BaseType;   /* 0x0 */
    uchar Cat;   /* 0x2 */
    unsigned char _gap_0x3[1];
    ushort Index;   /* 0x4 */
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[4];
    char *Name;   /* 0xc */
    hal_vec3 position;   /* 0x10 */
    hal_vec3 rotation;   /* 0x1c */
    hal_vec3 scaling;   /* 0x28 */
    ushort Spheres[12];   /* 0x34 */
    uint Flags;   /* 0x4c */
    unsigned char _gap_0x50[4];
    int MaxHealth;   /* 0x54 */
    unsigned char _gap_0x58[4];
    char *ModelName;   /* 0x5c */
    int ValidateFlag;   /* 0x60 */
    int ValidateCounter;   /* 0x64 */
    int ValidateCount;   /* 0x68 */
    int Health[1];   /* 0x6c */
    l3d_modify DestroyEvent;   /* 0x70 */
    int DestroyEvent_ModCount2;   /* 0x80 */
    int DestroyEvent_ModAmount2;   /* 0x84 */
    int OnMapGrid;   /* 0x88 */
    int SplineNameOffset;   /* 0x8c */
    float SplineSpeed;   /* 0x90 */
    float SplineOffset;   /* 0x94 */
    float SplineOffsetAngle;   /* 0x98 */
    float SplineStartTime;   /* 0x9c */
    float SplineHeight;   /* 0xa0 */
    float BobHeight;   /* 0xa4 */
    int Side;   /* 0xa8 */
    int Class5Target;   /* 0xac */
    int TargetClass;   /* 0xb0 */
    int TargetClass2;   /* 0xb4 */
    float ViewAngle[1];   /* 0xb8 */
    float ViewRange[1];   /* 0xbc */
    float TrackingSpeed[1];   /* 0xc0 */
    float FireAngle[1];   /* 0xc4 */
    float FireRange[1];   /* 0xc8 */
    float BurstTime;   /* 0xcc */
    float PauseTime;   /* 0xd0 */
    float Shots;   /* 0xd4 */
    float Jitter;   /* 0xd8 */
    float MaxTurn[1];   /* 0xdc */
};
RS3D_CHECK_SIZE(l3d_convoy, 0xe0);
RS3D_CHECK_OFFSET(l3d_convoy, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_convoy, Cat, 0x2);
RS3D_CHECK_OFFSET(l3d_convoy, Index, 0x4);
RS3D_CHECK_OFFSET(l3d_convoy, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_convoy, Name, 0xc);
RS3D_CHECK_OFFSET(l3d_convoy, position, 0x10);
RS3D_CHECK_OFFSET(l3d_convoy, rotation, 0x1c);
RS3D_CHECK_OFFSET(l3d_convoy, scaling, 0x28);
RS3D_CHECK_OFFSET(l3d_convoy, Spheres, 0x34);
RS3D_CHECK_OFFSET(l3d_convoy, Flags, 0x4c);
RS3D_CHECK_OFFSET(l3d_convoy, MaxHealth, 0x54);
RS3D_CHECK_OFFSET(l3d_convoy, ModelName, 0x5c);
RS3D_CHECK_OFFSET(l3d_convoy, ValidateFlag, 0x60);
RS3D_CHECK_OFFSET(l3d_convoy, ValidateCounter, 0x64);
RS3D_CHECK_OFFSET(l3d_convoy, ValidateCount, 0x68);
RS3D_CHECK_OFFSET(l3d_convoy, Health, 0x6c);
RS3D_CHECK_OFFSET(l3d_convoy, DestroyEvent, 0x70);
RS3D_CHECK_OFFSET(l3d_convoy, DestroyEvent_ModCount2, 0x80);
RS3D_CHECK_OFFSET(l3d_convoy, DestroyEvent_ModAmount2, 0x84);
RS3D_CHECK_OFFSET(l3d_convoy, OnMapGrid, 0x88);
RS3D_CHECK_OFFSET(l3d_convoy, SplineNameOffset, 0x8c);
RS3D_CHECK_OFFSET(l3d_convoy, SplineSpeed, 0x90);
RS3D_CHECK_OFFSET(l3d_convoy, SplineOffset, 0x94);
RS3D_CHECK_OFFSET(l3d_convoy, SplineOffsetAngle, 0x98);
RS3D_CHECK_OFFSET(l3d_convoy, SplineStartTime, 0x9c);
RS3D_CHECK_OFFSET(l3d_convoy, SplineHeight, 0xa0);
RS3D_CHECK_OFFSET(l3d_convoy, BobHeight, 0xa4);
RS3D_CHECK_OFFSET(l3d_convoy, Side, 0xa8);
RS3D_CHECK_OFFSET(l3d_convoy, Class5Target, 0xac);
RS3D_CHECK_OFFSET(l3d_convoy, TargetClass, 0xb0);
RS3D_CHECK_OFFSET(l3d_convoy, TargetClass2, 0xb4);
RS3D_CHECK_OFFSET(l3d_convoy, ViewAngle, 0xb8);
RS3D_CHECK_OFFSET(l3d_convoy, ViewRange, 0xbc);
RS3D_CHECK_OFFSET(l3d_convoy, TrackingSpeed, 0xc0);
RS3D_CHECK_OFFSET(l3d_convoy, FireAngle, 0xc4);
RS3D_CHECK_OFFSET(l3d_convoy, FireRange, 0xc8);
RS3D_CHECK_OFFSET(l3d_convoy, BurstTime, 0xcc);
RS3D_CHECK_OFFSET(l3d_convoy, PauseTime, 0xd0);
RS3D_CHECK_OFFSET(l3d_convoy, Shots, 0xd4);
RS3D_CHECK_OFFSET(l3d_convoy, Jitter, 0xd8);
RS3D_CHECK_OFFSET(l3d_convoy, MaxTurn, 0xdc);

struct l3d_list {
    uint count;   /* 0x0 */
    void **items;   /* 0x4 */
};
RS3D_CHECK_SIZE(l3d_list, 0x8);
RS3D_CHECK_OFFSET(l3d_list, count, 0x0);
RS3D_CHECK_OFFSET(l3d_list, items, 0x4);

struct l3d_dat {
    l3d_list lists[8];   /* 0x0 */
    uint hash_size;   /* 0x40 */
    l3d_hash_entry **hash;   /* 0x44 */
};
RS3D_CHECK_SIZE(l3d_dat, 0x48);
RS3D_CHECK_OFFSET(l3d_dat, lists, 0x0);
RS3D_CHECK_OFFSET(l3d_dat, hash_size, 0x40);
RS3D_CHECK_OFFSET(l3d_dat, hash, 0x44);

struct l3d_finish {
    int Destroy;   /* 0x0 */
};
RS3D_CHECK_SIZE(l3d_finish, 0x4);
RS3D_CHECK_OFFSET(l3d_finish, Destroy, 0x0);

struct l3d_gend {
    ushort BaseType;   /* 0x0 */
    uchar Cat;   /* 0x2 */
    unsigned char _gap_0x3[3];
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[4];
    char *Name;   /* 0xc */
    hal_vec3 position;   /* 0x10 */
    hal_vec3 rotation;   /* 0x1c */
    hal_vec3 scaling;   /* 0x28 */
    ushort Spheres[12];   /* 0x34 */
    uint Flags;   /* 0x4c */
    unsigned char _gap_0x50[4];
    int MaxHealth;   /* 0x54 */
    unsigned char _gap_0x58[4];
    char *ModelName;   /* 0x5c */
    int ValidateFlag;   /* 0x60 */
    int ValidateCounter;   /* 0x64 */
    int ValidateCount;   /* 0x68 */
    int Health[1];   /* 0x6c */
    l3d_modify DestroyEvent;   /* 0x70 */
    int DestroyEvent_ModCount2;   /* 0x80 */
    int DestroyEvent_ModAmount2;   /* 0x84 */
    int Side;   /* 0x88 */
    int Class5Target;   /* 0x8c */
    int DestroyedModel;   /* 0x90 */
    hal_vec3 DestroyedScale;   /* 0x94 */
    int NoPlayerDamage;   /* 0xa0 */
    int NoRadar;   /* 0xa4 */
};
RS3D_CHECK_SIZE(l3d_gend, 0xa8);
RS3D_CHECK_OFFSET(l3d_gend, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_gend, Cat, 0x2);
RS3D_CHECK_OFFSET(l3d_gend, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_gend, Name, 0xc);
RS3D_CHECK_OFFSET(l3d_gend, position, 0x10);
RS3D_CHECK_OFFSET(l3d_gend, rotation, 0x1c);
RS3D_CHECK_OFFSET(l3d_gend, scaling, 0x28);
RS3D_CHECK_OFFSET(l3d_gend, Spheres, 0x34);
RS3D_CHECK_OFFSET(l3d_gend, Flags, 0x4c);
RS3D_CHECK_OFFSET(l3d_gend, MaxHealth, 0x54);
RS3D_CHECK_OFFSET(l3d_gend, ModelName, 0x5c);
RS3D_CHECK_OFFSET(l3d_gend, ValidateFlag, 0x60);
RS3D_CHECK_OFFSET(l3d_gend, ValidateCounter, 0x64);
RS3D_CHECK_OFFSET(l3d_gend, ValidateCount, 0x68);
RS3D_CHECK_OFFSET(l3d_gend, Health, 0x6c);
RS3D_CHECK_OFFSET(l3d_gend, DestroyEvent, 0x70);
RS3D_CHECK_OFFSET(l3d_gend, DestroyEvent_ModCount2, 0x80);
RS3D_CHECK_OFFSET(l3d_gend, DestroyEvent_ModAmount2, 0x84);
RS3D_CHECK_OFFSET(l3d_gend, Side, 0x88);
RS3D_CHECK_OFFSET(l3d_gend, Class5Target, 0x8c);
RS3D_CHECK_OFFSET(l3d_gend, DestroyedModel, 0x90);
RS3D_CHECK_OFFSET(l3d_gend, DestroyedScale, 0x94);
RS3D_CHECK_OFFSET(l3d_gend, NoPlayerDamage, 0xa0);
RS3D_CHECK_OFFSET(l3d_gend, NoRadar, 0xa4);

struct l3d_genv {
    ushort BaseType;   /* 0x0 */
    uchar Cat;   /* 0x2 */
    unsigned char _gap_0x3[3];
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[4];
    char *Name;   /* 0xc */
    hal_vec3 position;   /* 0x10 */
    hal_vec3 rotation;   /* 0x1c */
    hal_vec3 scaling;   /* 0x28 */
    ushort Spheres[12];   /* 0x34 */
    uint Flags;   /* 0x4c */
    unsigned char _gap_0x50[4];
    int MaxHealth;   /* 0x54 */
    unsigned char _gap_0x58[4];
    char *ModelName;   /* 0x5c */
    int ValidateFlag;   /* 0x60 */
    int ValidateCounter;   /* 0x64 */
    int ValidateCount;   /* 0x68 */
    int Health[1];   /* 0x6c */
    l3d_modify DestroyEvent;   /* 0x70 */
    int DestroyEvent_ModCount2;   /* 0x80 */
    int DestroyEvent_ModAmount2;   /* 0x84 */
    int OnMapGrid;   /* 0x88 */
    int Type;   /* 0x8c */
    int SplineNameOffset;   /* 0x90 */
    float SplineSpeed;   /* 0x94 */
    float SplineOffset;   /* 0x98 */
    float SplineOffsetAngle;   /* 0x9c */
    float SplineStartTime;   /* 0xa0 */
    float SplineHeight;   /* 0xa4 */
    float BobHeight;   /* 0xa8 */
    int Side;   /* 0xac */
    int Class5Target;   /* 0xb0 */
};
RS3D_CHECK_SIZE(l3d_genv, 0xb4);
RS3D_CHECK_OFFSET(l3d_genv, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_genv, Cat, 0x2);
RS3D_CHECK_OFFSET(l3d_genv, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_genv, Name, 0xc);
RS3D_CHECK_OFFSET(l3d_genv, position, 0x10);
RS3D_CHECK_OFFSET(l3d_genv, rotation, 0x1c);
RS3D_CHECK_OFFSET(l3d_genv, scaling, 0x28);
RS3D_CHECK_OFFSET(l3d_genv, Spheres, 0x34);
RS3D_CHECK_OFFSET(l3d_genv, Flags, 0x4c);
RS3D_CHECK_OFFSET(l3d_genv, MaxHealth, 0x54);
RS3D_CHECK_OFFSET(l3d_genv, ModelName, 0x5c);
RS3D_CHECK_OFFSET(l3d_genv, ValidateFlag, 0x60);
RS3D_CHECK_OFFSET(l3d_genv, ValidateCounter, 0x64);
RS3D_CHECK_OFFSET(l3d_genv, ValidateCount, 0x68);
RS3D_CHECK_OFFSET(l3d_genv, Health, 0x6c);
RS3D_CHECK_OFFSET(l3d_genv, DestroyEvent, 0x70);
RS3D_CHECK_OFFSET(l3d_genv, DestroyEvent_ModCount2, 0x80);
RS3D_CHECK_OFFSET(l3d_genv, DestroyEvent_ModAmount2, 0x84);
RS3D_CHECK_OFFSET(l3d_genv, OnMapGrid, 0x88);
RS3D_CHECK_OFFSET(l3d_genv, Type, 0x8c);
RS3D_CHECK_OFFSET(l3d_genv, SplineNameOffset, 0x90);
RS3D_CHECK_OFFSET(l3d_genv, SplineSpeed, 0x94);
RS3D_CHECK_OFFSET(l3d_genv, SplineOffset, 0x98);
RS3D_CHECK_OFFSET(l3d_genv, SplineOffsetAngle, 0x9c);
RS3D_CHECK_OFFSET(l3d_genv, SplineStartTime, 0xa0);
RS3D_CHECK_OFFSET(l3d_genv, SplineHeight, 0xa4);
RS3D_CHECK_OFFSET(l3d_genv, BobHeight, 0xa8);
RS3D_CHECK_OFFSET(l3d_genv, Side, 0xac);
RS3D_CHECK_OFFSET(l3d_genv, Class5Target, 0xb0);

struct l3d_gturret {
    ushort BaseType;   /* 0x0 */
    uchar Cat;   /* 0x2 */
    unsigned char _gap_0x3[1];
    ushort Index;   /* 0x4 */
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[4];
    char *Name;   /* 0xc */
    hal_vec3 position;   /* 0x10 */
    hal_vec3 rotation;   /* 0x1c */
    hal_vec3 scaling;   /* 0x28 */
    ushort Spheres[12];   /* 0x34 */
    uint Flags;   /* 0x4c */
    unsigned char _gap_0x50[4];
    int MaxHealth;   /* 0x54 */
    unsigned char _gap_0x58[4];
    char *ModelName;   /* 0x5c */
    int ValidateFlag;   /* 0x60 */
    int ValidateCounter;   /* 0x64 */
    int ValidateCount;   /* 0x68 */
    int Health[1];   /* 0x6c */
    l3d_modify DestroyEvent;   /* 0x70 */
    int DestroyEvent_ModCount2;   /* 0x80 */
    int DestroyEvent_ModAmount2;   /* 0x84 */
    int OnMapGrid;   /* 0x88 */
    int Side;   /* 0x8c */
    int Class5Target;   /* 0x90 */
    int TargetClass;   /* 0x94 */
    float ViewAngle[1];   /* 0x98 */
    float TrackingSpeed[1];   /* 0x9c */
    float ViewRange[1];   /* 0xa0 */
    float FireAngle[1];   /* 0xa4 */
    float FireRange[1];   /* 0xa8 */
    float BurstTime;   /* 0xac */
    float PauseTime;   /* 0xb0 */
    float Shots;   /* 0xb4 */
    float Jitter;   /* 0xb8 */
    float Spread[1];   /* 0xbc */
};
RS3D_CHECK_SIZE(l3d_gturret, 0xc0);
RS3D_CHECK_OFFSET(l3d_gturret, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_gturret, Cat, 0x2);
RS3D_CHECK_OFFSET(l3d_gturret, Index, 0x4);
RS3D_CHECK_OFFSET(l3d_gturret, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_gturret, Name, 0xc);
RS3D_CHECK_OFFSET(l3d_gturret, position, 0x10);
RS3D_CHECK_OFFSET(l3d_gturret, rotation, 0x1c);
RS3D_CHECK_OFFSET(l3d_gturret, scaling, 0x28);
RS3D_CHECK_OFFSET(l3d_gturret, Spheres, 0x34);
RS3D_CHECK_OFFSET(l3d_gturret, Flags, 0x4c);
RS3D_CHECK_OFFSET(l3d_gturret, MaxHealth, 0x54);
RS3D_CHECK_OFFSET(l3d_gturret, ModelName, 0x5c);
RS3D_CHECK_OFFSET(l3d_gturret, ValidateFlag, 0x60);
RS3D_CHECK_OFFSET(l3d_gturret, ValidateCounter, 0x64);
RS3D_CHECK_OFFSET(l3d_gturret, ValidateCount, 0x68);
RS3D_CHECK_OFFSET(l3d_gturret, Health, 0x6c);
RS3D_CHECK_OFFSET(l3d_gturret, DestroyEvent, 0x70);
RS3D_CHECK_OFFSET(l3d_gturret, DestroyEvent_ModCount2, 0x80);
RS3D_CHECK_OFFSET(l3d_gturret, DestroyEvent_ModAmount2, 0x84);
RS3D_CHECK_OFFSET(l3d_gturret, OnMapGrid, 0x88);
RS3D_CHECK_OFFSET(l3d_gturret, Side, 0x8c);
RS3D_CHECK_OFFSET(l3d_gturret, Class5Target, 0x90);
RS3D_CHECK_OFFSET(l3d_gturret, TargetClass, 0x94);
RS3D_CHECK_OFFSET(l3d_gturret, ViewAngle, 0x98);
RS3D_CHECK_OFFSET(l3d_gturret, TrackingSpeed, 0x9c);
RS3D_CHECK_OFFSET(l3d_gturret, ViewRange, 0xa0);
RS3D_CHECK_OFFSET(l3d_gturret, FireAngle, 0xa4);
RS3D_CHECK_OFFSET(l3d_gturret, FireRange, 0xa8);
RS3D_CHECK_OFFSET(l3d_gturret, BurstTime, 0xac);
RS3D_CHECK_OFFSET(l3d_gturret, PauseTime, 0xb0);
RS3D_CHECK_OFFSET(l3d_gturret, Shots, 0xb4);
RS3D_CHECK_OFFSET(l3d_gturret, Jitter, 0xb8);
RS3D_CHECK_OFFSET(l3d_gturret, Spread, 0xbc);

struct l3d_gturret_lasers_or_missiles {
    ushort BaseType;   /* 0x0 */
    uchar Cat;   /* 0x2 */
    unsigned char _gap_0x3[1];
    ushort Index;   /* 0x4 */
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[4];
    char *Name;   /* 0xc */
    hal_vec3 position;   /* 0x10 */
    hal_vec3 rotation;   /* 0x1c */
    hal_vec3 scaling;   /* 0x28 */
    ushort Spheres[12];   /* 0x34 */
    uint Flags;   /* 0x4c */
    unsigned char _gap_0x50[4];
    int MaxHealth;   /* 0x54 */
    unsigned char _gap_0x58[4];
    char *ModelName;   /* 0x5c */
    int ValidateFlag;   /* 0x60 */
    int ValidateCounter;   /* 0x64 */
    int ValidateCount;   /* 0x68 */
    int Health[1];   /* 0x6c */
    l3d_modify DestroyEvent;   /* 0x70 */
    int DestroyEvent_ModCount2;   /* 0x80 */
    int DestroyEvent_ModAmount2;   /* 0x84 */
    int OnMapGrid;   /* 0x88 */
    int Side;   /* 0x8c */
    int Class5Target;   /* 0x90 */
    int TargetClass;   /* 0x94 */
    float ViewAngle[1];   /* 0x98 */
    float TrackingSpeed[1];   /* 0x9c */
    float ViewRange[1];   /* 0xa0 */
    float FireAngle[1];   /* 0xa4 */
    float FireRange[1];   /* 0xa8 */
    float BurstTime;   /* 0xac */
    float PauseTime;   /* 0xb0 */
    float Shots;   /* 0xb4 */
    float Jitter;   /* 0xb8 */
    float Spread[1];   /* 0xbc */
    int UseMissiles;   /* 0xc0 */
    int Missiles[1];   /* 0xc4 */
    int SingleShot;   /* 0xc8 */
    int Homing;   /* 0xcc */
    int SteerInterval[1];   /* 0xd0 */
    float HeightLimit;   /* 0xd4 */
};
RS3D_CHECK_SIZE(l3d_gturret_lasers_or_missiles, 0xd8);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, Cat, 0x2);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, Index, 0x4);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, Name, 0xc);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, position, 0x10);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, rotation, 0x1c);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, scaling, 0x28);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, Spheres, 0x34);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, Flags, 0x4c);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, MaxHealth, 0x54);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, ModelName, 0x5c);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, ValidateFlag, 0x60);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, ValidateCounter, 0x64);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, ValidateCount, 0x68);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, Health, 0x6c);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, DestroyEvent, 0x70);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, DestroyEvent_ModCount2, 0x80);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, DestroyEvent_ModAmount2, 0x84);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, OnMapGrid, 0x88);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, Side, 0x8c);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, Class5Target, 0x90);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, TargetClass, 0x94);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, ViewAngle, 0x98);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, TrackingSpeed, 0x9c);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, ViewRange, 0xa0);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, FireAngle, 0xa4);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, FireRange, 0xa8);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, BurstTime, 0xac);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, PauseTime, 0xb0);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, Shots, 0xb4);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, Jitter, 0xb8);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, Spread, 0xbc);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, UseMissiles, 0xc0);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, Missiles, 0xc4);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, SingleShot, 0xc8);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, Homing, 0xcc);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, SteerInterval, 0xd0);
RS3D_CHECK_OFFSET(l3d_gturret_lasers_or_missiles, HeightLimit, 0xd4);

struct l3d_gturret_missiles {
    ushort BaseType;   /* 0x0 */
    uchar Cat;   /* 0x2 */
    unsigned char _gap_0x3[1];
    ushort Index;   /* 0x4 */
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[4];
    char *Name;   /* 0xc */
    hal_vec3 position;   /* 0x10 */
    hal_vec3 rotation;   /* 0x1c */
    hal_vec3 scaling;   /* 0x28 */
    ushort Spheres[12];   /* 0x34 */
    uint Flags;   /* 0x4c */
    unsigned char _gap_0x50[4];
    int MaxHealth;   /* 0x54 */
    unsigned char _gap_0x58[4];
    char *ModelName;   /* 0x5c */
    int ValidateFlag;   /* 0x60 */
    int ValidateCounter;   /* 0x64 */
    int ValidateCount;   /* 0x68 */
    int Health[1];   /* 0x6c */
    l3d_modify DestroyEvent;   /* 0x70 */
    int DestroyEvent_ModCount2;   /* 0x80 */
    int DestroyEvent_ModAmount2;   /* 0x84 */
    int OnMapGrid;   /* 0x88 */
    int Side;   /* 0x8c */
    int Class5Target;   /* 0x90 */
    int TargetClass;   /* 0x94 */
    float ViewAngle[1];   /* 0x98 */
    float TrackingSpeed[1];   /* 0x9c */
    float ViewRange[1];   /* 0xa0 */
    float FireAngle[1];   /* 0xa4 */
    float FireRange[1];   /* 0xa8 */
    float BurstTime;   /* 0xac */
    float PauseTime;   /* 0xb0 */
    float Shots;   /* 0xb4 */
    float Jitter;   /* 0xb8 */
    float Spread[1];   /* 0xbc */
    int Missiles[1];   /* 0xc0 */
    int SingleShot;   /* 0xc4 */
    int Homing;   /* 0xc8 */
    int SteerInterval[1];   /* 0xcc */
    float HeightLimit;   /* 0xd0 */
};
RS3D_CHECK_SIZE(l3d_gturret_missiles, 0xd4);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, Cat, 0x2);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, Index, 0x4);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, Name, 0xc);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, position, 0x10);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, rotation, 0x1c);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, scaling, 0x28);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, Spheres, 0x34);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, Flags, 0x4c);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, MaxHealth, 0x54);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, ModelName, 0x5c);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, ValidateFlag, 0x60);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, ValidateCounter, 0x64);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, ValidateCount, 0x68);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, Health, 0x6c);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, DestroyEvent, 0x70);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, DestroyEvent_ModCount2, 0x80);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, DestroyEvent_ModAmount2, 0x84);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, OnMapGrid, 0x88);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, Side, 0x8c);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, Class5Target, 0x90);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, TargetClass, 0x94);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, ViewAngle, 0x98);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, TrackingSpeed, 0x9c);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, ViewRange, 0xa0);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, FireAngle, 0xa4);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, FireRange, 0xa8);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, BurstTime, 0xac);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, PauseTime, 0xb0);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, Shots, 0xb4);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, Jitter, 0xb8);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, Spread, 0xbc);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, Missiles, 0xc0);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, SingleShot, 0xc4);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, Homing, 0xc8);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, SteerInterval, 0xcc);
RS3D_CHECK_OFFSET(l3d_gturret_missiles, HeightLimit, 0xd0);

struct l3d_hash_entry {
    void *record;   /* 0x0 */
    char *name;   /* 0x4 */
};
RS3D_CHECK_SIZE(l3d_hash_entry, 0x8);
RS3D_CHECK_OFFSET(l3d_hash_entry, record, 0x0);
RS3D_CHECK_OFFSET(l3d_hash_entry, name, 0x4);

struct l3d_link {
    ushort ObjectCategory;   /* 0x0 */
    ushort Index;   /* 0x2 */
};
RS3D_CHECK_SIZE(l3d_link, 0x4);
RS3D_CHECK_OFFSET(l3d_link, ObjectCategory, 0x0);
RS3D_CHECK_OFFSET(l3d_link, Index, 0x2);

struct l3d_lnk {
    ushort Cat;   /* 0x0 */
    ushort Index;   /* 0x2 */
};
RS3D_CHECK_SIZE(l3d_lnk, 0x4);
RS3D_CHECK_OFFSET(l3d_lnk, Cat, 0x0);
RS3D_CHECK_OFFSET(l3d_lnk, Index, 0x2);

struct l3d_mshuttle {
    ushort BaseType;   /* 0x0 */
    uchar Cat;   /* 0x2 */
    unsigned char _gap_0x3[3];
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[4];
    char *Name;   /* 0xc */
    hal_vec3 position;   /* 0x10 */
    hal_vec3 rotation;   /* 0x1c */
    hal_vec3 scaling;   /* 0x28 */
    ushort Spheres[12];   /* 0x34 */
    uint Flags;   /* 0x4c */
    unsigned char _gap_0x50[4];
    int MaxHealth;   /* 0x54 */
    unsigned char _gap_0x58[4];
    char *ModelName;   /* 0x5c */
    int ValidateFlag;   /* 0x60 */
    int ValidateCounter;   /* 0x64 */
    int ValidateCount;   /* 0x68 */
    int Health[1];   /* 0x6c */
    l3d_modify DestroyEvent;   /* 0x70 */
    int DestroyEvent_ModCount2;   /* 0x80 */
    int DestroyEvent_ModAmount2;   /* 0x84 */
    int OnMapGrid;   /* 0x88 */
    int SplineNameOffset;   /* 0x8c */
    float SplineSpeed;   /* 0x90 */
    float SplineOffset;   /* 0x94 */
    float SplineOffsetAngle;   /* 0x98 */
    float SplineStartTime;   /* 0x9c */
    int NoGroundProbes;   /* 0xa0 */
    int NoObjectProbes;   /* 0xa4 */
    int ChaseAggression;   /* 0xa8 */
    float ChaseTurnRate;   /* 0xac */
    int WingsOpen;   /* 0xb0 */
    int StartNoseUp;   /* 0xb4 */
    int LevelFlight;   /* 0xb8 */
    int Side;   /* 0xbc */
    int Class5Target;   /* 0xc0 */
    int TargetClass;   /* 0xc4 */
    int TargetClass2;   /* 0xc8 */
    float ViewAngle[1];   /* 0xcc */
    float ViewRange[1];   /* 0xd0 */
    float BurstTime;   /* 0xd4 */
    float PauseTime;   /* 0xd8 */
    float Shots;   /* 0xdc */
    float Jitter;   /* 0xe0 */
    unsigned char _gap_0xe4[4];
    float MissileAngle[1];   /* 0xe8 */
    float MissileRange[1];   /* 0xec */
    float MissileBurstTime;   /* 0xf0 */
    float MissilePauseTime;   /* 0xf4 */
    float MissileShots;   /* 0xf8 */
    float MissileJitter;   /* 0xfc */
    float MaxTurn[1];   /* 0x100 */
};
RS3D_CHECK_SIZE(l3d_mshuttle, 0x104);
RS3D_CHECK_OFFSET(l3d_mshuttle, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_mshuttle, Cat, 0x2);
RS3D_CHECK_OFFSET(l3d_mshuttle, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_mshuttle, Name, 0xc);
RS3D_CHECK_OFFSET(l3d_mshuttle, position, 0x10);
RS3D_CHECK_OFFSET(l3d_mshuttle, rotation, 0x1c);
RS3D_CHECK_OFFSET(l3d_mshuttle, scaling, 0x28);
RS3D_CHECK_OFFSET(l3d_mshuttle, Spheres, 0x34);
RS3D_CHECK_OFFSET(l3d_mshuttle, Flags, 0x4c);
RS3D_CHECK_OFFSET(l3d_mshuttle, MaxHealth, 0x54);
RS3D_CHECK_OFFSET(l3d_mshuttle, ModelName, 0x5c);
RS3D_CHECK_OFFSET(l3d_mshuttle, ValidateFlag, 0x60);
RS3D_CHECK_OFFSET(l3d_mshuttle, ValidateCounter, 0x64);
RS3D_CHECK_OFFSET(l3d_mshuttle, ValidateCount, 0x68);
RS3D_CHECK_OFFSET(l3d_mshuttle, Health, 0x6c);
RS3D_CHECK_OFFSET(l3d_mshuttle, DestroyEvent, 0x70);
RS3D_CHECK_OFFSET(l3d_mshuttle, DestroyEvent_ModCount2, 0x80);
RS3D_CHECK_OFFSET(l3d_mshuttle, DestroyEvent_ModAmount2, 0x84);
RS3D_CHECK_OFFSET(l3d_mshuttle, OnMapGrid, 0x88);
RS3D_CHECK_OFFSET(l3d_mshuttle, SplineNameOffset, 0x8c);
RS3D_CHECK_OFFSET(l3d_mshuttle, SplineSpeed, 0x90);
RS3D_CHECK_OFFSET(l3d_mshuttle, SplineOffset, 0x94);
RS3D_CHECK_OFFSET(l3d_mshuttle, SplineOffsetAngle, 0x98);
RS3D_CHECK_OFFSET(l3d_mshuttle, SplineStartTime, 0x9c);
RS3D_CHECK_OFFSET(l3d_mshuttle, NoGroundProbes, 0xa0);
RS3D_CHECK_OFFSET(l3d_mshuttle, NoObjectProbes, 0xa4);
RS3D_CHECK_OFFSET(l3d_mshuttle, ChaseAggression, 0xa8);
RS3D_CHECK_OFFSET(l3d_mshuttle, ChaseTurnRate, 0xac);
RS3D_CHECK_OFFSET(l3d_mshuttle, WingsOpen, 0xb0);
RS3D_CHECK_OFFSET(l3d_mshuttle, StartNoseUp, 0xb4);
RS3D_CHECK_OFFSET(l3d_mshuttle, LevelFlight, 0xb8);
RS3D_CHECK_OFFSET(l3d_mshuttle, Side, 0xbc);
RS3D_CHECK_OFFSET(l3d_mshuttle, Class5Target, 0xc0);
RS3D_CHECK_OFFSET(l3d_mshuttle, TargetClass, 0xc4);
RS3D_CHECK_OFFSET(l3d_mshuttle, TargetClass2, 0xc8);
RS3D_CHECK_OFFSET(l3d_mshuttle, ViewAngle, 0xcc);
RS3D_CHECK_OFFSET(l3d_mshuttle, ViewRange, 0xd0);
RS3D_CHECK_OFFSET(l3d_mshuttle, BurstTime, 0xd4);
RS3D_CHECK_OFFSET(l3d_mshuttle, PauseTime, 0xd8);
RS3D_CHECK_OFFSET(l3d_mshuttle, Shots, 0xdc);
RS3D_CHECK_OFFSET(l3d_mshuttle, Jitter, 0xe0);
RS3D_CHECK_OFFSET(l3d_mshuttle, MissileAngle, 0xe8);
RS3D_CHECK_OFFSET(l3d_mshuttle, MissileRange, 0xec);
RS3D_CHECK_OFFSET(l3d_mshuttle, MissileBurstTime, 0xf0);
RS3D_CHECK_OFFSET(l3d_mshuttle, MissilePauseTime, 0xf4);
RS3D_CHECK_OFFSET(l3d_mshuttle, MissileShots, 0xf8);
RS3D_CHECK_OFFSET(l3d_mshuttle, MissileJitter, 0xfc);
RS3D_CHECK_OFFSET(l3d_mshuttle, MaxTurn, 0x100);

struct l3d_nupf {
    int Up;   /* 0x0 */
    float Time;   /* 0x4 */
};
RS3D_CHECK_SIZE(l3d_nupf, 0x8);
RS3D_CHECK_OFFSET(l3d_nupf, Up, 0x0);
RS3D_CHECK_OFFSET(l3d_nupf, Time, 0x4);

struct l3d_object {
    ushort BaseType;   /* 0x0 */
    uchar Cat;   /* 0x2 */
    unsigned char _gap_0x3[3];
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[4];
    char *Name;   /* 0xc */
    hal_vec3 position;   /* 0x10 */
    hal_vec3 rotation;   /* 0x1c */
    hal_vec3 scaling;   /* 0x28 */
    ushort Spheres[12];   /* 0x34 */
    uint Flags;   /* 0x4c */
    unsigned char _gap_0x50[4];
    int MaxHealth;   /* 0x54 */
    unsigned char _gap_0x58[4];
    char *ModelName;   /* 0x5c */
    int ValidateFlag;   /* 0x60 */
    int ValidateCounter;   /* 0x64 */
    int ValidateCount;   /* 0x68 */
};
RS3D_CHECK_SIZE(l3d_object, 0x6c);
RS3D_CHECK_OFFSET(l3d_object, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_object, Cat, 0x2);
RS3D_CHECK_OFFSET(l3d_object, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_object, Name, 0xc);
RS3D_CHECK_OFFSET(l3d_object, position, 0x10);
RS3D_CHECK_OFFSET(l3d_object, rotation, 0x1c);
RS3D_CHECK_OFFSET(l3d_object, scaling, 0x28);
RS3D_CHECK_OFFSET(l3d_object, Spheres, 0x34);
RS3D_CHECK_OFFSET(l3d_object, Flags, 0x4c);
RS3D_CHECK_OFFSET(l3d_object, MaxHealth, 0x54);
RS3D_CHECK_OFFSET(l3d_object, ModelName, 0x5c);
RS3D_CHECK_OFFSET(l3d_object, ValidateFlag, 0x60);
RS3D_CHECK_OFFSET(l3d_object, ValidateCounter, 0x64);
RS3D_CHECK_OFFSET(l3d_object, ValidateCount, 0x68);

struct l3d_objgen {
    ushort BaseType;   /* 0x0 */
    uchar Cat;   /* 0x2 */
    unsigned char _gap_0x3[1];
    ushort Index;   /* 0x4 */
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[4];
    char *Name;   /* 0xc */
    hal_vec3 position;   /* 0x10 */
    float Radius;   /* 0x1c */
    uint Flags;   /* 0x20 */
    unsigned char _gap_0x24[4];
    int NextAppearIndex;   /* 0x28 */
    int Alive;   /* 0x2c */
    int Killed;   /* 0x30 */
    int ValidateFlag;   /* 0x34 */
    int ValidateCounter;   /* 0x38 */
    int ValidateCount;   /* 0x3c */
    int OnMapGrid;   /* 0x40 */
    int IgnoreHeight;   /* 0x44 */
    l3d_modify EnterLeaveEvent[2];   /* 0x48 */
    int ObjectNamesOffset;   /* 0x68 */
    int MaxObjects;   /* 0x6c */
    int MaxAlive;   /* 0x70 */
    float AppearDelay;   /* 0x74 */
    int AppearNamesOffset;   /* 0x78 */
    int AppearRandom;   /* 0x7c */
    int CloneNameOffset;   /* 0x80 */
};
RS3D_CHECK_SIZE(l3d_objgen, 0x84);
RS3D_CHECK_OFFSET(l3d_objgen, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_objgen, Cat, 0x2);
RS3D_CHECK_OFFSET(l3d_objgen, Index, 0x4);
RS3D_CHECK_OFFSET(l3d_objgen, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_objgen, Name, 0xc);
RS3D_CHECK_OFFSET(l3d_objgen, position, 0x10);
RS3D_CHECK_OFFSET(l3d_objgen, Radius, 0x1c);
RS3D_CHECK_OFFSET(l3d_objgen, Flags, 0x20);
RS3D_CHECK_OFFSET(l3d_objgen, NextAppearIndex, 0x28);
RS3D_CHECK_OFFSET(l3d_objgen, Alive, 0x2c);
RS3D_CHECK_OFFSET(l3d_objgen, Killed, 0x30);
RS3D_CHECK_OFFSET(l3d_objgen, ValidateFlag, 0x34);
RS3D_CHECK_OFFSET(l3d_objgen, ValidateCounter, 0x38);
RS3D_CHECK_OFFSET(l3d_objgen, ValidateCount, 0x3c);
RS3D_CHECK_OFFSET(l3d_objgen, OnMapGrid, 0x40);
RS3D_CHECK_OFFSET(l3d_objgen, IgnoreHeight, 0x44);
RS3D_CHECK_OFFSET(l3d_objgen, EnterLeaveEvent, 0x48);
RS3D_CHECK_OFFSET(l3d_objgen, ObjectNamesOffset, 0x68);
RS3D_CHECK_OFFSET(l3d_objgen, MaxObjects, 0x6c);
RS3D_CHECK_OFFSET(l3d_objgen, MaxAlive, 0x70);
RS3D_CHECK_OFFSET(l3d_objgen, AppearDelay, 0x74);
RS3D_CHECK_OFFSET(l3d_objgen, AppearNamesOffset, 0x78);
RS3D_CHECK_OFFSET(l3d_objgen, AppearRandom, 0x7c);
RS3D_CHECK_OFFSET(l3d_objgen, CloneNameOffset, 0x80);

struct l3d_obstacle {
    ushort BaseType;   /* 0x0 */
    uchar Cat;   /* 0x2 */
    unsigned char _gap_0x3[3];
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[4];
    char *Name;   /* 0xc */
    hal_vec3 position;   /* 0x10 */
    hal_vec3 rotation;   /* 0x1c */
    hal_vec3 scaling;   /* 0x28 */
    ushort Spheres[12];   /* 0x34 */
    uint Flags;   /* 0x4c */
    unsigned char _gap_0x50[4];
    int MaxHealth;   /* 0x54 */
    unsigned char _gap_0x58[4];
    char *ModelName;   /* 0x5c */
    int ValidateFlag;   /* 0x60 */
    int ValidateCounter;   /* 0x64 */
    int ValidateCount;   /* 0x68 */
    int OnMapGrid;   /* 0x6c */
    int NoRadar;   /* 0x70 */
    l3d_modify DestroyEvent;   /* 0x74 */
    int DestroyEvent_ModCount2;   /* 0x84 */
    int DestroyEvent_ModAmount2;   /* 0x88 */
};
RS3D_CHECK_SIZE(l3d_obstacle, 0x8c);
RS3D_CHECK_OFFSET(l3d_obstacle, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_obstacle, Cat, 0x2);
RS3D_CHECK_OFFSET(l3d_obstacle, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_obstacle, Name, 0xc);
RS3D_CHECK_OFFSET(l3d_obstacle, position, 0x10);
RS3D_CHECK_OFFSET(l3d_obstacle, rotation, 0x1c);
RS3D_CHECK_OFFSET(l3d_obstacle, scaling, 0x28);
RS3D_CHECK_OFFSET(l3d_obstacle, Spheres, 0x34);
RS3D_CHECK_OFFSET(l3d_obstacle, Flags, 0x4c);
RS3D_CHECK_OFFSET(l3d_obstacle, MaxHealth, 0x54);
RS3D_CHECK_OFFSET(l3d_obstacle, ModelName, 0x5c);
RS3D_CHECK_OFFSET(l3d_obstacle, ValidateFlag, 0x60);
RS3D_CHECK_OFFSET(l3d_obstacle, ValidateCounter, 0x64);
RS3D_CHECK_OFFSET(l3d_obstacle, ValidateCount, 0x68);
RS3D_CHECK_OFFSET(l3d_obstacle, OnMapGrid, 0x6c);
RS3D_CHECK_OFFSET(l3d_obstacle, NoRadar, 0x70);
RS3D_CHECK_OFFSET(l3d_obstacle, DestroyEvent, 0x74);
RS3D_CHECK_OFFSET(l3d_obstacle, DestroyEvent_ModCount2, 0x84);
RS3D_CHECK_OFFSET(l3d_obstacle, DestroyEvent_ModAmount2, 0x88);

struct l3d_pgen {
    ushort BaseType;   /* 0x0 */
    uchar Cat;   /* 0x2 */
    unsigned char _gap_0x3[3];
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[4];
    char *Name;   /* 0xc */
    hal_vec3 position;   /* 0x10 */
    hal_vec3 rotation;   /* 0x1c */
    hal_vec3 scaling;   /* 0x28 */
    ushort Spheres[12];   /* 0x34 */
    uint Flags;   /* 0x4c */
    unsigned char _gap_0x50[4];
    int MaxHealth;   /* 0x54 */
    unsigned char _gap_0x58[4];
    char *ModelName;   /* 0x5c */
    int ValidateFlag;   /* 0x60 */
    int ValidateCounter;   /* 0x64 */
    int ValidateCount;   /* 0x68 */
    int Health[1];   /* 0x6c */
    l3d_modify DestroyEvent;   /* 0x70 */
    int DestroyEvent_ModCount2;   /* 0x80 */
    int DestroyEvent_ModAmount2;   /* 0x84 */
    int OnMapGrid;   /* 0x88 */
    int Side;   /* 0x8c */
    int Class5Target;   /* 0x90 */
    float SpinSpeed;   /* 0x94 */
};
RS3D_CHECK_SIZE(l3d_pgen, 0x98);
RS3D_CHECK_OFFSET(l3d_pgen, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_pgen, Cat, 0x2);
RS3D_CHECK_OFFSET(l3d_pgen, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_pgen, Name, 0xc);
RS3D_CHECK_OFFSET(l3d_pgen, position, 0x10);
RS3D_CHECK_OFFSET(l3d_pgen, rotation, 0x1c);
RS3D_CHECK_OFFSET(l3d_pgen, scaling, 0x28);
RS3D_CHECK_OFFSET(l3d_pgen, Spheres, 0x34);
RS3D_CHECK_OFFSET(l3d_pgen, Flags, 0x4c);
RS3D_CHECK_OFFSET(l3d_pgen, MaxHealth, 0x54);
RS3D_CHECK_OFFSET(l3d_pgen, ModelName, 0x5c);
RS3D_CHECK_OFFSET(l3d_pgen, ValidateFlag, 0x60);
RS3D_CHECK_OFFSET(l3d_pgen, ValidateCounter, 0x64);
RS3D_CHECK_OFFSET(l3d_pgen, ValidateCount, 0x68);
RS3D_CHECK_OFFSET(l3d_pgen, Health, 0x6c);
RS3D_CHECK_OFFSET(l3d_pgen, DestroyEvent, 0x70);
RS3D_CHECK_OFFSET(l3d_pgen, DestroyEvent_ModCount2, 0x80);
RS3D_CHECK_OFFSET(l3d_pgen, DestroyEvent_ModAmount2, 0x84);
RS3D_CHECK_OFFSET(l3d_pgen, OnMapGrid, 0x88);
RS3D_CHECK_OFFSET(l3d_pgen, Side, 0x8c);
RS3D_CHECK_OFFSET(l3d_pgen, Class5Target, 0x90);
RS3D_CHECK_OFFSET(l3d_pgen, SpinSpeed, 0x94);

struct l3d_pl_param {
    unsigned char _gap_0x0[12];
    char *Name;   /* 0xc */
    hal_vec3 position;   /* 0x10 */
    hal_vec3 rotation;   /* 0x1c */
    unsigned char _gap_0x28[56];
    int WaterLevel;   /* 0x60 */
    int WaveAmplitude;   /* 0x64 */
    float WaveSpeedX;   /* 0x68 */
    float WaveSpeedZ;   /* 0x6c */
    unsigned char _gap_0x70[20];
    float MinY;   /* 0x84 */
    float MaxY;   /* 0x88 */
    float EdgeMargin;   /* 0x8c */
};
RS3D_CHECK_SIZE(l3d_pl_param, 0x90);
RS3D_CHECK_OFFSET(l3d_pl_param, Name, 0xc);
RS3D_CHECK_OFFSET(l3d_pl_param, position, 0x10);
RS3D_CHECK_OFFSET(l3d_pl_param, rotation, 0x1c);
RS3D_CHECK_OFFSET(l3d_pl_param, WaterLevel, 0x60);
RS3D_CHECK_OFFSET(l3d_pl_param, WaveAmplitude, 0x64);
RS3D_CHECK_OFFSET(l3d_pl_param, WaveSpeedX, 0x68);
RS3D_CHECK_OFFSET(l3d_pl_param, WaveSpeedZ, 0x6c);
RS3D_CHECK_OFFSET(l3d_pl_param, MinY, 0x84);
RS3D_CHECK_OFFSET(l3d_pl_param, MaxY, 0x88);
RS3D_CHECK_OFFSET(l3d_pl_param, EdgeMargin, 0x8c);

struct l3d_probedroid {
    ushort BaseType;   /* 0x0 */
    uchar Cat;   /* 0x2 */
    unsigned char _gap_0x3[3];
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[4];
    char *Name;   /* 0xc */
    hal_vec3 position;   /* 0x10 */
    hal_vec3 rotation;   /* 0x1c */
    hal_vec3 scaling;   /* 0x28 */
    ushort Spheres[12];   /* 0x34 */
    uint Flags;   /* 0x4c */
    unsigned char _gap_0x50[4];
    int MaxHealth;   /* 0x54 */
    unsigned char _gap_0x58[4];
    char *ModelName;   /* 0x5c */
    int ValidateFlag;   /* 0x60 */
    int ValidateCounter;   /* 0x64 */
    int ValidateCount;   /* 0x68 */
    int Health[1];   /* 0x6c */
    l3d_modify DestroyEvent;   /* 0x70 */
    int DestroyEvent_ModCount2;   /* 0x80 */
    int DestroyEvent_ModAmount2;   /* 0x84 */
    int OnMapGrid;   /* 0x88 */
    int HomeNameOffset;   /* 0x8c */
    int Side;   /* 0x90 */
    int Class5Target;   /* 0x94 */
    int TargetClass;   /* 0x98 */
    int TargetClass2;   /* 0x9c */
    float ViewAngle[1];   /* 0xa0 */
    float ViewRange[1];   /* 0xa4 */
    float FireAngle[1];   /* 0xa8 */
    float FireRange[1];   /* 0xac */
    float BurstTime;   /* 0xb0 */
    float PauseTime;   /* 0xb4 */
    float Shots;   /* 0xb8 */
    float Jitter;   /* 0xbc */
    float Spread[1];   /* 0xc0 */
    float WeaponPower;   /* 0xc4 */
};
RS3D_CHECK_SIZE(l3d_probedroid, 0xc8);
RS3D_CHECK_OFFSET(l3d_probedroid, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_probedroid, Cat, 0x2);
RS3D_CHECK_OFFSET(l3d_probedroid, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_probedroid, Name, 0xc);
RS3D_CHECK_OFFSET(l3d_probedroid, position, 0x10);
RS3D_CHECK_OFFSET(l3d_probedroid, rotation, 0x1c);
RS3D_CHECK_OFFSET(l3d_probedroid, scaling, 0x28);
RS3D_CHECK_OFFSET(l3d_probedroid, Spheres, 0x34);
RS3D_CHECK_OFFSET(l3d_probedroid, Flags, 0x4c);
RS3D_CHECK_OFFSET(l3d_probedroid, MaxHealth, 0x54);
RS3D_CHECK_OFFSET(l3d_probedroid, ModelName, 0x5c);
RS3D_CHECK_OFFSET(l3d_probedroid, ValidateFlag, 0x60);
RS3D_CHECK_OFFSET(l3d_probedroid, ValidateCounter, 0x64);
RS3D_CHECK_OFFSET(l3d_probedroid, ValidateCount, 0x68);
RS3D_CHECK_OFFSET(l3d_probedroid, Health, 0x6c);
RS3D_CHECK_OFFSET(l3d_probedroid, DestroyEvent, 0x70);
RS3D_CHECK_OFFSET(l3d_probedroid, DestroyEvent_ModCount2, 0x80);
RS3D_CHECK_OFFSET(l3d_probedroid, DestroyEvent_ModAmount2, 0x84);
RS3D_CHECK_OFFSET(l3d_probedroid, OnMapGrid, 0x88);
RS3D_CHECK_OFFSET(l3d_probedroid, HomeNameOffset, 0x8c);
RS3D_CHECK_OFFSET(l3d_probedroid, Side, 0x90);
RS3D_CHECK_OFFSET(l3d_probedroid, Class5Target, 0x94);
RS3D_CHECK_OFFSET(l3d_probedroid, TargetClass, 0x98);
RS3D_CHECK_OFFSET(l3d_probedroid, TargetClass2, 0x9c);
RS3D_CHECK_OFFSET(l3d_probedroid, ViewAngle, 0xa0);
RS3D_CHECK_OFFSET(l3d_probedroid, ViewRange, 0xa4);
RS3D_CHECK_OFFSET(l3d_probedroid, FireAngle, 0xa8);
RS3D_CHECK_OFFSET(l3d_probedroid, FireRange, 0xac);
RS3D_CHECK_OFFSET(l3d_probedroid, BurstTime, 0xb0);
RS3D_CHECK_OFFSET(l3d_probedroid, PauseTime, 0xb4);
RS3D_CHECK_OFFSET(l3d_probedroid, Shots, 0xb8);
RS3D_CHECK_OFFSET(l3d_probedroid, Jitter, 0xbc);
RS3D_CHECK_OFFSET(l3d_probedroid, Spread, 0xc0);
RS3D_CHECK_OFFSET(l3d_probedroid, WeaponPower, 0xc4);

struct l3d_r_tr_cargo {
    ushort BaseType;   /* 0x0 */
    unsigned char _gap_0x2[4];
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[192];
    int num_lnk_CoachLinks;   /* 0xc8 */
    int lnk_CoachLinks;   /* 0xcc */
};
RS3D_CHECK_SIZE(l3d_r_tr_cargo, 0xd0);
RS3D_CHECK_OFFSET(l3d_r_tr_cargo, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_r_tr_cargo, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_r_tr_cargo, num_lnk_CoachLinks, 0xc8);
RS3D_CHECK_OFFSET(l3d_r_tr_cargo, lnk_CoachLinks, 0xcc);

struct l3d_r_tr_engine {
    ushort BaseType;   /* 0x0 */
    unsigned char _gap_0x2[4];
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[192];
    int VulnerableFlag;   /* 0xc8 */
    int VulnerableCounter;   /* 0xcc */
    int VulnerableCount;   /* 0xd0 */
    int num_lnk_CoachLinks;   /* 0xd4 */
    int lnk_CoachLinks;   /* 0xd8 */
};
RS3D_CHECK_SIZE(l3d_r_tr_engine, 0xdc);
RS3D_CHECK_OFFSET(l3d_r_tr_engine, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_r_tr_engine, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_r_tr_engine, VulnerableFlag, 0xc8);
RS3D_CHECK_OFFSET(l3d_r_tr_engine, VulnerableCounter, 0xcc);
RS3D_CHECK_OFFSET(l3d_r_tr_engine, VulnerableCount, 0xd0);
RS3D_CHECK_OFFSET(l3d_r_tr_engine, num_lnk_CoachLinks, 0xd4);
RS3D_CHECK_OFFSET(l3d_r_tr_engine, lnk_CoachLinks, 0xd8);

struct l3d_radar_marker {
    ushort BaseType;   /* 0x0 */
    unsigned char _gap_0x2[4];
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[4];
    char *Name;   /* 0xc */
    hal_vec3 position;   /* 0x10 */
    unsigned char _gap_0x1c[16];
    l3d_object *Target;   /* 0x2c */
    int ValidateFlag;   /* 0x30 */
    int ValidateCounter;   /* 0x34 */
    int ValidateCount;   /* 0x38 */
    int InvalidateFlag;   /* 0x3c */
    int InvalidateCounter;   /* 0x40 */
    int InvalidateCount;   /* 0x44 */
};
RS3D_CHECK_SIZE(l3d_radar_marker, 0x48);
RS3D_CHECK_OFFSET(l3d_radar_marker, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_radar_marker, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_radar_marker, Name, 0xc);
RS3D_CHECK_OFFSET(l3d_radar_marker, position, 0x10);
RS3D_CHECK_OFFSET(l3d_radar_marker, Target, 0x2c);
RS3D_CHECK_OFFSET(l3d_radar_marker, ValidateFlag, 0x30);
RS3D_CHECK_OFFSET(l3d_radar_marker, ValidateCounter, 0x34);
RS3D_CHECK_OFFSET(l3d_radar_marker, ValidateCount, 0x38);
RS3D_CHECK_OFFSET(l3d_radar_marker, InvalidateFlag, 0x3c);
RS3D_CHECK_OFFSET(l3d_radar_marker, InvalidateCounter, 0x40);
RS3D_CHECK_OFFSET(l3d_radar_marker, InvalidateCount, 0x44);

struct l3d_rdish {
    ushort BaseType;   /* 0x0 */
    uchar Cat;   /* 0x2 */
    unsigned char _gap_0x3[1];
    ushort Index;   /* 0x4 */
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[4];
    char *Name;   /* 0xc */
    hal_vec3 position;   /* 0x10 */
    hal_vec3 rotation;   /* 0x1c */
    hal_vec3 scaling;   /* 0x28 */
    ushort Spheres[12];   /* 0x34 */
    uint Flags;   /* 0x4c */
    unsigned char _gap_0x50[4];
    int MaxHealth;   /* 0x54 */
    unsigned char _gap_0x58[4];
    char *ModelName;   /* 0x5c */
    int ValidateFlag;   /* 0x60 */
    int ValidateCounter;   /* 0x64 */
    int ValidateCount;   /* 0x68 */
    int Health[1];   /* 0x6c */
    l3d_modify DestroyEvent;   /* 0x70 */
    int DestroyEvent_ModCount2;   /* 0x80 */
    int DestroyEvent_ModAmount2;   /* 0x84 */
    int OnMapGrid;   /* 0x88 */
    int Side;   /* 0x8c */
    int Class5Target;   /* 0x90 */
    float TrackingSpeed;   /* 0x94 */
    int SpinOnly;   /* 0x98 */
    int TargetClass;   /* 0x9c */
    float ViewAngle;   /* 0xa0 */
    float ViewRange;   /* 0xa4 */
};
RS3D_CHECK_SIZE(l3d_rdish, 0xa8);
RS3D_CHECK_OFFSET(l3d_rdish, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_rdish, Cat, 0x2);
RS3D_CHECK_OFFSET(l3d_rdish, Index, 0x4);
RS3D_CHECK_OFFSET(l3d_rdish, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_rdish, Name, 0xc);
RS3D_CHECK_OFFSET(l3d_rdish, position, 0x10);
RS3D_CHECK_OFFSET(l3d_rdish, rotation, 0x1c);
RS3D_CHECK_OFFSET(l3d_rdish, scaling, 0x28);
RS3D_CHECK_OFFSET(l3d_rdish, Spheres, 0x34);
RS3D_CHECK_OFFSET(l3d_rdish, Flags, 0x4c);
RS3D_CHECK_OFFSET(l3d_rdish, MaxHealth, 0x54);
RS3D_CHECK_OFFSET(l3d_rdish, ModelName, 0x5c);
RS3D_CHECK_OFFSET(l3d_rdish, ValidateFlag, 0x60);
RS3D_CHECK_OFFSET(l3d_rdish, ValidateCounter, 0x64);
RS3D_CHECK_OFFSET(l3d_rdish, ValidateCount, 0x68);
RS3D_CHECK_OFFSET(l3d_rdish, Health, 0x6c);
RS3D_CHECK_OFFSET(l3d_rdish, DestroyEvent, 0x70);
RS3D_CHECK_OFFSET(l3d_rdish, DestroyEvent_ModCount2, 0x80);
RS3D_CHECK_OFFSET(l3d_rdish, DestroyEvent_ModAmount2, 0x84);
RS3D_CHECK_OFFSET(l3d_rdish, OnMapGrid, 0x88);
RS3D_CHECK_OFFSET(l3d_rdish, Side, 0x8c);
RS3D_CHECK_OFFSET(l3d_rdish, Class5Target, 0x90);
RS3D_CHECK_OFFSET(l3d_rdish, TrackingSpeed, 0x94);
RS3D_CHECK_OFFSET(l3d_rdish, SpinOnly, 0x98);
RS3D_CHECK_OFFSET(l3d_rdish, TargetClass, 0x9c);
RS3D_CHECK_OFFSET(l3d_rdish, ViewAngle, 0xa0);
RS3D_CHECK_OFFSET(l3d_rdish, ViewRange, 0xa4);

struct l3d_shield {
    ushort BaseType;   /* 0x0 */
    uchar Cat;   /* 0x2 */
    unsigned char _gap_0x3[3];
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[4];
    char *Name;   /* 0xc */
    hal_vec3 position;   /* 0x10 */
    hal_vec3 rotation;   /* 0x1c */
    hal_vec3 scaling;   /* 0x28 */
    ushort Spheres[12];   /* 0x34 */
    uint Flags;   /* 0x4c */
    unsigned char _gap_0x50[4];
    int MaxHealth;   /* 0x54 */
    unsigned char _gap_0x58[4];
    char *ModelName;   /* 0x5c */
    int ValidateFlag;   /* 0x60 */
    int ValidateCounter;   /* 0x64 */
    int ValidateCount;   /* 0x68 */
    int OnMapGrid;   /* 0x6c */
    int AltModel;   /* 0x70 */
    int CollapseCounter;   /* 0x74 */
    int CollapseCount;   /* 0x78 */
    int CollapseFlag;   /* 0x7c */
    int CollapseFlagValue;   /* 0x80 */
};
RS3D_CHECK_SIZE(l3d_shield, 0x84);
RS3D_CHECK_OFFSET(l3d_shield, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_shield, Cat, 0x2);
RS3D_CHECK_OFFSET(l3d_shield, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_shield, Name, 0xc);
RS3D_CHECK_OFFSET(l3d_shield, position, 0x10);
RS3D_CHECK_OFFSET(l3d_shield, rotation, 0x1c);
RS3D_CHECK_OFFSET(l3d_shield, scaling, 0x28);
RS3D_CHECK_OFFSET(l3d_shield, Spheres, 0x34);
RS3D_CHECK_OFFSET(l3d_shield, Flags, 0x4c);
RS3D_CHECK_OFFSET(l3d_shield, MaxHealth, 0x54);
RS3D_CHECK_OFFSET(l3d_shield, ModelName, 0x5c);
RS3D_CHECK_OFFSET(l3d_shield, ValidateFlag, 0x60);
RS3D_CHECK_OFFSET(l3d_shield, ValidateCounter, 0x64);
RS3D_CHECK_OFFSET(l3d_shield, ValidateCount, 0x68);
RS3D_CHECK_OFFSET(l3d_shield, OnMapGrid, 0x6c);
RS3D_CHECK_OFFSET(l3d_shield, AltModel, 0x70);
RS3D_CHECK_OFFSET(l3d_shield, CollapseCounter, 0x74);
RS3D_CHECK_OFFSET(l3d_shield, CollapseCount, 0x78);
RS3D_CHECK_OFFSET(l3d_shield, CollapseFlag, 0x7c);
RS3D_CHECK_OFFSET(l3d_shield, CollapseFlagValue, 0x80);

struct l3d_shuttle {
    ushort BaseType;   /* 0x0 */
    uchar Cat;   /* 0x2 */
    unsigned char _gap_0x3[3];
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[4];
    char *Name;   /* 0xc */
    hal_vec3 position;   /* 0x10 */
    hal_vec3 rotation;   /* 0x1c */
    hal_vec3 scaling;   /* 0x28 */
    ushort Spheres[12];   /* 0x34 */
    uint Flags;   /* 0x4c */
    unsigned char _gap_0x50[4];
    int MaxHealth;   /* 0x54 */
    unsigned char _gap_0x58[4];
    char *ModelName;   /* 0x5c */
    int ValidateFlag;   /* 0x60 */
    int ValidateCounter;   /* 0x64 */
    int ValidateCount;   /* 0x68 */
    int Health[1];   /* 0x6c */
    l3d_modify DestroyEvent;   /* 0x70 */
    int DestroyEvent_ModCount2;   /* 0x80 */
    int DestroyEvent_ModAmount2;   /* 0x84 */
    int OnMapGrid;   /* 0x88 */
    int SplineNameOffset;   /* 0x8c */
    float SplineSpeed;   /* 0x90 */
    float SplineOffset;   /* 0x94 */
    float SplineOffsetAngle;   /* 0x98 */
    float SplineStartTime;   /* 0x9c */
    int NoGroundProbes;   /* 0xa0 */
    int NoObjectProbes;   /* 0xa4 */
    int ChaseAggression;   /* 0xa8 */
    float ChaseTurnRate;   /* 0xac */
    int WingsOpen;   /* 0xb0 */
    int StartNoseUp;   /* 0xb4 */
    int LevelFlight;   /* 0xb8 */
    int Side;   /* 0xbc */
    int Class5Target;   /* 0xc0 */
    int TargetClass;   /* 0xc4 */
    float ViewAngle[1];   /* 0xc8 */
    float ViewRange[1];   /* 0xcc */
    float BurstTime;   /* 0xd0 */
    float PauseTime;   /* 0xd4 */
    float Shots;   /* 0xd8 */
    float Jitter;   /* 0xdc */
    float MaxTurn[1];   /* 0xe0 */
};
RS3D_CHECK_SIZE(l3d_shuttle, 0xe4);
RS3D_CHECK_OFFSET(l3d_shuttle, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_shuttle, Cat, 0x2);
RS3D_CHECK_OFFSET(l3d_shuttle, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_shuttle, Name, 0xc);
RS3D_CHECK_OFFSET(l3d_shuttle, position, 0x10);
RS3D_CHECK_OFFSET(l3d_shuttle, rotation, 0x1c);
RS3D_CHECK_OFFSET(l3d_shuttle, scaling, 0x28);
RS3D_CHECK_OFFSET(l3d_shuttle, Spheres, 0x34);
RS3D_CHECK_OFFSET(l3d_shuttle, Flags, 0x4c);
RS3D_CHECK_OFFSET(l3d_shuttle, MaxHealth, 0x54);
RS3D_CHECK_OFFSET(l3d_shuttle, ModelName, 0x5c);
RS3D_CHECK_OFFSET(l3d_shuttle, ValidateFlag, 0x60);
RS3D_CHECK_OFFSET(l3d_shuttle, ValidateCounter, 0x64);
RS3D_CHECK_OFFSET(l3d_shuttle, ValidateCount, 0x68);
RS3D_CHECK_OFFSET(l3d_shuttle, Health, 0x6c);
RS3D_CHECK_OFFSET(l3d_shuttle, DestroyEvent, 0x70);
RS3D_CHECK_OFFSET(l3d_shuttle, DestroyEvent_ModCount2, 0x80);
RS3D_CHECK_OFFSET(l3d_shuttle, DestroyEvent_ModAmount2, 0x84);
RS3D_CHECK_OFFSET(l3d_shuttle, OnMapGrid, 0x88);
RS3D_CHECK_OFFSET(l3d_shuttle, SplineNameOffset, 0x8c);
RS3D_CHECK_OFFSET(l3d_shuttle, SplineSpeed, 0x90);
RS3D_CHECK_OFFSET(l3d_shuttle, SplineOffset, 0x94);
RS3D_CHECK_OFFSET(l3d_shuttle, SplineOffsetAngle, 0x98);
RS3D_CHECK_OFFSET(l3d_shuttle, SplineStartTime, 0x9c);
RS3D_CHECK_OFFSET(l3d_shuttle, NoGroundProbes, 0xa0);
RS3D_CHECK_OFFSET(l3d_shuttle, NoObjectProbes, 0xa4);
RS3D_CHECK_OFFSET(l3d_shuttle, ChaseAggression, 0xa8);
RS3D_CHECK_OFFSET(l3d_shuttle, ChaseTurnRate, 0xac);
RS3D_CHECK_OFFSET(l3d_shuttle, WingsOpen, 0xb0);
RS3D_CHECK_OFFSET(l3d_shuttle, StartNoseUp, 0xb4);
RS3D_CHECK_OFFSET(l3d_shuttle, LevelFlight, 0xb8);
RS3D_CHECK_OFFSET(l3d_shuttle, Side, 0xbc);
RS3D_CHECK_OFFSET(l3d_shuttle, Class5Target, 0xc0);
RS3D_CHECK_OFFSET(l3d_shuttle, TargetClass, 0xc4);
RS3D_CHECK_OFFSET(l3d_shuttle, ViewAngle, 0xc8);
RS3D_CHECK_OFFSET(l3d_shuttle, ViewRange, 0xcc);
RS3D_CHECK_OFFSET(l3d_shuttle, BurstTime, 0xd0);
RS3D_CHECK_OFFSET(l3d_shuttle, PauseTime, 0xd4);
RS3D_CHECK_OFFSET(l3d_shuttle, Shots, 0xd8);
RS3D_CHECK_OFFSET(l3d_shuttle, Jitter, 0xdc);
RS3D_CHECK_OFFSET(l3d_shuttle, MaxTurn, 0xe0);

struct l3d_soundbox {
    ushort BaseType;   /* 0x0 */
    unsigned char _gap_0x2[2];
    ushort Index;   /* 0x4 */
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[4];
    char *Name;   /* 0xc */
    hal_vec3 position;   /* 0x10 */
    unsigned char _gap_0x1c[12];
    hal_vec3 scaling;   /* 0x28 */
    uint Flags;   /* 0x34 */
    unsigned char _gap_0x38[4];
    uint EnterMusic;   /* 0x3c */
    uint Choice1;   /* 0x40 */
    uint Fallback;   /* 0x44 */
    uint LeaveMusic;   /* 0x48 */
    float InnerScale;   /* 0x4c */
    float EnterFadeInTime;   /* 0x50 */
    float EnterFadeOutTime;   /* 0x54 */
    float LeaveFadeInTime;   /* 0x58 */
    float LeaveFadeOutTime;   /* 0x5c */
    float PlayTime;   /* 0x60 */
    int Loops;   /* 0x64 */
    int MaxLoops;   /* 0x68 */
    int Uses;   /* 0x6c */
    float RetriggerDelay;   /* 0x70 */
    uchar Interrupt;   /* 0x74 */
    unsigned char _gap_0x75[3];
    float LeaveTime;   /* 0x78 */
    unsigned char _gap_0x7c[8];
    int ValidateFlag;   /* 0x84 */
    int ValidateFlag_to;   /* 0x88 */
    int ValidateCounter;   /* 0x8c */
    int ValidateCount;   /* 0x90 */
    uchar FlagIndex;   /* 0x94 */
    unsigned char _gap_0x95[3];
    uchar FlagValue;   /* 0x98 */
    unsigned char _gap_0x99[3];
    uchar CounterIndex;   /* 0x9c */
    unsigned char _gap_0x9d[3];
    int CounterLimit;   /* 0xa0 */
    int num_lnk_InnerBoxLinks;   /* 0xa4 */
    int lnk_InnerBoxLinks;   /* 0xa8 */
};
RS3D_CHECK_SIZE(l3d_soundbox, 0xac);
RS3D_CHECK_OFFSET(l3d_soundbox, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_soundbox, Index, 0x4);
RS3D_CHECK_OFFSET(l3d_soundbox, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_soundbox, Name, 0xc);
RS3D_CHECK_OFFSET(l3d_soundbox, position, 0x10);
RS3D_CHECK_OFFSET(l3d_soundbox, scaling, 0x28);
RS3D_CHECK_OFFSET(l3d_soundbox, Flags, 0x34);
RS3D_CHECK_OFFSET(l3d_soundbox, EnterMusic, 0x3c);
RS3D_CHECK_OFFSET(l3d_soundbox, Choice1, 0x40);
RS3D_CHECK_OFFSET(l3d_soundbox, Fallback, 0x44);
RS3D_CHECK_OFFSET(l3d_soundbox, LeaveMusic, 0x48);
RS3D_CHECK_OFFSET(l3d_soundbox, InnerScale, 0x4c);
RS3D_CHECK_OFFSET(l3d_soundbox, EnterFadeInTime, 0x50);
RS3D_CHECK_OFFSET(l3d_soundbox, EnterFadeOutTime, 0x54);
RS3D_CHECK_OFFSET(l3d_soundbox, LeaveFadeInTime, 0x58);
RS3D_CHECK_OFFSET(l3d_soundbox, LeaveFadeOutTime, 0x5c);
RS3D_CHECK_OFFSET(l3d_soundbox, PlayTime, 0x60);
RS3D_CHECK_OFFSET(l3d_soundbox, Loops, 0x64);
RS3D_CHECK_OFFSET(l3d_soundbox, MaxLoops, 0x68);
RS3D_CHECK_OFFSET(l3d_soundbox, Uses, 0x6c);
RS3D_CHECK_OFFSET(l3d_soundbox, RetriggerDelay, 0x70);
RS3D_CHECK_OFFSET(l3d_soundbox, Interrupt, 0x74);
RS3D_CHECK_OFFSET(l3d_soundbox, LeaveTime, 0x78);
RS3D_CHECK_OFFSET(l3d_soundbox, ValidateFlag, 0x84);
RS3D_CHECK_OFFSET(l3d_soundbox, ValidateFlag_to, 0x88);
RS3D_CHECK_OFFSET(l3d_soundbox, ValidateCounter, 0x8c);
RS3D_CHECK_OFFSET(l3d_soundbox, ValidateCount, 0x90);
RS3D_CHECK_OFFSET(l3d_soundbox, FlagIndex, 0x94);
RS3D_CHECK_OFFSET(l3d_soundbox, FlagValue, 0x98);
RS3D_CHECK_OFFSET(l3d_soundbox, CounterIndex, 0x9c);
RS3D_CHECK_OFFSET(l3d_soundbox, CounterLimit, 0xa0);
RS3D_CHECK_OFFSET(l3d_soundbox, num_lnk_InnerBoxLinks, 0xa4);
RS3D_CHECK_OFFSET(l3d_soundbox, lnk_InnerBoxLinks, 0xa8);

struct l3d_speed {
    float Speed;   /* 0x0 */
    int Relative;   /* 0x4 */
    float Time;   /* 0x8 */
};
RS3D_CHECK_SIZE(l3d_speed, 0xc);
RS3D_CHECK_OFFSET(l3d_speed, Speed, 0x0);
RS3D_CHECK_OFFSET(l3d_speed, Relative, 0x4);
RS3D_CHECK_OFFSET(l3d_speed, Time, 0x8);

struct l3d_target {
    int Class;   /* 0x0 */
    int Class2;   /* 0x4 */
    int NameOffset;   /* 0x8 */
    int Weapon;   /* 0xc */
    float Power;   /* 0x10 */
};
RS3D_CHECK_SIZE(l3d_target, 0x14);
RS3D_CHECK_OFFSET(l3d_target, Class, 0x0);
RS3D_CHECK_OFFSET(l3d_target, Class2, 0x4);
RS3D_CHECK_OFFSET(l3d_target, NameOffset, 0x8);
RS3D_CHECK_OFFSET(l3d_target, Weapon, 0xc);
RS3D_CHECK_OFFSET(l3d_target, Power, 0x10);

struct l3d_variance {
    float MaxVariance;   /* 0x0 */
    int Relative;   /* 0x4 */
    float Time;   /* 0x8 */
};
RS3D_CHECK_SIZE(l3d_variance, 0xc);
RS3D_CHECK_OFFSET(l3d_variance, MaxVariance, 0x0);
RS3D_CHECK_OFFSET(l3d_variance, Relative, 0x4);
RS3D_CHECK_OFFSET(l3d_variance, Time, 0x8);

struct l3d_wait {
    float Time;   /* 0x0 */
    int Flag;   /* 0x4 */
    int FlagValue;   /* 0x8 */
    int Counter;   /* 0xc */
    int Count;   /* 0x10 */
};
RS3D_CHECK_SIZE(l3d_wait, 0x14);
RS3D_CHECK_OFFSET(l3d_wait, Time, 0x0);
RS3D_CHECK_OFFSET(l3d_wait, Flag, 0x4);
RS3D_CHECK_OFFSET(l3d_wait, FlagValue, 0x8);
RS3D_CHECK_OFFSET(l3d_wait, Counter, 0xc);
RS3D_CHECK_OFFSET(l3d_wait, Count, 0x10);

union l3d_sphere_data {
    l3d_nupf nupf;
    l3d_speed speed;
    l3d_variance variance;
    l3d_finish finish;
    l3d_target target;
    l3d_wait wait;
    l3d_command command;
    int raw[6];
};
RS3D_CHECK_SIZE(l3d_sphere_data, 0x18);

struct l3d_sphere {
    ushort Type;   /* 0x0 */
    unsigned char _gap_0x2[4];
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[4];
    char *Name;   /* 0xc */
    hal_vec3 Pos;   /* 0x10 */
    float Radius;   /* 0x1c */
    uint Flags;   /* 0x20 */
    unsigned char _gap_0x24[4];
    int ValidateFlag;   /* 0x28 */
    int ValidateCounter;   /* 0x2c */
    int ValidateCount;   /* 0x30 */
    int ModCount;   /* 0x34 */
    int ModAmount;   /* 0x38 */
    int SetFlag;   /* 0x3c */
    int SetFlag_to;   /* 0x40 */
    l3d_sphere_data Data;   /* 0x44 */
};
RS3D_CHECK_SIZE(l3d_sphere, 0x5c);
RS3D_CHECK_OFFSET(l3d_sphere, Type, 0x0);
RS3D_CHECK_OFFSET(l3d_sphere, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_sphere, Name, 0xc);
RS3D_CHECK_OFFSET(l3d_sphere, Pos, 0x10);
RS3D_CHECK_OFFSET(l3d_sphere, Radius, 0x1c);
RS3D_CHECK_OFFSET(l3d_sphere, Flags, 0x20);
RS3D_CHECK_OFFSET(l3d_sphere, ValidateFlag, 0x28);
RS3D_CHECK_OFFSET(l3d_sphere, ValidateCounter, 0x2c);
RS3D_CHECK_OFFSET(l3d_sphere, ValidateCount, 0x30);
RS3D_CHECK_OFFSET(l3d_sphere, ModCount, 0x34);
RS3D_CHECK_OFFSET(l3d_sphere, ModAmount, 0x38);
RS3D_CHECK_OFFSET(l3d_sphere, SetFlag, 0x3c);
RS3D_CHECK_OFFSET(l3d_sphere, SetFlag_to, 0x40);
RS3D_CHECK_OFFSET(l3d_sphere, Data, 0x44);

struct l3d_spline_choice {
    int Type;   /* 0x0 */
    float opt1;   /* 0x4 */
    float opt2;   /* 0x8 */
    int NameOffset;   /* 0xc */
};
RS3D_CHECK_SIZE(l3d_spline_choice, 0x10);
RS3D_CHECK_OFFSET(l3d_spline_choice, Type, 0x0);
RS3D_CHECK_OFFSET(l3d_spline_choice, opt1, 0x4);
RS3D_CHECK_OFFSET(l3d_spline_choice, opt2, 0x8);
RS3D_CHECK_OFFSET(l3d_spline_choice, NameOffset, 0xc);

struct l3d_spline {
    unsigned char _gap_0x0[12];
    char *Name;   /* 0xc */
    hal_vec3 Pos;   /* 0x10 */
    int NumPoints;   /* 0x1c */
    hal_vec3 *Points;   /* 0x20 */
    float Length;   /* 0x24 */
    int NumEvents;   /* 0x28 */
    l3d_spline_event *Events;   /* 0x2c */
    unsigned char _gap_0x30[16];
    int EndReached_ModCount;   /* 0x40 */
    int EndReached_ModAmount;   /* 0x44 */
    int EndReached_SetFlag;   /* 0x48 */
    int EndReached_SetFlag_to;   /* 0x4c */
    int Inverted;   /* 0x50 */
    l3d_spline_choice Choices[8];   /* 0x54 */
    int NumLinks;   /* 0xd4 */
    int LinkOffset;   /* 0xd8 */
};
RS3D_CHECK_SIZE(l3d_spline, 0xdc);
RS3D_CHECK_OFFSET(l3d_spline, Name, 0xc);
RS3D_CHECK_OFFSET(l3d_spline, Pos, 0x10);
RS3D_CHECK_OFFSET(l3d_spline, NumPoints, 0x1c);
RS3D_CHECK_OFFSET(l3d_spline, Points, 0x20);
RS3D_CHECK_OFFSET(l3d_spline, Length, 0x24);
RS3D_CHECK_OFFSET(l3d_spline, NumEvents, 0x28);
RS3D_CHECK_OFFSET(l3d_spline, Events, 0x2c);
RS3D_CHECK_OFFSET(l3d_spline, EndReached_ModCount, 0x40);
RS3D_CHECK_OFFSET(l3d_spline, EndReached_ModAmount, 0x44);
RS3D_CHECK_OFFSET(l3d_spline, EndReached_SetFlag, 0x48);
RS3D_CHECK_OFFSET(l3d_spline, EndReached_SetFlag_to, 0x4c);
RS3D_CHECK_OFFSET(l3d_spline, Inverted, 0x50);
RS3D_CHECK_OFFSET(l3d_spline, Choices, 0x54);
RS3D_CHECK_OFFSET(l3d_spline, NumLinks, 0xd4);
RS3D_CHECK_OFFSET(l3d_spline, LinkOffset, 0xd8);

struct l3d_spline_event {
    float SplinePos;   /* 0x0 */
    unsigned char _gap_0x4[2];
    ushort LinkIdx;   /* 0x6 */
};
RS3D_CHECK_SIZE(l3d_spline_event, 0x8);
RS3D_CHECK_OFFSET(l3d_spline_event, SplinePos, 0x0);
RS3D_CHECK_OFFSET(l3d_spline_event, LinkIdx, 0x6);

struct l3d_state {
    l3d_dat *dat;   /* 0x0 */
    float min_x;   /* 0x4 */
    float min_z;   /* 0x8 */
    float max_x;   /* 0xc */
    float max_z;   /* 0x10 */
    int grid_w;   /* 0x14 */
    int grid_h;   /* 0x18 */
    ushort *map;   /* 0x1c */
};
RS3D_CHECK_SIZE(l3d_state, 0x20);
RS3D_CHECK_OFFSET(l3d_state, dat, 0x0);
RS3D_CHECK_OFFSET(l3d_state, min_x, 0x4);
RS3D_CHECK_OFFSET(l3d_state, min_z, 0x8);
RS3D_CHECK_OFFSET(l3d_state, max_x, 0xc);
RS3D_CHECK_OFFSET(l3d_state, max_z, 0x10);
RS3D_CHECK_OFFSET(l3d_state, grid_w, 0x14);
RS3D_CHECK_OFFSET(l3d_state, grid_h, 0x18);
RS3D_CHECK_OFFSET(l3d_state, map, 0x1c);

struct l3d_static_vars {
    object_inst *inst;   /* 0x0 */
    l3d_object *l3dParam;   /* 0x4 */
    obj_common common;   /* 0x8 */
    int OutOfRangeCount;   /* 0x38 */
    float radius;   /* 0x3c */
    sfx_glow glow;   /* 0x40 */
};
RS3D_CHECK_SIZE(l3d_static_vars, 0x78);
RS3D_CHECK_OFFSET(l3d_static_vars, inst, 0x0);
RS3D_CHECK_OFFSET(l3d_static_vars, l3dParam, 0x4);
RS3D_CHECK_OFFSET(l3d_static_vars, common, 0x8);
RS3D_CHECK_OFFSET(l3d_static_vars, OutOfRangeCount, 0x38);
RS3D_CHECK_OFFSET(l3d_static_vars, radius, 0x3c);
RS3D_CHECK_OFFSET(l3d_static_vars, glow, 0x40);

struct l3d_tdroid {
    ushort BaseType;   /* 0x0 */
    uchar Cat;   /* 0x2 */
    unsigned char _gap_0x3[3];
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[4];
    char *Name;   /* 0xc */
    hal_vec3 position;   /* 0x10 */
    hal_vec3 rotation;   /* 0x1c */
    hal_vec3 scaling;   /* 0x28 */
    ushort Spheres[12];   /* 0x34 */
    uint Flags;   /* 0x4c */
    unsigned char _gap_0x50[4];
    int MaxHealth;   /* 0x54 */
    unsigned char _gap_0x58[4];
    char *ModelName;   /* 0x5c */
    int ValidateFlag;   /* 0x60 */
    int ValidateCounter;   /* 0x64 */
    int ValidateCount;   /* 0x68 */
    int Health[1];   /* 0x6c */
    l3d_modify DestroyEvent;   /* 0x70 */
    int DestroyEvent_ModCount2;   /* 0x80 */
    int DestroyEvent_ModAmount2;   /* 0x84 */
    int OnMapGrid;   /* 0x88 */
    int SplineNameOffset;   /* 0x8c */
    float SplineSpeed[1];   /* 0x90 */
    unsigned char _gap_0x94[12];
    int Side;   /* 0xa0 */
    int Class5Target;   /* 0xa4 */
    int TargetClass;   /* 0xa8 */
    int TargetClass2;   /* 0xac */
    float ViewAngle[1];   /* 0xb0 */
    float ViewRange[1];   /* 0xb4 */
    float TrackingSpeed[1];   /* 0xb8 */
    float FireAngle[1];   /* 0xbc */
    float FireRange[1];   /* 0xc0 */
    float BurstTime;   /* 0xc4 */
    float PauseTime;   /* 0xc8 */
    float Shots;   /* 0xcc */
    float Jitter;   /* 0xd0 */
    float MaxTurn[1];   /* 0xd4 */
};
RS3D_CHECK_SIZE(l3d_tdroid, 0xd8);
RS3D_CHECK_OFFSET(l3d_tdroid, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_tdroid, Cat, 0x2);
RS3D_CHECK_OFFSET(l3d_tdroid, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_tdroid, Name, 0xc);
RS3D_CHECK_OFFSET(l3d_tdroid, position, 0x10);
RS3D_CHECK_OFFSET(l3d_tdroid, rotation, 0x1c);
RS3D_CHECK_OFFSET(l3d_tdroid, scaling, 0x28);
RS3D_CHECK_OFFSET(l3d_tdroid, Spheres, 0x34);
RS3D_CHECK_OFFSET(l3d_tdroid, Flags, 0x4c);
RS3D_CHECK_OFFSET(l3d_tdroid, MaxHealth, 0x54);
RS3D_CHECK_OFFSET(l3d_tdroid, ModelName, 0x5c);
RS3D_CHECK_OFFSET(l3d_tdroid, ValidateFlag, 0x60);
RS3D_CHECK_OFFSET(l3d_tdroid, ValidateCounter, 0x64);
RS3D_CHECK_OFFSET(l3d_tdroid, ValidateCount, 0x68);
RS3D_CHECK_OFFSET(l3d_tdroid, Health, 0x6c);
RS3D_CHECK_OFFSET(l3d_tdroid, DestroyEvent, 0x70);
RS3D_CHECK_OFFSET(l3d_tdroid, DestroyEvent_ModCount2, 0x80);
RS3D_CHECK_OFFSET(l3d_tdroid, DestroyEvent_ModAmount2, 0x84);
RS3D_CHECK_OFFSET(l3d_tdroid, OnMapGrid, 0x88);
RS3D_CHECK_OFFSET(l3d_tdroid, SplineNameOffset, 0x8c);
RS3D_CHECK_OFFSET(l3d_tdroid, SplineSpeed, 0x90);
RS3D_CHECK_OFFSET(l3d_tdroid, Side, 0xa0);
RS3D_CHECK_OFFSET(l3d_tdroid, Class5Target, 0xa4);
RS3D_CHECK_OFFSET(l3d_tdroid, TargetClass, 0xa8);
RS3D_CHECK_OFFSET(l3d_tdroid, TargetClass2, 0xac);
RS3D_CHECK_OFFSET(l3d_tdroid, ViewAngle, 0xb0);
RS3D_CHECK_OFFSET(l3d_tdroid, ViewRange, 0xb4);
RS3D_CHECK_OFFSET(l3d_tdroid, TrackingSpeed, 0xb8);
RS3D_CHECK_OFFSET(l3d_tdroid, FireAngle, 0xbc);
RS3D_CHECK_OFFSET(l3d_tdroid, FireRange, 0xc0);
RS3D_CHECK_OFFSET(l3d_tdroid, BurstTime, 0xc4);
RS3D_CHECK_OFFSET(l3d_tdroid, PauseTime, 0xc8);
RS3D_CHECK_OFFSET(l3d_tdroid, Shots, 0xcc);
RS3D_CHECK_OFFSET(l3d_tdroid, Jitter, 0xd0);
RS3D_CHECK_OFFSET(l3d_tdroid, MaxTurn, 0xd4);

struct l3d_techitem {
    ushort BaseType;   /* 0x0 */
    uchar Cat;   /* 0x2 */
    unsigned char _gap_0x3[3];
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[4];
    char *Name;   /* 0xc */
    hal_vec3 position;   /* 0x10 */
    hal_vec3 rotation;   /* 0x1c */
    hal_vec3 scaling;   /* 0x28 */
    ushort Spheres[12];   /* 0x34 */
    uint Flags;   /* 0x4c */
    unsigned char _gap_0x50[4];
    int MaxHealth;   /* 0x54 */
    unsigned char _gap_0x58[4];
    char *ModelName;   /* 0x5c */
    int ValidateFlag;   /* 0x60 */
    int ValidateCounter;   /* 0x64 */
    int ValidateCount;   /* 0x68 */
    int Upgrade;   /* 0x6c */
    float RiseHeight;   /* 0x70 */
    float RiseSpeed;   /* 0x74 */
    float BobHeight;   /* 0x78 */
    float BobSpeed;   /* 0x7c */
    l3d_modify PickupEvent;   /* 0x80 */
};
RS3D_CHECK_SIZE(l3d_techitem, 0x90);
RS3D_CHECK_OFFSET(l3d_techitem, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_techitem, Cat, 0x2);
RS3D_CHECK_OFFSET(l3d_techitem, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_techitem, Name, 0xc);
RS3D_CHECK_OFFSET(l3d_techitem, position, 0x10);
RS3D_CHECK_OFFSET(l3d_techitem, rotation, 0x1c);
RS3D_CHECK_OFFSET(l3d_techitem, scaling, 0x28);
RS3D_CHECK_OFFSET(l3d_techitem, Spheres, 0x34);
RS3D_CHECK_OFFSET(l3d_techitem, Flags, 0x4c);
RS3D_CHECK_OFFSET(l3d_techitem, MaxHealth, 0x54);
RS3D_CHECK_OFFSET(l3d_techitem, ModelName, 0x5c);
RS3D_CHECK_OFFSET(l3d_techitem, ValidateFlag, 0x60);
RS3D_CHECK_OFFSET(l3d_techitem, ValidateCounter, 0x64);
RS3D_CHECK_OFFSET(l3d_techitem, ValidateCount, 0x68);
RS3D_CHECK_OFFSET(l3d_techitem, Upgrade, 0x6c);
RS3D_CHECK_OFFSET(l3d_techitem, RiseHeight, 0x70);
RS3D_CHECK_OFFSET(l3d_techitem, RiseSpeed, 0x74);
RS3D_CHECK_OFFSET(l3d_techitem, BobHeight, 0x78);
RS3D_CHECK_OFFSET(l3d_techitem, BobSpeed, 0x7c);
RS3D_CHECK_OFFSET(l3d_techitem, PickupEvent, 0x80);

struct l3d_tie {
    ushort BaseType;   /* 0x0 */
    uchar Cat;   /* 0x2 */
    unsigned char _gap_0x3[3];
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[4];
    char *Name;   /* 0xc */
    hal_vec3 position;   /* 0x10 */
    hal_vec3 rotation;   /* 0x1c */
    hal_vec3 scaling;   /* 0x28 */
    ushort Spheres[12];   /* 0x34 */
    uint Flags;   /* 0x4c */
    unsigned char _gap_0x50[4];
    int MaxHealth;   /* 0x54 */
    unsigned char _gap_0x58[4];
    char *ModelName;   /* 0x5c */
    int ValidateFlag;   /* 0x60 */
    int ValidateCounter;   /* 0x64 */
    int ValidateCount;   /* 0x68 */
    int Health[1];   /* 0x6c */
    l3d_modify DestroyEvent;   /* 0x70 */
    int DestroyEvent_ModCount2;   /* 0x80 */
    int DestroyEvent_ModAmount2;   /* 0x84 */
    int OnMapGrid;   /* 0x88 */
    int SplineNameOffset;   /* 0x8c */
    float SplineSpeed[1];   /* 0x90 */
    float SplineVariance;   /* 0x94 */
    float SplineOffset;   /* 0x98 */
    float SplineOffsetAngle;   /* 0x9c */
    float SplineStartTime;   /* 0xa0 */
    int NoGroundProbes;   /* 0xa4 */
    int NoObjectProbes;   /* 0xa8 */
    int ChaseAggression;   /* 0xac */
    float ChaseTurnRate;   /* 0xb0 */
    int Side;   /* 0xb4 */
    int Class5Target;   /* 0xb8 */
    int TargetClass;   /* 0xbc */
    float ViewAngle[1];   /* 0xc0 */
    float ViewRange[1];   /* 0xc4 */
    float FireAngle[1];   /* 0xc8 */
    float FireRange[1];   /* 0xcc */
    float BurstTime;   /* 0xd0 */
    float PauseTime;   /* 0xd4 */
    float Shots;   /* 0xd8 */
    float Jitter;   /* 0xdc */
    float MaxTurn[1];   /* 0xe0 */
    int Bombs[1];   /* 0xe4 */
};
RS3D_CHECK_SIZE(l3d_tie, 0xe8);
RS3D_CHECK_OFFSET(l3d_tie, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_tie, Cat, 0x2);
RS3D_CHECK_OFFSET(l3d_tie, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_tie, Name, 0xc);
RS3D_CHECK_OFFSET(l3d_tie, position, 0x10);
RS3D_CHECK_OFFSET(l3d_tie, rotation, 0x1c);
RS3D_CHECK_OFFSET(l3d_tie, scaling, 0x28);
RS3D_CHECK_OFFSET(l3d_tie, Spheres, 0x34);
RS3D_CHECK_OFFSET(l3d_tie, Flags, 0x4c);
RS3D_CHECK_OFFSET(l3d_tie, MaxHealth, 0x54);
RS3D_CHECK_OFFSET(l3d_tie, ModelName, 0x5c);
RS3D_CHECK_OFFSET(l3d_tie, ValidateFlag, 0x60);
RS3D_CHECK_OFFSET(l3d_tie, ValidateCounter, 0x64);
RS3D_CHECK_OFFSET(l3d_tie, ValidateCount, 0x68);
RS3D_CHECK_OFFSET(l3d_tie, Health, 0x6c);
RS3D_CHECK_OFFSET(l3d_tie, DestroyEvent, 0x70);
RS3D_CHECK_OFFSET(l3d_tie, DestroyEvent_ModCount2, 0x80);
RS3D_CHECK_OFFSET(l3d_tie, DestroyEvent_ModAmount2, 0x84);
RS3D_CHECK_OFFSET(l3d_tie, OnMapGrid, 0x88);
RS3D_CHECK_OFFSET(l3d_tie, SplineNameOffset, 0x8c);
RS3D_CHECK_OFFSET(l3d_tie, SplineSpeed, 0x90);
RS3D_CHECK_OFFSET(l3d_tie, SplineVariance, 0x94);
RS3D_CHECK_OFFSET(l3d_tie, SplineOffset, 0x98);
RS3D_CHECK_OFFSET(l3d_tie, SplineOffsetAngle, 0x9c);
RS3D_CHECK_OFFSET(l3d_tie, SplineStartTime, 0xa0);
RS3D_CHECK_OFFSET(l3d_tie, NoGroundProbes, 0xa4);
RS3D_CHECK_OFFSET(l3d_tie, NoObjectProbes, 0xa8);
RS3D_CHECK_OFFSET(l3d_tie, ChaseAggression, 0xac);
RS3D_CHECK_OFFSET(l3d_tie, ChaseTurnRate, 0xb0);
RS3D_CHECK_OFFSET(l3d_tie, Side, 0xb4);
RS3D_CHECK_OFFSET(l3d_tie, Class5Target, 0xb8);
RS3D_CHECK_OFFSET(l3d_tie, TargetClass, 0xbc);
RS3D_CHECK_OFFSET(l3d_tie, ViewAngle, 0xc0);
RS3D_CHECK_OFFSET(l3d_tie, ViewRange, 0xc4);
RS3D_CHECK_OFFSET(l3d_tie, FireAngle, 0xc8);
RS3D_CHECK_OFFSET(l3d_tie, FireRange, 0xcc);
RS3D_CHECK_OFFSET(l3d_tie, BurstTime, 0xd0);
RS3D_CHECK_OFFSET(l3d_tie, PauseTime, 0xd4);
RS3D_CHECK_OFFSET(l3d_tie, Shots, 0xd8);
RS3D_CHECK_OFFSET(l3d_tie, Jitter, 0xdc);
RS3D_CHECK_OFFSET(l3d_tie, MaxTurn, 0xe0);
RS3D_CHECK_OFFSET(l3d_tie, Bombs, 0xe4);

struct l3d_tr_container {
    ushort BaseType;   /* 0x0 */
    unsigned char _gap_0x2[4];
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[192];
    int num_lnk_CoachLinks;   /* 0xc8 */
    int lnk_CoachLinks;   /* 0xcc */
};
RS3D_CHECK_SIZE(l3d_tr_container, 0xd0);
RS3D_CHECK_OFFSET(l3d_tr_container, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_tr_container, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_tr_container, num_lnk_CoachLinks, 0xc8);
RS3D_CHECK_OFFSET(l3d_tr_container, lnk_CoachLinks, 0xcc);

struct l3d_tr_defense {
    ushort BaseType;   /* 0x0 */
    unsigned char _gap_0x2[4];
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[276];
    int num_lnk_CoachLinks;   /* 0x11c */
    int lnk_CoachLinks;   /* 0x120 */
};
RS3D_CHECK_SIZE(l3d_tr_defense, 0x124);
RS3D_CHECK_OFFSET(l3d_tr_defense, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_tr_defense, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_tr_defense, num_lnk_CoachLinks, 0x11c);
RS3D_CHECK_OFFSET(l3d_tr_defense, lnk_CoachLinks, 0x120);

struct l3d_tr_engine {
    ushort BaseType;   /* 0x0 */
    uchar Cat;   /* 0x2 */
    unsigned char _gap_0x3[3];
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[4];
    char *Name;   /* 0xc */
    hal_vec3 position;   /* 0x10 */
    hal_vec3 rotation;   /* 0x1c */
    hal_vec3 scaling;   /* 0x28 */
    ushort Spheres[12];   /* 0x34 */
    uint Flags;   /* 0x4c */
    unsigned char _gap_0x50[4];
    int MaxHealth;   /* 0x54 */
    unsigned char _gap_0x58[4];
    char *ModelName;   /* 0x5c */
    int ValidateFlag;   /* 0x60 */
    int ValidateCounter;   /* 0x64 */
    int ValidateCount;   /* 0x68 */
    int Health[1];   /* 0x6c */
    l3d_modify DestroyEvent;   /* 0x70 */
    int DestroyEvent_ModCount2;   /* 0x80 */
    int DestroyEvent_ModAmount2;   /* 0x84 */
    int OnMapGrid;   /* 0x88 */
    int SplineNameOffset;   /* 0x8c */
    float SplineSpeed;   /* 0x90 */
    float SplineOffset;   /* 0x94 */
    float SplineOffsetAngle;   /* 0x98 */
    float SplineStartTime;   /* 0x9c */
    float BobHeight;   /* 0xa0 */
    int Side;   /* 0xa4 */
    int Class5Target;   /* 0xa8 */
    l3d_modify DisableEvent;   /* 0xac */
    int DisableEvent_ModCount2;   /* 0xbc */
    int DisableEvent_ModAmount2;   /* 0xc0 */
    int IonHealth[1];   /* 0xc4 */
    int TargetClass;   /* 0xc8 */
    int TargetClass2;   /* 0xcc */
    float ViewAngle[1];   /* 0xd0 */
    float ViewRange[1];   /* 0xd4 */
    float TrackingSpeed[1];   /* 0xd8 */
    float FireAngle[1];   /* 0xdc */
    float FireRange[1];   /* 0xe0 */
    float BurstTime;   /* 0xe4 */
    float PauseTime;   /* 0xe8 */
    float Shots;   /* 0xec */
    float Jitter;   /* 0xf0 */
    float MaxTurn[1];   /* 0xf4 */
    float ViewAngle2[1];   /* 0xf8 */
    float ViewRange2[1];   /* 0xfc */
    float FireAngle2[1];   /* 0x100 */
    float FireRange2[1];   /* 0x104 */
    float MissileBurstTime;   /* 0x108 */
    float MissilePauseTime;   /* 0x10c */
    float MissileShots;   /* 0x110 */
    float MissileJitter;   /* 0x114 */
    unsigned char _gap_0x118[4];
    int VulnerableFlag;   /* 0x11c */
    int VulnerableCounter;   /* 0x120 */
    int VulnerableCount;   /* 0x124 */
    int HatchFlag;   /* 0x128 */
    int HatchCounter;   /* 0x12c */
    int HatchCount;   /* 0x130 */
    int num_lnk_CoachLinks;   /* 0x134 */
    int lnk_CoachLinks;   /* 0x138 */
};
RS3D_CHECK_SIZE(l3d_tr_engine, 0x13c);
RS3D_CHECK_OFFSET(l3d_tr_engine, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_tr_engine, Cat, 0x2);
RS3D_CHECK_OFFSET(l3d_tr_engine, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_tr_engine, Name, 0xc);
RS3D_CHECK_OFFSET(l3d_tr_engine, position, 0x10);
RS3D_CHECK_OFFSET(l3d_tr_engine, rotation, 0x1c);
RS3D_CHECK_OFFSET(l3d_tr_engine, scaling, 0x28);
RS3D_CHECK_OFFSET(l3d_tr_engine, Spheres, 0x34);
RS3D_CHECK_OFFSET(l3d_tr_engine, Flags, 0x4c);
RS3D_CHECK_OFFSET(l3d_tr_engine, MaxHealth, 0x54);
RS3D_CHECK_OFFSET(l3d_tr_engine, ModelName, 0x5c);
RS3D_CHECK_OFFSET(l3d_tr_engine, ValidateFlag, 0x60);
RS3D_CHECK_OFFSET(l3d_tr_engine, ValidateCounter, 0x64);
RS3D_CHECK_OFFSET(l3d_tr_engine, ValidateCount, 0x68);
RS3D_CHECK_OFFSET(l3d_tr_engine, Health, 0x6c);
RS3D_CHECK_OFFSET(l3d_tr_engine, DestroyEvent, 0x70);
RS3D_CHECK_OFFSET(l3d_tr_engine, DestroyEvent_ModCount2, 0x80);
RS3D_CHECK_OFFSET(l3d_tr_engine, DestroyEvent_ModAmount2, 0x84);
RS3D_CHECK_OFFSET(l3d_tr_engine, OnMapGrid, 0x88);
RS3D_CHECK_OFFSET(l3d_tr_engine, SplineNameOffset, 0x8c);
RS3D_CHECK_OFFSET(l3d_tr_engine, SplineSpeed, 0x90);
RS3D_CHECK_OFFSET(l3d_tr_engine, SplineOffset, 0x94);
RS3D_CHECK_OFFSET(l3d_tr_engine, SplineOffsetAngle, 0x98);
RS3D_CHECK_OFFSET(l3d_tr_engine, SplineStartTime, 0x9c);
RS3D_CHECK_OFFSET(l3d_tr_engine, BobHeight, 0xa0);
RS3D_CHECK_OFFSET(l3d_tr_engine, Side, 0xa4);
RS3D_CHECK_OFFSET(l3d_tr_engine, Class5Target, 0xa8);
RS3D_CHECK_OFFSET(l3d_tr_engine, DisableEvent, 0xac);
RS3D_CHECK_OFFSET(l3d_tr_engine, DisableEvent_ModCount2, 0xbc);
RS3D_CHECK_OFFSET(l3d_tr_engine, DisableEvent_ModAmount2, 0xc0);
RS3D_CHECK_OFFSET(l3d_tr_engine, IonHealth, 0xc4);
RS3D_CHECK_OFFSET(l3d_tr_engine, TargetClass, 0xc8);
RS3D_CHECK_OFFSET(l3d_tr_engine, TargetClass2, 0xcc);
RS3D_CHECK_OFFSET(l3d_tr_engine, ViewAngle, 0xd0);
RS3D_CHECK_OFFSET(l3d_tr_engine, ViewRange, 0xd4);
RS3D_CHECK_OFFSET(l3d_tr_engine, TrackingSpeed, 0xd8);
RS3D_CHECK_OFFSET(l3d_tr_engine, FireAngle, 0xdc);
RS3D_CHECK_OFFSET(l3d_tr_engine, FireRange, 0xe0);
RS3D_CHECK_OFFSET(l3d_tr_engine, BurstTime, 0xe4);
RS3D_CHECK_OFFSET(l3d_tr_engine, PauseTime, 0xe8);
RS3D_CHECK_OFFSET(l3d_tr_engine, Shots, 0xec);
RS3D_CHECK_OFFSET(l3d_tr_engine, Jitter, 0xf0);
RS3D_CHECK_OFFSET(l3d_tr_engine, MaxTurn, 0xf4);
RS3D_CHECK_OFFSET(l3d_tr_engine, ViewAngle2, 0xf8);
RS3D_CHECK_OFFSET(l3d_tr_engine, ViewRange2, 0xfc);
RS3D_CHECK_OFFSET(l3d_tr_engine, FireAngle2, 0x100);
RS3D_CHECK_OFFSET(l3d_tr_engine, FireRange2, 0x104);
RS3D_CHECK_OFFSET(l3d_tr_engine, MissileBurstTime, 0x108);
RS3D_CHECK_OFFSET(l3d_tr_engine, MissilePauseTime, 0x10c);
RS3D_CHECK_OFFSET(l3d_tr_engine, MissileShots, 0x110);
RS3D_CHECK_OFFSET(l3d_tr_engine, MissileJitter, 0x114);
RS3D_CHECK_OFFSET(l3d_tr_engine, VulnerableFlag, 0x11c);
RS3D_CHECK_OFFSET(l3d_tr_engine, VulnerableCounter, 0x120);
RS3D_CHECK_OFFSET(l3d_tr_engine, VulnerableCount, 0x124);
RS3D_CHECK_OFFSET(l3d_tr_engine, HatchFlag, 0x128);
RS3D_CHECK_OFFSET(l3d_tr_engine, HatchCounter, 0x12c);
RS3D_CHECK_OFFSET(l3d_tr_engine, HatchCount, 0x130);
RS3D_CHECK_OFFSET(l3d_tr_engine, num_lnk_CoachLinks, 0x134);
RS3D_CHECK_OFFSET(l3d_tr_engine, lnk_CoachLinks, 0x138);

struct l3d_trigger {
    ushort BaseType;   /* 0x0 */
    uchar Cat;   /* 0x2 */
    unsigned char _gap_0x3[1];
    ushort Index;   /* 0x4 */
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[4];
    char *Name;   /* 0xc */
    hal_vec3 position;   /* 0x10 */
    float Radius;   /* 0x1c */
    uint Flags;   /* 0x20 */
    unsigned char _gap_0x24[4];
    int ValidateFlag;   /* 0x28 */
    int ValidateCounter;   /* 0x2c */
    int ValidateCount;   /* 0x30 */
    int IgnoreHeight;   /* 0x34 */
    l3d_modify EnterLeaveEvent[2];   /* 0x38 */
    int ObjectNamesOffset;   /* 0x58 */
};
RS3D_CHECK_SIZE(l3d_trigger, 0x5c);
RS3D_CHECK_OFFSET(l3d_trigger, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_trigger, Cat, 0x2);
RS3D_CHECK_OFFSET(l3d_trigger, Index, 0x4);
RS3D_CHECK_OFFSET(l3d_trigger, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_trigger, Name, 0xc);
RS3D_CHECK_OFFSET(l3d_trigger, position, 0x10);
RS3D_CHECK_OFFSET(l3d_trigger, Radius, 0x1c);
RS3D_CHECK_OFFSET(l3d_trigger, Flags, 0x20);
RS3D_CHECK_OFFSET(l3d_trigger, ValidateFlag, 0x28);
RS3D_CHECK_OFFSET(l3d_trigger, ValidateCounter, 0x2c);
RS3D_CHECK_OFFSET(l3d_trigger, ValidateCount, 0x30);
RS3D_CHECK_OFFSET(l3d_trigger, IgnoreHeight, 0x34);
RS3D_CHECK_OFFSET(l3d_trigger, EnterLeaveEvent, 0x38);
RS3D_CHECK_OFFSET(l3d_trigger, ObjectNamesOffset, 0x58);

struct l3d_trooper {
    ushort BaseType;   /* 0x0 */
    uchar Cat;   /* 0x2 */
    unsigned char _gap_0x3[3];
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[4];
    char *Name;   /* 0xc */
    hal_vec3 position;   /* 0x10 */
    hal_vec3 rotation;   /* 0x1c */
    hal_vec3 scaling;   /* 0x28 */
    ushort Spheres[12];   /* 0x34 */
    uint Flags;   /* 0x4c */
    unsigned char _gap_0x50[4];
    int MaxHealth;   /* 0x54 */
    unsigned char _gap_0x58[4];
    char *ModelName;   /* 0x5c */
    int ValidateFlag;   /* 0x60 */
    int ValidateCounter;   /* 0x64 */
    int ValidateCount;   /* 0x68 */
    int Health[1];   /* 0x6c */
    l3d_modify DestroyEvent;   /* 0x70 */
    int DestroyEvent_ModCount2;   /* 0x80 */
    int DestroyEvent_ModAmount2;   /* 0x84 */
    int OnMapGrid;   /* 0x88 */
    int LinkNameOffset;   /* 0x8c */
    float MoveSpeed;   /* 0x90 */
    float SplineOffset;   /* 0x94 */
    float SplineOffsetAngle;   /* 0x98 */
    float SplineStartTime;   /* 0x9c */
    int Side;   /* 0xa0 */
    int Class5Target;   /* 0xa4 */
    int TargetClass;   /* 0xa8 */
    float ViewAngle[1];   /* 0xac */
    float ViewRange[1];   /* 0xb0 */
    float FireAngle[1];   /* 0xb4 */
    float FireRange[1];   /* 0xb8 */
};
RS3D_CHECK_SIZE(l3d_trooper, 0xbc);
RS3D_CHECK_OFFSET(l3d_trooper, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_trooper, Cat, 0x2);
RS3D_CHECK_OFFSET(l3d_trooper, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_trooper, Name, 0xc);
RS3D_CHECK_OFFSET(l3d_trooper, position, 0x10);
RS3D_CHECK_OFFSET(l3d_trooper, rotation, 0x1c);
RS3D_CHECK_OFFSET(l3d_trooper, scaling, 0x28);
RS3D_CHECK_OFFSET(l3d_trooper, Spheres, 0x34);
RS3D_CHECK_OFFSET(l3d_trooper, Flags, 0x4c);
RS3D_CHECK_OFFSET(l3d_trooper, MaxHealth, 0x54);
RS3D_CHECK_OFFSET(l3d_trooper, ModelName, 0x5c);
RS3D_CHECK_OFFSET(l3d_trooper, ValidateFlag, 0x60);
RS3D_CHECK_OFFSET(l3d_trooper, ValidateCounter, 0x64);
RS3D_CHECK_OFFSET(l3d_trooper, ValidateCount, 0x68);
RS3D_CHECK_OFFSET(l3d_trooper, Health, 0x6c);
RS3D_CHECK_OFFSET(l3d_trooper, DestroyEvent, 0x70);
RS3D_CHECK_OFFSET(l3d_trooper, DestroyEvent_ModCount2, 0x80);
RS3D_CHECK_OFFSET(l3d_trooper, DestroyEvent_ModAmount2, 0x84);
RS3D_CHECK_OFFSET(l3d_trooper, OnMapGrid, 0x88);
RS3D_CHECK_OFFSET(l3d_trooper, LinkNameOffset, 0x8c);
RS3D_CHECK_OFFSET(l3d_trooper, MoveSpeed, 0x90);
RS3D_CHECK_OFFSET(l3d_trooper, SplineOffset, 0x94);
RS3D_CHECK_OFFSET(l3d_trooper, SplineOffsetAngle, 0x98);
RS3D_CHECK_OFFSET(l3d_trooper, SplineStartTime, 0x9c);
RS3D_CHECK_OFFSET(l3d_trooper, Side, 0xa0);
RS3D_CHECK_OFFSET(l3d_trooper, Class5Target, 0xa4);
RS3D_CHECK_OFFSET(l3d_trooper, TargetClass, 0xa8);
RS3D_CHECK_OFFSET(l3d_trooper, ViewAngle, 0xac);
RS3D_CHECK_OFFSET(l3d_trooper, ViewRange, 0xb0);
RS3D_CHECK_OFFSET(l3d_trooper, FireAngle, 0xb4);
RS3D_CHECK_OFFSET(l3d_trooper, FireRange, 0xb8);

struct l3d_wdev {
    ushort BaseType;   /* 0x0 */
    uchar Cat;   /* 0x2 */
    unsigned char _gap_0x3[3];
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[4];
    char *Name;   /* 0xc */
    hal_vec3 position;   /* 0x10 */
    hal_vec3 rotation;   /* 0x1c */
    hal_vec3 scaling;   /* 0x28 */
    ushort Spheres[12];   /* 0x34 */
    uint Flags;   /* 0x4c */
    unsigned char _gap_0x50[4];
    int MaxHealth;   /* 0x54 */
    unsigned char _gap_0x58[4];
    char *ModelName;   /* 0x5c */
    int ValidateFlag;   /* 0x60 */
    int ValidateCounter;   /* 0x64 */
    int ValidateCount;   /* 0x68 */
    int Health[1];   /* 0x6c */
    l3d_modify DestroyEvent;   /* 0x70 */
    int DestroyEvent_ModCount2;   /* 0x80 */
    int DestroyEvent_ModAmount2;   /* 0x84 */
    int OnMapGrid;   /* 0x88 */
    int SplineNameOffset;   /* 0x8c */
    float SplineSpeed;   /* 0x90 */
    float SplineOffset;   /* 0x94 */
    float SplineOffsetAngle;   /* 0x98 */
    float SplineStartTime;   /* 0x9c */
    float SplineHeight;   /* 0xa0 */
    float BobHeight;   /* 0xa4 */
    float BobSpeed;   /* 0xa8 */
    float DamageTiltAngle;   /* 0xac */
    float DamageTiltTime;   /* 0xb0 */
    int Side;   /* 0xb4 */
    int Class5Target;   /* 0xb8 */
    int GeneratorHealth[1];   /* 0xbc */
    l3d_modify GeneratorEvent;   /* 0xc0 */
    int GeneratorEvent_ModCount2;   /* 0xd0 */
    int GeneratorEvent_ModAmount2;   /* 0xd4 */
    float VacuumRange[1];   /* 0xd8 */
    float VacuumAngle[1];   /* 0xdc */
    float VacuumPull[1];   /* 0xe0 */
    int TptNameOffset;   /* 0xe4 */
    int SdhNameOffset;   /* 0xe8 */
    int BtgNameOffset;   /* 0xec */
    int BtmNameOffset;   /* 0xf0 */
    int SptNameOffset;   /* 0xf4 */
};
RS3D_CHECK_SIZE(l3d_wdev, 0xf8);
RS3D_CHECK_OFFSET(l3d_wdev, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_wdev, Cat, 0x2);
RS3D_CHECK_OFFSET(l3d_wdev, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_wdev, Name, 0xc);
RS3D_CHECK_OFFSET(l3d_wdev, position, 0x10);
RS3D_CHECK_OFFSET(l3d_wdev, rotation, 0x1c);
RS3D_CHECK_OFFSET(l3d_wdev, scaling, 0x28);
RS3D_CHECK_OFFSET(l3d_wdev, Spheres, 0x34);
RS3D_CHECK_OFFSET(l3d_wdev, Flags, 0x4c);
RS3D_CHECK_OFFSET(l3d_wdev, MaxHealth, 0x54);
RS3D_CHECK_OFFSET(l3d_wdev, ModelName, 0x5c);
RS3D_CHECK_OFFSET(l3d_wdev, ValidateFlag, 0x60);
RS3D_CHECK_OFFSET(l3d_wdev, ValidateCounter, 0x64);
RS3D_CHECK_OFFSET(l3d_wdev, ValidateCount, 0x68);
RS3D_CHECK_OFFSET(l3d_wdev, Health, 0x6c);
RS3D_CHECK_OFFSET(l3d_wdev, DestroyEvent, 0x70);
RS3D_CHECK_OFFSET(l3d_wdev, DestroyEvent_ModCount2, 0x80);
RS3D_CHECK_OFFSET(l3d_wdev, DestroyEvent_ModAmount2, 0x84);
RS3D_CHECK_OFFSET(l3d_wdev, OnMapGrid, 0x88);
RS3D_CHECK_OFFSET(l3d_wdev, SplineNameOffset, 0x8c);
RS3D_CHECK_OFFSET(l3d_wdev, SplineSpeed, 0x90);
RS3D_CHECK_OFFSET(l3d_wdev, SplineOffset, 0x94);
RS3D_CHECK_OFFSET(l3d_wdev, SplineOffsetAngle, 0x98);
RS3D_CHECK_OFFSET(l3d_wdev, SplineStartTime, 0x9c);
RS3D_CHECK_OFFSET(l3d_wdev, SplineHeight, 0xa0);
RS3D_CHECK_OFFSET(l3d_wdev, BobHeight, 0xa4);
RS3D_CHECK_OFFSET(l3d_wdev, BobSpeed, 0xa8);
RS3D_CHECK_OFFSET(l3d_wdev, DamageTiltAngle, 0xac);
RS3D_CHECK_OFFSET(l3d_wdev, DamageTiltTime, 0xb0);
RS3D_CHECK_OFFSET(l3d_wdev, Side, 0xb4);
RS3D_CHECK_OFFSET(l3d_wdev, Class5Target, 0xb8);
RS3D_CHECK_OFFSET(l3d_wdev, GeneratorHealth, 0xbc);
RS3D_CHECK_OFFSET(l3d_wdev, GeneratorEvent, 0xc0);
RS3D_CHECK_OFFSET(l3d_wdev, GeneratorEvent_ModCount2, 0xd0);
RS3D_CHECK_OFFSET(l3d_wdev, GeneratorEvent_ModAmount2, 0xd4);
RS3D_CHECK_OFFSET(l3d_wdev, VacuumRange, 0xd8);
RS3D_CHECK_OFFSET(l3d_wdev, VacuumAngle, 0xdc);
RS3D_CHECK_OFFSET(l3d_wdev, VacuumPull, 0xe0);
RS3D_CHECK_OFFSET(l3d_wdev, TptNameOffset, 0xe4);
RS3D_CHECK_OFFSET(l3d_wdev, SdhNameOffset, 0xe8);
RS3D_CHECK_OFFSET(l3d_wdev, BtgNameOffset, 0xec);
RS3D_CHECK_OFFSET(l3d_wdev, BtmNameOffset, 0xf0);
RS3D_CHECK_OFFSET(l3d_wdev, SptNameOffset, 0xf4);

struct l3d_wdev_gun {
    ushort BaseType;   /* 0x0 */
    uchar Cat;   /* 0x2 */
    unsigned char _gap_0x3[3];
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[4];
    char *Name;   /* 0xc */
    hal_vec3 position;   /* 0x10 */
    hal_vec3 rotation;   /* 0x1c */
    hal_vec3 scaling;   /* 0x28 */
    ushort Spheres[12];   /* 0x34 */
    uint Flags;   /* 0x4c */
    unsigned char _gap_0x50[16];
    int Health[1];   /* 0x60 */
    l3d_modify DestroyEvent;   /* 0x64 */
    int DestroyEvent_ModCount2;   /* 0x74 */
    int DestroyEvent_ModAmount2;   /* 0x78 */
    int TargetClass;   /* 0x7c */
    int TargetClass2;   /* 0x80 */
    float ViewAngle[1];   /* 0x84 */
    float TrackingSpeed[1];   /* 0x88 */
    float ViewRange[1];   /* 0x8c */
    float FireAngle[1];   /* 0x90 */
    float FireRange[1];   /* 0x94 */
    float BurstTime;   /* 0x98 */
    float PauseTime;   /* 0x9c */
    float Shots;   /* 0xa0 */
    float Jitter;   /* 0xa4 */
    int Missiles[1];   /* 0xa8 */
    int Homing;   /* 0xac */
    int SteerInterval[1];   /* 0xb0 */
    float HeightLimit;   /* 0xb4 */
    float HomingDelay;   /* 0xb8 */
    int ValidateFlag;   /* 0xbc */
    int ValidateCounter;   /* 0xc0 */
    int ValidateCount;   /* 0xc4 */
};
RS3D_CHECK_SIZE(l3d_wdev_gun, 0xc8);
RS3D_CHECK_OFFSET(l3d_wdev_gun, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_wdev_gun, Cat, 0x2);
RS3D_CHECK_OFFSET(l3d_wdev_gun, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_wdev_gun, Name, 0xc);
RS3D_CHECK_OFFSET(l3d_wdev_gun, position, 0x10);
RS3D_CHECK_OFFSET(l3d_wdev_gun, rotation, 0x1c);
RS3D_CHECK_OFFSET(l3d_wdev_gun, scaling, 0x28);
RS3D_CHECK_OFFSET(l3d_wdev_gun, Spheres, 0x34);
RS3D_CHECK_OFFSET(l3d_wdev_gun, Flags, 0x4c);
RS3D_CHECK_OFFSET(l3d_wdev_gun, Health, 0x60);
RS3D_CHECK_OFFSET(l3d_wdev_gun, DestroyEvent, 0x64);
RS3D_CHECK_OFFSET(l3d_wdev_gun, DestroyEvent_ModCount2, 0x74);
RS3D_CHECK_OFFSET(l3d_wdev_gun, DestroyEvent_ModAmount2, 0x78);
RS3D_CHECK_OFFSET(l3d_wdev_gun, TargetClass, 0x7c);
RS3D_CHECK_OFFSET(l3d_wdev_gun, TargetClass2, 0x80);
RS3D_CHECK_OFFSET(l3d_wdev_gun, ViewAngle, 0x84);
RS3D_CHECK_OFFSET(l3d_wdev_gun, TrackingSpeed, 0x88);
RS3D_CHECK_OFFSET(l3d_wdev_gun, ViewRange, 0x8c);
RS3D_CHECK_OFFSET(l3d_wdev_gun, FireAngle, 0x90);
RS3D_CHECK_OFFSET(l3d_wdev_gun, FireRange, 0x94);
RS3D_CHECK_OFFSET(l3d_wdev_gun, BurstTime, 0x98);
RS3D_CHECK_OFFSET(l3d_wdev_gun, PauseTime, 0x9c);
RS3D_CHECK_OFFSET(l3d_wdev_gun, Shots, 0xa0);
RS3D_CHECK_OFFSET(l3d_wdev_gun, Jitter, 0xa4);
RS3D_CHECK_OFFSET(l3d_wdev_gun, Missiles, 0xa8);
RS3D_CHECK_OFFSET(l3d_wdev_gun, Homing, 0xac);
RS3D_CHECK_OFFSET(l3d_wdev_gun, SteerInterval, 0xb0);
RS3D_CHECK_OFFSET(l3d_wdev_gun, HeightLimit, 0xb4);
RS3D_CHECK_OFFSET(l3d_wdev_gun, HomingDelay, 0xb8);
RS3D_CHECK_OFFSET(l3d_wdev_gun, ValidateFlag, 0xbc);
RS3D_CHECK_OFFSET(l3d_wdev_gun, ValidateCounter, 0xc0);
RS3D_CHECK_OFFSET(l3d_wdev_gun, ValidateCount, 0xc4);

struct l3d_wingman {
    ushort BaseType;   /* 0x0 */
    uchar Cat;   /* 0x2 */
    unsigned char _gap_0x3[3];
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[4];
    char *Name;   /* 0xc */
    hal_vec3 position;   /* 0x10 */
    hal_vec3 rotation;   /* 0x1c */
    hal_vec3 scaling;   /* 0x28 */
    ushort Spheres[12];   /* 0x34 */
    uint Flags;   /* 0x4c */
    unsigned char _gap_0x50[4];
    int MaxHealth;   /* 0x54 */
    unsigned char _gap_0x58[4];
    char *ModelName;   /* 0x5c */
    int ValidateFlag;   /* 0x60 */
    int ValidateCounter;   /* 0x64 */
    int ValidateCount;   /* 0x68 */
    int Health[1];   /* 0x6c */
    l3d_modify DestroyEvent;   /* 0x70 */
    int DestroyEvent_ModCount2;   /* 0x80 */
    int DestroyEvent_ModAmount2;   /* 0x84 */
    int OnMapGrid;   /* 0x88 */
    int CraftType;   /* 0x8c */
    int Voice;   /* 0x90 */
    int SplineNameOffset;   /* 0x94 */
    float SplineSpeed;   /* 0x98 */
    float SplineVariance;   /* 0x9c */
    float SplineOffset;   /* 0xa0 */
    float SplineOffsetAngle;   /* 0xa4 */
    float SplineStartTime;   /* 0xa8 */
    int Side;   /* 0xac */
    int Class5Target;   /* 0xb0 */
    int WingsOpen;   /* 0xb4 */
    int TargetClass;   /* 0xb8 */
    int TargetClass2;   /* 0xbc */
    float ViewAngle[1];   /* 0xc0 */
    float ViewRange[1];   /* 0xc4 */
    float FireAngle[1];   /* 0xc8 */
    float FireRange[1];   /* 0xcc */
    float BurstTime;   /* 0xd0 */
    float PauseTime;   /* 0xd4 */
    float Shots;   /* 0xd8 */
    float Jitter;   /* 0xdc */
    float MaxTurn[1];   /* 0xe0 */
};
RS3D_CHECK_SIZE(l3d_wingman, 0xe4);
RS3D_CHECK_OFFSET(l3d_wingman, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_wingman, Cat, 0x2);
RS3D_CHECK_OFFSET(l3d_wingman, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_wingman, Name, 0xc);
RS3D_CHECK_OFFSET(l3d_wingman, position, 0x10);
RS3D_CHECK_OFFSET(l3d_wingman, rotation, 0x1c);
RS3D_CHECK_OFFSET(l3d_wingman, scaling, 0x28);
RS3D_CHECK_OFFSET(l3d_wingman, Spheres, 0x34);
RS3D_CHECK_OFFSET(l3d_wingman, Flags, 0x4c);
RS3D_CHECK_OFFSET(l3d_wingman, MaxHealth, 0x54);
RS3D_CHECK_OFFSET(l3d_wingman, ModelName, 0x5c);
RS3D_CHECK_OFFSET(l3d_wingman, ValidateFlag, 0x60);
RS3D_CHECK_OFFSET(l3d_wingman, ValidateCounter, 0x64);
RS3D_CHECK_OFFSET(l3d_wingman, ValidateCount, 0x68);
RS3D_CHECK_OFFSET(l3d_wingman, Health, 0x6c);
RS3D_CHECK_OFFSET(l3d_wingman, DestroyEvent, 0x70);
RS3D_CHECK_OFFSET(l3d_wingman, DestroyEvent_ModCount2, 0x80);
RS3D_CHECK_OFFSET(l3d_wingman, DestroyEvent_ModAmount2, 0x84);
RS3D_CHECK_OFFSET(l3d_wingman, OnMapGrid, 0x88);
RS3D_CHECK_OFFSET(l3d_wingman, CraftType, 0x8c);
RS3D_CHECK_OFFSET(l3d_wingman, Voice, 0x90);
RS3D_CHECK_OFFSET(l3d_wingman, SplineNameOffset, 0x94);
RS3D_CHECK_OFFSET(l3d_wingman, SplineSpeed, 0x98);
RS3D_CHECK_OFFSET(l3d_wingman, SplineVariance, 0x9c);
RS3D_CHECK_OFFSET(l3d_wingman, SplineOffset, 0xa0);
RS3D_CHECK_OFFSET(l3d_wingman, SplineOffsetAngle, 0xa4);
RS3D_CHECK_OFFSET(l3d_wingman, SplineStartTime, 0xa8);
RS3D_CHECK_OFFSET(l3d_wingman, Side, 0xac);
RS3D_CHECK_OFFSET(l3d_wingman, Class5Target, 0xb0);
RS3D_CHECK_OFFSET(l3d_wingman, WingsOpen, 0xb4);
RS3D_CHECK_OFFSET(l3d_wingman, TargetClass, 0xb8);
RS3D_CHECK_OFFSET(l3d_wingman, TargetClass2, 0xbc);
RS3D_CHECK_OFFSET(l3d_wingman, ViewAngle, 0xc0);
RS3D_CHECK_OFFSET(l3d_wingman, ViewRange, 0xc4);
RS3D_CHECK_OFFSET(l3d_wingman, FireAngle, 0xc8);
RS3D_CHECK_OFFSET(l3d_wingman, FireRange, 0xcc);
RS3D_CHECK_OFFSET(l3d_wingman, BurstTime, 0xd0);
RS3D_CHECK_OFFSET(l3d_wingman, PauseTime, 0xd4);
RS3D_CHECK_OFFSET(l3d_wingman, Shots, 0xd8);
RS3D_CHECK_OFFSET(l3d_wingman, Jitter, 0xdc);
RS3D_CHECK_OFFSET(l3d_wingman, MaxTurn, 0xe0);

struct l3d_yacht {
    ushort BaseType;   /* 0x0 */
    uchar Cat;   /* 0x2 */
    unsigned char _gap_0x3[3];
    ushort ID;   /* 0x6 */
    unsigned char _gap_0x8[4];
    char *Name;   /* 0xc */
    hal_vec3 position;   /* 0x10 */
    hal_vec3 rotation;   /* 0x1c */
    hal_vec3 scaling;   /* 0x28 */
    ushort Spheres[12];   /* 0x34 */
    uint Flags;   /* 0x4c */
    unsigned char _gap_0x50[4];
    int MaxHealth;   /* 0x54 */
    int MaxIonHealth;   /* 0x58 */
    char *ModelName;   /* 0x5c */
    int ValidateFlag;   /* 0x60 */
    int ValidateCounter;   /* 0x64 */
    int ValidateCount;   /* 0x68 */
    int Health[1];   /* 0x6c */
    l3d_modify DestroyEvent;   /* 0x70 */
    int DestroyEvent_ModCount2;   /* 0x80 */
    int DestroyEvent_ModAmount2;   /* 0x84 */
    int OnMapGrid;   /* 0x88 */
    int SplineNameOffset;   /* 0x8c */
    float SplineSpeed;   /* 0x90 */
    float SplineOffset;   /* 0x94 */
    float SplineOffsetAngle;   /* 0x98 */
    float SplineStartTime;   /* 0x9c */
    int StartNoseUp;   /* 0xa0 */
    int Side;   /* 0xa4 */
    int Class5Target;   /* 0xa8 */
    int IonProof;   /* 0xac */
    l3d_modify DisableEvent;   /* 0xb0 */
    int DisableEvent_ModCount2;   /* 0xc0 */
    int DisableEvent_ModAmount2;   /* 0xc4 */
    int IonHealth[1];   /* 0xc8 */
};
RS3D_CHECK_SIZE(l3d_yacht, 0xcc);
RS3D_CHECK_OFFSET(l3d_yacht, BaseType, 0x0);
RS3D_CHECK_OFFSET(l3d_yacht, Cat, 0x2);
RS3D_CHECK_OFFSET(l3d_yacht, ID, 0x6);
RS3D_CHECK_OFFSET(l3d_yacht, Name, 0xc);
RS3D_CHECK_OFFSET(l3d_yacht, position, 0x10);
RS3D_CHECK_OFFSET(l3d_yacht, rotation, 0x1c);
RS3D_CHECK_OFFSET(l3d_yacht, scaling, 0x28);
RS3D_CHECK_OFFSET(l3d_yacht, Spheres, 0x34);
RS3D_CHECK_OFFSET(l3d_yacht, Flags, 0x4c);
RS3D_CHECK_OFFSET(l3d_yacht, MaxHealth, 0x54);
RS3D_CHECK_OFFSET(l3d_yacht, MaxIonHealth, 0x58);
RS3D_CHECK_OFFSET(l3d_yacht, ModelName, 0x5c);
RS3D_CHECK_OFFSET(l3d_yacht, ValidateFlag, 0x60);
RS3D_CHECK_OFFSET(l3d_yacht, ValidateCounter, 0x64);
RS3D_CHECK_OFFSET(l3d_yacht, ValidateCount, 0x68);
RS3D_CHECK_OFFSET(l3d_yacht, Health, 0x6c);
RS3D_CHECK_OFFSET(l3d_yacht, DestroyEvent, 0x70);
RS3D_CHECK_OFFSET(l3d_yacht, DestroyEvent_ModCount2, 0x80);
RS3D_CHECK_OFFSET(l3d_yacht, DestroyEvent_ModAmount2, 0x84);
RS3D_CHECK_OFFSET(l3d_yacht, OnMapGrid, 0x88);
RS3D_CHECK_OFFSET(l3d_yacht, SplineNameOffset, 0x8c);
RS3D_CHECK_OFFSET(l3d_yacht, SplineSpeed, 0x90);
RS3D_CHECK_OFFSET(l3d_yacht, SplineOffset, 0x94);
RS3D_CHECK_OFFSET(l3d_yacht, SplineOffsetAngle, 0x98);
RS3D_CHECK_OFFSET(l3d_yacht, SplineStartTime, 0x9c);
RS3D_CHECK_OFFSET(l3d_yacht, StartNoseUp, 0xa0);
RS3D_CHECK_OFFSET(l3d_yacht, Side, 0xa4);
RS3D_CHECK_OFFSET(l3d_yacht, Class5Target, 0xa8);
RS3D_CHECK_OFFSET(l3d_yacht, IonProof, 0xac);
RS3D_CHECK_OFFSET(l3d_yacht, DisableEvent, 0xb0);
RS3D_CHECK_OFFSET(l3d_yacht, DisableEvent_ModCount2, 0xc0);
RS3D_CHECK_OFFSET(l3d_yacht, DisableEvent_ModAmount2, 0xc4);
RS3D_CHECK_OFFSET(l3d_yacht, IonHealth, 0xc8);

struct layer_pool {
    layer_pool_item *Items;   /* 0x0 */
    ushort NumLayers;   /* 0x4 */
    ushort MaxNumLayers;   /* 0x6 */
};
RS3D_CHECK_SIZE(layer_pool, 0x8);
RS3D_CHECK_OFFSET(layer_pool, Items, 0x0);
RS3D_CHECK_OFFSET(layer_pool, NumLayers, 0x4);
RS3D_CHECK_OFFSET(layer_pool, MaxNumLayers, 0x6);

struct layer_pool_item {
    layer *layer;   /* 0x0 */
    uchar priority;   /* 0x4 */
    uchar visible;   /* 0x5 */
    ushort pad;   /* 0x6 */
};
RS3D_CHECK_SIZE(layer_pool_item, 0x8);
RS3D_CHECK_OFFSET(layer_pool_item, layer, 0x0);
RS3D_CHECK_OFFSET(layer_pool_item, priority, 0x4);
RS3D_CHECK_OFFSET(layer_pool_item, visible, 0x5);
RS3D_CHECK_OFFSET(layer_pool_item, pad, 0x6);

struct level_obj {
    char *Name;   /* 0x0 */
    object_inst *Inst;   /* 0x4 */
    l3d_object *LevelNode;   /* 0x8 */
    hal_vec3 Pos;   /* 0xc */
    hal_vec3 *Rot;   /* 0x18 */
    float Scale;   /* 0x1c */
};
RS3D_CHECK_SIZE(level_obj, 0x20);
RS3D_CHECK_OFFSET(level_obj, Name, 0x0);
RS3D_CHECK_OFFSET(level_obj, Inst, 0x4);
RS3D_CHECK_OFFSET(level_obj, LevelNode, 0x8);
RS3D_CHECK_OFFSET(level_obj, Pos, 0xc);
RS3D_CHECK_OFFSET(level_obj, Rot, 0x18);
RS3D_CHECK_OFFSET(level_obj, Scale, 0x1c);

struct level_param {
    uint field_0x0;   /* 0x0 */
    ushort field_0x4;   /* 0x4 */
    ushort field_0x6;   /* 0x6 */
    uint field_0x8;   /* 0x8 */
    uint terrain_format;   /* 0xc */
    uint field_0x10;   /* 0x10 */
    uint horizon_format_0;   /* 0x14 */
    uint horizon_format_1;   /* 0x18 */
    float sky_y_offset;   /* 0x1c */
    float sky_y_divisor;   /* 0x20 */
    uint horizon_color;   /* 0x24 */
    byte clear_color[3];   /* 0x28 */
    byte pad_0x2b;   /* 0x2b */
    short horizon_y_offset;   /* 0x2c */
    ushort pad_0x2e;   /* 0x2e */
};
RS3D_CHECK_SIZE(level_param, 0x30);
RS3D_CHECK_OFFSET(level_param, field_0x0, 0x0);
RS3D_CHECK_OFFSET(level_param, field_0x4, 0x4);
RS3D_CHECK_OFFSET(level_param, field_0x6, 0x6);
RS3D_CHECK_OFFSET(level_param, field_0x8, 0x8);
RS3D_CHECK_OFFSET(level_param, terrain_format, 0xc);
RS3D_CHECK_OFFSET(level_param, field_0x10, 0x10);
RS3D_CHECK_OFFSET(level_param, horizon_format_0, 0x14);
RS3D_CHECK_OFFSET(level_param, horizon_format_1, 0x18);
RS3D_CHECK_OFFSET(level_param, sky_y_offset, 0x1c);
RS3D_CHECK_OFFSET(level_param, sky_y_divisor, 0x20);
RS3D_CHECK_OFFSET(level_param, horizon_color, 0x24);
RS3D_CHECK_OFFSET(level_param, clear_color, 0x28);
RS3D_CHECK_OFFSET(level_param, pad_0x2b, 0x2b);
RS3D_CHECK_OFFSET(level_param, horizon_y_offset, 0x2c);
RS3D_CHECK_OFFSET(level_param, pad_0x2e, 0x2e);

typedef int __cdecl level_script_hook_fn(void);

typedef level_script_hook_fn *level_script_hook;

typedef int __cdecl level_script_update_fn(float dt);

typedef level_script_update_fn *level_script_update;

struct level_script {
    level_script_hook Init;   /* 0x0 */
    level_script_hook Restart;   /* 0x4 */
    level_script_hook CalculateFriendliesSaved;   /* 0x8 */
    level_script_update CheckComplexObjectives;   /* 0xc */
};
RS3D_CHECK_SIZE(level_script, 0x10);
RS3D_CHECK_OFFSET(level_script, Init, 0x0);
RS3D_CHECK_OFFSET(level_script, Restart, 0x4);
RS3D_CHECK_OFFSET(level_script, CalculateFriendliesSaved, 0x8);
RS3D_CHECK_OFFSET(level_script, CheckComplexObjectives, 0xc);

struct level_stats {
    uint Time;   /* 0x0 */
    uint ShotsFired;   /* 0x4 */
    uint ShotsHit;   /* 0x8 */
    ushort Kills;   /* 0xc */
    uchar FriendliesSaved;   /* 0xe */
    uchar Bonus;   /* 0xf */
};
RS3D_CHECK_SIZE(level_stats, 0x10);
RS3D_CHECK_OFFSET(level_stats, Time, 0x0);
RS3D_CHECK_OFFSET(level_stats, ShotsFired, 0x4);
RS3D_CHECK_OFFSET(level_stats, ShotsHit, 0x8);
RS3D_CHECK_OFFSET(level_stats, Kills, 0xc);
RS3D_CHECK_OFFSET(level_stats, FriendliesSaved, 0xe);
RS3D_CHECK_OFFSET(level_stats, Bonus, 0xf);

struct link {
    link *next;   /* 0x0 */
    link *prev;   /* 0x4 */
    bitmap_clip_rect rects[2];   /* 0x8 */
    index_entry *entry;   /* 0x28 */
    int num_rects;   /* 0x2c */
    uint flags;   /* 0x30 */
    char *text_start;   /* 0x34 */
    char *text_end;   /* 0x38 */
    uint link_color;   /* 0x3c */
    uint hilite_color;   /* 0x40 */
    int link_owner;   /* 0x44 */
};
RS3D_CHECK_SIZE(link, 0x48);
RS3D_CHECK_OFFSET(link, next, 0x0);
RS3D_CHECK_OFFSET(link, prev, 0x4);
RS3D_CHECK_OFFSET(link, rects, 0x8);
RS3D_CHECK_OFFSET(link, entry, 0x28);
RS3D_CHECK_OFFSET(link, num_rects, 0x2c);
RS3D_CHECK_OFFSET(link, flags, 0x30);
RS3D_CHECK_OFFSET(link, text_start, 0x34);
RS3D_CHECK_OFFSET(link, text_end, 0x38);
RS3D_CHECK_OFFSET(link, link_color, 0x3c);
RS3D_CHECK_OFFSET(link, hilite_color, 0x40);
RS3D_CHECK_OFFSET(link, link_owner, 0x44);

struct main_frontend_screen_config {
    ushort Width;   /* 0x0 */
    ushort Height;   /* 0x2 */
    ushort BorderTop;   /* 0x4 */
    ushort BorderBottom;   /* 0x6 */
    uchar Voices;   /* 0x8 */
    uchar Music;   /* 0x9 */
    uchar Sfx;   /* 0xa */
    unsigned char _gap_0xb[1];
    ushort field_0xc;   /* 0xc */
};
RS3D_CHECK_SIZE(main_frontend_screen_config, 0xe);
RS3D_CHECK_OFFSET(main_frontend_screen_config, Width, 0x0);
RS3D_CHECK_OFFSET(main_frontend_screen_config, Height, 0x2);
RS3D_CHECK_OFFSET(main_frontend_screen_config, BorderTop, 0x4);
RS3D_CHECK_OFFSET(main_frontend_screen_config, BorderBottom, 0x6);
RS3D_CHECK_OFFSET(main_frontend_screen_config, Voices, 0x8);
RS3D_CHECK_OFFSET(main_frontend_screen_config, Music, 0x9);
RS3D_CHECK_OFFSET(main_frontend_screen_config, Sfx, 0xa);
RS3D_CHECK_OFFSET(main_frontend_screen_config, field_0xc, 0xc);

struct medal_raw_requirements {
    float MaxTime;   /* 0x0 */
    ushort MinKills;   /* 0x4 */
    ushort MinAccuracy;   /* 0x6 */
    ushort MinFriendliesSaved;   /* 0x8 */
    ushort MinBonus;   /* 0xa */
};
RS3D_CHECK_SIZE(medal_raw_requirements, 0xc);
RS3D_CHECK_OFFSET(medal_raw_requirements, MaxTime, 0x0);
RS3D_CHECK_OFFSET(medal_raw_requirements, MinKills, 0x4);
RS3D_CHECK_OFFSET(medal_raw_requirements, MinAccuracy, 0x6);
RS3D_CHECK_OFFSET(medal_raw_requirements, MinFriendliesSaved, 0x8);
RS3D_CHECK_OFFSET(medal_raw_requirements, MinBonus, 0xa);

struct medal_requirements {
    uint MaxTime;   /* 0x0 */
    ushort MinKills;   /* 0x4 */
    byte MinAccuracy;   /* 0x6 */
    byte MinFriendliesSaved;   /* 0x7 */
    byte MinBonus;   /* 0x8 */
    unsigned char _gap_0x9[3];
};
RS3D_CHECK_SIZE(medal_requirements, 0xc);
RS3D_CHECK_OFFSET(medal_requirements, MaxTime, 0x0);
RS3D_CHECK_OFFSET(medal_requirements, MinKills, 0x4);
RS3D_CHECK_OFFSET(medal_requirements, MinAccuracy, 0x6);
RS3D_CHECK_OFFSET(medal_requirements, MinFriendliesSaved, 0x7);
RS3D_CHECK_OFFSET(medal_requirements, MinBonus, 0x8);

struct memory_request {
    list_node link;   /* 0x0 */
    void *chunk;   /* 0x8 */
    int bytes;   /* 0xc */
    int line;   /* 0x10 */
    char *file;   /* 0x14 */
    int alloc_count;   /* 0x18 */
};
RS3D_CHECK_SIZE(memory_request, 0x1c);
RS3D_CHECK_OFFSET(memory_request, link, 0x0);
RS3D_CHECK_OFFSET(memory_request, chunk, 0x8);
RS3D_CHECK_OFFSET(memory_request, bytes, 0xc);
RS3D_CHECK_OFFSET(memory_request, line, 0x10);
RS3D_CHECK_OFFSET(memory_request, file, 0x14);
RS3D_CHECK_OFFSET(memory_request, alloc_count, 0x18);

typedef void * __cdecl memory_services_alloc_fn(uint bytes, char *file, int line);

typedef void __cdecl memory_services_free_fn(void *ptr, char *file, int line);

typedef void * __cdecl memory_services_realloc_fn(void *ptr, uint bytes, char *file, int line);

struct memory_services {
    memory_services_alloc_fn *alloc;   /* 0x0 */
    memory_services_free_fn *free;   /* 0x4 */
    memory_services_realloc_fn *realloc;   /* 0x8 */
};
RS3D_CHECK_SIZE(memory_services, 0xc);
RS3D_CHECK_OFFSET(memory_services, alloc, 0x0);
RS3D_CHECK_OFFSET(memory_services, free, 0x4);
RS3D_CHECK_OFFSET(memory_services, realloc, 0x8);

struct message_attach_new_msg {
    ushort kind;   /* 0x0 */
    ushort parent;   /* 0x2 */
    obj_common *common;   /* 0x4 */
    hal_vec3 *offset;   /* 0x8 */
    object_inst *inst;   /* 0xc */
    int group;   /* 0x10 */
    ushort flags;   /* 0x14 */
    unsigned char _gap_0x16[2];
};
RS3D_CHECK_SIZE(message_attach_new_msg, 0x18);
RS3D_CHECK_OFFSET(message_attach_new_msg, kind, 0x0);
RS3D_CHECK_OFFSET(message_attach_new_msg, parent, 0x2);
RS3D_CHECK_OFFSET(message_attach_new_msg, common, 0x4);
RS3D_CHECK_OFFSET(message_attach_new_msg, offset, 0x8);
RS3D_CHECK_OFFSET(message_attach_new_msg, inst, 0xc);
RS3D_CHECK_OFFSET(message_attach_new_msg, group, 0x10);
RS3D_CHECK_OFFSET(message_attach_new_msg, flags, 0x14);

struct message_attach_vars {
    obj_common common;   /* 0x0 */
    hal_matrix rel;   /* 0x30 */
    hal_vec3 offset;   /* 0x60 */
    ushort parent;   /* 0x6c */
    ushort watch_group;   /* 0x6e */
    object_inst *inst;   /* 0x70 */
    short group;   /* 0x74 */
    short kind;   /* 0x76 */
    ushort flags;   /* 0x78 */
    unsigned char _gap_0x7a[2];
};
RS3D_CHECK_SIZE(message_attach_vars, 0x7c);
RS3D_CHECK_OFFSET(message_attach_vars, common, 0x0);
RS3D_CHECK_OFFSET(message_attach_vars, rel, 0x30);
RS3D_CHECK_OFFSET(message_attach_vars, offset, 0x60);
RS3D_CHECK_OFFSET(message_attach_vars, parent, 0x6c);
RS3D_CHECK_OFFSET(message_attach_vars, watch_group, 0x6e);
RS3D_CHECK_OFFSET(message_attach_vars, inst, 0x70);
RS3D_CHECK_OFFSET(message_attach_vars, group, 0x74);
RS3D_CHECK_OFFSET(message_attach_vars, kind, 0x76);
RS3D_CHECK_OFFSET(message_attach_vars, flags, 0x78);

typedef int __cdecl message_handler_fn_func(message_obj *obj, ushort msg, void *data);   /* the database's `message_handler_fn` */

typedef message_handler_fn_func *message_handler_fn;

struct message_node {
    message_obj *obj;   /* 0x0 */
    ushort next;   /* 0x4 */
    ushort prev;   /* 0x6 */
};
RS3D_CHECK_SIZE(message_node, 0x8);
RS3D_CHECK_OFFSET(message_node, obj, 0x0);
RS3D_CHECK_OFFSET(message_node, next, 0x4);
RS3D_CHECK_OFFSET(message_node, prev, 0x6);

struct message_obj {
    message_handler_fn handler;   /* 0x0 */
    void *data;   /* 0x4 */
    obj_common *common;   /* 0x8 */
    object_inst *inst;   /* 0xc */
    AI_VARS *ai;   /* 0x10 */
    ushort flags;   /* 0x14 */
    ushort id;   /* 0x16 */
    sbyte umem_slot;   /* 0x18 */
    char priority;   /* 0x19 */
    uchar lock;   /* 0x1a */
    uchar num_groups_member;   /* 0x1b */
    ushort groups_member[16];   /* 0x1c */
};
RS3D_CHECK_SIZE(message_obj, 0x3c);
RS3D_CHECK_OFFSET(message_obj, handler, 0x0);
RS3D_CHECK_OFFSET(message_obj, data, 0x4);
RS3D_CHECK_OFFSET(message_obj, common, 0x8);
RS3D_CHECK_OFFSET(message_obj, inst, 0xc);
RS3D_CHECK_OFFSET(message_obj, ai, 0x10);
RS3D_CHECK_OFFSET(message_obj, flags, 0x14);
RS3D_CHECK_OFFSET(message_obj, id, 0x16);
RS3D_CHECK_OFFSET(message_obj, umem_slot, 0x18);
RS3D_CHECK_OFFSET(message_obj, priority, 0x19);
RS3D_CHECK_OFFSET(message_obj, lock, 0x1a);
RS3D_CHECK_OFFSET(message_obj, num_groups_member, 0x1b);
RS3D_CHECK_OFFSET(message_obj, groups_member, 0x1c);

struct message_omem {
    sbyte top;   /* 0x0 */
    sbyte free_slots[64];   /* 0x1 */
    uchar pad_0x41[3];   /* 0x41 */
    message_omem *prev;   /* 0x44 */
    message_omem *next;   /* 0x48 */
    byte data[8192];   /* 0x4c */
};
RS3D_CHECK_SIZE(message_omem, 0x204c);
RS3D_CHECK_OFFSET(message_omem, top, 0x0);
RS3D_CHECK_OFFSET(message_omem, free_slots, 0x1);
RS3D_CHECK_OFFSET(message_omem, pad_0x41, 0x41);
RS3D_CHECK_OFFSET(message_omem, prev, 0x44);
RS3D_CHECK_OFFSET(message_omem, next, 0x48);
RS3D_CHECK_OFFSET(message_omem, data, 0x4c);

typedef void __cdecl mouse_services_Hide_fn(void);

typedef void __cdecl mouse_services_Read_fn(int *x, int *y, uint *buttons, uint mask);

typedef void __cdecl mouse_services_Restore_fn(void);

typedef int __cdecl mouse_services_SetPointerImage_fn(bitmap *, bitmap_clip_rect *rect, int hot_x, int hot_y);

typedef void __cdecl mouse_services_SetPointer_fn(int shape);

typedef void __cdecl mouse_services_SetXY_fn(int x, int y, int buttons);

typedef void __cdecl mouse_services_Show_fn(void);

typedef void __cdecl mouse_services_WaitButton_fn(int pressed);

struct mouse_services {
    mouse_services_SetXY_fn *SetXY;   /* 0x0 */
    mouse_services_SetPointer_fn *SetPointer;   /* 0x4 */
    mouse_services_SetPointerImage_fn *SetPointerImage;   /* 0x8 */
    mouse_services_Show_fn *Show;   /* 0xc */
    mouse_services_Hide_fn *Hide;   /* 0x10 */
    mouse_services_Restore_fn *Restore;   /* 0x14 */
    mouse_services_Read_fn *Read;   /* 0x18 */
    mouse_services_WaitButton_fn *WaitButton;   /* 0x1c */
};
RS3D_CHECK_SIZE(mouse_services, 0x20);
RS3D_CHECK_OFFSET(mouse_services, SetXY, 0x0);
RS3D_CHECK_OFFSET(mouse_services, SetPointer, 0x4);
RS3D_CHECK_OFFSET(mouse_services, SetPointerImage, 0x8);
RS3D_CHECK_OFFSET(mouse_services, Show, 0xc);
RS3D_CHECK_OFFSET(mouse_services, Hide, 0x10);
RS3D_CHECK_OFFSET(mouse_services, Restore, 0x14);
RS3D_CHECK_OFFSET(mouse_services, Read, 0x18);
RS3D_CHECK_OFFSET(mouse_services, WaitButton, 0x1c);

struct obj_object_type {
    scrobject_services *services;   /* 0x0 */
    char *name;   /* 0x4 */
    char *tag;   /* 0x8 */
};
RS3D_CHECK_SIZE(obj_object_type, 0xc);
RS3D_CHECK_OFFSET(obj_object_type, services, 0x0);
RS3D_CHECK_OFFSET(obj_object_type, name, 0x4);
RS3D_CHECK_OFFSET(obj_object_type, tag, 0x8);

struct object_odir {
    ushort next;   /* 0x0 */
    ushort pad_0x2;   /* 0x2 */
    hob_object *obj;   /* 0x4 */
    hob_file *opkg;   /* 0x8 */
};
RS3D_CHECK_SIZE(struct object_odir, 0xc);
RS3D_CHECK_OFFSET(struct object_odir, next, 0x0);
RS3D_CHECK_OFFSET(struct object_odir, pad_0x2, 0x2);
RS3D_CHECK_OFFSET(struct object_odir, obj, 0x4);
RS3D_CHECK_OFFSET(struct object_odir, opkg, 0x8);

struct object_point_iter {
    char name[6];   /* 0x0 */
    ushort count;   /* 0x6 */
    hob_point_group *next;   /* 0x8 */
};
RS3D_CHECK_SIZE(object_point_iter, 0xc);
RS3D_CHECK_OFFSET(object_point_iter, name, 0x0);
RS3D_CHECK_OFFSET(object_point_iter, count, 0x6);
RS3D_CHECK_OFFSET(object_point_iter, next, 0x8);

struct pageres_page {
    int count;   /* 0x0 */
    bitmap *bitmap;   /* 0x4 */
    byte palette[256][4];   /* 0x8 */
    byte alpha_palette[256][4];   /* 0x408 */
    bitmap_clip_rect cells[1];   /* 0x808 */
};
RS3D_CHECK_SIZE(pageres_page, 0x818);
RS3D_CHECK_OFFSET(pageres_page, count, 0x0);
RS3D_CHECK_OFFSET(pageres_page, bitmap, 0x4);
RS3D_CHECK_OFFSET(pageres_page, palette, 0x8);
RS3D_CHECK_OFFSET(pageres_page, alpha_palette, 0x408);
RS3D_CHECK_OFFSET(pageres_page, cells, 0x808);

struct pageres_pres {
    char tag[4];   /* 0x0 */
    byte field_0x4[6];   /* 0x4 */
    byte width[2];   /* 0xa */
    byte height[2];   /* 0xc */
    byte field_0xe[2];   /* 0xe */
    byte packed_size[4];   /* 0x10 */
    byte size[4];   /* 0x14 */
    byte field_0x18[10];   /* 0x18 */
    byte palette[256][4];   /* 0x22 */
    byte data[1];   /* 0x422 */
};
RS3D_CHECK_SIZE(pageres_pres, 0x423);
RS3D_CHECK_OFFSET(pageres_pres, tag, 0x0);
RS3D_CHECK_OFFSET(pageres_pres, field_0x4, 0x4);
RS3D_CHECK_OFFSET(pageres_pres, width, 0xa);
RS3D_CHECK_OFFSET(pageres_pres, height, 0xc);
RS3D_CHECK_OFFSET(pageres_pres, field_0xe, 0xe);
RS3D_CHECK_OFFSET(pageres_pres, packed_size, 0x10);
RS3D_CHECK_OFFSET(pageres_pres, size, 0x14);
RS3D_CHECK_OFFSET(pageres_pres, field_0x18, 0x18);
RS3D_CHECK_OFFSET(pageres_pres, palette, 0x22);
RS3D_CHECK_OFFSET(pageres_pres, data, 0x422);

struct particle_anim {
    ushort frame_end;   /* 0x0 */
    ushort frame_pos;   /* 0x2 */
    ushort frame_rate;   /* 0x4 */
    ushort color_end;   /* 0x6 */
    ushort color_pos;   /* 0x8 */
    ushort color_rate;   /* 0xa */
};
RS3D_CHECK_SIZE(particle_anim, 0xc);
RS3D_CHECK_OFFSET(particle_anim, frame_end, 0x0);
RS3D_CHECK_OFFSET(particle_anim, frame_pos, 0x2);
RS3D_CHECK_OFFSET(particle_anim, frame_rate, 0x4);
RS3D_CHECK_OFFSET(particle_anim, color_end, 0x6);
RS3D_CHECK_OFFSET(particle_anim, color_pos, 0x8);
RS3D_CHECK_OFFSET(particle_anim, color_rate, 0xa);

struct particle_object {
    ushort id;   /* 0x0 */
    ushort watch;   /* 0x2 */
    float life;   /* 0x4 */
};
RS3D_CHECK_SIZE(particle_object, 0x8);
RS3D_CHECK_OFFSET(particle_object, id, 0x0);
RS3D_CHECK_OFFSET(particle_object, watch, 0x2);
RS3D_CHECK_OFFSET(particle_object, life, 0x4);

union particle_vars {
    particle_anim anim;
    particle_object object;
};
RS3D_CHECK_SIZE(particle_vars, 0xc);

struct particle {
    ushort prev;   /* 0x0 */
    ushort next;   /* 0x2 */
    hal_vec3 pos;   /* 0x4 */
    hal_vec3 vel;   /* 0x10 */
    float life;   /* 0x1c */
    ushort flags;   /* 0x20 */
    ushort field_0x22;   /* 0x22 */
    particle_vars vars;   /* 0x24 */
    short size_rate;   /* 0x30 */
    byte pad_0x32[2];   /* 0x32 */
    sfx_sprite sprite;   /* 0x34 */
    ushort *frames;   /* 0x64 */
    hal_rgba *colors;   /* 0x68 */
};
RS3D_CHECK_SIZE(particle, 0x6c);
RS3D_CHECK_OFFSET(particle, prev, 0x0);
RS3D_CHECK_OFFSET(particle, next, 0x2);
RS3D_CHECK_OFFSET(particle, pos, 0x4);
RS3D_CHECK_OFFSET(particle, vel, 0x10);
RS3D_CHECK_OFFSET(particle, life, 0x1c);
RS3D_CHECK_OFFSET(particle, flags, 0x20);
RS3D_CHECK_OFFSET(particle, field_0x22, 0x22);
RS3D_CHECK_OFFSET(particle, vars, 0x24);
RS3D_CHECK_OFFSET(particle, size_rate, 0x30);
RS3D_CHECK_OFFSET(particle, pad_0x32, 0x32);
RS3D_CHECK_OFFSET(particle, sprite, 0x34);
RS3D_CHECK_OFFSET(particle, frames, 0x64);
RS3D_CHECK_OFFSET(particle, colors, 0x68);

struct particle_desc {
    float cull_radius;   /* 0x0 */
    hal_vec3 pos;   /* 0x4 */
    hal_vec3 velocity;   /* 0x10 */
    float speed_random;   /* 0x1c */
    hal_vec3 dir;   /* 0x20 */
    hal_vec3 side;   /* 0x2c */
    float radius;   /* 0x38 */
    short spread_dir;   /* 0x3c */
    short spread_side;   /* 0x3e */
    float rate;   /* 0x40 */
    float rate_random;   /* 0x44 */
    float rate_decay;   /* 0x48 */
    float life;   /* 0x4c */
    float life_random;   /* 0x50 */
    float drag;   /* 0x54 */
    float field_0x58;   /* 0x58 */
    float field_0x5c;   /* 0x5c */
    message_handler_fn handler;   /* 0x60 */
    ushort *frames;   /* 0x64 */
    hal_rgba *colors;   /* 0x68 */
    uchar num_frames;   /* 0x6c */
    uchar num_colors;   /* 0x6d */
    ushort frame_rate;   /* 0x6e */
    ushort start_size;   /* 0x70 */
    ushort end_size;   /* 0x72 */
    ushort count;   /* 0x74 */
    ushort pad_0x76;   /* 0x76 */
    uint mesh_flags;   /* 0x78 */
    ushort flags;   /* 0x7c */
    ushort field_0x7e;   /* 0x7e */
};
RS3D_CHECK_SIZE(particle_desc, 0x80);
RS3D_CHECK_OFFSET(particle_desc, cull_radius, 0x0);
RS3D_CHECK_OFFSET(particle_desc, pos, 0x4);
RS3D_CHECK_OFFSET(particle_desc, velocity, 0x10);
RS3D_CHECK_OFFSET(particle_desc, speed_random, 0x1c);
RS3D_CHECK_OFFSET(particle_desc, dir, 0x20);
RS3D_CHECK_OFFSET(particle_desc, side, 0x2c);
RS3D_CHECK_OFFSET(particle_desc, radius, 0x38);
RS3D_CHECK_OFFSET(particle_desc, spread_dir, 0x3c);
RS3D_CHECK_OFFSET(particle_desc, spread_side, 0x3e);
RS3D_CHECK_OFFSET(particle_desc, rate, 0x40);
RS3D_CHECK_OFFSET(particle_desc, rate_random, 0x44);
RS3D_CHECK_OFFSET(particle_desc, rate_decay, 0x48);
RS3D_CHECK_OFFSET(particle_desc, life, 0x4c);
RS3D_CHECK_OFFSET(particle_desc, life_random, 0x50);
RS3D_CHECK_OFFSET(particle_desc, drag, 0x54);
RS3D_CHECK_OFFSET(particle_desc, field_0x58, 0x58);
RS3D_CHECK_OFFSET(particle_desc, field_0x5c, 0x5c);
RS3D_CHECK_OFFSET(particle_desc, handler, 0x60);
RS3D_CHECK_OFFSET(particle_desc, frames, 0x64);
RS3D_CHECK_OFFSET(particle_desc, colors, 0x68);
RS3D_CHECK_OFFSET(particle_desc, num_frames, 0x6c);
RS3D_CHECK_OFFSET(particle_desc, num_colors, 0x6d);
RS3D_CHECK_OFFSET(particle_desc, frame_rate, 0x6e);
RS3D_CHECK_OFFSET(particle_desc, start_size, 0x70);
RS3D_CHECK_OFFSET(particle_desc, end_size, 0x72);
RS3D_CHECK_OFFSET(particle_desc, count, 0x74);
RS3D_CHECK_OFFSET(particle_desc, pad_0x76, 0x76);
RS3D_CHECK_OFFSET(particle_desc, mesh_flags, 0x78);
RS3D_CHECK_OFFSET(particle_desc, flags, 0x7c);
RS3D_CHECK_OFFSET(particle_desc, field_0x7e, 0x7e);

struct particle_emitter {
    particle_desc desc;   /* 0x0 */
    hal_node part;   /* 0x80 */
    hal_mesh mesh;   /* 0xcc */
    float emit_accum;   /* 0x110 */
    float elapsed;   /* 0x114 */
    ushort particles;   /* 0x118 */
    ushort pad_0x11a;   /* 0x11a */
    particle_force *attached[3];   /* 0x11c */
    ushort follow;   /* 0x128 */
    ushort pad_0x12a;   /* 0x12a */
    hal_vec3 follow_offset;   /* 0x12c */
    hal_vec3 velocity;   /* 0x138 */
    float velocity_scale;   /* 0x144 */
    uchar dead;   /* 0x148 */
    uchar pad_0x149[3];   /* 0x149 */
};
RS3D_CHECK_SIZE(particle_emitter, 0x14c);
RS3D_CHECK_OFFSET(particle_emitter, desc, 0x0);
RS3D_CHECK_OFFSET(particle_emitter, part, 0x80);
RS3D_CHECK_OFFSET(particle_emitter, mesh, 0xcc);
RS3D_CHECK_OFFSET(particle_emitter, emit_accum, 0x110);
RS3D_CHECK_OFFSET(particle_emitter, elapsed, 0x114);
RS3D_CHECK_OFFSET(particle_emitter, particles, 0x118);
RS3D_CHECK_OFFSET(particle_emitter, pad_0x11a, 0x11a);
RS3D_CHECK_OFFSET(particle_emitter, attached, 0x11c);
RS3D_CHECK_OFFSET(particle_emitter, follow, 0x128);
RS3D_CHECK_OFFSET(particle_emitter, pad_0x12a, 0x12a);
RS3D_CHECK_OFFSET(particle_emitter, follow_offset, 0x12c);
RS3D_CHECK_OFFSET(particle_emitter, velocity, 0x138);
RS3D_CHECK_OFFSET(particle_emitter, velocity_scale, 0x144);
RS3D_CHECK_OFFSET(particle_emitter, dead, 0x148);
RS3D_CHECK_OFFSET(particle_emitter, pad_0x149, 0x149);

struct particle_msg {
    particle_emitter *emitter;   /* 0x0 */
    particle *particle;   /* 0x4 */
    float dt;   /* 0x8 */
    DRAW_MSG *draw;   /* 0xc */
};
RS3D_CHECK_SIZE(particle_msg, 0x10);
RS3D_CHECK_OFFSET(particle_msg, emitter, 0x0);
RS3D_CHECK_OFFSET(particle_msg, particle, 0x4);
RS3D_CHECK_OFFSET(particle_msg, dt, 0x8);
RS3D_CHECK_OFFSET(particle_msg, draw, 0xc);

struct player_craft {
    object_inst *inst;   /* 0x0 */
    obj_common common;   /* 0x4 */
    ushort spheres[64];   /* 0x34 */
    ushort type;   /* 0xb4 */
    ushort obj_id;   /* 0xb6 */
    int player;   /* 0xb8 */
    shadow *shadow;   /* 0xbc */
    float health;   /* 0xc0 */
    float max_health;   /* 0xc4 */
    float shield;   /* 0xc8 */
    hal_vec3 angles;   /* 0xcc */
    float heading_delta;   /* 0xd8 */
    float pitch_delta;   /* 0xdc */
    float roll_delta;   /* 0xe0 */
    float loop_pitch_delta;   /* 0xe4 */
    float speed;   /* 0xe8 */
    float target_speed;   /* 0xec */
    float accel;   /* 0xf0 */
    float decel;   /* 0xf4 */
    float stick_gain;   /* 0xf8 */
    float bank_gain;   /* 0xfc */
    float height;   /* 0x100 */
    float field_0x104;   /* 0x104 */
    float max_altitude;   /* 0x108 */
    float field_0x10c;   /* 0x10c */
    float roll_rate;   /* 0x110 */
    float pitch_rate;   /* 0x114 */
    float heading_rate;   /* 0x118 */
    float field_0x11c;   /* 0x11c */
    float max_bank;   /* 0x120 */
    float max_pitch;   /* 0x124 */
    float steer_dead_zone;   /* 0x128 */
    float pitch_dead_zone;   /* 0x12c */
    float pitch_level_rate;   /* 0x130 */
    float roll_level_rate;   /* 0x134 */
    float hit_roll_kick;   /* 0x138 */
    float hit_roll;   /* 0x13c */
    float hit_roll_decay;   /* 0x140 */
    float field_0x144;   /* 0x144 */
    float hit_pitch_kick;   /* 0x148 */
    float hit_pitch;   /* 0x14c */
    float hit_pitch_decay;   /* 0x150 */
    float field_0x154;   /* 0x154 */
    ushort gun;   /* 0x158 */
    unsigned char _gap_0x15a[2];
    int fire_mode;   /* 0x15c */
    float fire_timer;   /* 0x160 */
    float fire_delay;   /* 0x164 */
    float linked_fire_delay;   /* 0x168 */
    float shot_power;   /* 0x16c */
    float field_0x170;   /* 0x170 */
    float field_0x174;   /* 0x174 */
    uint scnd_type;   /* 0x178 */
    int field_0x17c;   /* 0x17c */
    ushort flags;   /* 0x180 */
    unsigned char _gap_0x182[2];
    float state_timer;   /* 0x184 */
    int field_0x188;   /* 0x188 */
    float crash_timer;   /* 0x18c */
    float boost_timer;   /* 0x190 */
    int field_0x194;   /* 0x194 */
    hal_vec3 ext_velocity;   /* 0x198 */
    hal_vec3 ground_normals[2];   /* 0x1a4 */
    bool ground_normals_set;   /* 0x1bc */
    unsigned char _gap_0x1bd[3];
    int ff_effect;   /* 0x1c0 */
    int ff_effect_type;   /* 0x1c4 */
    int cam_num;   /* 0x1c8 */
    ushort node;   /* 0x1cc */
    unsigned char _gap_0x1ce[58];
    SND_EMITTER wake_snd;   /* 0x208 */
    bool wake_snd_on;   /* 0x24c */
    unsigned char _gap_0x24d[3];
    hal_matrix matrix;   /* 0x250 */
    hal_vec3 hpr;   /* 0x280 */
    unsigned char _gap_0x28c[2];
    ushort cockpit_id;   /* 0x28e */
    int craft;   /* 0x290 */
    int field_0x294;   /* 0x294 */
    int field_0x298;   /* 0x298 */
};
RS3D_CHECK_SIZE(player_craft, 0x29c);
RS3D_CHECK_OFFSET(player_craft, inst, 0x0);
RS3D_CHECK_OFFSET(player_craft, common, 0x4);
RS3D_CHECK_OFFSET(player_craft, spheres, 0x34);
RS3D_CHECK_OFFSET(player_craft, type, 0xb4);
RS3D_CHECK_OFFSET(player_craft, obj_id, 0xb6);
RS3D_CHECK_OFFSET(player_craft, player, 0xb8);
RS3D_CHECK_OFFSET(player_craft, shadow, 0xbc);
RS3D_CHECK_OFFSET(player_craft, health, 0xc0);
RS3D_CHECK_OFFSET(player_craft, max_health, 0xc4);
RS3D_CHECK_OFFSET(player_craft, shield, 0xc8);
RS3D_CHECK_OFFSET(player_craft, angles, 0xcc);
RS3D_CHECK_OFFSET(player_craft, heading_delta, 0xd8);
RS3D_CHECK_OFFSET(player_craft, pitch_delta, 0xdc);
RS3D_CHECK_OFFSET(player_craft, roll_delta, 0xe0);
RS3D_CHECK_OFFSET(player_craft, loop_pitch_delta, 0xe4);
RS3D_CHECK_OFFSET(player_craft, speed, 0xe8);
RS3D_CHECK_OFFSET(player_craft, target_speed, 0xec);
RS3D_CHECK_OFFSET(player_craft, accel, 0xf0);
RS3D_CHECK_OFFSET(player_craft, decel, 0xf4);
RS3D_CHECK_OFFSET(player_craft, stick_gain, 0xf8);
RS3D_CHECK_OFFSET(player_craft, bank_gain, 0xfc);
RS3D_CHECK_OFFSET(player_craft, height, 0x100);
RS3D_CHECK_OFFSET(player_craft, field_0x104, 0x104);
RS3D_CHECK_OFFSET(player_craft, max_altitude, 0x108);
RS3D_CHECK_OFFSET(player_craft, field_0x10c, 0x10c);
RS3D_CHECK_OFFSET(player_craft, roll_rate, 0x110);
RS3D_CHECK_OFFSET(player_craft, pitch_rate, 0x114);
RS3D_CHECK_OFFSET(player_craft, heading_rate, 0x118);
RS3D_CHECK_OFFSET(player_craft, field_0x11c, 0x11c);
RS3D_CHECK_OFFSET(player_craft, max_bank, 0x120);
RS3D_CHECK_OFFSET(player_craft, max_pitch, 0x124);
RS3D_CHECK_OFFSET(player_craft, steer_dead_zone, 0x128);
RS3D_CHECK_OFFSET(player_craft, pitch_dead_zone, 0x12c);
RS3D_CHECK_OFFSET(player_craft, pitch_level_rate, 0x130);
RS3D_CHECK_OFFSET(player_craft, roll_level_rate, 0x134);
RS3D_CHECK_OFFSET(player_craft, hit_roll_kick, 0x138);
RS3D_CHECK_OFFSET(player_craft, hit_roll, 0x13c);
RS3D_CHECK_OFFSET(player_craft, hit_roll_decay, 0x140);
RS3D_CHECK_OFFSET(player_craft, field_0x144, 0x144);
RS3D_CHECK_OFFSET(player_craft, hit_pitch_kick, 0x148);
RS3D_CHECK_OFFSET(player_craft, hit_pitch, 0x14c);
RS3D_CHECK_OFFSET(player_craft, hit_pitch_decay, 0x150);
RS3D_CHECK_OFFSET(player_craft, field_0x154, 0x154);
RS3D_CHECK_OFFSET(player_craft, gun, 0x158);
RS3D_CHECK_OFFSET(player_craft, fire_mode, 0x15c);
RS3D_CHECK_OFFSET(player_craft, fire_timer, 0x160);
RS3D_CHECK_OFFSET(player_craft, fire_delay, 0x164);
RS3D_CHECK_OFFSET(player_craft, linked_fire_delay, 0x168);
RS3D_CHECK_OFFSET(player_craft, shot_power, 0x16c);
RS3D_CHECK_OFFSET(player_craft, field_0x170, 0x170);
RS3D_CHECK_OFFSET(player_craft, field_0x174, 0x174);
RS3D_CHECK_OFFSET(player_craft, scnd_type, 0x178);
RS3D_CHECK_OFFSET(player_craft, field_0x17c, 0x17c);
RS3D_CHECK_OFFSET(player_craft, flags, 0x180);
RS3D_CHECK_OFFSET(player_craft, state_timer, 0x184);
RS3D_CHECK_OFFSET(player_craft, field_0x188, 0x188);
RS3D_CHECK_OFFSET(player_craft, crash_timer, 0x18c);
RS3D_CHECK_OFFSET(player_craft, boost_timer, 0x190);
RS3D_CHECK_OFFSET(player_craft, field_0x194, 0x194);
RS3D_CHECK_OFFSET(player_craft, ext_velocity, 0x198);
RS3D_CHECK_OFFSET(player_craft, ground_normals, 0x1a4);
RS3D_CHECK_OFFSET(player_craft, ground_normals_set, 0x1bc);
RS3D_CHECK_OFFSET(player_craft, ff_effect, 0x1c0);
RS3D_CHECK_OFFSET(player_craft, ff_effect_type, 0x1c4);
RS3D_CHECK_OFFSET(player_craft, cam_num, 0x1c8);
RS3D_CHECK_OFFSET(player_craft, node, 0x1cc);
RS3D_CHECK_OFFSET(player_craft, wake_snd, 0x208);
RS3D_CHECK_OFFSET(player_craft, wake_snd_on, 0x24c);
RS3D_CHECK_OFFSET(player_craft, matrix, 0x250);
RS3D_CHECK_OFFSET(player_craft, hpr, 0x280);
RS3D_CHECK_OFFSET(player_craft, cockpit_id, 0x28e);
RS3D_CHECK_OFFSET(player_craft, craft, 0x290);
RS3D_CHECK_OFFSET(player_craft, field_0x294, 0x294);
RS3D_CHECK_OFFSET(player_craft, field_0x298, 0x298);

struct player_info {
    uchar active;   /* 0x0 */
    unsigned char _gap_0x1[1];
    ushort craft_id;   /* 0x2 */
    player_craft craft;   /* 0x4 */
};
RS3D_CHECK_SIZE(player_info, 0x2a0);
RS3D_CHECK_OFFSET(player_info, active, 0x0);
RS3D_CHECK_OFFSET(player_info, craft_id, 0x2);
RS3D_CHECK_OFFSET(player_info, craft, 0x4);

struct polyglot_context {
    char *text;   /* 0x0 */
    char **keys;   /* 0x4 */
    int count;   /* 0x8 */
    int mode;   /* 0xc */
};
RS3D_CHECK_SIZE(polyglot_context, 0x10);
RS3D_CHECK_OFFSET(polyglot_context, text, 0x0);
RS3D_CHECK_OFFSET(polyglot_context, keys, 0x4);
RS3D_CHECK_OFFSET(polyglot_context, count, 0x8);
RS3D_CHECK_OFFSET(polyglot_context, mode, 0xc);

typedef void __cdecl polyglot_services_close_fn(void **ctx);

typedef int __cdecl polyglot_services_open_fn(void **ctx, char *filename);

typedef int __cdecl polyglot_services_set_fn(void *ctx, int what, int value);

typedef char * __cdecl polyglot_services_translate_fn(void *ctx, char *text);

struct polyglot_services {
    polyglot_services_open_fn *open;   /* 0x0 */
    polyglot_services_close_fn *close;   /* 0x4 */
    polyglot_services_translate_fn *translate;   /* 0x8 */
    polyglot_services_set_fn *set;   /* 0xc */
};
RS3D_CHECK_SIZE(polyglot_services, 0x10);
RS3D_CHECK_OFFSET(polyglot_services, open, 0x0);
RS3D_CHECK_OFFSET(polyglot_services, close, 0x4);
RS3D_CHECK_OFFSET(polyglot_services, translate, 0x8);
RS3D_CHECK_OFFSET(polyglot_services, set, 0xc);

struct radar_blip {
    ushort pixel;   /* 0x0 */
    uchar saved[4];   /* 0x2 */
};
RS3D_CHECK_SIZE(radar_blip, 0x6);
RS3D_CHECK_OFFSET(radar_blip, pixel, 0x0);
RS3D_CHECK_OFFSET(radar_blip, saved, 0x2);

struct radar_vars {
    uchar pixels[2048];   /* 0x0 */
    hal_material_desc material;   /* 0x800 */
    hal_tex_info tex;   /* 0x824 */
    ushort disp_mat;   /* 0x858 */
    ushort rdir_mat;   /* 0x85a */
    short center_x;   /* 0x85c */
    short center_z;   /* 0x85e */
    hal_matrix matrix;   /* 0x860 */
    hal_node part;   /* 0x890 */
    hal_mesh mesh;   /* 0x8dc */
    hal_prim_group facelist;   /* 0x920 */
    hal_vec3s vertices[22];   /* 0x930 */
    hal_tri faces[16];   /* 0x9e0 */
    radar_blip blips[64];   /* 0xc20 */
    ushort num_blips;   /* 0xda0 */
    ushort pad_0xda2;   /* 0xda2 */
    float pointer_angle;   /* 0xda4 */
    float pointer_width;   /* 0xda8 */
    float pointer_strength;   /* 0xdac */
    short target_marker;   /* 0xdb0 */
    ushort pad_0xdb2;   /* 0xdb2 */
    float target_timer;   /* 0xdb4 */
    uchar has_cockpit;   /* 0xdb8 */
    uchar pad_0xdb9[3];   /* 0xdb9 */
};
RS3D_CHECK_SIZE(radar_vars, 0xdbc);
RS3D_CHECK_OFFSET(radar_vars, pixels, 0x0);
RS3D_CHECK_OFFSET(radar_vars, material, 0x800);
RS3D_CHECK_OFFSET(radar_vars, tex, 0x824);
RS3D_CHECK_OFFSET(radar_vars, disp_mat, 0x858);
RS3D_CHECK_OFFSET(radar_vars, rdir_mat, 0x85a);
RS3D_CHECK_OFFSET(radar_vars, center_x, 0x85c);
RS3D_CHECK_OFFSET(radar_vars, center_z, 0x85e);
RS3D_CHECK_OFFSET(radar_vars, matrix, 0x860);
RS3D_CHECK_OFFSET(radar_vars, part, 0x890);
RS3D_CHECK_OFFSET(radar_vars, mesh, 0x8dc);
RS3D_CHECK_OFFSET(radar_vars, facelist, 0x920);
RS3D_CHECK_OFFSET(radar_vars, vertices, 0x930);
RS3D_CHECK_OFFSET(radar_vars, faces, 0x9e0);
RS3D_CHECK_OFFSET(radar_vars, blips, 0xc20);
RS3D_CHECK_OFFSET(radar_vars, num_blips, 0xda0);
RS3D_CHECK_OFFSET(radar_vars, pad_0xda2, 0xda2);
RS3D_CHECK_OFFSET(radar_vars, pointer_angle, 0xda4);
RS3D_CHECK_OFFSET(radar_vars, pointer_width, 0xda8);
RS3D_CHECK_OFFSET(radar_vars, pointer_strength, 0xdac);
RS3D_CHECK_OFFSET(radar_vars, target_marker, 0xdb0);
RS3D_CHECK_OFFSET(radar_vars, pad_0xdb2, 0xdb2);
RS3D_CHECK_OFFSET(radar_vars, target_timer, 0xdb4);
RS3D_CHECK_OFFSET(radar_vars, has_cockpit, 0xdb8);
RS3D_CHECK_OFFSET(radar_vars, pad_0xdb9, 0xdb9);

typedef void __cdecl readanim_services_Close_fn(void **handle);

typedef int __cdecl readanim_services_GetFrame_fn(void *handle, bitmap *, uint *palette);

typedef int __cdecl readanim_services_GetInfo_fn(void *handle, int *width, int *height, int *speed, int *format, int *frames);

typedef char * __cdecl readanim_services_Info_fn(int what);

typedef int __cdecl readanim_services_Load_fn(bitmap *, uint *palette, char *filename);

typedef int __cdecl readanim_services_Open_fn(void **handle, char *filename);

typedef int __cdecl readanim_services_Recognize_fn(char *filename, int pass);

struct readanim_services {
    readanim_services_Info_fn *Info;   /* 0x0 */
    readanim_services_Open_fn *Open;   /* 0x4 */
    readanim_services_Close_fn *Close;   /* 0x8 */
    readanim_services_GetInfo_fn *GetInfo;   /* 0xc */
    readanim_services_GetFrame_fn *GetFrame;   /* 0x10 */
    readanim_services_Load_fn *Load;   /* 0x14 */
    readanim_services_Recognize_fn *Recognize;   /* 0x18 */
};
RS3D_CHECK_SIZE(readanim_services, 0x1c);
RS3D_CHECK_OFFSET(readanim_services, Info, 0x0);
RS3D_CHECK_OFFSET(readanim_services, Open, 0x4);
RS3D_CHECK_OFFSET(readanim_services, Close, 0x8);
RS3D_CHECK_OFFSET(readanim_services, GetInfo, 0xc);
RS3D_CHECK_OFFSET(readanim_services, GetFrame, 0x10);
RS3D_CHECK_OFFSET(readanim_services, Load, 0x14);
RS3D_CHECK_OFFSET(readanim_services, Recognize, 0x18);

typedef int __cdecl registry_services_read_data_fn(char *name, void *data, int size);

typedef int __cdecl registry_services_read_string_fn(char *name, char *buf, int size);

typedef int __cdecl registry_services_read_value_fn(char *name);

typedef void __cdecl registry_services_set_entry_fn(char *software, char *company, char *product, char *version);

typedef int __cdecl registry_services_write_data_fn(char *name, void *data, int size);

typedef int __cdecl registry_services_write_string_fn(char *name, char *str);

typedef int __cdecl registry_services_write_value_fn(char *name, int value);

struct registry_services {
    registry_services_set_entry_fn *set_entry;   /* 0x0 */
    registry_services_read_value_fn *read_value;   /* 0x4 */
    registry_services_write_value_fn *write_value;   /* 0x8 */
    registry_services_read_data_fn *read_data;   /* 0xc */
    registry_services_write_data_fn *write_data;   /* 0x10 */
    registry_services_read_string_fn *read_string;   /* 0x14 */
    registry_services_write_string_fn *write_string;   /* 0x18 */
};
RS3D_CHECK_SIZE(registry_services, 0x1c);
RS3D_CHECK_OFFSET(registry_services, set_entry, 0x0);
RS3D_CHECK_OFFSET(registry_services, read_value, 0x4);
RS3D_CHECK_OFFSET(registry_services, write_value, 0x8);
RS3D_CHECK_OFFSET(registry_services, read_data, 0xc);
RS3D_CHECK_OFFSET(registry_services, write_data, 0x10);
RS3D_CHECK_OFFSET(registry_services, read_string, 0x14);
RS3D_CHECK_OFFSET(registry_services, write_string, 0x18);

typedef void __cdecl resource_services_free_fn(void **data);

typedef int __cdecl resource_services_load_fn(void **data, int *size, char *name);

struct resource_services {
    resource_services_load_fn *load;   /* 0x0 */
    resource_services_free_fn *free;   /* 0x4 */
};
RS3D_CHECK_SIZE(resource_services, 0x8);
RS3D_CHECK_OFFSET(resource_services, load, 0x0);
RS3D_CHECK_OFFSET(resource_services, free, 0x4);

struct rogue_keyboard_event {
    int key;   /* 0x0 */
    int scancode;   /* 0x4 */
};
RS3D_CHECK_SIZE(rogue_keyboard_event, 0x8);
RS3D_CHECK_OFFSET(rogue_keyboard_event, key, 0x0);
RS3D_CHECK_OFFSET(rogue_keyboard_event, scancode, 0x4);

struct rogue_keyboard_key {
    int scancode;   /* 0x0 */
    char *name;   /* 0x4 */
};
RS3D_CHECK_SIZE(rogue_keyboard_key, 0x8);
RS3D_CHECK_OFFSET(rogue_keyboard_key, scancode, 0x0);
RS3D_CHECK_OFFSET(rogue_keyboard_key, name, 0x4);

struct rsFoovars {
    obj_common common;   /* 0x0 */
    object_inst *inst;   /* 0x30 */
    hal_node *tnode_Body;   /* 0x34 */
    hal_node *tnode_Guns;   /* 0x38 */
    hob_tnode *node_Body;   /* 0x3c */
    hob_tnode *node_Guns;   /* 0x40 */
    float scale;   /* 0x44 */
    float BodyYaw;   /* 0x48 */
    float BodyPitch;   /* 0x4c */
    float RecoilTime;   /* 0x50 */
    float RecoilAmount;   /* 0x54 */
    float FireDelay;   /* 0x58 */
    uchar NextGun;   /* 0x5c */
    unsigned char _gap_0x5d[3];
    float Speed;   /* 0x60 */
    float BrakeTime;   /* 0x64 */
    float TargetYaw;   /* 0x68 */
    float TargetPitch;   /* 0x6c */
    ushort field_0x70;   /* 0x70 */
    ushort obj_id;   /* 0x72 */
    hal_animset *AnimationData[3];   /* 0x74 */
    int AnimationObjectHandle;   /* 0x80 */
    uint AnimationHandle;   /* 0x84 */
    float AnimationPhase;   /* 0x88 */
    float AnimationDuration;   /* 0x8c */
    float AnimationRate;   /* 0x90 */
    uchar field_0x94[11];   /* 0x94 */
    uchar field_0x9f;   /* 0x9f */
    short anim_type;   /* 0xa0 */
    bool BlockedAhead;   /* 0xa2 */
    bool BlockedBehind;   /* 0xa3 */
    camera_desc *CamCopy;   /* 0xa4 */
    ushort field_0xa8;   /* 0xa8 */
    bool StepBPlayed;   /* 0xaa */
    bool StepAPlayed;   /* 0xab */
    ushort HeadId;   /* 0xac */
    bool Settling;   /* 0xae */
    bool restore_flag;   /* 0xaf */
    float health;   /* 0xb0 */
};
RS3D_CHECK_SIZE(rsFoovars, 0xb4);
RS3D_CHECK_OFFSET(rsFoovars, common, 0x0);
RS3D_CHECK_OFFSET(rsFoovars, inst, 0x30);
RS3D_CHECK_OFFSET(rsFoovars, tnode_Body, 0x34);
RS3D_CHECK_OFFSET(rsFoovars, tnode_Guns, 0x38);
RS3D_CHECK_OFFSET(rsFoovars, node_Body, 0x3c);
RS3D_CHECK_OFFSET(rsFoovars, node_Guns, 0x40);
RS3D_CHECK_OFFSET(rsFoovars, scale, 0x44);
RS3D_CHECK_OFFSET(rsFoovars, BodyYaw, 0x48);
RS3D_CHECK_OFFSET(rsFoovars, BodyPitch, 0x4c);
RS3D_CHECK_OFFSET(rsFoovars, RecoilTime, 0x50);
RS3D_CHECK_OFFSET(rsFoovars, RecoilAmount, 0x54);
RS3D_CHECK_OFFSET(rsFoovars, FireDelay, 0x58);
RS3D_CHECK_OFFSET(rsFoovars, NextGun, 0x5c);
RS3D_CHECK_OFFSET(rsFoovars, Speed, 0x60);
RS3D_CHECK_OFFSET(rsFoovars, BrakeTime, 0x64);
RS3D_CHECK_OFFSET(rsFoovars, TargetYaw, 0x68);
RS3D_CHECK_OFFSET(rsFoovars, TargetPitch, 0x6c);
RS3D_CHECK_OFFSET(rsFoovars, field_0x70, 0x70);
RS3D_CHECK_OFFSET(rsFoovars, obj_id, 0x72);
RS3D_CHECK_OFFSET(rsFoovars, AnimationData, 0x74);
RS3D_CHECK_OFFSET(rsFoovars, AnimationObjectHandle, 0x80);
RS3D_CHECK_OFFSET(rsFoovars, AnimationHandle, 0x84);
RS3D_CHECK_OFFSET(rsFoovars, AnimationPhase, 0x88);
RS3D_CHECK_OFFSET(rsFoovars, AnimationDuration, 0x8c);
RS3D_CHECK_OFFSET(rsFoovars, AnimationRate, 0x90);
RS3D_CHECK_OFFSET(rsFoovars, field_0x94, 0x94);
RS3D_CHECK_OFFSET(rsFoovars, field_0x9f, 0x9f);
RS3D_CHECK_OFFSET(rsFoovars, anim_type, 0xa0);
RS3D_CHECK_OFFSET(rsFoovars, BlockedAhead, 0xa2);
RS3D_CHECK_OFFSET(rsFoovars, BlockedBehind, 0xa3);
RS3D_CHECK_OFFSET(rsFoovars, CamCopy, 0xa4);
RS3D_CHECK_OFFSET(rsFoovars, field_0xa8, 0xa8);
RS3D_CHECK_OFFSET(rsFoovars, StepBPlayed, 0xaa);
RS3D_CHECK_OFFSET(rsFoovars, StepAPlayed, 0xab);
RS3D_CHECK_OFFSET(rsFoovars, HeadId, 0xac);
RS3D_CHECK_OFFSET(rsFoovars, Settling, 0xae);
RS3D_CHECK_OFFSET(rsFoovars, restore_flag, 0xaf);
RS3D_CHECK_OFFSET(rsFoovars, health, 0xb0);

struct save_data {
    uint Flags;   /* 0x0 */
    uint Options;   /* 0x4 */
    uint Cheats[2];   /* 0x8 */
    uchar MusicVolume;   /* 0x10 */
    uchar EffectsVolume;   /* 0x11 */
    uchar VoiceVolume;   /* 0x12 */
    uchar ControlSet;   /* 0x13 */
    saved_game Slots[11];   /* 0x14 */
    uchar UsedSlots;   /* 0x300 */
    uchar CurrentSlot;   /* 0x301 */
    high_score HighScores[10];   /* 0x302 */
    unsigned char _gap_0x406[1];
    uchar CutscenesSeen[5];   /* 0x407 */
    uchar Language;   /* 0x40c */
    uchar ExpansionPak;   /* 0x40d */
    unsigned char _gap_0x40e[6];
};
RS3D_CHECK_SIZE(save_data, 0x414);
RS3D_CHECK_OFFSET(save_data, Flags, 0x0);
RS3D_CHECK_OFFSET(save_data, Options, 0x4);
RS3D_CHECK_OFFSET(save_data, Cheats, 0x8);
RS3D_CHECK_OFFSET(save_data, MusicVolume, 0x10);
RS3D_CHECK_OFFSET(save_data, EffectsVolume, 0x11);
RS3D_CHECK_OFFSET(save_data, VoiceVolume, 0x12);
RS3D_CHECK_OFFSET(save_data, ControlSet, 0x13);
RS3D_CHECK_OFFSET(save_data, Slots, 0x14);
RS3D_CHECK_OFFSET(save_data, UsedSlots, 0x300);
RS3D_CHECK_OFFSET(save_data, CurrentSlot, 0x301);
RS3D_CHECK_OFFSET(save_data, HighScores, 0x302);
RS3D_CHECK_OFFSET(save_data, CutscenesSeen, 0x407);
RS3D_CHECK_OFFSET(save_data, Language, 0x40c);
RS3D_CHECK_OFFSET(save_data, ExpansionPak, 0x40d);

struct score_menu_item {
    uint flags;   /* 0x0 */
    short text_id;   /* 0x4 */
    short arg;   /* 0x6 */
};
RS3D_CHECK_SIZE(score_menu_item, 0x8);
RS3D_CHECK_OFFSET(score_menu_item, flags, 0x0);
RS3D_CHECK_OFFSET(score_menu_item, text_id, 0x4);
RS3D_CHECK_OFFSET(score_menu_item, arg, 0x6);

struct score_vars {
    ushort radar_mats[4];   /* 0x0 */
    ushort player_id_mat;   /* 0x8 */
    ushort field_0xa;   /* 0xa */
    ushort field_0xc;   /* 0xc */
    ushort craft_mat;   /* 0xe */
    ushort missile_mat;   /* 0x10 */
    ushort level_mat;   /* 0x12 */
    ushort ammo_mats[2];   /* 0x14 */
    ushort font_mats[16];   /* 0x18 */
    ushort wb_mat;   /* 0x38 */
    ushort wp_mat;   /* 0x3a */
    layer layers[9];   /* 0x3c */
    layer_pos ammo_offsets[2];   /* 0x1ec */
    layer_pos radar_offsets[4];   /* 0x1f4 */
    hal_rgba colors[9];   /* 0x204 */
    ushort lives_time;   /* 0x228 */
    ushort pad_0x22a;   /* 0x22a */
    hal_node *radar_part;   /* 0x22c */
    radar_vars *radar;   /* 0x230 */
    uint player;   /* 0x234 */
    float pulse_phase;   /* 0x238 */
    float hit_flash;   /* 0x23c */
    float last_health;   /* 0x240 */
    float field_0x244;   /* 0x244 */
    float wipe_speed;   /* 0x248 */
    float wipe_timer;   /* 0x24c */
    object_inst *logo;   /* 0x250 */
    hob_snode *logo_wnd;   /* 0x254 */
    uchar pause_state;   /* 0x258 */
    unsigned char _gap_0x259[3];
    float pause_fade;   /* 0x25c */
    float logo_light_angle;   /* 0x260 */
    layer pause_layers[16];   /* 0x264 */
    ushort pause_map[300];   /* 0x564 */
    ushort saved_locked_buttons[3];   /* 0x7bc */
    byte speech_objective;   /* 0x7c2 */
    byte speaking_objective;   /* 0x7c3 */
    layer_pos pause_offsets[300];   /* 0x7c4 */
    hal_node pause_node;   /* 0xc74 */
    hal_mesh pause_mesh;   /* 0xcc0 */
    hal_prim_group pause_group;   /* 0xd04 */
    hal_quad_flat pause_quad;   /* 0xd14 */
    hal_vec3s pause_verts[4];   /* 0xd2c */
    short pause_sel;   /* 0xd4c */
    byte pause_page;   /* 0xd4e */
    bool select_held;   /* 0xd4f */
    byte save_countdown;   /* 0xd50 */
    unsigned char _gap_0xd51[3];
    float pause_pulse;   /* 0xd54 */
    float logo_time;   /* 0xd58 */
    float repeat_timer;   /* 0xd5c */
    float field_0xd60;   /* 0xd60 */
    float speech_timer;   /* 0xd64 */
    score_gauge gauges[7];   /* 0xd68 */
    uchar has_cockpit;   /* 0xf60 */
    uchar missile_id;   /* 0xf61 */
    uchar missile_level;   /* 0xf62 */
    uchar field_0xf63;   /* 0xf63 */
};
RS3D_CHECK_SIZE(score_vars, 0xf64);
RS3D_CHECK_OFFSET(score_vars, radar_mats, 0x0);
RS3D_CHECK_OFFSET(score_vars, player_id_mat, 0x8);
RS3D_CHECK_OFFSET(score_vars, field_0xa, 0xa);
RS3D_CHECK_OFFSET(score_vars, field_0xc, 0xc);
RS3D_CHECK_OFFSET(score_vars, craft_mat, 0xe);
RS3D_CHECK_OFFSET(score_vars, missile_mat, 0x10);
RS3D_CHECK_OFFSET(score_vars, level_mat, 0x12);
RS3D_CHECK_OFFSET(score_vars, ammo_mats, 0x14);
RS3D_CHECK_OFFSET(score_vars, font_mats, 0x18);
RS3D_CHECK_OFFSET(score_vars, wb_mat, 0x38);
RS3D_CHECK_OFFSET(score_vars, wp_mat, 0x3a);
RS3D_CHECK_OFFSET(score_vars, layers, 0x3c);
RS3D_CHECK_OFFSET(score_vars, ammo_offsets, 0x1ec);
RS3D_CHECK_OFFSET(score_vars, radar_offsets, 0x1f4);
RS3D_CHECK_OFFSET(score_vars, colors, 0x204);
RS3D_CHECK_OFFSET(score_vars, lives_time, 0x228);
RS3D_CHECK_OFFSET(score_vars, pad_0x22a, 0x22a);
RS3D_CHECK_OFFSET(score_vars, radar_part, 0x22c);
RS3D_CHECK_OFFSET(score_vars, radar, 0x230);
RS3D_CHECK_OFFSET(score_vars, player, 0x234);
RS3D_CHECK_OFFSET(score_vars, pulse_phase, 0x238);
RS3D_CHECK_OFFSET(score_vars, hit_flash, 0x23c);
RS3D_CHECK_OFFSET(score_vars, last_health, 0x240);
RS3D_CHECK_OFFSET(score_vars, field_0x244, 0x244);
RS3D_CHECK_OFFSET(score_vars, wipe_speed, 0x248);
RS3D_CHECK_OFFSET(score_vars, wipe_timer, 0x24c);
RS3D_CHECK_OFFSET(score_vars, logo, 0x250);
RS3D_CHECK_OFFSET(score_vars, logo_wnd, 0x254);
RS3D_CHECK_OFFSET(score_vars, pause_state, 0x258);
RS3D_CHECK_OFFSET(score_vars, pause_fade, 0x25c);
RS3D_CHECK_OFFSET(score_vars, logo_light_angle, 0x260);
RS3D_CHECK_OFFSET(score_vars, pause_layers, 0x264);
RS3D_CHECK_OFFSET(score_vars, pause_map, 0x564);
RS3D_CHECK_OFFSET(score_vars, saved_locked_buttons, 0x7bc);
RS3D_CHECK_OFFSET(score_vars, speech_objective, 0x7c2);
RS3D_CHECK_OFFSET(score_vars, speaking_objective, 0x7c3);
RS3D_CHECK_OFFSET(score_vars, pause_offsets, 0x7c4);
RS3D_CHECK_OFFSET(score_vars, pause_node, 0xc74);
RS3D_CHECK_OFFSET(score_vars, pause_mesh, 0xcc0);
RS3D_CHECK_OFFSET(score_vars, pause_group, 0xd04);
RS3D_CHECK_OFFSET(score_vars, pause_quad, 0xd14);
RS3D_CHECK_OFFSET(score_vars, pause_verts, 0xd2c);
RS3D_CHECK_OFFSET(score_vars, pause_sel, 0xd4c);
RS3D_CHECK_OFFSET(score_vars, pause_page, 0xd4e);
RS3D_CHECK_OFFSET(score_vars, select_held, 0xd4f);
RS3D_CHECK_OFFSET(score_vars, save_countdown, 0xd50);
RS3D_CHECK_OFFSET(score_vars, pause_pulse, 0xd54);
RS3D_CHECK_OFFSET(score_vars, logo_time, 0xd58);
RS3D_CHECK_OFFSET(score_vars, repeat_timer, 0xd5c);
RS3D_CHECK_OFFSET(score_vars, field_0xd60, 0xd60);
RS3D_CHECK_OFFSET(score_vars, speech_timer, 0xd64);
RS3D_CHECK_OFFSET(score_vars, gauges, 0xd68);
RS3D_CHECK_OFFSET(score_vars, has_cockpit, 0xf60);
RS3D_CHECK_OFFSET(score_vars, missile_id, 0xf61);
RS3D_CHECK_OFFSET(score_vars, missile_level, 0xf62);
RS3D_CHECK_OFFSET(score_vars, field_0xf63, 0xf63);

typedef int __cdecl scrobject_services_Activate_fn(void *object, int x, int y, int buttons);

typedef int __cdecl scrobject_services_Alloc_fn(void **object);

typedef void __cdecl scrobject_services_Animate_fn(void *object, int progress, int force, int time);

typedef void __cdecl scrobject_services_BeginUpdateLinks_fn(void);

typedef char * __cdecl scrobject_services_Describe_fn(int what);

typedef int __cdecl scrobject_services_Drag_fn(void *object, int handle, int *x, int *y, int width, int height, int begin);

typedef void __cdecl scrobject_services_Draw_fn(void *object, bitmap *, bitmap_clip_rect *rect, int color, int edit);

typedef void __cdecl scrobject_services_EndUpdateLinks_fn(void);

typedef void __cdecl scrobject_services_Export_fn(void *object);

typedef void __cdecl scrobject_services_Free_fn(void **handle);

typedef int __cdecl scrobject_services_GetVal_fn(void *object, int what, void *p3, void *p4, void *p5, void *p6);

typedef void __cdecl scrobject_services_Import_fn(void *object);

typedef int __cdecl scrobject_services_Load_fn(void *file, void *object);

typedef void __cdecl scrobject_services_Modify_fn(void *object);

typedef void __cdecl scrobject_services_Properties_fn(void *object);

typedef int __cdecl scrobject_services_Save_fn(void *file, void *object, int indent);

typedef int __cdecl scrobject_services_SetVal_fn(void *object, int what, int p3, int p4, int p5, int p6);

typedef void __cdecl scrobject_services_UpdateLinks_fn(swe_object *object);

typedef void __cdecl scrobject_services_Update_fn(void *object, int flag);

struct scrobject_services {
    scrobject_services_Describe_fn *Describe;   /* 0x0 */
    scrobject_services_Alloc_fn *Alloc;   /* 0x4 */
    scrobject_services_Free_fn *Free;   /* 0x8 */
    scrobject_services_Load_fn *Load;   /* 0xc */
    scrobject_services_Save_fn *Save;   /* 0x10 */
    scrobject_services_BeginUpdateLinks_fn *BeginUpdateLinks;   /* 0x14 */
    scrobject_services_EndUpdateLinks_fn *EndUpdateLinks;   /* 0x18 */
    scrobject_services_UpdateLinks_fn *UpdateLinks;   /* 0x1c */
    scrobject_services_Update_fn *Update;   /* 0x20 */
    scrobject_services_Animate_fn *Animate;   /* 0x24 */
    scrobject_services_Draw_fn *Draw;   /* 0x28 */
    scrobject_services_Modify_fn *Modify;   /* 0x2c */
    scrobject_services_Properties_fn *Properties;   /* 0x30 */
    scrobject_services_Import_fn *Import;   /* 0x34 */
    scrobject_services_Export_fn *Export;   /* 0x38 */
    scrobject_services_Drag_fn *Drag;   /* 0x3c */
    scrobject_services_Activate_fn *Activate;   /* 0x40 */
    scrobject_services_SetVal_fn *SetVal;   /* 0x44 */
    scrobject_services_GetVal_fn *GetVal;   /* 0x48 */
};
RS3D_CHECK_SIZE(scrobject_services, 0x4c);
RS3D_CHECK_OFFSET(scrobject_services, Describe, 0x0);
RS3D_CHECK_OFFSET(scrobject_services, Alloc, 0x4);
RS3D_CHECK_OFFSET(scrobject_services, Free, 0x8);
RS3D_CHECK_OFFSET(scrobject_services, Load, 0xc);
RS3D_CHECK_OFFSET(scrobject_services, Save, 0x10);
RS3D_CHECK_OFFSET(scrobject_services, BeginUpdateLinks, 0x14);
RS3D_CHECK_OFFSET(scrobject_services, EndUpdateLinks, 0x18);
RS3D_CHECK_OFFSET(scrobject_services, UpdateLinks, 0x1c);
RS3D_CHECK_OFFSET(scrobject_services, Update, 0x20);
RS3D_CHECK_OFFSET(scrobject_services, Animate, 0x24);
RS3D_CHECK_OFFSET(scrobject_services, Draw, 0x28);
RS3D_CHECK_OFFSET(scrobject_services, Modify, 0x2c);
RS3D_CHECK_OFFSET(scrobject_services, Properties, 0x30);
RS3D_CHECK_OFFSET(scrobject_services, Import, 0x34);
RS3D_CHECK_OFFSET(scrobject_services, Export, 0x38);
RS3D_CHECK_OFFSET(scrobject_services, Drag, 0x3c);
RS3D_CHECK_OFFSET(scrobject_services, Activate, 0x40);
RS3D_CHECK_OFFSET(scrobject_services, SetVal, 0x44);
RS3D_CHECK_OFFSET(scrobject_services, GetVal, 0x48);

struct scroller_letter {
    hal_prim_group Group;   /* 0x0 */
    hal_quad Quad;   /* 0x10 */
};
RS3D_CHECK_SIZE(scroller_letter, 0x38);
RS3D_CHECK_OFFSET(scroller_letter, Group, 0x0);
RS3D_CHECK_OFFSET(scroller_letter, Quad, 0x10);

struct scroller_obj {
    char *Name;   /* 0x0 */
    object_inst *Inst;   /* 0x4 */
    l3d_object *LevelNode;   /* 0x8 */
    hal_vec3 Pos;   /* 0xc */
    hal_vec3 Rot;   /* 0x18 */
    hal_vec3 Scale;   /* 0x24 */
};
RS3D_CHECK_SIZE(scroller_obj, 0x30);
RS3D_CHECK_OFFSET(scroller_obj, Name, 0x0);
RS3D_CHECK_OFFSET(scroller_obj, Inst, 0x4);
RS3D_CHECK_OFFSET(scroller_obj, LevelNode, 0x8);
RS3D_CHECK_OFFSET(scroller_obj, Pos, 0xc);
RS3D_CHECK_OFFSET(scroller_obj, Rot, 0x18);
RS3D_CHECK_OFFSET(scroller_obj, Scale, 0x24);

struct scroller_row {
    hal_mesh Mesh;   /* 0x0 */
    hal_vec3 *Verts;   /* 0x44 */
};
RS3D_CHECK_SIZE(scroller_row, 0x48);
RS3D_CHECK_OFFSET(scroller_row, Mesh, 0x0);
RS3D_CHECK_OFFSET(scroller_row, Verts, 0x44);

struct select_level_beam {
    hal_node Node;   /* 0x0 */
    hal_mesh Mesh;   /* 0x4c */
    hal_prim_group Group;   /* 0x90 */
    uint TriFlags;   /* 0xa0 */
    uint TriMode;   /* 0xa4 */
    uint TriMaterial;   /* 0xa8 */
    ushort TriVerts[3];   /* 0xac */
    unsigned char _gap_0xb2[2];
    hal_rgba TriColors[3];   /* 0xb4 */
    hal_vec3 Verts[3];   /* 0xc0 */
};
RS3D_CHECK_SIZE(select_level_beam, 0xe4);
RS3D_CHECK_OFFSET(select_level_beam, Node, 0x0);
RS3D_CHECK_OFFSET(select_level_beam, Mesh, 0x4c);
RS3D_CHECK_OFFSET(select_level_beam, Group, 0x90);
RS3D_CHECK_OFFSET(select_level_beam, TriFlags, 0xa0);
RS3D_CHECK_OFFSET(select_level_beam, TriMode, 0xa4);
RS3D_CHECK_OFFSET(select_level_beam, TriMaterial, 0xa8);
RS3D_CHECK_OFFSET(select_level_beam, TriVerts, 0xac);
RS3D_CHECK_OFFSET(select_level_beam, TriColors, 0xb4);
RS3D_CHECK_OFFSET(select_level_beam, Verts, 0xc0);

struct shadow {
    float side_offset;   /* 0x0 */
    float dir_offset;   /* 0x4 */
    float size_x;   /* 0x8 */
    float size_z;   /* 0xc */
    float light_shift;   /* 0x10 */
    float fade_dist;   /* 0x14 */
    float opacity;   /* 0x18 */
    short ray_wait;   /* 0x1c */
    short alpha;   /* 0x1e */
    hal_node part;   /* 0x20 */
    hal_mesh mesh;   /* 0x6c */
    hal_prim_group facelist;   /* 0xb0 */
    hal_quad faces[4];   /* 0xc0 */
    hal_vec3 vertices[9];   /* 0x160 */
};
RS3D_CHECK_SIZE(shadow, 0x1cc);
RS3D_CHECK_OFFSET(shadow, side_offset, 0x0);
RS3D_CHECK_OFFSET(shadow, dir_offset, 0x4);
RS3D_CHECK_OFFSET(shadow, size_x, 0x8);
RS3D_CHECK_OFFSET(shadow, size_z, 0xc);
RS3D_CHECK_OFFSET(shadow, light_shift, 0x10);
RS3D_CHECK_OFFSET(shadow, fade_dist, 0x14);
RS3D_CHECK_OFFSET(shadow, opacity, 0x18);
RS3D_CHECK_OFFSET(shadow, ray_wait, 0x1c);
RS3D_CHECK_OFFSET(shadow, alpha, 0x1e);
RS3D_CHECK_OFFSET(shadow, part, 0x20);
RS3D_CHECK_OFFSET(shadow, mesh, 0x6c);
RS3D_CHECK_OFFSET(shadow, facelist, 0xb0);
RS3D_CHECK_OFFSET(shadow, faces, 0xc0);
RS3D_CHECK_OFFSET(shadow, vertices, 0x160);

struct shadow_fading_mark_new_msg {
    float x;   /* 0x0 */
    float z;   /* 0x4 */
    float size_x;   /* 0x8 */
    float size_z;   /* 0xc */
    ushort type;   /* 0x10 */
    unsigned char _gap_0x12[2];
};
RS3D_CHECK_SIZE(shadow_fading_mark_new_msg, 0x14);
RS3D_CHECK_OFFSET(shadow_fading_mark_new_msg, x, 0x0);
RS3D_CHECK_OFFSET(shadow_fading_mark_new_msg, z, 0x4);
RS3D_CHECK_OFFSET(shadow_fading_mark_new_msg, size_x, 0x8);
RS3D_CHECK_OFFSET(shadow_fading_mark_new_msg, size_z, 0xc);
RS3D_CHECK_OFFSET(shadow_fading_mark_new_msg, type, 0x10);

struct shadow_fading_mark_vars {
    hal_vec3 pos;   /* 0x0 */
    shadow *sv;   /* 0xc */
    float opacity;   /* 0x10 */
};
RS3D_CHECK_SIZE(shadow_fading_mark_vars, 0x14);
RS3D_CHECK_OFFSET(shadow_fading_mark_vars, pos, 0x0);
RS3D_CHECK_OFFSET(shadow_fading_mark_vars, sv, 0xc);
RS3D_CHECK_OFFSET(shadow_fading_mark_vars, opacity, 0x10);

struct shadow_image {
    int size;   /* 0x0 */
    hal_tex_info tex;   /* 0x4 */
};
RS3D_CHECK_SIZE(shadow_image, 0x38);
RS3D_CHECK_OFFSET(shadow_image, size, 0x0);
RS3D_CHECK_OFFSET(shadow_image, tex, 0x4);

struct shadow_mark_new_msg {
    obj_common *common;   /* 0x0 */
    float size_x;   /* 0x4 */
    float size_z;   /* 0x8 */
    ushort type;   /* 0xc */
    unsigned char _gap_0xe[2];
};
RS3D_CHECK_SIZE(shadow_mark_new_msg, 0x10);
RS3D_CHECK_OFFSET(shadow_mark_new_msg, common, 0x0);
RS3D_CHECK_OFFSET(shadow_mark_new_msg, size_x, 0x4);
RS3D_CHECK_OFFSET(shadow_mark_new_msg, size_z, 0x8);
RS3D_CHECK_OFFSET(shadow_mark_new_msg, type, 0xc);

struct shadow_mark_vars {
    hal_vec3 pos;   /* 0x0 */
    shadow *sv;   /* 0xc */
};
RS3D_CHECK_SIZE(shadow_mark_vars, 0x10);
RS3D_CHECK_OFFSET(shadow_mark_vars, pos, 0x0);
RS3D_CHECK_OFFSET(shadow_mark_vars, sv, 0xc);

struct tagTEXTMETRICA {
    LONG tmHeight;   /* 0x0 */
    LONG tmAscent;   /* 0x4 */
    LONG tmDescent;   /* 0x8 */
    LONG tmInternalLeading;   /* 0xc */
    LONG tmExternalLeading;   /* 0x10 */
    LONG tmAveCharWidth;   /* 0x14 */
    LONG tmMaxCharWidth;   /* 0x18 */
    LONG tmWeight;   /* 0x1c */
    LONG tmOverhang;   /* 0x20 */
    LONG tmDigitizedAspectX;   /* 0x24 */
    LONG tmDigitizedAspectY;   /* 0x28 */
    BYTE tmFirstChar;   /* 0x2c */
    BYTE tmLastChar;   /* 0x2d */
    BYTE tmDefaultChar;   /* 0x2e */
    BYTE tmBreakChar;   /* 0x2f */
    BYTE tmItalic;   /* 0x30 */
    BYTE tmUnderlined;   /* 0x31 */
    BYTE tmStruckOut;   /* 0x32 */
    BYTE tmPitchAndFamily;   /* 0x33 */
    BYTE tmCharSet;   /* 0x34 */
    unsigned char _gap_0x35[3];
};
RS3D_CHECK_SIZE(tagTEXTMETRICA, 0x38);
RS3D_CHECK_OFFSET(tagTEXTMETRICA, tmHeight, 0x0);
RS3D_CHECK_OFFSET(tagTEXTMETRICA, tmAscent, 0x4);
RS3D_CHECK_OFFSET(tagTEXTMETRICA, tmDescent, 0x8);
RS3D_CHECK_OFFSET(tagTEXTMETRICA, tmInternalLeading, 0xc);
RS3D_CHECK_OFFSET(tagTEXTMETRICA, tmExternalLeading, 0x10);
RS3D_CHECK_OFFSET(tagTEXTMETRICA, tmAveCharWidth, 0x14);
RS3D_CHECK_OFFSET(tagTEXTMETRICA, tmMaxCharWidth, 0x18);
RS3D_CHECK_OFFSET(tagTEXTMETRICA, tmWeight, 0x1c);
RS3D_CHECK_OFFSET(tagTEXTMETRICA, tmOverhang, 0x20);
RS3D_CHECK_OFFSET(tagTEXTMETRICA, tmDigitizedAspectX, 0x24);
RS3D_CHECK_OFFSET(tagTEXTMETRICA, tmDigitizedAspectY, 0x28);
RS3D_CHECK_OFFSET(tagTEXTMETRICA, tmFirstChar, 0x2c);
RS3D_CHECK_OFFSET(tagTEXTMETRICA, tmLastChar, 0x2d);
RS3D_CHECK_OFFSET(tagTEXTMETRICA, tmDefaultChar, 0x2e);
RS3D_CHECK_OFFSET(tagTEXTMETRICA, tmBreakChar, 0x2f);
RS3D_CHECK_OFFSET(tagTEXTMETRICA, tmItalic, 0x30);
RS3D_CHECK_OFFSET(tagTEXTMETRICA, tmUnderlined, 0x31);
RS3D_CHECK_OFFSET(tagTEXTMETRICA, tmStruckOut, 0x32);
RS3D_CHECK_OFFSET(tagTEXTMETRICA, tmPitchAndFamily, 0x33);
RS3D_CHECK_OFFSET(tagTEXTMETRICA, tmCharSet, 0x34);

struct shell_window {
    char text[256][128];   /* 0x0 */
    ushort cursor_x;   /* 0x8000 */
    ushort cursor_y;   /* 0x8002 */
    ushort client_width;   /* 0x8004 */
    ushort client_height;   /* 0x8006 */
    ushort scroll_x;   /* 0x8008 */
    ushort scroll_y;   /* 0x800a */
    tagTEXTMETRICA tm;   /* 0x800c */
    ushort columns;   /* 0x8044 */
    ushort rows;   /* 0x8046 */
    bool autoscroll;   /* 0x8048 */
    uchar pad_8049[3];   /* 0x8049 */
    HWND hwnd;   /* 0x804c */
};
RS3D_CHECK_SIZE(shell_window, 0x8050);
RS3D_CHECK_OFFSET(shell_window, text, 0x0);
RS3D_CHECK_OFFSET(shell_window, cursor_x, 0x8000);
RS3D_CHECK_OFFSET(shell_window, cursor_y, 0x8002);
RS3D_CHECK_OFFSET(shell_window, client_width, 0x8004);
RS3D_CHECK_OFFSET(shell_window, client_height, 0x8006);
RS3D_CHECK_OFFSET(shell_window, scroll_x, 0x8008);
RS3D_CHECK_OFFSET(shell_window, scroll_y, 0x800a);
RS3D_CHECK_OFFSET(shell_window, tm, 0x800c);
RS3D_CHECK_OFFSET(shell_window, columns, 0x8044);
RS3D_CHECK_OFFSET(shell_window, rows, 0x8046);
RS3D_CHECK_OFFSET(shell_window, autoscroll, 0x8048);
RS3D_CHECK_OFFSET(shell_window, pad_8049, 0x8049);
RS3D_CHECK_OFFSET(shell_window, hwnd, 0x804c);

struct sky_cloud_layer {
    float y_offset;   /* 0x0 */
    float parallax;   /* 0x4 */
    float scroll_x;   /* 0x8 */
    float scroll_z;   /* 0xc */
    float last_x;   /* 0x10 */
    float last_z;   /* 0x14 */
    uchar tiles[16];   /* 0x18 */
    uchar field_0x28[16];   /* 0x28 */
};
RS3D_CHECK_SIZE(sky_cloud_layer, 0x38);
RS3D_CHECK_OFFSET(sky_cloud_layer, y_offset, 0x0);
RS3D_CHECK_OFFSET(sky_cloud_layer, parallax, 0x4);
RS3D_CHECK_OFFSET(sky_cloud_layer, scroll_x, 0x8);
RS3D_CHECK_OFFSET(sky_cloud_layer, scroll_z, 0xc);
RS3D_CHECK_OFFSET(sky_cloud_layer, last_x, 0x10);
RS3D_CHECK_OFFSET(sky_cloud_layer, last_z, 0x14);
RS3D_CHECK_OFFSET(sky_cloud_layer, tiles, 0x18);
RS3D_CHECK_OFFSET(sky_cloud_layer, field_0x28, 0x28);

struct sky_clouds {
    hal_node parts[50];   /* 0x0 */
    hal_mesh meshes[50];   /* 0xed8 */
    hal_mesh quad_meshes[14];   /* 0x1c20 */
    hal_prim_group quad_lists[14];   /* 0x1fd8 */
    hal_quad quads[14];   /* 0x20b8 */
    uchar field_0x22e8[604];   /* 0x22e8 */
    ushort *c_mat;   /* 0x2544 */
    uchar field_0x2548[50];   /* 0x2548 */
    uchar field_0x257a[50];   /* 0x257a */
    uchar field_0x25ac;   /* 0x25ac */
    uchar pad_0x25ad[3];   /* 0x25ad */
    sky_cloud_layer layers[4];   /* 0x25b0 */
};
RS3D_CHECK_SIZE(sky_clouds, 0x2690);
RS3D_CHECK_OFFSET(sky_clouds, parts, 0x0);
RS3D_CHECK_OFFSET(sky_clouds, meshes, 0xed8);
RS3D_CHECK_OFFSET(sky_clouds, quad_meshes, 0x1c20);
RS3D_CHECK_OFFSET(sky_clouds, quad_lists, 0x1fd8);
RS3D_CHECK_OFFSET(sky_clouds, quads, 0x20b8);
RS3D_CHECK_OFFSET(sky_clouds, field_0x22e8, 0x22e8);
RS3D_CHECK_OFFSET(sky_clouds, c_mat, 0x2544);
RS3D_CHECK_OFFSET(sky_clouds, field_0x2548, 0x2548);
RS3D_CHECK_OFFSET(sky_clouds, field_0x257a, 0x257a);
RS3D_CHECK_OFFSET(sky_clouds, field_0x25ac, 0x25ac);
RS3D_CHECK_OFFSET(sky_clouds, pad_0x25ad, 0x25ad);
RS3D_CHECK_OFFSET(sky_clouds, layers, 0x25b0);

struct sky_horizon_face {
    uint flags;   /* 0x0 */
    uint mode;   /* 0x4 */
    uint material;   /* 0x8 */
    ushort verts[4];   /* 0xc */
    uint colors[4];   /* 0x14 */
};
RS3D_CHECK_SIZE(sky_horizon_face, 0x24);
RS3D_CHECK_OFFSET(sky_horizon_face, flags, 0x0);
RS3D_CHECK_OFFSET(sky_horizon_face, mode, 0x4);
RS3D_CHECK_OFFSET(sky_horizon_face, material, 0x8);
RS3D_CHECK_OFFSET(sky_horizon_face, verts, 0xc);
RS3D_CHECK_OFFSET(sky_horizon_face, colors, 0x14);

struct sky_vars {
    uint field_0x0;   /* 0x0 */
    float scale;   /* 0x4 */
    float y_offset;   /* 0x8 */
    float y_divisor;   /* 0xc */
    float horizon_y;   /* 0x10 */
    float horizon_radius;   /* 0x14 */
    object_inst *inst;   /* 0x18 */
    hal_mesh pie_meshes[16];   /* 0x1c */
    hal_prim_group pie_lists[16];   /* 0x45c */
    sky_horizon_face horizon_faces[30];   /* 0x55c */
    hal_vec3s horizon_vertices[120];   /* 0x994 */
    object_inst *moons[2];   /* 0xd54 */
    int num_moons;   /* 0xd5c */
    hal_vec3 moon_pos[2];   /* 0xd60 */
    float moon_scale[2];   /* 0xd78 */
    sky_clouds *clouds;   /* 0xd80 */
    hal_vec3 light_dir;   /* 0xd84 */
    uint field_0xd90;   /* 0xd90 */
};
RS3D_CHECK_SIZE(sky_vars, 0xd94);
RS3D_CHECK_OFFSET(sky_vars, field_0x0, 0x0);
RS3D_CHECK_OFFSET(sky_vars, scale, 0x4);
RS3D_CHECK_OFFSET(sky_vars, y_offset, 0x8);
RS3D_CHECK_OFFSET(sky_vars, y_divisor, 0xc);
RS3D_CHECK_OFFSET(sky_vars, horizon_y, 0x10);
RS3D_CHECK_OFFSET(sky_vars, horizon_radius, 0x14);
RS3D_CHECK_OFFSET(sky_vars, inst, 0x18);
RS3D_CHECK_OFFSET(sky_vars, pie_meshes, 0x1c);
RS3D_CHECK_OFFSET(sky_vars, pie_lists, 0x45c);
RS3D_CHECK_OFFSET(sky_vars, horizon_faces, 0x55c);
RS3D_CHECK_OFFSET(sky_vars, horizon_vertices, 0x994);
RS3D_CHECK_OFFSET(sky_vars, moons, 0xd54);
RS3D_CHECK_OFFSET(sky_vars, num_moons, 0xd5c);
RS3D_CHECK_OFFSET(sky_vars, moon_pos, 0xd60);
RS3D_CHECK_OFFSET(sky_vars, moon_scale, 0xd78);
RS3D_CHECK_OFFSET(sky_vars, clouds, 0xd80);
RS3D_CHECK_OFFSET(sky_vars, light_dir, 0xd84);
RS3D_CHECK_OFFSET(sky_vars, field_0xd90, 0xd90);

struct songmgr_box_info {
    float PlayTime;   /* 0x0 */
    float LeaveTime;   /* 0x4 */
    unsigned char _gap_0x8[16];
    int Loops;   /* 0x18 */
    int MaxLoops;   /* 0x1c */
    ushort Fallback;   /* 0x20 */
    ushort Choice1;   /* 0x22 */
    ushort field_0x24;   /* 0x24 */
    uchar field_0x26;   /* 0x26 */
    uchar Interrupt;   /* 0x27 */
    bool Enter;   /* 0x28 */
    uchar FlagIndex;   /* 0x29 */
    uchar FlagValue;   /* 0x2a */
    uchar CounterIndex;   /* 0x2b */
    int CounterLimit;   /* 0x2c */
};
RS3D_CHECK_SIZE(songmgr_box_info, 0x30);
RS3D_CHECK_OFFSET(songmgr_box_info, PlayTime, 0x0);
RS3D_CHECK_OFFSET(songmgr_box_info, LeaveTime, 0x4);
RS3D_CHECK_OFFSET(songmgr_box_info, Loops, 0x18);
RS3D_CHECK_OFFSET(songmgr_box_info, MaxLoops, 0x1c);
RS3D_CHECK_OFFSET(songmgr_box_info, Fallback, 0x20);
RS3D_CHECK_OFFSET(songmgr_box_info, Choice1, 0x22);
RS3D_CHECK_OFFSET(songmgr_box_info, field_0x24, 0x24);
RS3D_CHECK_OFFSET(songmgr_box_info, field_0x26, 0x26);
RS3D_CHECK_OFFSET(songmgr_box_info, Interrupt, 0x27);
RS3D_CHECK_OFFSET(songmgr_box_info, Enter, 0x28);
RS3D_CHECK_OFFSET(songmgr_box_info, FlagIndex, 0x29);
RS3D_CHECK_OFFSET(songmgr_box_info, FlagValue, 0x2a);
RS3D_CHECK_OFFSET(songmgr_box_info, CounterIndex, 0x2b);
RS3D_CHECK_OFFSET(songmgr_box_info, CounterLimit, 0x2c);

struct songmgr_box_request {
    float PlayTime;   /* 0x0 */
    float LeaveTime;   /* 0x4 */
    int Loops;   /* 0x8 */
    int MaxLoops;   /* 0xc */
    int field_0x10;   /* 0x10 */
    int field_0x14;   /* 0x14 */
    int field_0x18;   /* 0x18 */
    int field_0x1c;   /* 0x1c */
    ushort Music;   /* 0x20 */
    ushort Fallback;   /* 0x22 */
    ushort Choice1;   /* 0x24 */
    ushort field_0x26;   /* 0x26 */
    ushort FadeInTime;   /* 0x28 */
    ushort FadeOutTime;   /* 0x2a */
    ushort BoxIndex;   /* 0x2c */
    bool Enter;   /* 0x2e */
    bool StopPrev;   /* 0x2f */
    uchar field_0x30;   /* 0x30 */
    uchar Interrupt;   /* 0x31 */
    bool Sync;   /* 0x32 */
    uchar FlagIndex;   /* 0x33 */
    uchar FlagValue;   /* 0x34 */
    uchar CounterIndex;   /* 0x35 */
    unsigned char _gap_0x36[2];
    int CounterLimit;   /* 0x38 */
};
RS3D_CHECK_SIZE(songmgr_box_request, 0x3c);
RS3D_CHECK_OFFSET(songmgr_box_request, PlayTime, 0x0);
RS3D_CHECK_OFFSET(songmgr_box_request, LeaveTime, 0x4);
RS3D_CHECK_OFFSET(songmgr_box_request, Loops, 0x8);
RS3D_CHECK_OFFSET(songmgr_box_request, MaxLoops, 0xc);
RS3D_CHECK_OFFSET(songmgr_box_request, field_0x10, 0x10);
RS3D_CHECK_OFFSET(songmgr_box_request, field_0x14, 0x14);
RS3D_CHECK_OFFSET(songmgr_box_request, field_0x18, 0x18);
RS3D_CHECK_OFFSET(songmgr_box_request, field_0x1c, 0x1c);
RS3D_CHECK_OFFSET(songmgr_box_request, Music, 0x20);
RS3D_CHECK_OFFSET(songmgr_box_request, Fallback, 0x22);
RS3D_CHECK_OFFSET(songmgr_box_request, Choice1, 0x24);
RS3D_CHECK_OFFSET(songmgr_box_request, field_0x26, 0x26);
RS3D_CHECK_OFFSET(songmgr_box_request, FadeInTime, 0x28);
RS3D_CHECK_OFFSET(songmgr_box_request, FadeOutTime, 0x2a);
RS3D_CHECK_OFFSET(songmgr_box_request, BoxIndex, 0x2c);
RS3D_CHECK_OFFSET(songmgr_box_request, Enter, 0x2e);
RS3D_CHECK_OFFSET(songmgr_box_request, StopPrev, 0x2f);
RS3D_CHECK_OFFSET(songmgr_box_request, field_0x30, 0x30);
RS3D_CHECK_OFFSET(songmgr_box_request, Interrupt, 0x31);
RS3D_CHECK_OFFSET(songmgr_box_request, Sync, 0x32);
RS3D_CHECK_OFFSET(songmgr_box_request, FlagIndex, 0x33);
RS3D_CHECK_OFFSET(songmgr_box_request, FlagValue, 0x34);
RS3D_CHECK_OFFSET(songmgr_box_request, CounterIndex, 0x35);
RS3D_CHECK_OFFSET(songmgr_box_request, CounterLimit, 0x38);

struct songmgr_paused {
    uint Key;   /* 0x0 */
    uint sid;   /* 0x4 */
    uint Age;   /* 0x8 */
    bool Muted;   /* 0xc */
    unsigned char _gap_0xd[3];
};
RS3D_CHECK_SIZE(songmgr_paused, 0x10);
RS3D_CHECK_OFFSET(songmgr_paused, Key, 0x0);
RS3D_CHECK_OFFSET(songmgr_paused, sid, 0x4);
RS3D_CHECK_OFFSET(songmgr_paused, Age, 0x8);
RS3D_CHECK_OFFSET(songmgr_paused, Muted, 0xc);

struct songmgr_push {
    ushort Index;   /* 0x0 */
    short Priority;   /* 0x2 */
    short Group;   /* 0x4 */
    short Next;   /* 0x6 */
};
RS3D_CHECK_SIZE(songmgr_push, 0x8);
RS3D_CHECK_OFFSET(songmgr_push, Index, 0x0);
RS3D_CHECK_OFFSET(songmgr_push, Priority, 0x2);
RS3D_CHECK_OFFSET(songmgr_push, Group, 0x4);
RS3D_CHECK_OFFSET(songmgr_push, Next, 0x6);

struct songmgr_song {
    uint sid;   /* 0x0 */
    ushort Group;   /* 0x4 */
    ushort Song;   /* 0x6 */
    uchar Volume;   /* 0x8 */
    unsigned char _gap_0x9[1];
    short Music;   /* 0xa */
    bool StopPrev;   /* 0xc */
    bool MutePrev;   /* 0xd */
    bool Resume;   /* 0xe */
    bool Sync;   /* 0xf */
    ushort FadeOutTime;   /* 0x10 */
    ushort FadeInTime;   /* 0x12 */
    unsigned char _gap_0x14[16];
};
RS3D_CHECK_SIZE(songmgr_song, 0x24);
RS3D_CHECK_OFFSET(songmgr_song, sid, 0x0);
RS3D_CHECK_OFFSET(songmgr_song, Group, 0x4);
RS3D_CHECK_OFFSET(songmgr_song, Song, 0x6);
RS3D_CHECK_OFFSET(songmgr_song, Volume, 0x8);
RS3D_CHECK_OFFSET(songmgr_song, Music, 0xa);
RS3D_CHECK_OFFSET(songmgr_song, StopPrev, 0xc);
RS3D_CHECK_OFFSET(songmgr_song, MutePrev, 0xd);
RS3D_CHECK_OFFSET(songmgr_song, Resume, 0xe);
RS3D_CHECK_OFFSET(songmgr_song, Sync, 0xf);
RS3D_CHECK_OFFSET(songmgr_song, FadeOutTime, 0x10);
RS3D_CHECK_OFFSET(songmgr_song, FadeInTime, 0x12);

struct songmgr_song_info {
    ushort Group;   /* 0x0 */
    ushort Song;   /* 0x2 */
    uchar Volume;   /* 0x4 */
    uchar Priority;   /* 0x5 */
};
RS3D_CHECK_SIZE(songmgr_song_info, 0x6);
RS3D_CHECK_OFFSET(songmgr_song_info, Group, 0x0);
RS3D_CHECK_OFFSET(songmgr_song_info, Song, 0x2);
RS3D_CHECK_OFFSET(songmgr_song_info, Volume, 0x4);
RS3D_CHECK_OFFSET(songmgr_song_info, Priority, 0x5);

struct songmgr_stack_entry {
    uint sid;   /* 0x0 */
    ushort Group;   /* 0x4 */
    ushort Song;   /* 0x6 */
    short Music;   /* 0x8 */
    uchar Volume;   /* 0xa */
    unsigned char _gap_0xb[17];
};
RS3D_CHECK_SIZE(songmgr_stack_entry, 0x1c);
RS3D_CHECK_OFFSET(songmgr_stack_entry, sid, 0x0);
RS3D_CHECK_OFFSET(songmgr_stack_entry, Group, 0x4);
RS3D_CHECK_OFFSET(songmgr_stack_entry, Song, 0x6);
RS3D_CHECK_OFFSET(songmgr_stack_entry, Music, 0x8);
RS3D_CHECK_OFFSET(songmgr_stack_entry, Volume, 0xa);

struct sou_sound {
    int type;   /* 0x0 */
    int fxid;   /* 0x4 */
};
RS3D_CHECK_SIZE(sou_sound, 0x8);
RS3D_CHECK_OFFSET(sou_sound, type, 0x0);
RS3D_CHECK_OFFSET(sou_sound, fxid, 0x4);

typedef void __cdecl sound_services_start_fn(void);

typedef void __cdecl sound_services_stop_fn(void);

struct sound_services {
    unsigned char _gap_0x0[8];
    sound_services_start_fn *start;   /* 0x8 */
    sound_services_stop_fn *stop;   /* 0xc */
};
RS3D_CHECK_SIZE(sound_services, 0x10);
RS3D_CHECK_OFFSET(sound_services, start, 0x8);
RS3D_CHECK_OFFSET(sound_services, stop, 0xc);

struct speech_queue {
    float Delay;   /* 0x0 */
    float Timer;   /* 0x4 */
    ushort Ids[8];   /* 0x8 */
    ushort Count;   /* 0x18 */
    uchar Current;   /* 0x1a */
    uchar Volume;   /* 0x1b */
    uchar Voice;   /* 0x1c */
    uchar Playing;   /* 0x1d */
    uchar Stopping;   /* 0x1e */
    uchar pad_0x1f;   /* 0x1f */
    float Fade;   /* 0x20 */
};
RS3D_CHECK_SIZE(speech_queue, 0x24);
RS3D_CHECK_OFFSET(speech_queue, Delay, 0x0);
RS3D_CHECK_OFFSET(speech_queue, Timer, 0x4);
RS3D_CHECK_OFFSET(speech_queue, Ids, 0x8);
RS3D_CHECK_OFFSET(speech_queue, Count, 0x18);
RS3D_CHECK_OFFSET(speech_queue, Current, 0x1a);
RS3D_CHECK_OFFSET(speech_queue, Volume, 0x1b);
RS3D_CHECK_OFFSET(speech_queue, Voice, 0x1c);
RS3D_CHECK_OFFSET(speech_queue, Playing, 0x1d);
RS3D_CHECK_OFFSET(speech_queue, Stopping, 0x1e);
RS3D_CHECK_OFFSET(speech_queue, pad_0x1f, 0x1f);
RS3D_CHECK_OFFSET(speech_queue, Fade, 0x20);

struct speech_queue_entry {
    float Delay;   /* 0x0 */
    ushort Id;   /* 0x4 */
    ushort Flags;   /* 0x6 */
    uchar Volume;   /* 0x8 */
    unsigned char _gap_0x9[3];
};
RS3D_CHECK_SIZE(speech_queue_entry, 0xc);
RS3D_CHECK_OFFSET(speech_queue_entry, Delay, 0x0);
RS3D_CHECK_OFFSET(speech_queue_entry, Id, 0x4);
RS3D_CHECK_OFFSET(speech_queue_entry, Flags, 0x6);
RS3D_CHECK_OFFSET(speech_queue_entry, Volume, 0x8);

typedef int __cdecl sprite_services_Alloc_fn(int *sprite, int width, int height, int flags);

typedef void __cdecl sprite_services_Free_fn(int *sprite);

typedef bitmap * __cdecl sprite_services_GetBitmap_fn(int sprite);

typedef void __cdecl sprite_services_Hide_fn(int sprite);

typedef void __cdecl sprite_services_Move_fn(int sprite, int x, int y, int flags);

typedef void __cdecl sprite_services_SetImage_fn(int sprite, bitmap *, bitmap_clip_rect *rect);

typedef void __cdecl sprite_services_Show_fn(int sprite);

struct sprite_services {
    sprite_services_Alloc_fn *Alloc;   /* 0x0 */
    sprite_services_Free_fn *Free;   /* 0x4 */
    sprite_services_SetImage_fn *SetImage;   /* 0x8 */
    sprite_services_GetBitmap_fn *GetBitmap;   /* 0xc */
    sprite_services_Show_fn *Show;   /* 0x10 */
    sprite_services_Hide_fn *Hide;   /* 0x14 */
    sprite_services_Move_fn *Move;   /* 0x18 */
};
RS3D_CHECK_SIZE(sprite_services, 0x1c);
RS3D_CHECK_OFFSET(sprite_services, Alloc, 0x0);
RS3D_CHECK_OFFSET(sprite_services, Free, 0x4);
RS3D_CHECK_OFFSET(sprite_services, SetImage, 0x8);
RS3D_CHECK_OFFSET(sprite_services, GetBitmap, 0xc);
RS3D_CHECK_OFFSET(sprite_services, Show, 0x10);
RS3D_CHECK_OFFSET(sprite_services, Hide, 0x14);
RS3D_CHECK_OFFSET(sprite_services, Move, 0x18);

struct static_tree_desc_s {
    ct_data *static_tree;   /* 0x0 */
    intf *extra_bits;   /* 0x4 */
    int extra_base;   /* 0x8 */
    int elems;   /* 0xc */
    int max_length;   /* 0x10 */
};
RS3D_CHECK_SIZE(static_tree_desc_s, 0x14);
RS3D_CHECK_OFFSET(static_tree_desc_s, static_tree, 0x0);
RS3D_CHECK_OFFSET(static_tree_desc_s, extra_bits, 0x4);
RS3D_CHECK_OFFSET(static_tree_desc_s, extra_base, 0x8);
RS3D_CHECK_OFFSET(static_tree_desc_s, elems, 0xc);
RS3D_CHECK_OFFSET(static_tree_desc_s, max_length, 0x10);

struct stream_decoder {
    short history[160];   /* 0x0 */
    int filter_state[9];   /* 0x140 */
    short postfilter_state;   /* 0x164 */
    short last_lag;   /* 0x166 */
    short coeff_hist[2][8];   /* 0x168 */
    short coeff_bank;   /* 0x188 */
    short run_blocks_left;   /* 0x18a */
    short silent_blocks_left;   /* 0x18c */
    unsigned char _gap_0x18e[2];
    byte *source;   /* 0x190 */
    short *pcm;   /* 0x194 */
    uint pcm_samples;   /* 0x198 */
    uint fetch_ring[1024];   /* 0x19c */
    unsigned char _gap_0x119c[12288];
    ushort blocks_left;   /* 0x419c */
    ushort rate;   /* 0x419e */
    uint fetch_dwords_left;   /* 0x41a0 */
    int play_samples_left;   /* 0x41a4 */
    uint bit_pos;   /* 0x41a8 */
    uint consumed_bytes;   /* 0x41ac */
    uint fetched_bytes;   /* 0x41b0 */
    uint play_pos;   /* 0x41b4 */
    uint decode_pos;   /* 0x41b8 */
    byte field_0x41bc;   /* 0x41bc */
    sbyte state;   /* 0x41bd */
    sbyte blocks_per_pass;   /* 0x41be */
    byte fetch_done;   /* 0x41bf */
};
RS3D_CHECK_SIZE(stream_decoder, 0x41c0);
RS3D_CHECK_OFFSET(stream_decoder, history, 0x0);
RS3D_CHECK_OFFSET(stream_decoder, filter_state, 0x140);
RS3D_CHECK_OFFSET(stream_decoder, postfilter_state, 0x164);
RS3D_CHECK_OFFSET(stream_decoder, last_lag, 0x166);
RS3D_CHECK_OFFSET(stream_decoder, coeff_hist, 0x168);
RS3D_CHECK_OFFSET(stream_decoder, coeff_bank, 0x188);
RS3D_CHECK_OFFSET(stream_decoder, run_blocks_left, 0x18a);
RS3D_CHECK_OFFSET(stream_decoder, silent_blocks_left, 0x18c);
RS3D_CHECK_OFFSET(stream_decoder, source, 0x190);
RS3D_CHECK_OFFSET(stream_decoder, pcm, 0x194);
RS3D_CHECK_OFFSET(stream_decoder, pcm_samples, 0x198);
RS3D_CHECK_OFFSET(stream_decoder, fetch_ring, 0x19c);
RS3D_CHECK_OFFSET(stream_decoder, blocks_left, 0x419c);
RS3D_CHECK_OFFSET(stream_decoder, rate, 0x419e);
RS3D_CHECK_OFFSET(stream_decoder, fetch_dwords_left, 0x41a0);
RS3D_CHECK_OFFSET(stream_decoder, play_samples_left, 0x41a4);
RS3D_CHECK_OFFSET(stream_decoder, bit_pos, 0x41a8);
RS3D_CHECK_OFFSET(stream_decoder, consumed_bytes, 0x41ac);
RS3D_CHECK_OFFSET(stream_decoder, fetched_bytes, 0x41b0);
RS3D_CHECK_OFFSET(stream_decoder, play_pos, 0x41b4);
RS3D_CHECK_OFFSET(stream_decoder, decode_pos, 0x41b8);
RS3D_CHECK_OFFSET(stream_decoder, field_0x41bc, 0x41bc);
RS3D_CHECK_OFFSET(stream_decoder, state, 0x41bd);
RS3D_CHECK_OFFSET(stream_decoder, blocks_per_pass, 0x41be);
RS3D_CHECK_OFFSET(stream_decoder, fetch_done, 0x41bf);

struct stream_slot {
    stream_decoder decoder;   /* 0x0 */
    byte state;   /* 0x41c0 */
    byte vol;   /* 0x41c1 */
    byte pan;   /* 0x41c2 */
    byte span;   /* 0x41c3 */
    byte prio;   /* 0x41c4 */
    unsigned char _gap_0x41c5[3];
    uint frq;   /* 0x41c8 */
    uint stid;   /* 0x41cc */
    short *buffer;   /* 0x41d0 */
    uint samples;   /* 0x41d4 */
    uint played_samples;   /* 0x41d8 */
    float duration;   /* 0x41dc */
    byte stop_countdown;   /* 0x41e0 */
    byte fxvol;   /* 0x41e1 */
    unsigned char _gap_0x41e2[2];
    uint handle;   /* 0x41e4 */
};
RS3D_CHECK_SIZE(stream_slot, 0x41e8);
RS3D_CHECK_OFFSET(stream_slot, decoder, 0x0);
RS3D_CHECK_OFFSET(stream_slot, state, 0x41c0);
RS3D_CHECK_OFFSET(stream_slot, vol, 0x41c1);
RS3D_CHECK_OFFSET(stream_slot, pan, 0x41c2);
RS3D_CHECK_OFFSET(stream_slot, span, 0x41c3);
RS3D_CHECK_OFFSET(stream_slot, prio, 0x41c4);
RS3D_CHECK_OFFSET(stream_slot, frq, 0x41c8);
RS3D_CHECK_OFFSET(stream_slot, stid, 0x41cc);
RS3D_CHECK_OFFSET(stream_slot, buffer, 0x41d0);
RS3D_CHECK_OFFSET(stream_slot, samples, 0x41d4);
RS3D_CHECK_OFFSET(stream_slot, played_samples, 0x41d8);
RS3D_CHECK_OFFSET(stream_slot, duration, 0x41dc);
RS3D_CHECK_OFFSET(stream_slot, stop_countdown, 0x41e0);
RS3D_CHECK_OFFSET(stream_slot, fxvol, 0x41e1);
RS3D_CHECK_OFFSET(stream_slot, handle, 0x41e4);

typedef int __cdecl streamer_error_fn(int code, char *name);

typedef void __cdecl streamer_services_close_fn(void *streamer);

typedef int __cdecl streamer_services_create_fn(void **streamer, uint buffer_size, int max_frame_size);

typedef void __cdecl streamer_services_destroy_fn(void **streamer);

typedef int __cdecl streamer_services_field_0xc_fn(void *streamer);

typedef void __cdecl streamer_services_fill_fn(void *streamer, int max_bytes);

typedef int __cdecl streamer_services_get_fill_fn(void *streamer);

typedef int __cdecl streamer_services_get_frame_fn(void *streamer, int frame_size);

typedef int __cdecl streamer_services_open_fn(void *streamer, char *name, int offset);

struct streamer_services {
    streamer_services_create_fn *create;   /* 0x0 */
    streamer_services_destroy_fn *destroy;   /* 0x4 */
    streamer_services_open_fn *open;   /* 0x8 */
    streamer_services_field_0xc_fn *is_ready;   /* 0xc */
    streamer_services_fill_fn *fill;   /* 0x10 */
    streamer_services_get_frame_fn *get_frame;   /* 0x14 */
    streamer_services_close_fn *close;   /* 0x18 */
    streamer_services_get_fill_fn *get_fill;   /* 0x1c */
};
RS3D_CHECK_SIZE(streamer_services, 0x20);
RS3D_CHECK_OFFSET(streamer_services, create, 0x0);
RS3D_CHECK_OFFSET(streamer_services, destroy, 0x4);
RS3D_CHECK_OFFSET(streamer_services, open, 0x8);
RS3D_CHECK_OFFSET(streamer_services, is_ready, 0xc);
RS3D_CHECK_OFFSET(streamer_services, fill, 0x10);
RS3D_CHECK_OFFSET(streamer_services, get_frame, 0x14);
RS3D_CHECK_OFFSET(streamer_services, close, 0x18);
RS3D_CHECK_OFFSET(streamer_services, get_fill, 0x1c);

struct streamer_state {
    byte *buffer;   /* 0x0 */
    byte *buffer_end;   /* 0x4 */
    int buffer_size;   /* 0x8 */
    int max_frame_size;   /* 0xc */
    int busy;   /* 0x10 */
    int rewind_pending;   /* 0x14 */
    int has_data;   /* 0x18 */
    byte *start_pos;   /* 0x1c */
    int start_skip;   /* 0x20 */
    byte *write_pos;   /* 0x24 */
    byte *read_pos;   /* 0x28 */
    int frame_size;   /* 0x2c */
    void *file;   /* 0x30 */
    int file_pos;   /* 0x34 */
    int file_size;   /* 0x38 */
    char file_name[200];   /* 0x3c */
    int open_offset;   /* 0x104 */
    int open_pending;   /* 0x108 */
    streamer_error_fn *error_callback;   /* 0x10c */
};
RS3D_CHECK_SIZE(streamer_state, 0x110);
RS3D_CHECK_OFFSET(streamer_state, buffer, 0x0);
RS3D_CHECK_OFFSET(streamer_state, buffer_end, 0x4);
RS3D_CHECK_OFFSET(streamer_state, buffer_size, 0x8);
RS3D_CHECK_OFFSET(streamer_state, max_frame_size, 0xc);
RS3D_CHECK_OFFSET(streamer_state, busy, 0x10);
RS3D_CHECK_OFFSET(streamer_state, rewind_pending, 0x14);
RS3D_CHECK_OFFSET(streamer_state, has_data, 0x18);
RS3D_CHECK_OFFSET(streamer_state, start_pos, 0x1c);
RS3D_CHECK_OFFSET(streamer_state, start_skip, 0x20);
RS3D_CHECK_OFFSET(streamer_state, write_pos, 0x24);
RS3D_CHECK_OFFSET(streamer_state, read_pos, 0x28);
RS3D_CHECK_OFFSET(streamer_state, frame_size, 0x2c);
RS3D_CHECK_OFFSET(streamer_state, file, 0x30);
RS3D_CHECK_OFFSET(streamer_state, file_pos, 0x34);
RS3D_CHECK_OFFSET(streamer_state, file_size, 0x38);
RS3D_CHECK_OFFSET(streamer_state, file_name, 0x3c);
RS3D_CHECK_OFFSET(streamer_state, open_offset, 0x104);
RS3D_CHECK_OFFSET(streamer_state, open_pending, 0x108);
RS3D_CHECK_OFFSET(streamer_state, error_callback, 0x10c);

struct subtitle {
    ushort text_id;   /* 0x0 */
    uchar laid_out;   /* 0x2 */
    uchar page;   /* 0x3 */
    uchar num_lines;   /* 0x4 */
    uchar line_height;   /* 0x5 */
    ushort pad_0x6;   /* 0x6 */
    uint voice;   /* 0x8 */
    short scroll_y;   /* 0xc */
    ushort chars_shown;   /* 0xe */
    ushort num_chars;   /* 0x10 */
    short x;   /* 0x12 */
    short y;   /* 0x14 */
    short width;   /* 0x16 */
    float timer;   /* 0x18 */
    float duration;   /* 0x1c */
};
RS3D_CHECK_SIZE(subtitle, 0x20);
RS3D_CHECK_OFFSET(subtitle, text_id, 0x0);
RS3D_CHECK_OFFSET(subtitle, laid_out, 0x2);
RS3D_CHECK_OFFSET(subtitle, page, 0x3);
RS3D_CHECK_OFFSET(subtitle, num_lines, 0x4);
RS3D_CHECK_OFFSET(subtitle, line_height, 0x5);
RS3D_CHECK_OFFSET(subtitle, pad_0x6, 0x6);
RS3D_CHECK_OFFSET(subtitle, voice, 0x8);
RS3D_CHECK_OFFSET(subtitle, scroll_y, 0xc);
RS3D_CHECK_OFFSET(subtitle, chars_shown, 0xe);
RS3D_CHECK_OFFSET(subtitle, num_chars, 0x10);
RS3D_CHECK_OFFSET(subtitle, x, 0x12);
RS3D_CHECK_OFFSET(subtitle, y, 0x14);
RS3D_CHECK_OFFSET(subtitle, width, 0x16);
RS3D_CHECK_OFFSET(subtitle, timer, 0x18);
RS3D_CHECK_OFFSET(subtitle, duration, 0x1c);

struct swe_object {
    swe_object *next;   /* 0x0 */
    swe_object *prev;   /* 0x4 */
    int type;   /* 0x8 */
    char name[40];   /* 0xc */
    bitmap_clip_rect rect;   /* 0x34 */
    int hitpoly[8];   /* 0x44 */
    int border_thickness;   /* 0x64 */
    int border_spacing;   /* 0x68 */
    uint border_color;   /* 0x6c */
    uint foreground_color;   /* 0x70 */
    uint background_color;   /* 0x74 */
    int anim_start;   /* 0x78 */
    int anim_duration;   /* 0x7c */
    int ease_out;   /* 0x80 */
    int ease_in;   /* 0x84 */
    int rollover_sound;   /* 0x88 */
    int activate_sound;   /* 0x8c */
    int unrollover_sound;   /* 0x90 */
    int pointer;   /* 0x94 */
    int flags;   /* 0x98 */
    int code;   /* 0x9c */
    int symtab;   /* 0xa0 */
    char link_dir[200];   /* 0xa4 */
    char link_file[64];   /* 0x16c */
    scrobject_services *services;   /* 0x1ac */
    char slave[40];   /* 0x1b0 */
    unsigned char _gap_0x1d8[4];
    int drawn;   /* 0x1dc */
};
RS3D_CHECK_SIZE(swe_object, 0x1e0);
RS3D_CHECK_OFFSET(swe_object, next, 0x0);
RS3D_CHECK_OFFSET(swe_object, prev, 0x4);
RS3D_CHECK_OFFSET(swe_object, type, 0x8);
RS3D_CHECK_OFFSET(swe_object, name, 0xc);
RS3D_CHECK_OFFSET(swe_object, rect, 0x34);
RS3D_CHECK_OFFSET(swe_object, hitpoly, 0x44);
RS3D_CHECK_OFFSET(swe_object, border_thickness, 0x64);
RS3D_CHECK_OFFSET(swe_object, border_spacing, 0x68);
RS3D_CHECK_OFFSET(swe_object, border_color, 0x6c);
RS3D_CHECK_OFFSET(swe_object, foreground_color, 0x70);
RS3D_CHECK_OFFSET(swe_object, background_color, 0x74);
RS3D_CHECK_OFFSET(swe_object, anim_start, 0x78);
RS3D_CHECK_OFFSET(swe_object, anim_duration, 0x7c);
RS3D_CHECK_OFFSET(swe_object, ease_out, 0x80);
RS3D_CHECK_OFFSET(swe_object, ease_in, 0x84);
RS3D_CHECK_OFFSET(swe_object, rollover_sound, 0x88);
RS3D_CHECK_OFFSET(swe_object, activate_sound, 0x8c);
RS3D_CHECK_OFFSET(swe_object, unrollover_sound, 0x90);
RS3D_CHECK_OFFSET(swe_object, pointer, 0x94);
RS3D_CHECK_OFFSET(swe_object, flags, 0x98);
RS3D_CHECK_OFFSET(swe_object, code, 0x9c);
RS3D_CHECK_OFFSET(swe_object, symtab, 0xa0);
RS3D_CHECK_OFFSET(swe_object, link_dir, 0xa4);
RS3D_CHECK_OFFSET(swe_object, link_file, 0x16c);
RS3D_CHECK_OFFSET(swe_object, services, 0x1ac);
RS3D_CHECK_OFFSET(swe_object, slave, 0x1b0);
RS3D_CHECK_OFFSET(swe_object, drawn, 0x1dc);

struct swe_anim {
    swe_object object;   /* 0x0 */
    char anim_dir[200];   /* 0x1e0 */
    char anim_file[64];   /* 0x2a8 */
    char cur_anim_dir[200];   /* 0x2e8 */
    char cur_anim_file[64];   /* 0x3b0 */
    int frame_rate;   /* 0x3f0 */
    int field_0x3f4;   /* 0x3f4 */
    uint anim_flags;   /* 0x3f8 */
    animplay_player *anim;   /* 0x3fc */
    int xshift;   /* 0x400 */
    int yshift;   /* 0x404 */
    int once;   /* 0x408 */
    int max_frame_size;   /* 0x40c */
    int spool_size;   /* 0x410 */
    int drawn;   /* 0x414 */
    int done;   /* 0x418 */
};
RS3D_CHECK_SIZE(swe_anim, 0x41c);
RS3D_CHECK_OFFSET(swe_anim, object, 0x0);
RS3D_CHECK_OFFSET(swe_anim, anim_dir, 0x1e0);
RS3D_CHECK_OFFSET(swe_anim, anim_file, 0x2a8);
RS3D_CHECK_OFFSET(swe_anim, cur_anim_dir, 0x2e8);
RS3D_CHECK_OFFSET(swe_anim, cur_anim_file, 0x3b0);
RS3D_CHECK_OFFSET(swe_anim, frame_rate, 0x3f0);
RS3D_CHECK_OFFSET(swe_anim, field_0x3f4, 0x3f4);
RS3D_CHECK_OFFSET(swe_anim, anim_flags, 0x3f8);
RS3D_CHECK_OFFSET(swe_anim, anim, 0x3fc);
RS3D_CHECK_OFFSET(swe_anim, xshift, 0x400);
RS3D_CHECK_OFFSET(swe_anim, yshift, 0x404);
RS3D_CHECK_OFFSET(swe_anim, once, 0x408);
RS3D_CHECK_OFFSET(swe_anim, max_frame_size, 0x40c);
RS3D_CHECK_OFFSET(swe_anim, spool_size, 0x410);
RS3D_CHECK_OFFSET(swe_anim, drawn, 0x414);
RS3D_CHECK_OFFSET(swe_anim, done, 0x418);

struct swe_arrow {
    swe_object object;   /* 0x0 */
    int head_type;   /* 0x1e0 */
    int body_type;   /* 0x1e4 */
    int start_opacity;   /* 0x1e8 */
    int final_opacity;   /* 0x1ec */
    uint arrow_flags;   /* 0x1f0 */
    int drawn;   /* 0x1f4 */
    int cur_length;   /* 0x1f8 */
};
RS3D_CHECK_SIZE(swe_arrow, 0x1fc);
RS3D_CHECK_OFFSET(swe_arrow, object, 0x0);
RS3D_CHECK_OFFSET(swe_arrow, head_type, 0x1e0);
RS3D_CHECK_OFFSET(swe_arrow, body_type, 0x1e4);
RS3D_CHECK_OFFSET(swe_arrow, start_opacity, 0x1e8);
RS3D_CHECK_OFFSET(swe_arrow, final_opacity, 0x1ec);
RS3D_CHECK_OFFSET(swe_arrow, arrow_flags, 0x1f0);
RS3D_CHECK_OFFSET(swe_arrow, drawn, 0x1f4);
RS3D_CHECK_OFFSET(swe_arrow, cur_length, 0x1f8);

struct swe_graphic {
    swe_object object;   /* 0x0 */
    void *images;   /* 0x1e0 */
    int format;   /* 0x1e4 */
    bitmap_clip_rect src;   /* 0x1e8 */
    int image_width;   /* 0x1f8 */
    int image_height;   /* 0x1fc */
    char image_dir[200];   /* 0x200 */
    char image_file[64];   /* 0x2c8 */
    uint palette[256];   /* 0x308 */
    uint hilite_palette[256];   /* 0x708 */
    int pageflip;   /* 0xb08 */
    int frame_rate;   /* 0xb0c */
    int end_hold;   /* 0xb10 */
    int start_hold;   /* 0xb14 */
    int slide_x;   /* 0xb18 */
    int slide_y;   /* 0xb1c */
    int start_opacity;   /* 0xb20 */
    int final_opacity;   /* 0xb24 */
    int brightness;   /* 0xb28 */
    int contrast;   /* 0xb2c */
    int transparent_color;   /* 0xb30 */
    uint image_flags;   /* 0xb34 */
    bitmap_clip_rect dirty_rect;   /* 0xb38 */
    int cur_slide_x;   /* 0xb48 */
    int cur_slide_y;   /* 0xb4c */
    int cur_opacity;   /* 0xb50 */
    uint cur_state;   /* 0xb54 */
    int drawn;   /* 0xb58 */
    int num_frames;   /* 0xb5c */
    int frame;   /* 0xb60 */
    int hold;   /* 0xb64 */
    int reverse;   /* 0xb68 */
    int last_time;   /* 0xb6c */
    int frame_time;   /* 0xb70 */
};
RS3D_CHECK_SIZE(swe_graphic, 0xb74);
RS3D_CHECK_OFFSET(swe_graphic, object, 0x0);
RS3D_CHECK_OFFSET(swe_graphic, images, 0x1e0);
RS3D_CHECK_OFFSET(swe_graphic, format, 0x1e4);
RS3D_CHECK_OFFSET(swe_graphic, src, 0x1e8);
RS3D_CHECK_OFFSET(swe_graphic, image_width, 0x1f8);
RS3D_CHECK_OFFSET(swe_graphic, image_height, 0x1fc);
RS3D_CHECK_OFFSET(swe_graphic, image_dir, 0x200);
RS3D_CHECK_OFFSET(swe_graphic, image_file, 0x2c8);
RS3D_CHECK_OFFSET(swe_graphic, palette, 0x308);
RS3D_CHECK_OFFSET(swe_graphic, hilite_palette, 0x708);
RS3D_CHECK_OFFSET(swe_graphic, pageflip, 0xb08);
RS3D_CHECK_OFFSET(swe_graphic, frame_rate, 0xb0c);
RS3D_CHECK_OFFSET(swe_graphic, end_hold, 0xb10);
RS3D_CHECK_OFFSET(swe_graphic, start_hold, 0xb14);
RS3D_CHECK_OFFSET(swe_graphic, slide_x, 0xb18);
RS3D_CHECK_OFFSET(swe_graphic, slide_y, 0xb1c);
RS3D_CHECK_OFFSET(swe_graphic, start_opacity, 0xb20);
RS3D_CHECK_OFFSET(swe_graphic, final_opacity, 0xb24);
RS3D_CHECK_OFFSET(swe_graphic, brightness, 0xb28);
RS3D_CHECK_OFFSET(swe_graphic, contrast, 0xb2c);
RS3D_CHECK_OFFSET(swe_graphic, transparent_color, 0xb30);
RS3D_CHECK_OFFSET(swe_graphic, image_flags, 0xb34);
RS3D_CHECK_OFFSET(swe_graphic, dirty_rect, 0xb38);
RS3D_CHECK_OFFSET(swe_graphic, cur_slide_x, 0xb48);
RS3D_CHECK_OFFSET(swe_graphic, cur_slide_y, 0xb4c);
RS3D_CHECK_OFFSET(swe_graphic, cur_opacity, 0xb50);
RS3D_CHECK_OFFSET(swe_graphic, cur_state, 0xb54);
RS3D_CHECK_OFFSET(swe_graphic, drawn, 0xb58);
RS3D_CHECK_OFFSET(swe_graphic, num_frames, 0xb5c);
RS3D_CHECK_OFFSET(swe_graphic, frame, 0xb60);
RS3D_CHECK_OFFSET(swe_graphic, hold, 0xb64);
RS3D_CHECK_OFFSET(swe_graphic, reverse, 0xb68);
RS3D_CHECK_OFFSET(swe_graphic, last_time, 0xb6c);
RS3D_CHECK_OFFSET(swe_graphic, frame_time, 0xb70);

struct swe_graphic_cache_entry {
    char *filename;   /* 0x0 */
    int frames;   /* 0x4 */
    int width;   /* 0x8 */
    int height;   /* 0xc */
    int format;   /* 0x10 */
    uint palette[256];   /* 0x14 */
    bitmap **bitmaps;   /* 0x414 */
};
RS3D_CHECK_SIZE(swe_graphic_cache_entry, 0x418);
RS3D_CHECK_OFFSET(swe_graphic_cache_entry, filename, 0x0);
RS3D_CHECK_OFFSET(swe_graphic_cache_entry, frames, 0x4);
RS3D_CHECK_OFFSET(swe_graphic_cache_entry, width, 0x8);
RS3D_CHECK_OFFSET(swe_graphic_cache_entry, height, 0xc);
RS3D_CHECK_OFFSET(swe_graphic_cache_entry, format, 0x10);
RS3D_CHECK_OFFSET(swe_graphic_cache_entry, palette, 0x14);
RS3D_CHECK_OFFSET(swe_graphic_cache_entry, bitmaps, 0x414);

struct swe_mapnode_map {
    swe_object object;   /* 0x0 */
    list_node list_link;   /* 0x1e0 */
    char view_dir[200];   /* 0x1e8 */
    char view_file[64];   /* 0x2b0 */
    char node[50];   /* 0x2f0 */
    unsigned char _gap_0x322[2];
    uint text_color;   /* 0x324 */
    uint hilite_text_color;   /* 0x328 */
    uint node_color;   /* 0x32c */
    uint hilite_node_color;   /* 0x330 */
    uint link_color;   /* 0x334 */
    unsigned char _gap_0x338[4];
    int slide_x;   /* 0x33c */
    int slide_y;   /* 0x340 */
    int start_opacity;   /* 0x344 */
    int final_opacity;   /* 0x348 */
    int field_0x34c;   /* 0x34c */
    int node_x;   /* 0x350 */
    int node_y;   /* 0x354 */
    int field_0x358;   /* 0x358 */
    int cur_link_hilite;   /* 0x35c */
    int link_owner;   /* 0x360 */
    int drawn;   /* 0x364 */
    int cur_slide_x;   /* 0x368 */
    int cur_slide_y;   /* 0x36c */
    int cur_opacity;   /* 0x370 */
    uint cur_state;   /* 0x374 */
};
RS3D_CHECK_SIZE(swe_mapnode_map, 0x378);
RS3D_CHECK_OFFSET(swe_mapnode_map, object, 0x0);
RS3D_CHECK_OFFSET(swe_mapnode_map, list_link, 0x1e0);
RS3D_CHECK_OFFSET(swe_mapnode_map, view_dir, 0x1e8);
RS3D_CHECK_OFFSET(swe_mapnode_map, view_file, 0x2b0);
RS3D_CHECK_OFFSET(swe_mapnode_map, node, 0x2f0);
RS3D_CHECK_OFFSET(swe_mapnode_map, text_color, 0x324);
RS3D_CHECK_OFFSET(swe_mapnode_map, hilite_text_color, 0x328);
RS3D_CHECK_OFFSET(swe_mapnode_map, node_color, 0x32c);
RS3D_CHECK_OFFSET(swe_mapnode_map, hilite_node_color, 0x330);
RS3D_CHECK_OFFSET(swe_mapnode_map, link_color, 0x334);
RS3D_CHECK_OFFSET(swe_mapnode_map, slide_x, 0x33c);
RS3D_CHECK_OFFSET(swe_mapnode_map, slide_y, 0x340);
RS3D_CHECK_OFFSET(swe_mapnode_map, start_opacity, 0x344);
RS3D_CHECK_OFFSET(swe_mapnode_map, final_opacity, 0x348);
RS3D_CHECK_OFFSET(swe_mapnode_map, field_0x34c, 0x34c);
RS3D_CHECK_OFFSET(swe_mapnode_map, node_x, 0x350);
RS3D_CHECK_OFFSET(swe_mapnode_map, node_y, 0x354);
RS3D_CHECK_OFFSET(swe_mapnode_map, field_0x358, 0x358);
RS3D_CHECK_OFFSET(swe_mapnode_map, cur_link_hilite, 0x35c);
RS3D_CHECK_OFFSET(swe_mapnode_map, link_owner, 0x360);
RS3D_CHECK_OFFSET(swe_mapnode_map, drawn, 0x364);
RS3D_CHECK_OFFSET(swe_mapnode_map, cur_slide_x, 0x368);
RS3D_CHECK_OFFSET(swe_mapnode_map, cur_slide_y, 0x36c);
RS3D_CHECK_OFFSET(swe_mapnode_map, cur_opacity, 0x370);
RS3D_CHECK_OFFSET(swe_mapnode_map, cur_state, 0x374);

struct swe_mapnode_node {
    swe_object object;   /* 0x0 */
    list_node list_link;   /* 0x1e0 */
    char name[50];   /* 0x1e8 */
    char alias[50];   /* 0x21a */
    uint flags;   /* 0x24c */
    uint text_color;   /* 0x250 */
    uint node_color;   /* 0x254 */
    uint link_color;   /* 0x258 */
    int radius;   /* 0x25c */
    int text_x_offset;   /* 0x260 */
    int text_y_offset;   /* 0x264 */
    unsigned char _gap_0x268[16];
    int num_links;   /* 0x278 */
    char links[8][50];   /* 0x27c */
    int link_x[8];   /* 0x40c */
    int link_y[8];   /* 0x42c */
    int drawn;   /* 0x44c */
};
RS3D_CHECK_SIZE(swe_mapnode_node, 0x450);
RS3D_CHECK_OFFSET(swe_mapnode_node, object, 0x0);
RS3D_CHECK_OFFSET(swe_mapnode_node, list_link, 0x1e0);
RS3D_CHECK_OFFSET(swe_mapnode_node, name, 0x1e8);
RS3D_CHECK_OFFSET(swe_mapnode_node, alias, 0x21a);
RS3D_CHECK_OFFSET(swe_mapnode_node, flags, 0x24c);
RS3D_CHECK_OFFSET(swe_mapnode_node, text_color, 0x250);
RS3D_CHECK_OFFSET(swe_mapnode_node, node_color, 0x254);
RS3D_CHECK_OFFSET(swe_mapnode_node, link_color, 0x258);
RS3D_CHECK_OFFSET(swe_mapnode_node, radius, 0x25c);
RS3D_CHECK_OFFSET(swe_mapnode_node, text_x_offset, 0x260);
RS3D_CHECK_OFFSET(swe_mapnode_node, text_y_offset, 0x264);
RS3D_CHECK_OFFSET(swe_mapnode_node, num_links, 0x278);
RS3D_CHECK_OFFSET(swe_mapnode_node, links, 0x27c);
RS3D_CHECK_OFFSET(swe_mapnode_node, link_x, 0x40c);
RS3D_CHECK_OFFSET(swe_mapnode_node, link_y, 0x42c);
RS3D_CHECK_OFFSET(swe_mapnode_node, drawn, 0x44c);

struct swe_radio {
    swe_object object;   /* 0x0 */
    char check_text[21];   /* 0x1e0 */
    char uncheck_text[21];   /* 0x1f5 */
    unsigned char _gap_0x20a[2];
    char *text;   /* 0x20c */
    uint radio_flags;   /* 0x210 */
    uint foreground_color;   /* 0x214 */
    uint background_color;   /* 0x218 */
    int border_thickness;   /* 0x21c */
    int border_spacing;   /* 0x220 */
    uint border_color;   /* 0x224 */
    int checked_line;   /* 0x228 */
    int line_height;   /* 0x22c */
    int mark_width;   /* 0x230 */
    int num_lines;   /* 0x234 */
    int line_start[20];   /* 0x238 */
    int line_length[20];   /* 0x288 */
    int drawn;   /* 0x2d8 */
    uint cur_state;   /* 0x2dc */
};
RS3D_CHECK_SIZE(swe_radio, 0x2e0);
RS3D_CHECK_OFFSET(swe_radio, object, 0x0);
RS3D_CHECK_OFFSET(swe_radio, check_text, 0x1e0);
RS3D_CHECK_OFFSET(swe_radio, uncheck_text, 0x1f5);
RS3D_CHECK_OFFSET(swe_radio, text, 0x20c);
RS3D_CHECK_OFFSET(swe_radio, radio_flags, 0x210);
RS3D_CHECK_OFFSET(swe_radio, foreground_color, 0x214);
RS3D_CHECK_OFFSET(swe_radio, background_color, 0x218);
RS3D_CHECK_OFFSET(swe_radio, border_thickness, 0x21c);
RS3D_CHECK_OFFSET(swe_radio, border_spacing, 0x220);
RS3D_CHECK_OFFSET(swe_radio, border_color, 0x224);
RS3D_CHECK_OFFSET(swe_radio, checked_line, 0x228);
RS3D_CHECK_OFFSET(swe_radio, line_height, 0x22c);
RS3D_CHECK_OFFSET(swe_radio, mark_width, 0x230);
RS3D_CHECK_OFFSET(swe_radio, num_lines, 0x234);
RS3D_CHECK_OFFSET(swe_radio, line_start, 0x238);
RS3D_CHECK_OFFSET(swe_radio, line_length, 0x288);
RS3D_CHECK_OFFSET(swe_radio, drawn, 0x2d8);
RS3D_CHECK_OFFSET(swe_radio, cur_state, 0x2dc);

struct swe_scroll {
    swe_object object;   /* 0x0 */
    uint hilite_foreground_color;   /* 0x1e0 */
    uint hilite_background_color;   /* 0x1e4 */
    char *lines[500];   /* 0x1e8 */
    int font;   /* 0x9b8 */
    uint scroll_flags;   /* 0x9bc */
    int num_visible;   /* 0x9c0 */
    int num_records;   /* 0x9c4 */
    int line_height;   /* 0x9c8 */
    int border_top;   /* 0x9cc */
    int border_bottom;   /* 0x9d0 */
    int border_left;   /* 0x9d4 */
    int border_right;   /* 0x9d8 */
    int line_gap;   /* 0x9dc */
    dbs_database *database;   /* 0x9e0 */
    int record;   /* 0x9e4 */
    int field;   /* 0x9e8 */
    char database_dir[200];   /* 0x9ec */
    char database_file[64];   /* 0xab4 */
    int slide_x;   /* 0xaf4 */
    int slide_y;   /* 0xaf8 */
    int start_opacity;   /* 0xafc */
    int final_opacity;   /* 0xb00 */
    int top_record;   /* 0xb04 */
    bitmap_clip_rect text_rect;   /* 0xb08 */
    void *scrollbar;   /* 0xb18 */
    int drawn;   /* 0xb1c */
    int cur_slide_x;   /* 0xb20 */
    int cur_slide_y;   /* 0xb24 */
    int cur_opacity;   /* 0xb28 */
    uint cur_state;   /* 0xb2c */
};
RS3D_CHECK_SIZE(swe_scroll, 0xb30);
RS3D_CHECK_OFFSET(swe_scroll, object, 0x0);
RS3D_CHECK_OFFSET(swe_scroll, hilite_foreground_color, 0x1e0);
RS3D_CHECK_OFFSET(swe_scroll, hilite_background_color, 0x1e4);
RS3D_CHECK_OFFSET(swe_scroll, lines, 0x1e8);
RS3D_CHECK_OFFSET(swe_scroll, font, 0x9b8);
RS3D_CHECK_OFFSET(swe_scroll, scroll_flags, 0x9bc);
RS3D_CHECK_OFFSET(swe_scroll, num_visible, 0x9c0);
RS3D_CHECK_OFFSET(swe_scroll, num_records, 0x9c4);
RS3D_CHECK_OFFSET(swe_scroll, line_height, 0x9c8);
RS3D_CHECK_OFFSET(swe_scroll, border_top, 0x9cc);
RS3D_CHECK_OFFSET(swe_scroll, border_bottom, 0x9d0);
RS3D_CHECK_OFFSET(swe_scroll, border_left, 0x9d4);
RS3D_CHECK_OFFSET(swe_scroll, border_right, 0x9d8);
RS3D_CHECK_OFFSET(swe_scroll, line_gap, 0x9dc);
RS3D_CHECK_OFFSET(swe_scroll, database, 0x9e0);
RS3D_CHECK_OFFSET(swe_scroll, record, 0x9e4);
RS3D_CHECK_OFFSET(swe_scroll, field, 0x9e8);
RS3D_CHECK_OFFSET(swe_scroll, database_dir, 0x9ec);
RS3D_CHECK_OFFSET(swe_scroll, database_file, 0xab4);
RS3D_CHECK_OFFSET(swe_scroll, slide_x, 0xaf4);
RS3D_CHECK_OFFSET(swe_scroll, slide_y, 0xaf8);
RS3D_CHECK_OFFSET(swe_scroll, start_opacity, 0xafc);
RS3D_CHECK_OFFSET(swe_scroll, final_opacity, 0xb00);
RS3D_CHECK_OFFSET(swe_scroll, top_record, 0xb04);
RS3D_CHECK_OFFSET(swe_scroll, text_rect, 0xb08);
RS3D_CHECK_OFFSET(swe_scroll, scrollbar, 0xb18);
RS3D_CHECK_OFFSET(swe_scroll, drawn, 0xb1c);
RS3D_CHECK_OFFSET(swe_scroll, cur_slide_x, 0xb20);
RS3D_CHECK_OFFSET(swe_scroll, cur_slide_y, 0xb24);
RS3D_CHECK_OFFSET(swe_scroll, cur_opacity, 0xb28);
RS3D_CHECK_OFFSET(swe_scroll, cur_state, 0xb2c);

struct swe_string {
    swe_object object;   /* 0x0 */
    void *widget;   /* 0x1e0 */
    int max_character_count;   /* 0x1e4 */
    int file_value;   /* 0x1e8 */
    uint field_flags;   /* 0x1ec */
    int drawn;   /* 0x1f0 */
};
RS3D_CHECK_SIZE(swe_string, 0x1f4);
RS3D_CHECK_OFFSET(swe_string, object, 0x0);
RS3D_CHECK_OFFSET(swe_string, widget, 0x1e0);
RS3D_CHECK_OFFSET(swe_string, max_character_count, 0x1e4);
RS3D_CHECK_OFFSET(swe_string, file_value, 0x1e8);
RS3D_CHECK_OFFSET(swe_string, field_flags, 0x1ec);
RS3D_CHECK_OFFSET(swe_string, drawn, 0x1f0);

struct swe_text {
    swe_object object;   /* 0x0 */
    char *text;   /* 0x1e0 */
    char *display_text;   /* 0x1e4 */
    int text_start;   /* 0x1e8 */
    unsigned char _gap_0x1ec[4];
    uint text_flags;   /* 0x1f0 */
    uint link_color;   /* 0x1f4 */
    uint hilite_color;   /* 0x1f8 */
    int border_top;   /* 0x1fc */
    int border_bottom;   /* 0x200 */
    int border_left;   /* 0x204 */
    int border_right;   /* 0x208 */
    int font;   /* 0x20c */
    dbs_database *database;   /* 0x210 */
    int record;   /* 0x214 */
    int field;   /* 0x218 */
    char database_dir[200];   /* 0x21c */
    char database_file[64];   /* 0x2e4 */
    int slide_x;   /* 0x324 */
    int slide_y;   /* 0x328 */
    int start_opacity;   /* 0x32c */
    int final_opacity;   /* 0x330 */
    bitmap_clip_rect text_rect;   /* 0x334 */
    void *scrollbar;   /* 0x344 */
    void *old_scrollbar;   /* 0x348 */
    int link_owner;   /* 0x34c */
    int scroll;   /* 0x350 */
    int drawn;   /* 0x354 */
    int cur_link_hilite;   /* 0x358 */
    bitmap_clip_rect dirty_rect;   /* 0x35c */
    int cur_slide_x;   /* 0x36c */
    int cur_slide_y;   /* 0x370 */
    int cur_opacity;   /* 0x374 */
    int cur_hidden;   /* 0x378 */
    uint cur_state;   /* 0x37c */
    int text_bottom;   /* 0x380 */
};
RS3D_CHECK_SIZE(swe_text, 0x384);
RS3D_CHECK_OFFSET(swe_text, object, 0x0);
RS3D_CHECK_OFFSET(swe_text, text, 0x1e0);
RS3D_CHECK_OFFSET(swe_text, display_text, 0x1e4);
RS3D_CHECK_OFFSET(swe_text, text_start, 0x1e8);
RS3D_CHECK_OFFSET(swe_text, text_flags, 0x1f0);
RS3D_CHECK_OFFSET(swe_text, link_color, 0x1f4);
RS3D_CHECK_OFFSET(swe_text, hilite_color, 0x1f8);
RS3D_CHECK_OFFSET(swe_text, border_top, 0x1fc);
RS3D_CHECK_OFFSET(swe_text, border_bottom, 0x200);
RS3D_CHECK_OFFSET(swe_text, border_left, 0x204);
RS3D_CHECK_OFFSET(swe_text, border_right, 0x208);
RS3D_CHECK_OFFSET(swe_text, font, 0x20c);
RS3D_CHECK_OFFSET(swe_text, database, 0x210);
RS3D_CHECK_OFFSET(swe_text, record, 0x214);
RS3D_CHECK_OFFSET(swe_text, field, 0x218);
RS3D_CHECK_OFFSET(swe_text, database_dir, 0x21c);
RS3D_CHECK_OFFSET(swe_text, database_file, 0x2e4);
RS3D_CHECK_OFFSET(swe_text, slide_x, 0x324);
RS3D_CHECK_OFFSET(swe_text, slide_y, 0x328);
RS3D_CHECK_OFFSET(swe_text, start_opacity, 0x32c);
RS3D_CHECK_OFFSET(swe_text, final_opacity, 0x330);
RS3D_CHECK_OFFSET(swe_text, text_rect, 0x334);
RS3D_CHECK_OFFSET(swe_text, scrollbar, 0x344);
RS3D_CHECK_OFFSET(swe_text, old_scrollbar, 0x348);
RS3D_CHECK_OFFSET(swe_text, link_owner, 0x34c);
RS3D_CHECK_OFFSET(swe_text, scroll, 0x350);
RS3D_CHECK_OFFSET(swe_text, drawn, 0x354);
RS3D_CHECK_OFFSET(swe_text, cur_link_hilite, 0x358);
RS3D_CHECK_OFFSET(swe_text, dirty_rect, 0x35c);
RS3D_CHECK_OFFSET(swe_text, cur_slide_x, 0x36c);
RS3D_CHECK_OFFSET(swe_text, cur_slide_y, 0x370);
RS3D_CHECK_OFFSET(swe_text, cur_opacity, 0x374);
RS3D_CHECK_OFFSET(swe_text, cur_hidden, 0x378);
RS3D_CHECK_OFFSET(swe_text, cur_state, 0x37c);
RS3D_CHECK_OFFSET(swe_text, text_bottom, 0x380);

#pragma pack(push, 1)
struct tWAVEFORMATEX {
    WORD wFormatTag;   /* 0x0 */
    WORD nChannels;   /* 0x2 */
    DWORD nSamplesPerSec;   /* 0x4 */
    DWORD nAvgBytesPerSec;   /* 0x8 */
    WORD nBlockAlign;   /* 0xc */
    WORD wBitsPerSample;   /* 0xe */
    WORD cbSize;   /* 0x10 */
};
#pragma pack(pop)
RS3D_CHECK_SIZE(tWAVEFORMATEX, 0x12);
RS3D_CHECK_OFFSET(tWAVEFORMATEX, wFormatTag, 0x0);
RS3D_CHECK_OFFSET(tWAVEFORMATEX, nChannels, 0x2);
RS3D_CHECK_OFFSET(tWAVEFORMATEX, nSamplesPerSec, 0x4);
RS3D_CHECK_OFFSET(tWAVEFORMATEX, nAvgBytesPerSec, 0x8);
RS3D_CHECK_OFFSET(tWAVEFORMATEX, nBlockAlign, 0xc);
RS3D_CHECK_OFFSET(tWAVEFORMATEX, wBitsPerSample, 0xe);
RS3D_CHECK_OFFSET(tWAVEFORMATEX, cbSize, 0x10);

struct tagDDDEVICEIDENTIFIER {
    char szDriver[512];   /* 0x0 */
    char szDescription[512];   /* 0x200 */
    LARGE_INTEGER liDriverVersion;   /* 0x400 */
    DWORD dwVendorId;   /* 0x408 */
    DWORD dwDeviceId;   /* 0x40c */
    DWORD dwSubSysId;   /* 0x410 */
    DWORD dwRevision;   /* 0x414 */
    GUID guidDeviceIdentifier;   /* 0x418 */
};
RS3D_CHECK_SIZE(tagDDDEVICEIDENTIFIER, 0x428);
RS3D_CHECK_OFFSET(tagDDDEVICEIDENTIFIER, szDriver, 0x0);
RS3D_CHECK_OFFSET(tagDDDEVICEIDENTIFIER, szDescription, 0x200);
RS3D_CHECK_OFFSET(tagDDDEVICEIDENTIFIER, liDriverVersion, 0x400);
RS3D_CHECK_OFFSET(tagDDDEVICEIDENTIFIER, dwVendorId, 0x408);
RS3D_CHECK_OFFSET(tagDDDEVICEIDENTIFIER, dwDeviceId, 0x40c);
RS3D_CHECK_OFFSET(tagDDDEVICEIDENTIFIER, dwSubSysId, 0x410);
RS3D_CHECK_OFFSET(tagDDDEVICEIDENTIFIER, dwRevision, 0x414);
RS3D_CHECK_OFFSET(tagDDDEVICEIDENTIFIER, guidDeviceIdentifier, 0x418);

struct tagPOINT {
    LONG x;   /* 0x0 */
    LONG y;   /* 0x4 */
};
RS3D_CHECK_SIZE(tagPOINT, 0x8);
RS3D_CHECK_OFFSET(tagPOINT, x, 0x0);
RS3D_CHECK_OFFSET(tagPOINT, y, 0x4);

struct tagMSG {
    HWND hwnd;   /* 0x0 */
    UINT message;   /* 0x4 */
    WPARAM wParam;   /* 0x8 */
    LPARAM lParam;   /* 0xc */
    DWORD time;   /* 0x10 */
    POINT pt;   /* 0x14 */
};
RS3D_CHECK_SIZE(tagMSG, 0x1c);
RS3D_CHECK_OFFSET(tagMSG, hwnd, 0x0);
RS3D_CHECK_OFFSET(tagMSG, message, 0x4);
RS3D_CHECK_OFFSET(tagMSG, wParam, 0x8);
RS3D_CHECK_OFFSET(tagMSG, lParam, 0xc);
RS3D_CHECK_OFFSET(tagMSG, time, 0x10);
RS3D_CHECK_OFFSET(tagMSG, pt, 0x14);

struct tagPAINTSTRUCT {
    HDC hdc;   /* 0x0 */
    BOOL fErase;   /* 0x4 */
    RECT rcPaint;   /* 0x8 */
    BOOL fRestore;   /* 0x18 */
    BOOL fIncUpdate;   /* 0x1c */
    BYTE rgbReserved[32];   /* 0x20 */
};
RS3D_CHECK_SIZE(tagPAINTSTRUCT, 0x40);
RS3D_CHECK_OFFSET(tagPAINTSTRUCT, hdc, 0x0);
RS3D_CHECK_OFFSET(tagPAINTSTRUCT, fErase, 0x4);
RS3D_CHECK_OFFSET(tagPAINTSTRUCT, rcPaint, 0x8);
RS3D_CHECK_OFFSET(tagPAINTSTRUCT, fRestore, 0x18);
RS3D_CHECK_OFFSET(tagPAINTSTRUCT, fIncUpdate, 0x1c);
RS3D_CHECK_OFFSET(tagPAINTSTRUCT, rgbReserved, 0x20);

struct tagPALETTEENTRY {
    BYTE peRed;   /* 0x0 */
    BYTE peGreen;   /* 0x1 */
    BYTE peBlue;   /* 0x2 */
    BYTE peFlags;   /* 0x3 */
};
RS3D_CHECK_SIZE(tagPALETTEENTRY, 0x4);
RS3D_CHECK_OFFSET(tagPALETTEENTRY, peRed, 0x0);
RS3D_CHECK_OFFSET(tagPALETTEENTRY, peGreen, 0x1);
RS3D_CHECK_OFFSET(tagPALETTEENTRY, peBlue, 0x2);
RS3D_CHECK_OFFSET(tagPALETTEENTRY, peFlags, 0x3);

struct tagSCROLLINFO {
    UINT cbSize;   /* 0x0 */
    UINT fMask;   /* 0x4 */
    int nMin;   /* 0x8 */
    int nMax;   /* 0xc */
    UINT nPage;   /* 0x10 */
    int nPos;   /* 0x14 */
    int nTrackPos;   /* 0x18 */
};
RS3D_CHECK_SIZE(tagSCROLLINFO, 0x1c);
RS3D_CHECK_OFFSET(tagSCROLLINFO, cbSize, 0x0);
RS3D_CHECK_OFFSET(tagSCROLLINFO, fMask, 0x4);
RS3D_CHECK_OFFSET(tagSCROLLINFO, nMin, 0x8);
RS3D_CHECK_OFFSET(tagSCROLLINFO, nMax, 0xc);
RS3D_CHECK_OFFSET(tagSCROLLINFO, nPage, 0x10);
RS3D_CHECK_OFFSET(tagSCROLLINFO, nPos, 0x14);
RS3D_CHECK_OFFSET(tagSCROLLINFO, nTrackPos, 0x18);

struct tagWNDCLASSA {
    UINT style;   /* 0x0 */
    WNDPROC lpfnWndProc;   /* 0x4 */
    int cbClsExtra;   /* 0x8 */
    int cbWndExtra;   /* 0xc */
    HINSTANCE hInstance;   /* 0x10 */
    HICON hIcon;   /* 0x14 */
    HCURSOR hCursor;   /* 0x18 */
    HBRUSH hbrBackground;   /* 0x1c */
    LPCSTR lpszMenuName;   /* 0x20 */
    LPCSTR lpszClassName;   /* 0x24 */
};
RS3D_CHECK_SIZE(tagWNDCLASSA, 0x28);
RS3D_CHECK_OFFSET(tagWNDCLASSA, style, 0x0);
RS3D_CHECK_OFFSET(tagWNDCLASSA, lpfnWndProc, 0x4);
RS3D_CHECK_OFFSET(tagWNDCLASSA, cbClsExtra, 0x8);
RS3D_CHECK_OFFSET(tagWNDCLASSA, cbWndExtra, 0xc);
RS3D_CHECK_OFFSET(tagWNDCLASSA, hInstance, 0x10);
RS3D_CHECK_OFFSET(tagWNDCLASSA, hIcon, 0x14);
RS3D_CHECK_OFFSET(tagWNDCLASSA, hCursor, 0x18);
RS3D_CHECK_OFFSET(tagWNDCLASSA, hbrBackground, 0x1c);
RS3D_CHECK_OFFSET(tagWNDCLASSA, lpszMenuName, 0x20);
RS3D_CHECK_OFFSET(tagWNDCLASSA, lpszClassName, 0x24);

struct tc_cable {
    byte state;   /* 0x0 */
    byte head;   /* 0x1 */
    byte count;   /* 0x2 */
    bool has_target;   /* 0x3 */
    obj_common launch;   /* 0x4 */
    hal_vec3 target;   /* 0x34 */
    hal_vec3 end_pos;   /* 0x40 */
    float end_vel_y;   /* 0x4c */
    int cable_id;   /* 0x50 */
};
RS3D_CHECK_SIZE(tc_cable, 0x54);
RS3D_CHECK_OFFSET(tc_cable, state, 0x0);
RS3D_CHECK_OFFSET(tc_cable, head, 0x1);
RS3D_CHECK_OFFSET(tc_cable, count, 0x2);
RS3D_CHECK_OFFSET(tc_cable, has_target, 0x3);
RS3D_CHECK_OFFSET(tc_cable, launch, 0x4);
RS3D_CHECK_OFFSET(tc_cable, target, 0x34);
RS3D_CHECK_OFFSET(tc_cable, end_pos, 0x40);
RS3D_CHECK_OFFSET(tc_cable, end_vel_y, 0x4c);
RS3D_CHECK_OFFSET(tc_cable, cable_id, 0x50);

struct tc_segment {
    hal_vec3 pos;   /* 0x0 */
    float vel_y;   /* 0xc */
    hal_matrix mtx;   /* 0x10 */
    object_simple_inst inst;   /* 0x40 */
    bool active;   /* 0xdc */
    bool grounded;   /* 0xdd */
    uchar pad_0xde[2];   /* 0xde */
};
RS3D_CHECK_SIZE(tc_segment, 0xe0);
RS3D_CHECK_OFFSET(tc_segment, pos, 0x0);
RS3D_CHECK_OFFSET(tc_segment, vel_y, 0xc);
RS3D_CHECK_OFFSET(tc_segment, mtx, 0x10);
RS3D_CHECK_OFFSET(tc_segment, inst, 0x40);
RS3D_CHECK_OFFSET(tc_segment, active, 0xdc);
RS3D_CHECK_OFFSET(tc_segment, grounded, 0xdd);
RS3D_CHECK_OFFSET(tc_segment, pad_0xde, 0xde);

struct tex_anim {
    hal_texanim_info *buf;   /* 0x0 */
    short num_frames;   /* 0x4 */
    ushort flags;   /* 0x6 */
    uint frame_pos;   /* 0x8 */
    uint speed;   /* 0xc */
};
RS3D_CHECK_SIZE(tex_anim, 0x10);
RS3D_CHECK_OFFSET(tex_anim, buf, 0x0);
RS3D_CHECK_OFFSET(tex_anim, num_frames, 0x4);
RS3D_CHECK_OFFSET(tex_anim, flags, 0x6);
RS3D_CHECK_OFFSET(tex_anim, frame_pos, 0x8);
RS3D_CHECK_OFFSET(tex_anim, speed, 0xc);

struct tex_anim_palette_cycle {
    ushort palette;   /* 0x0 */
    uchar first;   /* 0x2 */
    uchar count;   /* 0x3 */
    ushort flags;   /* 0x4 */
    ushort speed;   /* 0x6 */
    ushort phase;   /* 0x8 */
};
RS3D_CHECK_SIZE(tex_anim_palette_cycle, 0xa);
RS3D_CHECK_OFFSET(tex_anim_palette_cycle, palette, 0x0);
RS3D_CHECK_OFFSET(tex_anim_palette_cycle, first, 0x2);
RS3D_CHECK_OFFSET(tex_anim_palette_cycle, count, 0x3);
RS3D_CHECK_OFFSET(tex_anim_palette_cycle, flags, 0x4);
RS3D_CHECK_OFFSET(tex_anim_palette_cycle, speed, 0x6);
RS3D_CHECK_OFFSET(tex_anim_palette_cycle, phase, 0x8);

#pragma pack(push, 1)
struct text_bitmap_font {
    unsigned char _gap_0x0[4];
    int offsets[128];   /* 0x4 */
    byte glyph_data[1028];   /* 0x204 */
};
#pragma pack(pop)
RS3D_CHECK_SIZE(text_bitmap_font, 0x608);
RS3D_CHECK_OFFSET(text_bitmap_font, offsets, 0x4);
RS3D_CHECK_OFFSET(text_bitmap_font, glyph_data, 0x204);

struct text_font {
    text_font *next;   /* 0x0 */
    text_font *prev;   /* 0x4 */
    void *res;   /* 0x8 */
    int count;   /* 0xc */
    int height;   /* 0x10 */
    int index;   /* 0x14 */
};
RS3D_CHECK_SIZE(text_font, 0x18);
RS3D_CHECK_OFFSET(text_font, next, 0x0);
RS3D_CHECK_OFFSET(text_font, prev, 0x4);
RS3D_CHECK_OFFSET(text_font, res, 0x8);
RS3D_CHECK_OFFSET(text_font, count, 0xc);
RS3D_CHECK_OFFSET(text_font, height, 0x10);
RS3D_CHECK_OFFSET(text_font, index, 0x14);

typedef void __cdecl text_services_close_fn(void **font);

typedef void __cdecl text_services_draw_char_fn(void *font, bitmap *, bitmap_clip_rect *clip, int x, int y, int default_color, int back_color, uint flags, char c);

typedef int __cdecl text_services_draw_fn(void *font, bitmap *, bitmap_clip_rect *clip, int x, int y, int default_color, int back_color, uint flags, bitmap_clip_rect *bounds, char *str);

typedef int __cdecl text_services_get_height_fn(void *font, char *str);

typedef int __cdecl text_services_get_height_n_fn(void *font, char *str, int len);

typedef int __cdecl text_services_get_width_fn(void *font, char *str);

typedef int __cdecl text_services_get_width_n_fn(void *font, char *str, int len);

typedef int __cdecl text_services_open_fn(void **font, int count, char *name, ...);

typedef int __cdecl text_services_printf_fn(void *font, bitmap *, bitmap_clip_rect *clip, int x, int y, int default_color, int back_color, uint flags, bitmap_clip_rect *bounds, char *format, ...);

struct text_services {
    text_services_open_fn *open;   /* 0x0 */
    text_services_close_fn *close;   /* 0x4 */
    text_services_get_width_fn *get_width;   /* 0x8 */
    text_services_get_height_fn *get_height;   /* 0xc */
    text_services_get_width_n_fn *get_width_n;   /* 0x10 */
    text_services_get_height_n_fn *get_height_n;   /* 0x14 */
    text_services_draw_fn *draw;   /* 0x18 */
    text_services_printf_fn *printf;   /* 0x1c */
    text_services_draw_char_fn *draw_char;   /* 0x20 */
};
RS3D_CHECK_SIZE(text_services, 0x24);
RS3D_CHECK_OFFSET(text_services, open, 0x0);
RS3D_CHECK_OFFSET(text_services, close, 0x4);
RS3D_CHECK_OFFSET(text_services, get_width, 0x8);
RS3D_CHECK_OFFSET(text_services, get_height, 0xc);
RS3D_CHECK_OFFSET(text_services, get_width_n, 0x10);
RS3D_CHECK_OFFSET(text_services, get_height_n, 0x14);
RS3D_CHECK_OFFSET(text_services, draw, 0x18);
RS3D_CHECK_OFFSET(text_services, printf, 0x1c);
RS3D_CHECK_OFFSET(text_services, draw_char, 0x20);

struct textres_header {
    ushort num_languages;   /* 0x0 */
    ushort num_strings;   /* 0x2 */
    uint lang_offsets[6];   /* 0x4 */
};
RS3D_CHECK_SIZE(textres_header, 0x1c);
RS3D_CHECK_OFFSET(textres_header, num_languages, 0x0);
RS3D_CHECK_OFFSET(textres_header, num_strings, 0x2);
RS3D_CHECK_OFFSET(textres_header, lang_offsets, 0x4);

struct tile_cache_tile {
    ushort prev;   /* 0x0 */
    ushort next;   /* 0x2 */
    ushort copy_prev;   /* 0x4 */
    ushort copy_next;   /* 0x6 */
    ushort copy_src;   /* 0x8 */
    ushort cnorm[5];   /* 0xa */
    ushort flags;   /* 0x14 */
    ushort index;   /* 0x16 */
    short x;   /* 0x18 */
    short z;   /* 0x1a */
    ushort tcache_index;   /* 0x1c */
    ushort node;   /* 0x1e */
    hal_hmtile patch;   /* 0x20 */
    float mid_height;   /* 0x50 */
    hal_rgba colors[25];   /* 0x54 */
};
RS3D_CHECK_SIZE(tile_cache_tile, 0xb8);
RS3D_CHECK_OFFSET(tile_cache_tile, prev, 0x0);
RS3D_CHECK_OFFSET(tile_cache_tile, next, 0x2);
RS3D_CHECK_OFFSET(tile_cache_tile, copy_prev, 0x4);
RS3D_CHECK_OFFSET(tile_cache_tile, copy_next, 0x6);
RS3D_CHECK_OFFSET(tile_cache_tile, copy_src, 0x8);
RS3D_CHECK_OFFSET(tile_cache_tile, cnorm, 0xa);
RS3D_CHECK_OFFSET(tile_cache_tile, flags, 0x14);
RS3D_CHECK_OFFSET(tile_cache_tile, index, 0x16);
RS3D_CHECK_OFFSET(tile_cache_tile, x, 0x18);
RS3D_CHECK_OFFSET(tile_cache_tile, z, 0x1a);
RS3D_CHECK_OFFSET(tile_cache_tile, tcache_index, 0x1c);
RS3D_CHECK_OFFSET(tile_cache_tile, node, 0x1e);
RS3D_CHECK_OFFSET(tile_cache_tile, patch, 0x20);
RS3D_CHECK_OFFSET(tile_cache_tile, mid_height, 0x50);
RS3D_CHECK_OFFSET(tile_cache_tile, colors, 0x54);

struct timer_entry {
    insane_timer_callback callback;   /* 0x0 */
    int period;   /* 0x4 */
    uint flags;   /* 0x8 */
    void *user;   /* 0xc */
    int busy;   /* 0x10 */
    int count;   /* 0x14 */
    int deferred_busy;   /* 0x18 */
    int ticked;   /* 0x1c */
};
RS3D_CHECK_SIZE(timer_entry, 0x20);
RS3D_CHECK_OFFSET(timer_entry, callback, 0x0);
RS3D_CHECK_OFFSET(timer_entry, period, 0x4);
RS3D_CHECK_OFFSET(timer_entry, flags, 0x8);
RS3D_CHECK_OFFSET(timer_entry, user, 0xc);
RS3D_CHECK_OFFSET(timer_entry, busy, 0x10);
RS3D_CHECK_OFFSET(timer_entry, count, 0x14);
RS3D_CHECK_OFFSET(timer_entry, deferred_busy, 0x18);
RS3D_CHECK_OFFSET(timer_entry, ticked, 0x1c);

typedef int __cdecl timer_services_add_fn(insane_timer_callback callback, int period, uint flags, void *user);

typedef void __cdecl timer_services_field_0x20_fn(int elapsed);

typedef int __cdecl timer_services_get_time_fn(void);

typedef int __cdecl timer_services_get_time_step_fn(void);

typedef void __cdecl timer_services_remove_fn(int timer);

typedef void __cdecl timer_services_resume_fn(void);

typedef void __cdecl timer_services_set_period_fn(int timer, int period);

typedef void __cdecl timer_services_suspend_fn(void);

typedef void __cdecl timer_services_wait_fn(int time);

struct timer_services {
    timer_services_add_fn *add;   /* 0x0 */
    timer_services_remove_fn *remove;   /* 0x4 */
    timer_services_suspend_fn *suspend;   /* 0x8 */
    timer_services_resume_fn *resume;   /* 0xc */
    timer_services_set_period_fn *set_period;   /* 0x10 */
    timer_services_wait_fn *wait;   /* 0x14 */
    timer_services_get_time_fn *get_time;   /* 0x18 */
    timer_services_get_time_step_fn *get_time_step;   /* 0x1c */
    timer_services_field_0x20_fn *adjust;   /* 0x20 */
};
RS3D_CHECK_SIZE(timer_services, 0x24);
RS3D_CHECK_OFFSET(timer_services, add, 0x0);
RS3D_CHECK_OFFSET(timer_services, remove, 0x4);
RS3D_CHECK_OFFSET(timer_services, suspend, 0x8);
RS3D_CHECK_OFFSET(timer_services, resume, 0xc);
RS3D_CHECK_OFFSET(timer_services, set_period, 0x10);
RS3D_CHECK_OFFSET(timer_services, wait, 0x14);
RS3D_CHECK_OFFSET(timer_services, get_time, 0x18);
RS3D_CHECK_OFFSET(timer_services, get_time_step, 0x1c);
RS3D_CHECK_OFFSET(timer_services, adjust, 0x20);

struct title_bio {
    ushort Name;   /* 0x0 */
    unsigned char _gap_0x2[2];
    char *Image;   /* 0x4 */
    ushort Width;   /* 0x8 */
    ushort Height;   /* 0xa */
    ushort X;   /* 0xc */
    ushort Y;   /* 0xe */
    short TitleX;   /* 0x10 */
    ushort Text;   /* 0x12 */
    ushort Indent;   /* 0x14 */
    ushort IndentEnd;   /* 0x16 */
    ushort Speech[5];   /* 0x18 */
    unsigned char _gap_0x22[2];
};
RS3D_CHECK_SIZE(title_bio, 0x24);
RS3D_CHECK_OFFSET(title_bio, Name, 0x0);
RS3D_CHECK_OFFSET(title_bio, Image, 0x4);
RS3D_CHECK_OFFSET(title_bio, Width, 0x8);
RS3D_CHECK_OFFSET(title_bio, Height, 0xa);
RS3D_CHECK_OFFSET(title_bio, X, 0xc);
RS3D_CHECK_OFFSET(title_bio, Y, 0xe);
RS3D_CHECK_OFFSET(title_bio, TitleX, 0x10);
RS3D_CHECK_OFFSET(title_bio, Text, 0x12);
RS3D_CHECK_OFFSET(title_bio, Indent, 0x14);
RS3D_CHECK_OFFSET(title_bio, IndentEnd, 0x16);
RS3D_CHECK_OFFSET(title_bio, Speech, 0x18);

struct title_craft_show {
    uchar State;   /* 0x0 */
    uchar Craft;   /* 0x1 */
    ushort pad_0x2;   /* 0x2 */
    float Time;   /* 0x4 */
    float Fade;   /* 0x8 */
    float Spin;   /* 0xc */
    object_inst *Instance;   /* 0x10 */
    CRAFT_FX_VARS *CraftFX;   /* 0x14 */
    sfx_glow Sfx;   /* 0x18 */
};
RS3D_CHECK_SIZE(title_craft_show, 0x50);
RS3D_CHECK_OFFSET(title_craft_show, State, 0x0);
RS3D_CHECK_OFFSET(title_craft_show, Craft, 0x1);
RS3D_CHECK_OFFSET(title_craft_show, pad_0x2, 0x2);
RS3D_CHECK_OFFSET(title_craft_show, Time, 0x4);
RS3D_CHECK_OFFSET(title_craft_show, Fade, 0x8);
RS3D_CHECK_OFFSET(title_craft_show, Spin, 0xc);
RS3D_CHECK_OFFSET(title_craft_show, Instance, 0x10);
RS3D_CHECK_OFFSET(title_craft_show, CraftFX, 0x14);
RS3D_CHECK_OFFSET(title_craft_show, Sfx, 0x18);

struct title_credits {
    char *Cur;   /* 0x0 */
    char *Script;   /* 0x4 */
    float Hold;   /* 0x8 */
    float Fade;   /* 0xc */
    uint LayerMask;   /* 0x10 */
    uchar State;   /* 0x14 */
    uchar Mode;   /* 0x15 */
    uchar pad_0x16[2];   /* 0x16 */
    char *Left;   /* 0x18 */
    char *Right;   /* 0x1c */
    char *Mid[14];   /* 0x20 */
    float Scroll;   /* 0x58 */
    float ScrollSpeed;   /* 0x5c */
    uchar Quit;   /* 0x60 */
    uchar pad_0x61[3];   /* 0x61 */
};
RS3D_CHECK_SIZE(title_credits, 0x64);
RS3D_CHECK_OFFSET(title_credits, Cur, 0x0);
RS3D_CHECK_OFFSET(title_credits, Script, 0x4);
RS3D_CHECK_OFFSET(title_credits, Hold, 0x8);
RS3D_CHECK_OFFSET(title_credits, Fade, 0xc);
RS3D_CHECK_OFFSET(title_credits, LayerMask, 0x10);
RS3D_CHECK_OFFSET(title_credits, State, 0x14);
RS3D_CHECK_OFFSET(title_credits, Mode, 0x15);
RS3D_CHECK_OFFSET(title_credits, pad_0x16, 0x16);
RS3D_CHECK_OFFSET(title_credits, Left, 0x18);
RS3D_CHECK_OFFSET(title_credits, Right, 0x1c);
RS3D_CHECK_OFFSET(title_credits, Mid, 0x20);
RS3D_CHECK_OFFSET(title_credits, Scroll, 0x58);
RS3D_CHECK_OFFSET(title_credits, ScrollSpeed, 0x5c);
RS3D_CHECK_OFFSET(title_credits, Quit, 0x60);
RS3D_CHECK_OFFSET(title_credits, pad_0x61, 0x61);

struct title_hiscores {
    uchar State;   /* 0x0 */
    char First;   /* 0x1 */
    char Dir;   /* 0x2 */
    unsigned char _gap_0x3[1];
    float Time;   /* 0x4 */
    float LayerX[20];   /* 0x8 */
    float LayerY[20];   /* 0x58 */
};
RS3D_CHECK_SIZE(title_hiscores, 0xa8);
RS3D_CHECK_OFFSET(title_hiscores, State, 0x0);
RS3D_CHECK_OFFSET(title_hiscores, First, 0x1);
RS3D_CHECK_OFFSET(title_hiscores, Dir, 0x2);
RS3D_CHECK_OFFSET(title_hiscores, Time, 0x4);
RS3D_CHECK_OFFSET(title_hiscores, LayerX, 0x8);
RS3D_CHECK_OFFSET(title_hiscores, LayerY, 0x58);

struct title_letter_quad {
    hal_quad_gouraud Quad;   /* 0x0 */
    short Normal;   /* 0x34 */
    ushort pad_0x36;   /* 0x36 */
};
RS3D_CHECK_SIZE(title_letter_quad, 0x38);
RS3D_CHECK_OFFSET(title_letter_quad, Quad, 0x0);
RS3D_CHECK_OFFSET(title_letter_quad, Normal, 0x34);
RS3D_CHECK_OFFSET(title_letter_quad, pad_0x36, 0x36);

struct title_letters {
    hal_node Nodes[2];   /* 0x0 */
    hal_mesh Meshes[2];   /* 0x98 */
    hal_prim_group Groups[2];   /* 0x120 */
    title_letter_quad Front[29];   /* 0x140 */
    title_letter_quad Back[29];   /* 0x798 */
    hal_vec3 Verts[116];   /* 0xdf0 */
    hal_vec3 Normals[29];   /* 0x1360 */
    float Speed;   /* 0x14bc */
    float Angle;   /* 0x14c0 */
    float Time;   /* 0x14c4 */
    float Y;   /* 0x14c8 */
    float Tilt;   /* 0x14cc */
    byte Current;   /* 0x14d0 */
    unsigned char _gap_0x14d1[3];
};
RS3D_CHECK_SIZE(title_letters, 0x14d4);
RS3D_CHECK_OFFSET(title_letters, Nodes, 0x0);
RS3D_CHECK_OFFSET(title_letters, Meshes, 0x98);
RS3D_CHECK_OFFSET(title_letters, Groups, 0x120);
RS3D_CHECK_OFFSET(title_letters, Front, 0x140);
RS3D_CHECK_OFFSET(title_letters, Back, 0x798);
RS3D_CHECK_OFFSET(title_letters, Verts, 0xdf0);
RS3D_CHECK_OFFSET(title_letters, Normals, 0x1360);
RS3D_CHECK_OFFSET(title_letters, Speed, 0x14bc);
RS3D_CHECK_OFFSET(title_letters, Angle, 0x14c0);
RS3D_CHECK_OFFSET(title_letters, Time, 0x14c4);
RS3D_CHECK_OFFSET(title_letters, Y, 0x14c8);
RS3D_CHECK_OFFSET(title_letters, Tilt, 0x14cc);
RS3D_CHECK_OFFSET(title_letters, Current, 0x14d0);

struct title_menu {
    char *Title;   /* 0x0 */
    uchar Id;   /* 0x4 */
    uchar Back;   /* 0x5 */
    unsigned char _gap_0x6[2];
    char *Entry[8];   /* 0x8 */
    uchar Action[8];   /* 0x28 */
    layer_pos EntryPos[8];   /* 0x30 */
    short TitleX;   /* 0x50 */
    short TitleY;   /* 0x52 */
    float EntryScale[8];   /* 0x54 */
    uint EntryArg[8];   /* 0x74 */
    uchar Selected;   /* 0x94 */
    uchar NumEntries;   /* 0x95 */
    short Y;   /* 0x96 */
    ushort Enabled;   /* 0x98 */
    unsigned char _gap_0x9a[2];
    float HiliteOffset;   /* 0x9c */
    float Pulse;   /* 0xa0 */
    float TitleFade;   /* 0xa4 */
    unsigned char _gap_0xa8[4];
    char *NextTitle;   /* 0xac */
    float EntryX[8];   /* 0xb0 */
    float EntryY[8];   /* 0xd0 */
    float TitleLayerX;   /* 0xf0 */
    float TitleLayerY;   /* 0xf4 */
};
RS3D_CHECK_SIZE(title_menu, 0xf8);
RS3D_CHECK_OFFSET(title_menu, Title, 0x0);
RS3D_CHECK_OFFSET(title_menu, Id, 0x4);
RS3D_CHECK_OFFSET(title_menu, Back, 0x5);
RS3D_CHECK_OFFSET(title_menu, Entry, 0x8);
RS3D_CHECK_OFFSET(title_menu, Action, 0x28);
RS3D_CHECK_OFFSET(title_menu, EntryPos, 0x30);
RS3D_CHECK_OFFSET(title_menu, TitleX, 0x50);
RS3D_CHECK_OFFSET(title_menu, TitleY, 0x52);
RS3D_CHECK_OFFSET(title_menu, EntryScale, 0x54);
RS3D_CHECK_OFFSET(title_menu, EntryArg, 0x74);
RS3D_CHECK_OFFSET(title_menu, Selected, 0x94);
RS3D_CHECK_OFFSET(title_menu, NumEntries, 0x95);
RS3D_CHECK_OFFSET(title_menu, Y, 0x96);
RS3D_CHECK_OFFSET(title_menu, Enabled, 0x98);
RS3D_CHECK_OFFSET(title_menu, HiliteOffset, 0x9c);
RS3D_CHECK_OFFSET(title_menu, Pulse, 0xa0);
RS3D_CHECK_OFFSET(title_menu, TitleFade, 0xa4);
RS3D_CHECK_OFFSET(title_menu, NextTitle, 0xac);
RS3D_CHECK_OFFSET(title_menu, EntryX, 0xb0);
RS3D_CHECK_OFFSET(title_menu, EntryY, 0xd0);
RS3D_CHECK_OFFSET(title_menu, TitleLayerX, 0xf0);
RS3D_CHECK_OFFSET(title_menu, TitleLayerY, 0xf4);

struct title_option {
    ushort ClearText;   /* 0x0 */
    ushort SetText;   /* 0x2 */
    uchar Global;   /* 0x4 */
    unsigned char _gap_0x5[1];
    ushort Bit;   /* 0x6 */
    ushort Menu;   /* 0x8 */
    unsigned char _gap_0xa[1];
    uchar Group;   /* 0xb */
};
RS3D_CHECK_SIZE(title_option, 0xc);
RS3D_CHECK_OFFSET(title_option, ClearText, 0x0);
RS3D_CHECK_OFFSET(title_option, SetText, 0x2);
RS3D_CHECK_OFFSET(title_option, Global, 0x4);
RS3D_CHECK_OFFSET(title_option, Bit, 0x6);
RS3D_CHECK_OFFSET(title_option, Menu, 0x8);
RS3D_CHECK_OFFSET(title_option, Group, 0xb);

struct title_show_craft {
    char *Path;   /* 0x0 */
    char *Name;   /* 0x4 */
    float Scale;   /* 0x8 */
    float Y;   /* 0xc */
};
RS3D_CHECK_SIZE(title_show_craft, 0x10);
RS3D_CHECK_OFFSET(title_show_craft, Path, 0x0);
RS3D_CHECK_OFFSET(title_show_craft, Name, 0x4);
RS3D_CHECK_OFFSET(title_show_craft, Scale, 0x8);
RS3D_CHECK_OFFSET(title_show_craft, Y, 0xc);

struct title_slider {
    layer Bar;   /* 0x0 */
    layer Back;   /* 0x30 */
    backdrop_shadow Shadow;   /* 0x60 */
    uchar field_0x74;   /* 0x74 */
    uchar pad_0x75[3];   /* 0x75 */
};
RS3D_CHECK_SIZE(title_slider, 0x78);
RS3D_CHECK_OFFSET(title_slider, Bar, 0x0);
RS3D_CHECK_OFFSET(title_slider, Back, 0x30);
RS3D_CHECK_OFFSET(title_slider, Shadow, 0x60);
RS3D_CHECK_OFFSET(title_slider, field_0x74, 0x74);
RS3D_CHECK_OFFSET(title_slider, pad_0x75, 0x75);

struct title_slot {
    backdrop *Backdrop;   /* 0x0 */
    short X;   /* 0x4 */
    short Y;   /* 0x6 */
    float Scale;   /* 0x8 */
    saved_game *SavedGame;   /* 0xc */
    char Name[4];   /* 0x10 */
    uchar Rank;   /* 0x14 */
    uchar IsEmpty;   /* 0x15 */
    uchar Loaded;   /* 0x16 */
    unsigned char _gap_0x17[1];
    float Alpha;   /* 0x18 */
    float Fade;   /* 0x1c */
    uchar LoadId;   /* 0x20 */
    char Image[32];   /* 0x21 */
    uchar State;   /* 0x41 */
    unsigned char _gap_0x42[2];
    float LogoAngle;   /* 0x44 */
};
RS3D_CHECK_SIZE(title_slot, 0x48);
RS3D_CHECK_OFFSET(title_slot, Backdrop, 0x0);
RS3D_CHECK_OFFSET(title_slot, X, 0x4);
RS3D_CHECK_OFFSET(title_slot, Y, 0x6);
RS3D_CHECK_OFFSET(title_slot, Scale, 0x8);
RS3D_CHECK_OFFSET(title_slot, SavedGame, 0xc);
RS3D_CHECK_OFFSET(title_slot, Name, 0x10);
RS3D_CHECK_OFFSET(title_slot, Rank, 0x14);
RS3D_CHECK_OFFSET(title_slot, IsEmpty, 0x15);
RS3D_CHECK_OFFSET(title_slot, Loaded, 0x16);
RS3D_CHECK_OFFSET(title_slot, Alpha, 0x18);
RS3D_CHECK_OFFSET(title_slot, Fade, 0x1c);
RS3D_CHECK_OFFSET(title_slot, LoadId, 0x20);
RS3D_CHECK_OFFSET(title_slot, Image, 0x21);
RS3D_CHECK_OFFSET(title_slot, State, 0x41);
RS3D_CHECK_OFFSET(title_slot, LogoAngle, 0x44);

struct title_song {
    char *Name;   /* 0x0 */
    uint Song;   /* 0x4 */
};
RS3D_CHECK_SIZE(title_song, 0x8);
RS3D_CHECK_OFFSET(title_song, Name, 0x0);
RS3D_CHECK_OFFSET(title_song, Song, 0x4);

struct title_song_group {
    ushort Song;   /* 0x0 */
    ushort Group;   /* 0x2 */
};
RS3D_CHECK_SIZE(title_song_group, 0x4);
RS3D_CHECK_OFFSET(title_song_group, Song, 0x0);
RS3D_CHECK_OFFSET(title_song_group, Group, 0x2);

struct title_swap {
    float Pos;   /* 0x0 */
    backdrop *From;   /* 0x4 */
    backdrop *To;   /* 0x8 */
    uchar Dir;   /* 0xc */
    uchar pad_0xd[3];   /* 0xd */
    int LastColumn;   /* 0x10 */
    title_swap_tiles *Tiles;   /* 0x14 */
};
RS3D_CHECK_SIZE(title_swap, 0x18);
RS3D_CHECK_OFFSET(title_swap, Pos, 0x0);
RS3D_CHECK_OFFSET(title_swap, From, 0x4);
RS3D_CHECK_OFFSET(title_swap, To, 0x8);
RS3D_CHECK_OFFSET(title_swap, Dir, 0xc);
RS3D_CHECK_OFFSET(title_swap, pad_0xd, 0xd);
RS3D_CHECK_OFFSET(title_swap, LastColumn, 0x10);
RS3D_CHECK_OFFSET(title_swap, Tiles, 0x14);

struct title_swap_tiles {
    ushort NumTiles;   /* 0x0 */
    ushort pad_0x2;   /* 0x2 */
    hal_node Node;   /* 0x4 */
    hal_mesh Mesh;   /* 0x50 */
    hal_prim_group Group;   /* 0x94 */
    hal_quad_gouraud Tiles[48];   /* 0xa4 */
    hal_vec3 Verts[192];   /* 0xa64 */
};
RS3D_CHECK_SIZE(title_swap_tiles, 0x1364);
RS3D_CHECK_OFFSET(title_swap_tiles, NumTiles, 0x0);
RS3D_CHECK_OFFSET(title_swap_tiles, pad_0x2, 0x2);
RS3D_CHECK_OFFSET(title_swap_tiles, Node, 0x4);
RS3D_CHECK_OFFSET(title_swap_tiles, Mesh, 0x50);
RS3D_CHECK_OFFSET(title_swap_tiles, Group, 0x94);
RS3D_CHECK_OFFSET(title_swap_tiles, Tiles, 0xa4);
RS3D_CHECK_OFFSET(title_swap_tiles, Verts, 0xa64);

struct trail_desc {
    uchar num_locs;   /* 0x0 */
    unsigned char _gap_0x1[3];
    trail_loc *locs;   /* 0x4 */
};
RS3D_CHECK_SIZE(trail_desc, 0x8);
RS3D_CHECK_OFFSET(trail_desc, num_locs, 0x0);
RS3D_CHECK_OFFSET(trail_desc, locs, 0x4);

struct trail_info {
    player_craft *craft;   /* 0x0 */
    trail_desc *desc;   /* 0x4 */
    ushort *loc[2];   /* 0x8 */
    uchar state;   /* 0x10 */
    uchar speed_trails;   /* 0x11 */
    uchar mode;   /* 0x12 */
    uchar prev_mode;   /* 0x13 */
    float timer;   /* 0x14 */
};
RS3D_CHECK_SIZE(trail_info, 0x18);
RS3D_CHECK_OFFSET(trail_info, craft, 0x0);
RS3D_CHECK_OFFSET(trail_info, desc, 0x4);
RS3D_CHECK_OFFSET(trail_info, loc, 0x8);
RS3D_CHECK_OFFSET(trail_info, state, 0x10);
RS3D_CHECK_OFFSET(trail_info, speed_trails, 0x11);
RS3D_CHECK_OFFSET(trail_info, mode, 0x12);
RS3D_CHECK_OFFSET(trail_info, prev_mode, 0x13);
RS3D_CHECK_OFFSET(trail_info, timer, 0x14);

struct trail_length_desc {
    float min_speed;   /* 0x0 */
    float max_speed;   /* 0x4 */
    float base_length;   /* 0x8 */
    float length_span;   /* 0xc */
    float accel_length;   /* 0x10 */
    float brake_length;   /* 0x14 */
    float grow_rate;   /* 0x18 */
    float shrink_rate;   /* 0x1c */
    float max_accel;   /* 0x20 */
};
RS3D_CHECK_SIZE(trail_length_desc, 0x24);
RS3D_CHECK_OFFSET(trail_length_desc, min_speed, 0x0);
RS3D_CHECK_OFFSET(trail_length_desc, max_speed, 0x4);
RS3D_CHECK_OFFSET(trail_length_desc, base_length, 0x8);
RS3D_CHECK_OFFSET(trail_length_desc, length_span, 0xc);
RS3D_CHECK_OFFSET(trail_length_desc, accel_length, 0x10);
RS3D_CHECK_OFFSET(trail_length_desc, brake_length, 0x14);
RS3D_CHECK_OFFSET(trail_length_desc, grow_rate, 0x18);
RS3D_CHECK_OFFSET(trail_length_desc, shrink_rate, 0x1c);
RS3D_CHECK_OFFSET(trail_length_desc, max_accel, 0x20);

struct trail_loc {
    char *name;   /* 0x0 */
    uchar node;   /* 0x4 */
    uchar flags;   /* 0x5 */
    unsigned char _gap_0x6[2];
    float width;   /* 0x8 */
    float length;   /* 0xc */
};
RS3D_CHECK_SIZE(trail_loc, 0x10);
RS3D_CHECK_OFFSET(trail_loc, name, 0x0);
RS3D_CHECK_OFFSET(trail_loc, node, 0x4);
RS3D_CHECK_OFFSET(trail_loc, flags, 0x5);
RS3D_CHECK_OFFSET(trail_loc, width, 0x8);
RS3D_CHECK_OFFSET(trail_loc, length, 0xc);

typedef char *va_list;

typedef void __cdecl video_services_BlitLookup_fn(bitmap *, int x, int y, bitmap_clip_rect *rect, void *table);

typedef void __cdecl video_services_Blit_fn(bitmap *, int x, int y, bitmap_clip_rect *rect);

typedef bitmap * __cdecl video_services_GetBitmap_fn(void);

typedef void __cdecl video_services_GetSize_fn(int *width, int *height);

typedef void __cdecl video_services_Grab_fn(bitmap *, int x, int y, bitmap_clip_rect *rect);

typedef void __cdecl video_services_PaletteFillRange_fn(uint color, int start, int count);

typedef int __cdecl video_services_PaletteGetGamma_fn(void);

typedef uint * __cdecl video_services_PaletteGet_fn(void);

typedef void __cdecl video_services_PaletteSetGamma_fn(int gamma);

typedef void __cdecl video_services_PaletteShowRange_fn(uint *palette, int start, int count);

typedef void __cdecl video_services_PaletteShow_fn(uint *palette);

struct video_services {
    video_services_GetSize_fn *GetSize;   /* 0x0 */
    video_services_GetBitmap_fn *GetBitmap;   /* 0x4 */
    video_services_Blit_fn *Blit;   /* 0x8 */
    video_services_Grab_fn *Grab;   /* 0xc */
    video_services_PaletteShow_fn *PaletteShow;   /* 0x10 */
    video_services_PaletteShowRange_fn *PaletteShowRange;   /* 0x14 */
    video_services_PaletteFillRange_fn *PaletteFillRange;   /* 0x18 */
    video_services_PaletteGet_fn *PaletteGet;   /* 0x1c */
    video_services_PaletteSetGamma_fn *PaletteSetGamma;   /* 0x20 */
    video_services_PaletteGetGamma_fn *PaletteGetGamma;   /* 0x24 */
    video_services_BlitLookup_fn *BlitLookup;   /* 0x28 */
};
RS3D_CHECK_SIZE(video_services, 0x2c);
RS3D_CHECK_OFFSET(video_services, GetSize, 0x0);
RS3D_CHECK_OFFSET(video_services, GetBitmap, 0x4);
RS3D_CHECK_OFFSET(video_services, Blit, 0x8);
RS3D_CHECK_OFFSET(video_services, Grab, 0xc);
RS3D_CHECK_OFFSET(video_services, PaletteShow, 0x10);
RS3D_CHECK_OFFSET(video_services, PaletteShowRange, 0x14);
RS3D_CHECK_OFFSET(video_services, PaletteFillRange, 0x18);
RS3D_CHECK_OFFSET(video_services, PaletteGet, 0x1c);
RS3D_CHECK_OFFSET(video_services, PaletteSetGamma, 0x20);
RS3D_CHECK_OFFSET(video_services, PaletteGetGamma, 0x24);
RS3D_CHECK_OFFSET(video_services, BlitLookup, 0x28);

struct video_sprite {
    bitmap *image;   /* 0x0 */
    bitmap *composite;   /* 0x4 */
    bitmap *background;   /* 0x8 */
    bitmap_clip_rect rect;   /* 0xc */
    bitmap_clip_rect drawn;   /* 0x1c */
    bitmap_clip_rect clip;   /* 0x2c */
    int flags;   /* 0x3c */
    int on_screen;   /* 0x40 */
    int lock;   /* 0x44 */
    int shown;   /* 0x48 */
    int dirty;   /* 0x4c */
    int move_x;   /* 0x50 */
    int move_y;   /* 0x54 */
    uint palette[256];   /* 0x58 */
};
RS3D_CHECK_SIZE(video_sprite, 0x458);
RS3D_CHECK_OFFSET(video_sprite, image, 0x0);
RS3D_CHECK_OFFSET(video_sprite, composite, 0x4);
RS3D_CHECK_OFFSET(video_sprite, background, 0x8);
RS3D_CHECK_OFFSET(video_sprite, rect, 0xc);
RS3D_CHECK_OFFSET(video_sprite, drawn, 0x1c);
RS3D_CHECK_OFFSET(video_sprite, clip, 0x2c);
RS3D_CHECK_OFFSET(video_sprite, flags, 0x3c);
RS3D_CHECK_OFFSET(video_sprite, on_screen, 0x40);
RS3D_CHECK_OFFSET(video_sprite, lock, 0x44);
RS3D_CHECK_OFFSET(video_sprite, shown, 0x48);
RS3D_CHECK_OFFSET(video_sprite, dirty, 0x4c);
RS3D_CHECK_OFFSET(video_sprite, move_x, 0x50);
RS3D_CHECK_OFFSET(video_sprite, move_y, 0x54);
RS3D_CHECK_OFFSET(video_sprite, palette, 0x58);

struct video_tile {
    uint material;   /* 0x0 */
    byte field_0x4;   /* 0x4 */
    unsigned char _gap_0x5[3];
};
RS3D_CHECK_SIZE(video_tile, 0x8);
RS3D_CHECK_OFFSET(video_tile, material, 0x0);
RS3D_CHECK_OFFSET(video_tile, field_0x4, 0x4);

typedef void __cdecl virtherc_services_fill_rect_fn(int x, int y, int width, int height, char fill_char);

typedef void __cdecl virtherc_services_get_cursor_fn(int *x, int *y);

typedef int __cdecl virtherc_services_get_height_fn(void);

typedef char * __cdecl virtherc_services_get_row_fn(int y);

typedef int __cdecl virtherc_services_get_width_fn(void);

typedef void __cdecl virtherc_services_printf_fn(char *format, ...);

typedef void __cdecl virtherc_services_printf_nowrap_fn(char *format, ...);

typedef void __cdecl virtherc_services_putc_fn(char c);

typedef void __cdecl virtherc_services_set_cursor_fn(int x, int y);

struct virtherc_services {
    virtherc_services_set_cursor_fn *set_cursor;   /* 0x0 */
    virtherc_services_get_cursor_fn *get_cursor;   /* 0x4 */
    virtherc_services_putc_fn *putc;   /* 0x8 */
    virtherc_services_printf_fn *printf;   /* 0xc */
    virtherc_services_printf_nowrap_fn *printf_nowrap;   /* 0x10 */
    virtherc_services_fill_rect_fn *fill_rect;   /* 0x14 */
    virtherc_services_get_height_fn *get_height;   /* 0x18 */
    virtherc_services_get_width_fn *get_width;   /* 0x1c */
    virtherc_services_get_row_fn *get_row;   /* 0x20 */
};
RS3D_CHECK_SIZE(virtherc_services, 0x24);
RS3D_CHECK_OFFSET(virtherc_services, set_cursor, 0x0);
RS3D_CHECK_OFFSET(virtherc_services, get_cursor, 0x4);
RS3D_CHECK_OFFSET(virtherc_services, putc, 0x8);
RS3D_CHECK_OFFSET(virtherc_services, printf, 0xc);
RS3D_CHECK_OFFSET(virtherc_services, printf_nowrap, 0x10);
RS3D_CHECK_OFFSET(virtherc_services, fill_rect, 0x14);
RS3D_CHECK_OFFSET(virtherc_services, get_height, 0x18);
RS3D_CHECK_OFFSET(virtherc_services, get_width, 0x1c);
RS3D_CHECK_OFFSET(virtherc_services, get_row, 0x20);

struct water_tex_anim {
    ushort *src;   /* 0x0 */
    ushort base_tex;   /* 0x4 */
    ushort num_frames;   /* 0x6 */
    ushort tcache;   /* 0x8 */
    ushort field_0xa;   /* 0xa */
    float phase;   /* 0xc */
    float rate;   /* 0x10 */
};
RS3D_CHECK_SIZE(water_tex_anim, 0x14);
RS3D_CHECK_OFFSET(water_tex_anim, src, 0x0);
RS3D_CHECK_OFFSET(water_tex_anim, base_tex, 0x4);
RS3D_CHECK_OFFSET(water_tex_anim, num_frames, 0x6);
RS3D_CHECK_OFFSET(water_tex_anim, tcache, 0x8);
RS3D_CHECK_OFFSET(water_tex_anim, field_0xa, 0xa);
RS3D_CHECK_OFFSET(water_tex_anim, phase, 0xc);
RS3D_CHECK_OFFSET(water_tex_anim, rate, 0x10);

struct winobj {
    list_node link;   /* 0x0 */
    bitmap *draw_bitmap;   /* 0x8 */
    bitmap_clip_rect draw;   /* 0xc */
    bitmap_clip_rect screen;   /* 0x1c */
    bitmap_clip_rect inner_draw;   /* 0x2c */
    bitmap_clip_rect inner_screen;   /* 0x3c */
    void *widget;   /* 0x4c */
    winobj_proc proc;   /* 0x50 */
    list_header children;   /* 0x54 */
    winobj *parent;   /* 0x64 */
    bitmap *bitmap;   /* 0x68 */
    bitmap_clip_rect rect;   /* 0x6c */
    bitmap_clip_rect requested;   /* 0x7c */
    void *user;   /* 0x8c */
    uint flags;   /* 0x90 */
    int margin_top;   /* 0x94 */
    int margin_bottom;   /* 0x98 */
    int margin_left;   /* 0x9c */
    int margin_right;   /* 0xa0 */
};
RS3D_CHECK_SIZE(winobj, 0xa4);
RS3D_CHECK_OFFSET(winobj, link, 0x0);
RS3D_CHECK_OFFSET(winobj, draw_bitmap, 0x8);
RS3D_CHECK_OFFSET(winobj, draw, 0xc);
RS3D_CHECK_OFFSET(winobj, screen, 0x1c);
RS3D_CHECK_OFFSET(winobj, inner_draw, 0x2c);
RS3D_CHECK_OFFSET(winobj, inner_screen, 0x3c);
RS3D_CHECK_OFFSET(winobj, widget, 0x4c);
RS3D_CHECK_OFFSET(winobj, proc, 0x50);
RS3D_CHECK_OFFSET(winobj, children, 0x54);
RS3D_CHECK_OFFSET(winobj, parent, 0x64);
RS3D_CHECK_OFFSET(winobj, bitmap, 0x68);
RS3D_CHECK_OFFSET(winobj, rect, 0x6c);
RS3D_CHECK_OFFSET(winobj, requested, 0x7c);
RS3D_CHECK_OFFSET(winobj, user, 0x8c);
RS3D_CHECK_OFFSET(winobj, flags, 0x90);
RS3D_CHECK_OFFSET(winobj, margin_top, 0x94);
RS3D_CHECK_OFFSET(winobj, margin_bottom, 0x98);
RS3D_CHECK_OFFSET(winobj, margin_left, 0x9c);
RS3D_CHECK_OFFSET(winobj, margin_right, 0xa0);

struct wor_script_env {
    bitmap *bitmap;   /* 0x0 */
    bitmap_clip_rect *clip;   /* 0x4 */
    int frame;   /* 0x8 */
    int field_0xc;   /* 0xc */
    int mouse_x;   /* 0x10 */
    int mouse_y;   /* 0x14 */
    uint mouse_buttons;   /* 0x18 */
};
RS3D_CHECK_SIZE(wor_script_env, 0x1c);
RS3D_CHECK_OFFSET(wor_script_env, bitmap, 0x0);
RS3D_CHECK_OFFSET(wor_script_env, clip, 0x4);
RS3D_CHECK_OFFSET(wor_script_env, frame, 0x8);
RS3D_CHECK_OFFSET(wor_script_env, field_0xc, 0xc);
RS3D_CHECK_OFFSET(wor_script_env, mouse_x, 0x10);
RS3D_CHECK_OFFSET(wor_script_env, mouse_y, 0x14);
RS3D_CHECK_OFFSET(wor_script_env, mouse_buttons, 0x18);

struct wor_state {
    bitmap *cursor_bitmap;   /* 0x0 */
    void *cursor_anim;   /* 0x4 */
    int cursor_frame;   /* 0x8 */
    int cursor_count;   /* 0xc */
    int font_count;   /* 0x10 */
    int view_symtab;   /* 0x14 */
    int view_enter;   /* 0x18 */
    int view_loop;   /* 0x1c */
    int view_exit;   /* 0x20 */
    int template_count;   /* 0x24 */
    int template_enter[10];   /* 0x28 */
    int template_loop[10];   /* 0x50 */
    int template_exit[10];   /* 0x78 */
    void *scripts_disabled_window;   /* 0xa0 */
    void *fonts_window;   /* 0xa4 */
    bitmap_clip_rect fonts_window_rect;   /* 0xa8 */
    char underlay_dir[200];   /* 0xb8 */
    char underlay_file[64];   /* 0x180 */
    char overlay_dir[200];   /* 0x1c0 */
    char overlay_file[64];   /* 0x288 */
    int message_count;   /* 0x2c8 */
};
RS3D_CHECK_SIZE(wor_state, 0x2cc);
RS3D_CHECK_OFFSET(wor_state, cursor_bitmap, 0x0);
RS3D_CHECK_OFFSET(wor_state, cursor_anim, 0x4);
RS3D_CHECK_OFFSET(wor_state, cursor_frame, 0x8);
RS3D_CHECK_OFFSET(wor_state, cursor_count, 0xc);
RS3D_CHECK_OFFSET(wor_state, font_count, 0x10);
RS3D_CHECK_OFFSET(wor_state, view_symtab, 0x14);
RS3D_CHECK_OFFSET(wor_state, view_enter, 0x18);
RS3D_CHECK_OFFSET(wor_state, view_loop, 0x1c);
RS3D_CHECK_OFFSET(wor_state, view_exit, 0x20);
RS3D_CHECK_OFFSET(wor_state, template_count, 0x24);
RS3D_CHECK_OFFSET(wor_state, template_enter, 0x28);
RS3D_CHECK_OFFSET(wor_state, template_loop, 0x50);
RS3D_CHECK_OFFSET(wor_state, template_exit, 0x78);
RS3D_CHECK_OFFSET(wor_state, scripts_disabled_window, 0xa0);
RS3D_CHECK_OFFSET(wor_state, fonts_window, 0xa4);
RS3D_CHECK_OFFSET(wor_state, fonts_window_rect, 0xa8);
RS3D_CHECK_OFFSET(wor_state, underlay_dir, 0xb8);
RS3D_CHECK_OFFSET(wor_state, underlay_file, 0x180);
RS3D_CHECK_OFFSET(wor_state, overlay_dir, 0x1c0);
RS3D_CHECK_OFFSET(wor_state, overlay_file, 0x288);
RS3D_CHECK_OFFSET(wor_state, message_count, 0x2c8);

struct world_hmap {
    ushort *grid;   /* 0x0 */
    hmp_tile *tiles;   /* 0x4 */
    ushort *omap;   /* 0x8 */
    ushort *tcache;   /* 0xc */
    float height_scale;   /* 0x10 */
    float origin_x;   /* 0x14 */
    float origin_y;   /* 0x18 */
    float origin_z;   /* 0x1c */
    float min_x;   /* 0x20 */
    float max_x;   /* 0x24 */
    float size_x;   /* 0x28 */
    float min_z;   /* 0x2c */
    float max_z;   /* 0x30 */
    float size_z;   /* 0x34 */
    ushort width;   /* 0x38 */
    ushort height;   /* 0x3a */
    float ambient[3];   /* 0x3c */
    hmp_light *lights[4];   /* 0x48 */
};
RS3D_CHECK_SIZE(struct world_hmap, 0x58);
RS3D_CHECK_OFFSET(struct world_hmap, grid, 0x0);
RS3D_CHECK_OFFSET(struct world_hmap, tiles, 0x4);
RS3D_CHECK_OFFSET(struct world_hmap, omap, 0x8);
RS3D_CHECK_OFFSET(struct world_hmap, tcache, 0xc);
RS3D_CHECK_OFFSET(struct world_hmap, height_scale, 0x10);
RS3D_CHECK_OFFSET(struct world_hmap, origin_x, 0x14);
RS3D_CHECK_OFFSET(struct world_hmap, origin_y, 0x18);
RS3D_CHECK_OFFSET(struct world_hmap, origin_z, 0x1c);
RS3D_CHECK_OFFSET(struct world_hmap, min_x, 0x20);
RS3D_CHECK_OFFSET(struct world_hmap, max_x, 0x24);
RS3D_CHECK_OFFSET(struct world_hmap, size_x, 0x28);
RS3D_CHECK_OFFSET(struct world_hmap, min_z, 0x2c);
RS3D_CHECK_OFFSET(struct world_hmap, max_z, 0x30);
RS3D_CHECK_OFFSET(struct world_hmap, size_z, 0x34);
RS3D_CHECK_OFFSET(struct world_hmap, width, 0x38);
RS3D_CHECK_OFFSET(struct world_hmap, height, 0x3a);
RS3D_CHECK_OFFSET(struct world_hmap, ambient, 0x3c);
RS3D_CHECK_OFFSET(struct world_hmap, lights, 0x48);

struct world_map_node {
    ushort prev;   /* 0x0 */
    ushort next;   /* 0x2 */
    ushort kind;   /* 0x4 */
    ushort cell;   /* 0x6 */
    void *obj;   /* 0x8 */
};
RS3D_CHECK_SIZE(world_map_node, 0xc);
RS3D_CHECK_OFFSET(world_map_node, prev, 0x0);
RS3D_CHECK_OFFSET(world_map_node, next, 0x2);
RS3D_CHECK_OFFSET(world_map_node, kind, 0x4);
RS3D_CHECK_OFFSET(world_map_node, cell, 0x6);
RS3D_CHECK_OFFSET(world_map_node, obj, 0x8);

struct world_pc_text {
    uchar pixels[2048];   /* 0x0 */
    uchar palette[48];   /* 0x800 */
};
RS3D_CHECK_SIZE(world_pc_text, 0x830);
RS3D_CHECK_OFFSET(world_pc_text, pixels, 0x0);
RS3D_CHECK_OFFSET(world_pc_text, palette, 0x800);

struct world_sorted_tile {
    world_sorted_tile *prev;   /* 0x0 */
    world_sorted_tile *next;   /* 0x4 */
    float dist2;   /* 0x8 */
    int x;   /* 0xc */
    int z;   /* 0x10 */
    tile_cache_tile *tile;   /* 0x14 */
};
RS3D_CHECK_SIZE(world_sorted_tile, 0x18);
RS3D_CHECK_OFFSET(world_sorted_tile, prev, 0x0);
RS3D_CHECK_OFFSET(world_sorted_tile, next, 0x4);
RS3D_CHECK_OFFSET(world_sorted_tile, dist2, 0x8);
RS3D_CHECK_OFFSET(world_sorted_tile, x, 0xc);
RS3D_CHECK_OFFSET(world_sorted_tile, z, 0x10);
RS3D_CHECK_OFFSET(world_sorted_tile, tile, 0x14);

struct world_vars {
    hal_node part;   /* 0x0 */
    hal_mesh mesh0;   /* 0x4c */
    hal_mesh mesh1;   /* 0x90 */
    ushort sky_id;   /* 0xd4 */
    ushort pad_0xd6;   /* 0xd6 */
    int frame_count;   /* 0xd8 */
    hal_vec3 view_dir;   /* 0xdc */
};
RS3D_CHECK_SIZE(world_vars, 0xe8);
RS3D_CHECK_OFFSET(world_vars, part, 0x0);
RS3D_CHECK_OFFSET(world_vars, mesh0, 0x4c);
RS3D_CHECK_OFFSET(world_vars, mesh1, 0x90);
RS3D_CHECK_OFFSET(world_vars, sky_id, 0xd4);
RS3D_CHECK_OFFSET(world_vars, pad_0xd6, 0xd6);
RS3D_CHECK_OFFSET(world_vars, frame_count, 0xd8);
RS3D_CHECK_OFFSET(world_vars, view_dir, 0xdc);

typedef void __cdecl writeanim_services_Close_fn(void **handle);

typedef char * __cdecl writeanim_services_Info_fn(int what);

typedef int __cdecl writeanim_services_Open_fn(void **handle, char *filename);

typedef int __cdecl writeanim_services_PutFrame_fn(void *handle, bitmap *, uint *palette);

typedef int __cdecl writeanim_services_Recognize_fn(char *filename);

typedef int __cdecl writeanim_services_Save_fn(bitmap *, uint *palette, char *filename);

typedef int __cdecl writeanim_services_field_0x1c_fn(void *handle, int p2, int p3, int p4, int p5, int p6);

typedef int __cdecl writeanim_services_field_0x20_fn(void *handle, int p2, int p3, int p4, int p5, int p6);

typedef int __cdecl writeanim_services_field_0xc_fn(void *handle, int p2, int p3, int p4);

struct writeanim_services {
    writeanim_services_Info_fn *Info;   /* 0x0 */
    writeanim_services_Open_fn *Open;   /* 0x4 */
    writeanim_services_Close_fn *Close;   /* 0x8 */
    writeanim_services_field_0xc_fn *field_0xc;   /* 0xc */
    writeanim_services_PutFrame_fn *PutFrame;   /* 0x10 */
    writeanim_services_Save_fn *Save;   /* 0x14 */
    writeanim_services_Recognize_fn *Recognize;   /* 0x18 */
    writeanim_services_field_0x1c_fn *field_0x1c;   /* 0x1c */
    writeanim_services_field_0x20_fn *field_0x20;   /* 0x20 */
};
RS3D_CHECK_SIZE(writeanim_services, 0x24);
RS3D_CHECK_OFFSET(writeanim_services, Info, 0x0);
RS3D_CHECK_OFFSET(writeanim_services, Open, 0x4);
RS3D_CHECK_OFFSET(writeanim_services, Close, 0x8);
RS3D_CHECK_OFFSET(writeanim_services, field_0xc, 0xc);
RS3D_CHECK_OFFSET(writeanim_services, PutFrame, 0x10);
RS3D_CHECK_OFFSET(writeanim_services, Save, 0x14);
RS3D_CHECK_OFFSET(writeanim_services, Recognize, 0x18);
RS3D_CHECK_OFFSET(writeanim_services, field_0x1c, 0x1c);
RS3D_CHECK_OFFSET(writeanim_services, field_0x20, 0x20);

struct zfilio_handle {
    void *file;   /* 0x0 */
    int is_gz;   /* 0x4 */
    int size;   /* 0x8 */
    int gz_pos;   /* 0xc */
    int pos;   /* 0x10 */
};
RS3D_CHECK_SIZE(zfilio_handle, 0x14);
RS3D_CHECK_OFFSET(zfilio_handle, file, 0x0);
RS3D_CHECK_OFFSET(zfilio_handle, is_gz, 0x4);
RS3D_CHECK_OFFSET(zfilio_handle, size, 0x8);
RS3D_CHECK_OFFSET(zfilio_handle, gz_pos, 0xc);
RS3D_CHECK_OFFSET(zfilio_handle, pos, 0x10);
