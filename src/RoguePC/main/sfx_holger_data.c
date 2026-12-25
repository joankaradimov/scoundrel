/* sfx_holger.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

char *sfx_shock_models[4] = {"shock_sml", "shock_big", "shock_sph", "shock_sph"};
ushort sfx_glow_blink_rates[19][4] = {
    {0},
    {4096, 3072, 256, 3072},
    {0},
    {4096, 3072, 256, 3072},
    {4096, 3072, 256, 3072},
    {0},
    {4096, 3072, 256, 3072},
    {4096, 3072, 256, 3072},
    {4096, 3072, 256, 3072},
    {2048, 3072, 384, 3072},
    {0},
    {0},
    {4096, 3072, 256, 3072},
    {0},
    {4096, 3072, 256, 3072}
};
hal_rgba sfx_glow_colors[20] = {
    {.r = 255, .g = 255, .b = 255, .a = 255},
    {.r = 255, .g = 255, .b = 255, .a = 255},
    {.r = 255, .g = 255, .b = 255, .a = 255},
    {.r = 255, .g = 60, .b = 60, .a = 255},
    {.r = 255, .g = 60, .b = 60, .a = 255},
    {.r = 255, .g = 255, .b = 255, .a = 255},
    {.r = 255, .g = 60, .b = 60, .a = 255},
    {.r = 190, .g = 255, .b = 190, .a = 255},
    {.r = 255, .g = 255, .a = 255},
    {.r = 255, .g = 60, .b = 60, .a = 255},
    {.r = 255, .g = 255, .b = 255, .a = 255},
    {.r = 245, .g = 245, .b = 255, .a = 255},
    {.r = 255, .g = 255, .b = 60, .a = 255},
    {.r = 245, .g = 245, .b = 255, .a = 255},
    {.r = 255, .g = 255, .b = 255, .a = 255},
    {.r = 255, .g = 60, .b = 60, .a = 255},
    {.r = 255, .g = 255, .b = 255, .a = 255},
    {.r = 255, .g = 255, .b = 255, .a = 255},
    {.r = 255, .g = 255, .b = 255, .a = 255}
};
float sfx_glow_sizes[20] = {
    0.8f, 0.1875f, 0.1875f, 0.25f, 0.25f, 0.1875f, 0.5f, 0.25f, 0.25f, 0.5f, 0.6f, 9.0f, 0.25f, 2.1f, 0.25f, 0.1875f,
    0.9f, 0.03f, 0.3f
};
float sfx_glow_offsets[20] = {
    0.3f, 0.1f, 0, 0.1f, 0.3f, 0.3f, 0.1f, 0.3f, 0.3f, 0.3f, 0.3f, 1.0f, 0.1f, 1.0f, 0.3f, 0.3f, 0.4f, 0.1f, 0.3f
};
SFX_MODEL_FLAGS sfx_model_flags[41] = {
    {.name = "i_ltsrc_hi", .flags = 1},
    {.name = "i_lnd_hi", .flags = 1025},
    {.name = "imp_shuttle", .flags = 4},
    {.name = "b_lrsp", .flags = 16},
    {.name = "b_cr2_hi", .flags = 8192},
    {.name = "b_cr4_hi", .flags = 2048},
    {.name = "b_cr5_hi", .flags = 8192},
    {.name = "b_cr6_hi", .flags = 2048},
    {.name = "b_cr7_hi", .flags = 8192},
    {.name = "b_cr8_hi", .flags = 2048},
    {.name = "b_20sb_hi", .flags = 8},
    {.name = "b_tec_hi", .flags = 2},
    {.name = "b_km1_hi", .flags = 32},
    {.name = "b_km2_hi", .flags = 32},
    {.name = "b_km3_hi", .flags = 8},
    {.name = "b_km4_hi", .flags = 32},
    {.name = "b_km5new_hi", .flags = 32},
    {.name = "b_km6_hi", .flags = 32},
    {.name = "b_km7_hi", .flags = 32},
    {.name = "i_trd2_hi", .flags = 8},
    {.name = "b_gs1_hi", .flags = 32},
    {.name = "b_gs2_hi", .flags = 8},
    {.name = "i_rfc_hi", .flags = 8},
    {.name = "b_me5_hi", .flags = 8},
    {.name = "b_med_hi", .flags = 8},
    {.name = "b_pwrtran_hi", .flags = 514},
    {.name = "waveskimmer", .flags = 8},
    {.name = "v_hls_hi", .flags = 4},
    {.name = "wrld_dvstr", .flags = 256},
    {.name = "reb_transport", .flags = 2048},
    {.name = "raptor", .flags = 0x80800},
    {.name = "b_trp_hi", .flags = 256},
    {.name = "b_tsp_hi", .flags = 256},
    {.name = "r_blk_hi", .flags = 4096},
    {.name = "b_thcap_hi", .flags = 2048},
    {.name = "r_tr_pillar", .flags = 32768},
    {.name = "v_crs_hi", .flags = 0x10000},
    {.name = "probe_droid", .flags = 0x20000},
    {.name = "v_ya2_hi", .flags = 0x40000},
    {.name = "v_ya4_hi", .flags = 0x40000}
};
sfx_trail_model sfx_trail_mesh;
uchar sfx_glow_num_free;
obj_common *sfx_glow_frames;
int sfx_trail_count;
uchar *sfx_glow_free_slots;
