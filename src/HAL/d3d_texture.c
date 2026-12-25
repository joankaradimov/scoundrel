#include "rs3d_decls.h"

/* d3d_texture.c: the Direct3D back end's textures and palettes. It asks the device for the texture formats
   it has, picks one for each of the HAL's formats, and creates the surfaces and DirectDraw palettes and
   converts the pixels into them. Of each palette it keeps a copy of its own, from which a cycled palette is
   uploaded again; an indexed texture whose format on the device is not an indexed one gets its colours when
   it is converted, and cycling its palette changes nothing on the screen. hal_glide_texture is its
   counterpart. */

/* DirectDraw and Direct3D constants, under the platform's names */
#ifndef DDPF_PALETTEINDEXED4
#define DDPF_PALETTEINDEXED4 0x8
#endif
#ifndef DDPF_PALETTEINDEXED8
#define DDPF_PALETTEINDEXED8 0x20
#endif
#ifndef DDPF_RGB
#define DDPF_RGB 0x40
#endif
#ifndef DDPF_LUMINANCE
#define DDPF_LUMINANCE 0x20000
#endif
#ifndef DDPCAPS_4BIT
#define DDPCAPS_4BIT 0x1
#endif
#ifndef DDPCAPS_8BIT
#define DDPCAPS_8BIT 0x4
#endif
#ifndef DDPCAPS_INITIALIZE
#define DDPCAPS_INITIALIZE 0x8
#endif
#ifndef DDPCAPS_ALLOW256
#define DDPCAPS_ALLOW256 0x40
#endif
#ifndef DDSD_CAPS
#define DDSD_CAPS 0x1
#endif
#ifndef DDSD_HEIGHT
#define DDSD_HEIGHT 0x2
#endif
#ifndef DDSD_WIDTH
#define DDSD_WIDTH 0x4
#endif
#ifndef DDSD_PIXELFORMAT
#define DDSD_PIXELFORMAT 0x1000
#endif
#ifndef DDSCAPS_TEXTURE
#define DDSCAPS_TEXTURE 0x1000
#endif
#ifndef DDSCAPS2_TEXTUREMANAGE
#define DDSCAPS2_TEXTUREMANAGE 0x10
#endif
#ifndef DDLOCK_WAIT
#define DDLOCK_WAIT 0x1
#endif
#ifndef DDLOCK_WRITEONLY
#define DDLOCK_WRITEONLY 0x20
#endif
#ifndef D3DPTEXTURECAPS_SQUAREONLY
#define D3DPTEXTURECAPS_SQUAREONLY 0x20
#endif
#ifndef D3DENUMRET_CANCEL
#define D3DENUMRET_CANCEL 0
#endif
#ifndef D3DENUMRET_OK
#define D3DENUMRET_OK 1
#endif

/* a HAL format word: the kind of the texels and the flags */
#ifndef HAL_FORMAT_KIND
#define HAL_FORMAT_KIND 0xf
#endif
#ifndef HAL_FORMAT_PAL4
#define HAL_FORMAT_PAL4 0
#endif
#ifndef HAL_FORMAT_PAL8
#define HAL_FORMAT_PAL8 1 /* indexes into a palette of 256 colors */
#endif
#ifndef HAL_FORMAT_RGB16
#define HAL_FORMAT_RGB16 2
#endif
#ifndef HAL_FORMAT_RGB32
#define HAL_FORMAT_RGB32 3 /* 3 bytes a texel in the data, unless it has an alpha */
#endif
#ifndef HAL_FORMAT_GREY4
#define HAL_FORMAT_GREY4 4
#endif
#ifndef HAL_FORMAT_GREY8
#define HAL_FORMAT_GREY8 5
#endif
#ifndef HAL_FORMAT_ALPHA_MAP8
#define HAL_FORMAT_ALPHA_MAP8 0x400 /* a separate alpha map of 8 bits a texel */
#endif
#ifndef HAL_FORMAT_ALPHA_MAP4
#define HAL_FORMAT_ALPHA_MAP4 0x800 /* a separate alpha map of 4 bits a texel */
#endif
#ifndef HAL_FORMAT_VALUE_ALPHA
#define HAL_FORMAT_VALUE_ALPHA 0x2000 /* the texel's value is its alpha */
#endif
#ifndef HAL_FORMAT_COLORKEY
#define HAL_FORMAT_COLORKEY 0x4000 /* texels of the color key are transparent */
#endif
#ifndef HAL_FORMAT_ALPHA
#define HAL_FORMAT_ALPHA 0x8000 /* the data has an alpha of its own */
#endif
#ifndef HAL_NO_PALETTE
#define HAL_NO_PALETTE 0xffff
#endif

/* hal_d3d_texformat.flags: the kind of a device format, and whether it has alpha bits */
#ifndef TEXFORMAT_KIND
#define TEXFORMAT_KIND 0xf
#endif
#ifndef TEXFORMAT_PAL4
#define TEXFORMAT_PAL4 0
#endif
#ifndef TEXFORMAT_PAL8
#define TEXFORMAT_PAL8 1
#endif
#ifndef TEXFORMAT_RGB16
#define TEXFORMAT_RGB16 2
#endif
#ifndef TEXFORMAT_RGB32
#define TEXFORMAT_RGB32 3
#endif
#ifndef TEXFORMAT_LUMINANCE
#define TEXFORMAT_LUMINANCE 5
#endif
#ifndef TEXFORMAT_ALPHA
#define TEXFORMAT_ALPHA 0x8000
#endif

/* the shift and the bit count of each channel of a device format, as the converters take them */
#define TEXFORMAT_CHANNELS(fmt) \
    (fmt)->r_shift, (fmt)->r_bits, (fmt)->g_shift, (fmt)->g_bits, \
    (fmt)->b_shift, (fmt)->b_bits, (fmt)->a_shift, (fmt)->a_bits
#ifndef HAL_TEXFORM_GRAY
#define HAL_TEXFORM_GRAY 0x8
#endif
#ifndef HAL_TEXFORM_RGBA
#define HAL_TEXFORM_RGBA 0x4
#endif

/* Converts a texture's pixel levels from its HAL format into the device format chosen in
   hal_d3d_format_map, writing into dest. Returns false when an indexed texture's colours were
   looked up (the device format is not an indexed one), otherwise true. */
bool __fastcall hal_d3d_ConvertTexture(void *dest, ushort tex_id, void **data, hal_rgb *palette,
                                       uchar alpha_shift, hal_rgba *colorkey)
{
    hal_d3d_texture *dtex;
    hal_d3d_texformat *fmt;
    ushort src_width;
    ushort src_height;
    ushort dest_width;
    ushort dest_height;
    ushort format;
    ushort kind;
    int level;
    bool indexed_kept;

    dtex = hal_d3d_textures[tex_id];
    hal_SetInvertAlpha(d3d.invert_alpha);
    src_width = dtex->width;
    src_height = dtex->height;
    dest_width = dtex->surf_width;
    dest_height = dtex->surf_height;
    indexed_kept = true;

    for (level = 0; level < dtex->num_mipmaps; level++) {
        format = dtex->format;
        switch (format & HAL_FORMAT_KIND) {
        case HAL_FORMAT_PAL4: /* 4-bit indexed */
            if (format & HAL_FORMAT_ALPHA) {
                fmt = &hal_d3d_texformats[hal_d3d_format_map[3]];
                if ((fmt->flags & TEXFORMAT_KIND) == TEXFORMAT_RGB16) {
                    dest = hal_ExpandIndex4ToPacked16(dest, dest_width, dest_height, data[level],
                                                      src_width, src_height, TEXFORMAT_CHANNELS(fmt),
                                                      palette, colorkey, 1);
                } else {
                    dest = hal_ExpandIndex4ToPacked32(dest, dest_width, dest_height, data[level],
                                                      src_width, src_height, TEXFORMAT_CHANNELS(fmt),
                                                      palette, colorkey, 1);
                }
                indexed_kept = false;
            } else if (colorkey != NULL) {
                fmt = &hal_d3d_texformats[hal_d3d_format_map[3]];
                if ((fmt->flags & TEXFORMAT_KIND) == TEXFORMAT_RGB16) {
                    dest = hal_ExpandIndex4ToPacked16(dest, dest_width, dest_height, data[level],
                                                      src_width, src_height, TEXFORMAT_CHANNELS(fmt),
                                                      palette, colorkey, 0);
                } else {
                    dest = hal_ExpandIndex4ToPacked32(dest, dest_width, dest_height, data[level],
                                                      src_width, src_height, TEXFORMAT_CHANNELS(fmt),
                                                      palette, colorkey, 0);
                }
                indexed_kept = false;
            } else {
                fmt = &hal_d3d_texformats[hal_d3d_format_map[8]];
                kind = fmt->flags & TEXFORMAT_KIND;
                if (kind == TEXFORMAT_PAL4) {
                    dest = hal_ExpandIndex4ToIndex4(dest, dest_width, dest_height, data[level],
                                                    src_width, src_height, palette, 1);
                } else if (kind == TEXFORMAT_PAL8) {
                    dest = hal_ExpandIndex4To8Bit(dest, dest_width, dest_height, data[level],
                                                  src_width, src_height, palette, NULL);
                } else {
                    if (kind == TEXFORMAT_RGB16) {
                        dest = hal_ExpandIndex4ToPacked16(dest, dest_width, dest_height, data[level],
                                                          src_width, src_height,
                                                          TEXFORMAT_CHANNELS(fmt), palette, NULL, 0);
                    } else {
                        dest = hal_ExpandIndex4ToPacked32(dest, dest_width, dest_height, data[level],
                                                          src_width, src_height,
                                                          TEXFORMAT_CHANNELS(fmt), palette, NULL, 0);
                    }
                    indexed_kept = false;
                }
            }
            break;

        case HAL_FORMAT_PAL8: /* 8-bit indexed */
            if (format & HAL_FORMAT_ALPHA) {
                fmt = &hal_d3d_texformats[hal_d3d_format_map[7]];
                if ((fmt->flags & TEXFORMAT_KIND) == TEXFORMAT_RGB16) {
                    dest = hal_ConvertIndex8ToPacked16(dest, dest_width, dest_height, data[level],
                                                       src_width, src_height, TEXFORMAT_CHANNELS(fmt),
                                                       palette, colorkey, 1);
                } else {
                    dest = hal_ConvertIndex8ToPacked32(dest, dest_width, dest_height, data[level],
                                                       src_width, src_height, TEXFORMAT_CHANNELS(fmt),
                                                       palette, colorkey, 1);
                }
                indexed_kept = false;
            } else if (colorkey != NULL) {
                fmt = &hal_d3d_texformats[hal_d3d_format_map[7]];
                if ((fmt->flags & TEXFORMAT_KIND) == TEXFORMAT_RGB16) {
                    dest = hal_ConvertIndex8ToPacked16(dest, dest_width, dest_height, data[level],
                                                       src_width, src_height, TEXFORMAT_CHANNELS(fmt),
                                                       palette, colorkey, 0);
                } else {
                    dest = hal_ConvertIndex8ToPacked32(dest, dest_width, dest_height, data[level],
                                                       src_width, src_height, TEXFORMAT_CHANNELS(fmt),
                                                       palette, colorkey, 0);
                }
                indexed_kept = false;
            } else {
                fmt = &hal_d3d_texformats[hal_d3d_format_map[2]];
                kind = fmt->flags & TEXFORMAT_KIND;
                if (kind == TEXFORMAT_PAL8) {
                    dest = hal_ConvertIndex8To8Bit(dest, dest_width, dest_height, data[level],
                                                   src_width, src_height, palette, NULL);
                } else {
                    if (kind == TEXFORMAT_RGB16) {
                        dest = hal_ConvertIndex8ToPacked16(dest, dest_width, dest_height, data[level],
                                                           src_width, src_height,
                                                           TEXFORMAT_CHANNELS(fmt), palette, NULL, 0);
                    } else {
                        dest = hal_ConvertIndex8ToPacked32(dest, dest_width, dest_height, data[level],
                                                           src_width, src_height,
                                                           TEXFORMAT_CHANNELS(fmt), palette, NULL, 0);
                    }
                    indexed_kept = false;
                }
            }
            break;

        case HAL_FORMAT_RGB16: { /* 16-bit 1555 */
            hal_alpha_src alpha_src;

            if (format & HAL_FORMAT_ALPHA_MAP4) {
                fmt = &hal_d3d_texformats[hal_d3d_format_map[11]];
                alpha_src.map = data[level + 1];
                alpha_src.shift = alpha_shift;
                if ((fmt->flags & TEXFORMAT_KIND) == TEXFORMAT_RGB16) {
                    dest = hal_Convert1555ToPacked16(dest, dest_width, dest_height, data[level],
                                                     src_width, src_height, TEXFORMAT_CHANNELS(fmt),
                                                     NULL, 1, &alpha_src);
                } else {
                    dest = hal_Convert1555ToPacked32(dest, dest_width, dest_height, data[level],
                                                     src_width, src_height, TEXFORMAT_CHANNELS(fmt),
                                                     NULL, 1, &alpha_src);
                }
            } else if (format & HAL_FORMAT_ALPHA_MAP8) {
                fmt = &hal_d3d_texformats[hal_d3d_format_map[11]];
                alpha_src.map = data[level + 1];
                alpha_src.shift = alpha_shift;
                if ((fmt->flags & TEXFORMAT_KIND) == TEXFORMAT_RGB16) {
                    dest = hal_Convert1555ToPacked16(dest, dest_width, dest_height, data[level],
                                                     src_width, src_height, TEXFORMAT_CHANNELS(fmt),
                                                     NULL, 2, &alpha_src);
                } else {
                    dest = hal_Convert1555ToPacked32(dest, dest_width, dest_height, data[level],
                                                     src_width, src_height, TEXFORMAT_CHANNELS(fmt),
                                                     NULL, 2, &alpha_src);
                }
            } else {
                fmt = &hal_d3d_texformats[hal_d3d_format_map[5]];
                if ((fmt->flags & TEXFORMAT_KIND) == TEXFORMAT_RGB16) {
                    dest = hal_Convert1555ToPacked16(dest, dest_width, dest_height, data[level],
                                                     src_width, src_height, TEXFORMAT_CHANNELS(fmt),
                                                     colorkey, 0, NULL);
                } else {
                    dest = hal_Convert1555ToPacked32(dest, dest_width, dest_height, data[level],
                                                     src_width, src_height, TEXFORMAT_CHANNELS(fmt),
                                                     colorkey, 0, NULL);
                }
            }
            break;
        }

        case HAL_FORMAT_RGB32: /* 24-bit, or 32-bit with alpha */
            if (format & HAL_FORMAT_ALPHA) {
                fmt = &hal_d3d_texformats[hal_d3d_format_map[10]];
                if ((fmt->flags & TEXFORMAT_KIND) == TEXFORMAT_RGB16) {
                    dest = hal_Convert32BitToPacked16(dest, dest_width, dest_height, data[level],
                                                      src_width, src_height, TEXFORMAT_CHANNELS(fmt),
                                                      0);
                } else {
                    dest = hal_Convert32BitToPacked32(dest, dest_width, dest_height, data[level],
                                                      src_width, src_height, TEXFORMAT_CHANNELS(fmt),
                                                      0);
                }
            } else {
                fmt = &hal_d3d_texformats[hal_d3d_format_map[4]];
                if ((fmt->flags & TEXFORMAT_KIND) == TEXFORMAT_RGB16) {
                    dest = hal_Convert24BitToPacked16(dest, dest_width, dest_height, data[level],
                                                      src_width, src_height, TEXFORMAT_CHANNELS(fmt),
                                                      colorkey);
                } else {
                    dest = hal_Convert24BitToPacked32(dest, dest_width, dest_height, data[level],
                                                      src_width, src_height, TEXFORMAT_CHANNELS(fmt),
                                                      colorkey);
                }
            }
            break;

        case HAL_FORMAT_GREY4: /* 4-bit intensity */
            if (format & HAL_FORMAT_ALPHA) {
                fmt = &hal_d3d_texformats[hal_d3d_format_map[1]];
                kind = fmt->flags & TEXFORMAT_KIND;
                if (kind == TEXFORMAT_LUMINANCE) {
                    if (fmt->g_bits == 4) {
                        dest = hal_Convert4BitAlphaToValueAlpha4(dest, dest_width, dest_height,
                                                                 data[level], src_width, src_height,
                                                                 0);
                    } else {
                        dest = hal_Convert4BitAlphaToValueAlpha(dest, dest_width, dest_height,
                                                                data[level], src_width, src_height,
                                                                0);
                    }
                } else if (kind == TEXFORMAT_RGB16) {
                    dest = hal_Convert4BitAlphaToPacked16(dest, dest_width, dest_height, data[level],
                                                          src_width, src_height,
                                                          TEXFORMAT_CHANNELS(fmt), NULL);
                } else {
                    dest = hal_Convert4BitAlphaToPacked32(dest, dest_width, dest_height, data[level],
                                                          src_width, src_height,
                                                          TEXFORMAT_CHANNELS(fmt), NULL);
                }
            } else if (format & HAL_FORMAT_VALUE_ALPHA) {
                fmt = &hal_d3d_texformats[hal_d3d_format_map[1]];
                kind = fmt->flags & TEXFORMAT_KIND;
                if (kind == TEXFORMAT_LUMINANCE) {
                    if (fmt->g_bits == 4) {
                        dest = hal_Expand4BitTo4Bit(dest, dest_width, dest_height, data[level],
                                                    src_width, src_height, NULL, 4);
                    } else {
                        dest = hal_Expand4BitTo8Bit(dest, dest_width, dest_height, data[level],
                                                    src_width, src_height, NULL, 0xc);
                    }
                } else if (kind == TEXFORMAT_RGB16) {
                    dest = hal_Expand4BitToPacked16Key(dest, dest_width, dest_height, data[level],
                                                       src_width, src_height, TEXFORMAT_CHANNELS(fmt),
                                                       NULL, 4);
                } else {
                    dest = hal_Expand4BitToPacked32Key(dest, dest_width, dest_height, data[level],
                                                       src_width, src_height, TEXFORMAT_CHANNELS(fmt),
                                                       NULL, 4);
                }
            } else if (format & (HAL_FORMAT_ALPHA_MAP8 | HAL_FORMAT_ALPHA_MAP4)) {
                hal_alpha_src alpha_src;
                uint flags;

                flags = (format & HAL_FORMAT_ALPHA_MAP4) ? 1 : 2;
                alpha_src.map = data[level + 1];
                alpha_src.shift = alpha_shift;
                fmt = &hal_d3d_texformats[hal_d3d_format_map[1]];
                kind = fmt->flags & TEXFORMAT_KIND;
                if (kind == TEXFORMAT_LUMINANCE) {
                    if (fmt->g_bits == 4) {
                        _assert("FALSE", "d3d_texture.c", 292);
                    } else {
                        dest = hal_Expand4BitToValueAlpha(dest, dest_width, dest_height, data[level],
                                                          src_width, src_height, flags, &alpha_src);
                    }
                } else if (kind == TEXFORMAT_RGB16) {
                    dest = hal_Expand4BitToPacked16(dest, dest_width, dest_height, data[level],
                                                    src_width, src_height, TEXFORMAT_CHANNELS(fmt),
                                                    flags, &alpha_src);
                } else {
                    dest = hal_Expand4BitToPacked32(dest, dest_width, dest_height, data[level],
                                                    src_width, src_height, TEXFORMAT_CHANNELS(fmt),
                                                    flags, &alpha_src);
                }
            } else if (format & HAL_FORMAT_COLORKEY) {
                fmt = &hal_d3d_texformats[hal_d3d_format_map[1]];
                kind = fmt->flags & TEXFORMAT_KIND;
                if (kind == TEXFORMAT_LUMINANCE) {
                    if (fmt->g_bits == 4) {
                        dest = hal_Expand4BitTo4Bit(dest, dest_width, dest_height, data[level],
                                                    src_width, src_height, colorkey, 0);
                    } else {
                        dest = hal_Expand4BitTo8Bit(dest, dest_width, dest_height, data[level],
                                                    src_width, src_height, colorkey, 8);
                    }
                } else if (kind == TEXFORMAT_RGB16) {
                    dest = hal_Expand4BitToPacked16Key(dest, dest_width, dest_height, data[level],
                                                       src_width, src_height, TEXFORMAT_CHANNELS(fmt),
                                                       colorkey, 0);
                } else {
                    dest = hal_Expand4BitToPacked32Key(dest, dest_width, dest_height, data[level],
                                                       src_width, src_height, TEXFORMAT_CHANNELS(fmt),
                                                       colorkey, 0);
                }
            } else {
                fmt = &hal_d3d_texformats[hal_d3d_format_map[9]];
                kind = fmt->flags & TEXFORMAT_KIND;
                if (kind == TEXFORMAT_LUMINANCE) {
                    if (fmt->g_bits == 4) {
                        dest = hal_Expand4BitTo4Bit(dest, dest_width, dest_height, data[level],
                                                    src_width, src_height, NULL,
                                                    fmt->a_bits != 0 ? 4 : 0);
                    } else {
                        dest = hal_Expand4BitTo8Bit(dest, dest_width, dest_height, data[level],
                                                    src_width, src_height, NULL,
                                                    fmt->a_bits != 0 ? 0xc : 8);
                    }
                } else if (kind == TEXFORMAT_RGB16) {
                    dest = hal_Expand4BitToPacked16Key(dest, dest_width, dest_height, data[level],
                                                       src_width, src_height, TEXFORMAT_CHANNELS(fmt),
                                                       NULL, 0);
                } else {
                    dest = hal_Expand4BitToPacked32Key(dest, dest_width, dest_height, data[level],
                                                       src_width, src_height, TEXFORMAT_CHANNELS(fmt),
                                                       NULL, 0);
                }
            }
            break;

        case HAL_FORMAT_GREY8: /* 8-bit intensity */
            if (format & HAL_FORMAT_ALPHA) {
                fmt = &hal_d3d_texformats[hal_d3d_format_map[6]];
                kind = fmt->flags & TEXFORMAT_KIND;
                if (kind == TEXFORMAT_LUMINANCE) {
                    if (fmt->g_bits == 4) {
                        dest = hal_Convert8BitAlphaToValueAlpha4(dest, dest_width, dest_height,
                                                                 data[level], src_width, src_height,
                                                                 0);
                    } else {
                        dest = hal_Convert8BitAlphaToValueAlpha(dest, dest_width, dest_height,
                                                                data[level], src_width, src_height,
                                                                0);
                    }
                } else if (kind == TEXFORMAT_RGB16) {
                    dest = hal_Convert8BitAlphaToPacked16(dest, dest_width, dest_height, data[level],
                                                          src_width, src_height,
                                                          TEXFORMAT_CHANNELS(fmt), NULL);
                } else {
                    dest = hal_Convert8BitAlphaToPacked32(dest, dest_width, dest_height, data[level],
                                                          src_width, src_height,
                                                          TEXFORMAT_CHANNELS(fmt), NULL);
                }
            } else if (format & HAL_FORMAT_VALUE_ALPHA) {
                fmt = &hal_d3d_texformats[hal_d3d_format_map[6]];
                kind = fmt->flags & TEXFORMAT_KIND;
                if (kind == TEXFORMAT_LUMINANCE) {
                    if (fmt->g_bits == 4) {
                        dest = hal_Convert8BitTo4Bit(dest, dest_width, dest_height, data[level],
                                                     src_width, src_height, NULL, 4);
                    } else {
                        dest = hal_Convert8BitTo8Bit(dest, dest_width, dest_height, data[level],
                                                     src_width, src_height, NULL, 4);
                    }
                } else if (kind == TEXFORMAT_RGB16) {
                    dest = hal_Convert8BitToPacked16Key(dest, dest_width, dest_height, data[level],
                                                        src_width, src_height,
                                                        TEXFORMAT_CHANNELS(fmt), NULL, 4);
                } else {
                    dest = hal_Convert8BitToPacked32Key(dest, dest_width, dest_height, data[level],
                                                        src_width, src_height,
                                                        TEXFORMAT_CHANNELS(fmt), NULL, 4);
                }
            } else if (format & (HAL_FORMAT_ALPHA_MAP8 | HAL_FORMAT_ALPHA_MAP4)) {
                hal_alpha_src alpha_src;
                uint flags;

                flags = (format & HAL_FORMAT_ALPHA_MAP4) ? 1 : 2;
                alpha_src.map = data[level + 1];
                alpha_src.shift = alpha_shift;
                fmt = &hal_d3d_texformats[hal_d3d_format_map[6]];
                kind = fmt->flags & TEXFORMAT_KIND;
                if (kind == TEXFORMAT_LUMINANCE) {
                    if (fmt->g_bits == 4) {
                        dest = hal_Convert8BitToValueAlpha4(dest, dest_width, dest_height, data[level],
                                                            src_width, src_height, flags, &alpha_src);
                    } else {
                        dest = hal_Convert8BitToValueAlpha(dest, dest_width, dest_height, data[level],
                                                           src_width, src_height, flags, &alpha_src);
                    }
                } else if (kind == TEXFORMAT_RGB16) {
                    dest = hal_Convert8BitToPacked16(dest, dest_width, dest_height, data[level],
                                                     src_width, src_height, TEXFORMAT_CHANNELS(fmt),
                                                     flags, &alpha_src);
                } else {
                    dest = hal_Convert8BitToPacked32(dest, dest_width, dest_height, data[level],
                                                     src_width, src_height, TEXFORMAT_CHANNELS(fmt),
                                                     flags, &alpha_src);
                }
            } else if (format & HAL_FORMAT_COLORKEY) {
                fmt = &hal_d3d_texformats[hal_d3d_format_map[6]];
                kind = fmt->flags & TEXFORMAT_KIND;
                if (kind == TEXFORMAT_LUMINANCE) {
                    if (fmt->g_bits == 4) {
                        dest = hal_Convert8BitTo4Bit(dest, dest_width, dest_height, data[level],
                                                     src_width, src_height, colorkey, 0);
                    } else {
                        dest = hal_Convert8BitTo8Bit(dest, dest_width, dest_height, data[level],
                                                     src_width, src_height, colorkey, 0);
                    }
                } else if (kind == TEXFORMAT_RGB16) {
                    dest = hal_Convert8BitToPacked16Key(dest, dest_width, dest_height, data[level],
                                                        src_width, src_height,
                                                        TEXFORMAT_CHANNELS(fmt), colorkey, 0);
                } else {
                    dest = hal_Convert8BitToPacked32Key(dest, dest_width, dest_height, data[level],
                                                        src_width, src_height,
                                                        TEXFORMAT_CHANNELS(fmt), colorkey, 0);
                }
            } else {
                fmt = &hal_d3d_texformats[hal_d3d_format_map[0]];
                kind = fmt->flags & TEXFORMAT_KIND;
                if (kind == TEXFORMAT_LUMINANCE) {
                    if (fmt->g_bits == 4) {
                        dest = hal_Convert8BitTo4Bit(dest, dest_width, dest_height, data[level],
                                                     src_width, src_height, NULL, 0);
                    } else {
                        dest = hal_Convert8BitTo8Bit(dest, dest_width, dest_height, data[level],
                                                     src_width, src_height, NULL, 0);
                    }
                } else if (kind == TEXFORMAT_RGB16) {
                    dest = hal_Convert8BitToPacked16Key(dest, dest_width, dest_height, data[level],
                                                        src_width, src_height,
                                                        TEXFORMAT_CHANNELS(fmt), NULL, 0);
                } else {
                    dest = hal_Convert8BitToPacked32Key(dest, dest_width, dest_height, data[level],
                                                        src_width, src_height,
                                                        TEXFORMAT_CHANNELS(fmt), NULL, 0);
                }
            }
            break;
        }
        dest_width >>= 1;
        dest_height >>= 1;
        src_width >>= 1;
        src_height >>= 1;
    }
    return indexed_kept;
}

/* Returns a palette's RGB copy. */
hal_rgb * __fastcall hal_d3d_GetPaletteData(ushort pal_id)
{
    return hal_d3d_palettes[pal_id].rgb;
}

/* Frees a palette's RGB copy and releases its DirectDraw palette. */
void __fastcall hal_d3d_DeletePalette(ushort pal_id)
{
    LPDIRECTDRAWPALETTE ddpal;

    if (hal_d3d_palettes[pal_id].rgb != NULL) {
        gsys_free(hal_d3d_palettes[pal_id].rgb);
        hal_d3d_palettes[pal_id].rgb = NULL;
        /* note: ddpal keeps the released pointer */
        ddpal = hal_d3d_palettes[pal_id].ddpal;
        if (ddpal != NULL) {
            ddpal->lpVtbl->Release(ddpal);
        }
    }
}

/* Copies the first count entries of a palette's RGB copy into its DirectDraw palette. */
void __fastcall hal_d3d_UploadPalette(ushort pal_id, ushort count)
{
    PALETTEENTRY entries[256];
    LPDIRECTDRAWPALETTE ddpal;
    hal_rgb *rgb;
    int i;

    rgb = hal_d3d_palettes[pal_id].rgb;
    if (rgb != NULL) {
        for (i = 0; i < count; i++) {
            entries[i].peRed = rgb[i].r;
            entries[i].peGreen = rgb[i].g;
            entries[i].peBlue = rgb[i].b;
            entries[i].peFlags = 0;
        }
        ddpal = hal_d3d_palettes[pal_id].ddpal;
        if (ddpal != NULL) {
            ddpal->lpVtbl->SetEntries(ddpal, 0, 0, count, entries);
        }
    }
}

/* Copies count - first palette entries, from the start of src to the start of dst, and returns
   true; returns false without copying when alpha or a colour key is asked for. */
bool __fastcall hal_d3d_ConvertPalette(hal_rgb *dst, hal_rgb *src, uchar first, ushort count,
                                       uchar alpha, hal_rgba *colorkey)
{
    ushort i;

    if (alpha != 0 || colorkey != NULL) {
        return false;
    }
    for (i = first; i < count; i++) {
        dst->r = src->r;
        dst->g = src->g;
        dst->b = src->b;
        dst++;
        src++;
    }
    return true;
}

/* Creates a palette: keeps an RGB copy and creates a 16- or 256-entry DirectDraw palette. pal_id
   HAL_NO_PALETTE takes the first free one. Returns its id, or HAL_NO_PALETTE. */
ushort __fastcall hal_d3d_CreatePalette(ushort pal_id, hal_rgb *colors, ushort count)
{
    PALETTEENTRY entries[256];
    HRESULT error;
    int i;

    if (pal_id == HAL_NO_PALETTE) {
        for (pal_id = 0; pal_id < 2048; pal_id++) {
            if (hal_d3d_palettes[pal_id].rgb == NULL) {
                break;
            }
        }
    }
    if (pal_id == 2048) {
        return HAL_NO_PALETTE;
    }
    hal_d3d_palettes[pal_id].rgb = gsys_malloc(count * sizeof(hal_rgb), 0);
    if (hal_d3d_palettes[pal_id].rgb == NULL) {
        return HAL_NO_PALETTE;
    }
    memcpy(hal_d3d_palettes[pal_id].rgb, colors, count * sizeof(hal_rgb));
    hal_d3d_palettes[pal_id].count = count;
    for (i = 0; i < count; i++) {
        entries[i].peRed = colors[i].r;
        entries[i].peGreen = colors[i].g;
        entries[i].peBlue = colors[i].b;
        entries[i].peFlags = 0;
    }
    error = hal_d3d_ddraw->lpVtbl->CreatePalette(
        hal_d3d_ddraw,
        (count == 16 ? DDPCAPS_4BIT : DDPCAPS_8BIT | DDPCAPS_ALLOW256) | DDPCAPS_INITIALIZE,
        entries, &hal_d3d_palettes[pal_id].ddpal, NULL);
    if (error != 0) {
        hal_d3d_LogError("creating palette", error);
        gsys_free(hal_d3d_palettes[pal_id].rgb);
        hal_d3d_palettes[pal_id].rgb = NULL;
        return HAL_NO_PALETTE;
    }
    return pal_id;
}

/* Like hal_d3d_CreatePalette but without a DirectDraw palette: keeps only the RGB copy, for an indexed
   texture on a surface that is not indexed. A change of the copy does not show: the surface's pixels
   have their colours already. */
ushort __fastcall hal_d3d_CreateSoftPalette(ushort pal_id, hal_rgb *colors, ushort count)
{
    PALETTEENTRY entries[256];
    int i;

    if (pal_id == HAL_NO_PALETTE) {
        for (pal_id = 0; pal_id < 2048; pal_id++) {
            if (hal_d3d_palettes[pal_id].rgb == NULL) {
                break;
            }
        }
    }
    if (pal_id == 2048) {
        return HAL_NO_PALETTE;
    }
    hal_d3d_palettes[pal_id].rgb = gsys_malloc(count * sizeof(hal_rgb), 0);
    if (hal_d3d_palettes[pal_id].rgb == NULL) {
        return HAL_NO_PALETTE;
    }
    memcpy(hal_d3d_palettes[pal_id].rgb, colors, count * sizeof(hal_rgb));
    hal_d3d_palettes[pal_id].count = count;
    /* note: the entries are filled in and never used */
    for (i = 0; i < count; i++) {
        entries[i].peRed = colors[i].r;
        entries[i].peGreen = colors[i].g;
        entries[i].peBlue = colors[i].b;
        entries[i].peFlags = 0;
    }
    hal_d3d_palettes[pal_id].ddpal = NULL;
    return pal_id;
}

/* Rotates entries first..first+count-1 of a palette by one place, down where step is negative and
   up otherwise, and uploads the palette's first count entries. Going up, the last entry of the range
   goes to entry 0, not to entry first. Returns false when the palette has no RGB copy or when
   first+count reaches its entry count. */
bool __fastcall hal_d3d_CyclePalette(ushort pal_id, uchar first, ushort count, char step)
{
    uchar *rgb;
    ushort offset;
    int end;
    uchar r;
    uchar g;
    uchar b;

    if (hal_d3d_palettes[pal_id].rgb == NULL) {
        return false;
    }
    rgb = &hal_d3d_palettes[pal_id].rgb->r;
    end = first + count;
    if (end >= hal_d3d_palettes[pal_id].count) {
        return false;
    }
    if (step < 0) {
        r = rgb[first * 3];
        g = rgb[first * 3 + 1];
        b = rgb[first * 3 + 2];
        for (offset = (ushort)((first + 1) * 3); offset < end * 3; offset += 3) {
            rgb[offset - 3] = rgb[offset];
            rgb[offset - 2] = rgb[offset + 1];
            rgb[offset - 1] = rgb[offset + 2];
        }
        rgb[end * 3 - 3] = r;
        rgb[end * 3 - 2] = g;
        rgb[end * 3 - 1] = b;
    } else {
        r = rgb[end * 3 - 3];
        g = rgb[end * 3 - 2];
        b = rgb[end * 3 - 1];
        for (offset = (ushort)((first + count) * 3 - 3); offset > first * 3; offset -= 3) {
            rgb[offset] = rgb[offset - 3];
            rgb[offset + 1] = rgb[offset - 2];
            rgb[offset + 2] = rgb[offset - 1];
        }
        /* note: the saved entry goes to entry 0, not to entry first */
        rgb[0] = r;
        rgb[1] = g;
        rgb[2] = b;
    }
    hal_d3d_UploadPalette(pal_id, count);
    return true;
}

/* Returns a texture's palette id, or HAL_NO_PALETTE when it has none or there is no texture. */
ushort __fastcall hal_d3d_GetTexturePalette(ushort tex_id)
{
    if (hal_d3d_textures[tex_id] == NULL) {
        return HAL_NO_PALETTE;
    }
    return hal_d3d_textures[tex_id]->palette;
}

/* Frees a texture: its palette, texture interface, surface and record. */
void __fastcall hal_d3d_DeleteTexture(ushort tex_id)
{
    hal_d3d_texture **slot;

    slot = &hal_d3d_textures[tex_id];
    if (*slot != NULL) {
        if ((*slot)->palette != HAL_NO_PALETTE) {
            hal_d3d_DeletePalette((*slot)->palette);
        }
        (*slot)->texture->lpVtbl->Release((*slot)->texture);
        (*slot)->surface->lpVtbl->Release((*slot)->surface);
        gsys_free(*slot);
        *slot = NULL;
    }
}

/* Direct3D back end of hal_CreateTexture: allocates the texture record, picks a surface format,
   creates and fills a texture surface (with a palette when the format is indexed) and queries
   IDirect3DTexture2. The texture tex_id is deleted first where that is not 0xffff. Returns the new
   texture's id, or 0xffff: on a failure, and for a texture of more than one level. */
ushort __fastcall hal_d3d_CreateTexture(ushort tex_id, hal_tex_info *tex, hal_rgb *palette,
                                        ushort width, ushort height, ushort format,
                                        uchar num_mipmaps, uchar alpha_shift, hal_rgba *colorkey,
                                        char *name)
{
    DDSURFACEDESC2 desc;
    hal_d3d_texture *dtex;
    LPDIRECTDRAWSURFACE4 *surface;
    HRESULT error;
    ushort id;
    ushort kind;
    bool indexed_kept;

    if (tex_id != 0xffff) {
        hal_d3d_DeleteTexture(tex_id);
    }
    /* note: the new texture takes the first free id, which need not be the one just freed */
    for (id = 0; id < 2048; id++) {
        if (hal_d3d_textures[id] == NULL) {
            break;
        }
    }
    if (id == 2048) {
        return 0xffff;
    }
    dtex = gsys_malloc(sizeof(hal_d3d_texture), 0);
    hal_d3d_textures[id] = dtex;
    if (dtex == NULL) {
        return 0xffff;
    }

    strcpy(dtex->name, name);
    dtex->format = format;
    dtex->width = width;
    dtex->height = height;
    if (format & 0x1000) {
        dtex->num_mipmaps = 1;
    } else {
        dtex->num_mipmaps = num_mipmaps;
    }
    if (format & HAL_FORMAT_COLORKEY) {
        dtex->colorkey = *colorkey;
    }

    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(desc);
    dtex->pixel_format = hal_d3d_ChooseTextureFormat(
        &dtex->surf_width, &dtex->surf_height, &desc.field_0x48.ddpfPixelFormat, dtex->u_scale,
        dtex->v_scale, dtex->u_bias, dtex->v_bias, &dtex->data_size, dtex);
    if (dtex->num_mipmaps != 1) {
        goto failed;
    }

    desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
    desc.ddsCaps.dwCaps = DDSCAPS_TEXTURE;
    desc.ddsCaps.dwCaps2 = DDSCAPS2_TEXTUREMANAGE;
    desc.dwWidth = dtex->surf_width;
    desc.dwHeight = dtex->surf_height;
    surface = &dtex->surface;
    error = hal_d3d_ddraw->lpVtbl->CreateSurface(hal_d3d_ddraw, &desc, surface, NULL);
    if (error != 0) {
        hal_d3d_LogError("creating texture surface", error);
        goto failed;
    }
    (*surface)->lpVtbl->GetSurfaceDesc(*surface, &desc);

    if (desc.field_0x48.ddpfPixelFormat.dwFlags & (DDPF_PALETTEINDEXED4 | DDPF_PALETTEINDEXED8)) {
        dtex->palette = hal_d3d_CreatePalette(
            HAL_NO_PALETTE, palette,
            (desc.field_0x48.ddpfPixelFormat.dwFlags & DDPF_PALETTEINDEXED4) ? 16 : 256);
        if (dtex->palette == HAL_NO_PALETTE) {
            (*surface)->lpVtbl->Release(*surface);
            goto failed;
        }
        error = (*surface)->lpVtbl->SetPalette(*surface, hal_d3d_GetDDPalette(dtex->palette));
        if (error != 0) {
            hal_d3d_LogError("setting palette", error);
            (*surface)->lpVtbl->Release(*surface);
            goto failed;
        }
    } else {
        dtex->palette = HAL_NO_PALETTE;
    }

    error = (*surface)->lpVtbl->Lock(*surface, NULL, &desc, DDLOCK_WRITEONLY | DDLOCK_WAIT, NULL);
    if (error != 0) {
        hal_d3d_LogError("locking texture surface", error);
        (*surface)->lpVtbl->Release(*surface);
        goto failed;
    }
    indexed_kept = hal_d3d_ConvertTexture(desc.lpSurface, id, tex->data, palette, alpha_shift,
                                          (format & HAL_FORMAT_COLORKEY) ? &dtex->colorkey : NULL);
    error = (*surface)->lpVtbl->Unlock(*surface, NULL);
    if (error != 0) {
        hal_d3d_LogError("unlocking texture surface", error);
        (*surface)->lpVtbl->Release(*surface);
        goto failed;
    }
    error = (*surface)->lpVtbl->QueryInterface(*surface, &IID_IDirect3DTexture2,
                                               (void **)&dtex->texture);
    if (error != 0) {
        hal_d3d_LogError("querying texture interface", error);
        (*surface)->lpVtbl->Release(*surface);
        goto failed;
    }

    kind = dtex->format & HAL_FORMAT_KIND;
    if ((kind == HAL_FORMAT_PAL4 || kind == HAL_FORMAT_PAL8) && !indexed_kept) {
        dtex->palette = hal_d3d_CreateSoftPalette(HAL_NO_PALETTE, palette,
                                                  kind == HAL_FORMAT_PAL4 ? 16 : 256);
    }
    return id;

failed:
    /* note: a palette made before the failure is not freed */
    gsys_free(dtex);
    hal_d3d_textures[id] = NULL;
    return 0xffff;
}

/* Picks the device texture format for a texture's HAL format, copies its DDPIXELFORMAT to pf and
   returns it, and computes the surface size, the texture-coordinate scales and biases and the
   surface's size in bytes. The surface size is the next power of two, raised to the device's minimum
   (16 at least) and as its square-only flag or its aspect ratio asks; one above the device's maximum
   is an assert, not cut down. */
DDPIXELFORMAT * __fastcall hal_d3d_ChooseTextureFormat(ushort *iw, ushort *ih, DDPIXELFORMAT *pf,
                                                       float *u_scale, float *v_scale,
                                                       float *u_bias, float *v_bias,
                                                       uint *data_size, hal_d3d_texture *tex)
{
    hal_d3d_texformat *fmt; /* note: not set for a HAL format above 5 */
    DDPIXELFORMAT *ddpf;
    ushort w;
    ushort h;
    uchar wbits;
    uchar hbits;
    double aspect;

    switch (tex->format & HAL_FORMAT_KIND) {
    case HAL_FORMAT_PAL4:
        if (tex->format & (HAL_FORMAT_COLORKEY | HAL_FORMAT_ALPHA)) {
            fmt = &hal_d3d_texformats[hal_d3d_format_map[3]];
        } else {
            fmt = &hal_d3d_texformats[hal_d3d_format_map[8]];
        }
        break;
    case HAL_FORMAT_PAL8:
        if (tex->format & (HAL_FORMAT_COLORKEY | HAL_FORMAT_ALPHA)) {
            fmt = &hal_d3d_texformats[hal_d3d_format_map[7]];
        } else {
            fmt = &hal_d3d_texformats[hal_d3d_format_map[2]];
        }
        break;
    case HAL_FORMAT_RGB16:
        if (tex->format & (HAL_FORMAT_ALPHA_MAP8 | HAL_FORMAT_ALPHA_MAP4)) {
            fmt = &hal_d3d_texformats[hal_d3d_format_map[11]];
        } else {
            fmt = &hal_d3d_texformats[hal_d3d_format_map[5]];
        }
        break;
    case HAL_FORMAT_RGB32:
        if (tex->format & HAL_FORMAT_ALPHA) {
            fmt = &hal_d3d_texformats[hal_d3d_format_map[10]];
        } else {
            fmt = &hal_d3d_texformats[hal_d3d_format_map[4]];
        }
        break;
    case HAL_FORMAT_GREY4:
        if (tex->format & (HAL_FORMAT_ALPHA | HAL_FORMAT_COLORKEY | HAL_FORMAT_VALUE_ALPHA
                           | HAL_FORMAT_ALPHA_MAP4 | HAL_FORMAT_ALPHA_MAP8)) {
            fmt = &hal_d3d_texformats[hal_d3d_format_map[1]];
        } else {
            fmt = &hal_d3d_texformats[hal_d3d_format_map[9]];
        }
        break;
    case HAL_FORMAT_GREY8:
        if (tex->format & (HAL_FORMAT_ALPHA | HAL_FORMAT_COLORKEY | HAL_FORMAT_VALUE_ALPHA
                           | HAL_FORMAT_ALPHA_MAP4 | HAL_FORMAT_ALPHA_MAP8)) {
            fmt = &hal_d3d_texformats[hal_d3d_format_map[6]];
        } else {
            fmt = &hal_d3d_texformats[hal_d3d_format_map[0]];
        }
        break;
    }
    ddpf = &fmt->ddpf;
    *pf = *ddpf;

    w = tex->width - 1;
    h = tex->height - 1;
    for (wbits = 0; w != 0; w >>= 1) {
        wbits++;
    }
    for (hbits = 0; h != 0; h >>= 1) {
        hbits++;
    }
    *iw = (ushort)(1 << wbits);
    *ih = (ushort)(1 << hbits);

    if (d3d.hal_caps.dwMinTextureWidth < 16) {
        d3d.hal_caps.dwMinTextureWidth = 16;
    }
    if (d3d.hal_caps.dwMinTextureHeight < 16) {
        d3d.hal_caps.dwMinTextureHeight = 16;
    }
    *iw = (ushort)(*iw < d3d.hal_caps.dwMinTextureWidth ? d3d.hal_caps.dwMinTextureWidth : *iw);
    *ih = (ushort)(*ih < d3d.hal_caps.dwMinTextureHeight ? d3d.hal_caps.dwMinTextureHeight : *ih);

    if (d3d.hal_caps.dpcTriCaps.dwTextureCaps & D3DPTEXTURECAPS_SQUAREONLY) {
        if (*iw != *ih) {
            if (*iw < *ih) {
                *iw = *ih;
            } else {
                *ih = *iw;
            }
        }
    } else if (d3d.hal_caps.dwMaxTextureAspectRatio != 0) {
        aspect = (double)*iw / (double)*ih;
        if (aspect > (double)d3d.hal_caps.dwMaxTextureAspectRatio) {
            *ih = (ushort)(int)(aspect / (double)d3d.hal_caps.dwMaxTextureAspectRatio
                                * (double)*ih);
            if (*ih > d3d.hal_caps.dwMaxTextureHeight) {
                _assert("*ih<=d3d.hal_caps.dwMaxTextureHeight", "d3d_texture.c", 594);
            }
        }
    }

    if (d3d.hal_caps.dwMaxTextureWidth != 0 && d3d.hal_caps.dwMaxTextureHeight != 0) {
        if (*iw > d3d.hal_caps.dwMaxTextureWidth) {
            _assert("*iw<=d3d.hal_caps.dwMaxTextureWidth", "d3d_texture.c", 603);
        }
        if (*ih > d3d.hal_caps.dwMaxTextureHeight) {
            _assert("*ih<=d3d.hal_caps.dwMaxTextureHeight", "d3d_texture.c", 604);
        }
    }

    if (ddpf->dwFlags & DDPF_PALETTEINDEXED4) {
        *data_size = *iw * *ih / 2;
    } else if (ddpf->dwFlags & DDPF_PALETTEINDEXED8) {
        *data_size = *iw * *ih;
    } else {
        *data_size = ddpf->field_0xc.dwRGBBitCount * *iw * *ih >> 3;
    }

    /* the display list takes element 1 of each while bilinear filtering is on, element 0 otherwise */
    switch (hal_d3d_texcoord_mode) {
    case 0:
        u_scale[0] = u_scale[1] = (float)(tex->width - 1) / (float)*iw;
        v_scale[0] = v_scale[1] = (float)(tex->height - 1) / (float)*ih;
        u_bias[0] = u_bias[1] = 0.5f / (float)(tex->width - 1);
        v_bias[0] = v_bias[1] = 0.5f / (float)(tex->height - 1);
        break;
    case 1: /* note: the same as case 0 */
        u_scale[0] = u_scale[1] = (float)(tex->width - 1) / (float)*iw;
        v_scale[0] = v_scale[1] = (float)(tex->height - 1) / (float)*ih;
        u_bias[0] = u_bias[1] = 0.5f / (float)(tex->width - 1);
        v_bias[0] = v_bias[1] = 0.5f / (float)(tex->height - 1);
        break;
    case 2:
        u_scale[1] = (float)(tex->width - 1) / (float)*iw;
        v_scale[1] = (float)(tex->height - 1) / (float)*ih;
        u_bias[1] = 0.5f / (float)(tex->width - 1);
        v_bias[1] = 0.5f / (float)(tex->height - 1);
        /* the driver's version: from x.10.1 on, both sets are the same */
        if ((short)hal_d3d_device_identifier.liDriverVersion.s.HighPart > 10
            || ((short)hal_d3d_device_identifier.liDriverVersion.s.HighPart == 10
                && (short)(hal_d3d_device_identifier.liDriverVersion.s.LowPart >> 16) >= 1)) {
            u_scale[0] = u_scale[1];
            v_scale[0] = v_scale[1];
            u_bias[0] = u_bias[1];
            v_bias[0] = v_bias[1];
        } else {
            u_scale[0] = (float)(tex->width - 1) / (float)*iw;
            v_scale[0] = (float)(tex->height - 1) / (float)*ih;
            u_bias[0] = 0.0f;
            v_bias[0] = 0.0f;
        }
        break;
    case 3:
        u_scale[0] = (float)(tex->width - 1) / (float)*iw;
        v_scale[0] = (float)(tex->height - 1) / (float)*ih;
        u_bias[0] = 0.0f;
        v_bias[0] = 0.5f / (float)(tex->height - 1);
        u_scale[1] = (float)(tex->width - 1) / (float)*iw;
        v_scale[1] = (float)(tex->height - 1) / (float)*ih;
        u_bias[1] = 0.5f / (float)(tex->width - 1);
        v_bias[1] = 0.5f / (float)(tex->height - 1);
        break;
    }
    return ddpf;
}

/* Returns a palette's DirectDraw palette. */
LPDIRECTDRAWPALETTE __fastcall hal_d3d_GetDDPalette(ushort pal_id)
{
    return hal_d3d_palettes[pal_id].ddpal;
}

/* Returns a texture's width and height (0 when there is no texture). */
void __fastcall hal_d3d_GetTextureSize(ushort tex_id, ushort *width, ushort *height)
{
    if (hal_d3d_textures[tex_id] == NULL) {
        *width = *height = 0;
        return;
    }
    *width = hal_d3d_textures[tex_id]->width;
    *height = hal_d3d_textures[tex_id]->height;
}

/* Returns whether a texture's HAL format word equals format (false when there is no texture). */
bool __fastcall hal_d3d_IsTextureFormat(ushort tex_id, ushort format)
{
    if (hal_d3d_textures[tex_id] == NULL) {
        return false;
    }
    return hal_d3d_textures[tex_id]->format == format;
}

/* Fills a texture-animation record for a texture: handle, frame size (pixels plus palette),
   colour key and format. */
void __fastcall hal_d3d_GetTexAnimInfo(ushort tex_id, hal_texanim_info *info)
{
    info->size = hal_d3d_textures[tex_id]->data_size;
    info->handle = tex_id;
    info->colorkey = hal_d3d_textures[tex_id]->colorkey;
    info->format = hal_d3d_textures[tex_id]->format;
    if (hal_d3d_textures[tex_id]->palette != HAL_NO_PALETTE) {
        info->size += hal_d3d_palettes[hal_d3d_textures[tex_id]->palette].count * 3;
    }
    info->allocated = 0;
}

/* Copies a texture-animation frame into its texture: the pixels into the surface, then the palette
   that follows them into the palette's RGB copy, which it uploads. */
void __fastcall hal_d3d_SetTexAnimFrame(hal_texanim_info *info, void *frame)
{
    DDSURFACEDESC2 desc;
    hal_d3d_texture **slot;
    uchar *pixels;
    uint size;
    ushort pal_id;
    HRESULT error;

    pixels = frame;
    slot = &hal_d3d_textures[(ushort)info->handle];
    if ((*slot)->palette != HAL_NO_PALETTE) {
        size = info->size - hal_d3d_palettes[(*slot)->palette].count * 3;
    } else {
        size = info->size;
    }

    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(desc);
    error = (*slot)->surface->lpVtbl->Lock((*slot)->surface, NULL, &desc,
                                           DDLOCK_WRITEONLY | DDLOCK_WAIT, NULL);
    if (error != 0) {
        hal_d3d_LogError("texanim-lock", error);
    } else {
        gsys_memcpy(desc.lpSurface, pixels, size);
        error = (*slot)->surface->lpVtbl->Unlock((*slot)->surface, NULL);
        if (error != 0) {
            hal_d3d_LogError("texanim-unlock", error);
        }
    }

    pal_id = (*slot)->palette;
    if (pal_id != HAL_NO_PALETTE) {
        gsys_memcpy(hal_d3d_GetPaletteData(pal_id), pixels + size,
                    hal_d3d_palettes[pal_id].count * 3);
        hal_d3d_UploadPalette(pal_id, hal_d3d_palettes[pal_id].count);
    }
}

/* Returns the position of a bitmask's lowest set bit and the length of its run of ones (0 and 0
   for an empty mask). */
void __fastcall hal_d3d_GetMaskShift(uchar *shift, uchar *bits, uint mask)
{
    uint bit;
    uchar end;

    *shift = 0;
    bit = 1;
    while ((mask & bit) == 0 && *shift < 32) {
        bit <<= 1;
        (*shift)++;
    }
    if (*shift == 32) {
        *shift = 0;
        *bits = 0;
        return;
    }
    end = *shift;
    while ((mask & bit) != 0 && end < 32) {
        bit <<= 1;
        end++;
    }
    *bits = end - *shift;
}

/* Describes a texture's surface format in a hal_texform (palettized 4 or 8 bit, luminance, or RGB
   with shifts and bit counts). */
void __fastcall hal_d3d_GetTexForm(ushort tex_id, hal_texform *form)
{
    hal_d3d_texture *dtex;

    dtex = hal_d3d_textures[tex_id];
    if (dtex->pixel_format->dwFlags & DDPF_PALETTEINDEXED4) {
        form->flags = 1;
        form->bpp = 4;
    } else if (dtex->pixel_format->dwFlags & DDPF_PALETTEINDEXED8) {
        form->flags = 2;
        form->bpp = 8;
    } else if (dtex->pixel_format->dwFlags & DDPF_LUMINANCE) {
        form->flags = HAL_TEXFORM_GRAY;
        form->bpp = (uchar)dtex->pixel_format->field_0xc.dwLuminanceBitCount;
        hal_d3d_GetMaskShift(&form->g_shift, &form->g_bits,
                             dtex->pixel_format->field_0x10.dwLuminanceBitMask);
        hal_d3d_GetMaskShift(&form->a_shift, &form->a_bits,
                             dtex->pixel_format->field_0x1c.dwLuminanceAlphaBitMask);
        form->r_bits = form->b_bits = form->g_bits;
        form->r_shift = form->b_shift = form->g_shift;
    } else {
        form->flags = HAL_TEXFORM_RGBA;
        form->bpp = (uchar)dtex->pixel_format->field_0xc.dwRGBBitCount;
        hal_d3d_GetMaskShift(&form->r_shift, &form->r_bits,
                             dtex->pixel_format->field_0x10.dwRBitMask);
        hal_d3d_GetMaskShift(&form->g_shift, &form->g_bits,
                             dtex->pixel_format->field_0x14.dwGBitMask);
        hal_d3d_GetMaskShift(&form->b_shift, &form->b_bits,
                             dtex->pixel_format->field_0x18.dwBBitMask);
        hal_d3d_GetMaskShift(&form->a_shift, &form->a_bits,
                             dtex->pixel_format->field_0x1c.dwRGBAlphaBitMask);
    }
}

/* Returns a texture's HAL format word. */
ushort __fastcall hal_d3d_GetTextureFormat(ushort tex_id)
{
    return hal_d3d_textures[tex_id]->format;
}

/* Returns whether the device supports alpha testing. */
bool __cdecl hal_d3d_CanAlphaTest(void)
{
    return d3d.has_alpha_test;
}

/* Texture init: clears the texture and palette tables, enumerates the device's texture formats and
   picks one for each HAL format (its index goes to hal_d3d_format_map). */
void __cdecl hal_d3d_InitTextures(void)
{
    hal_d3d_texformat *fmt;
    int mini;
    int min_error;
    int min_max_error;
    int error;
    int i;
    ushort kind;

    memset(hal_d3d_textures, 0, sizeof(hal_d3d_textures));
    for (i = 0; i < 2048; i++) {
        hal_d3d_palettes[i].rgb = NULL;
    }
    hal_d3d_InitTexCoordMode();
    hal_d3d_texformat_num = 0;
    d3d.device->lpVtbl->EnumTextureFormats(d3d.device, hal_d3d_EnumTextureFormatsCallback,
                                               NULL);

    /* 16 bit, 1555 */
    mini = 0xffff;
    min_error = 256;
    min_max_error = 256;
    for (i = 0; i < hal_d3d_texformat_num; i++) {
        kind = hal_d3d_texformats[i].flags & TEXFORMAT_KIND;
        if (kind == TEXFORMAT_RGB16 || kind == TEXFORMAT_RGB32) {
            hal_d3d_MatchTextureFormat(&mini, &min_error, &min_max_error, i, 5, 5, 5, 1);
        }
    }
    if (mini == 0xffff) {
        _assert("mini!=0xFFFF", "d3d_texture.c", 1586);
    }
    hal_d3d_format_map[5] = mini;

    /* 16 bit with a separate alpha map */
    mini = 0xffff;
    min_error = 256;
    min_max_error = 256;
    for (i = 0; i < hal_d3d_texformat_num; i++) {
        kind = hal_d3d_texformats[i].flags & TEXFORMAT_KIND;
        if ((kind == TEXFORMAT_RGB16 || kind == TEXFORMAT_RGB32)
            && (hal_d3d_texformats[i].flags & TEXFORMAT_ALPHA)) {
            hal_d3d_MatchTextureFormat(&mini, &min_error, &min_max_error, i, 5, 5, 5, 8);
        }
    }
    if (mini == 0xffff) {
        _assert("mini!=0xFFFF", "d3d_texture.c", 1616);
    }
    hal_d3d_format_map[11] = mini;

    /* 24 bit */
    mini = 0xffff;
    min_error = 256;
    min_max_error = 256;
    for (i = 0; i < hal_d3d_texformat_num; i++) {
        kind = hal_d3d_texformats[i].flags & TEXFORMAT_KIND;
        if (kind == TEXFORMAT_RGB16 || kind == TEXFORMAT_RGB32) {
            hal_d3d_MatchTextureFormat(&mini, &min_error, &min_max_error, i, 8, 8, 8, 0);
        }
    }
    if (mini == 0xffff) {
        _assert("mini!=0xFFFF", "d3d_texture.c", 1643);
    }
    hal_d3d_format_map[4] = mini;

    /* 32 bit */
    mini = 0xffff;
    min_error = 256;
    min_max_error = 256;
    for (i = 0; i < hal_d3d_texformat_num; i++) {
        kind = hal_d3d_texformats[i].flags & TEXFORMAT_KIND;
        if ((kind == TEXFORMAT_RGB16 || kind == TEXFORMAT_RGB32)
            && (hal_d3d_texformats[i].flags & TEXFORMAT_ALPHA)) {
            hal_d3d_MatchTextureFormat(&mini, &min_error, &min_max_error, i, 8, 8, 8, 8);
        }
    }
    if (mini == 0xffff) {
        _assert("mini!=0xFFFF", "d3d_texture.c", 1672);
    }
    hal_d3d_format_map[10] = mini;

    /* 4-bit indexed: an indexed format before a packed one, 4 bit before 8 */
    mini = 0xffff;
    min_error = 256;
    for (i = 0; i < hal_d3d_texformat_num; i++) {
        fmt = &hal_d3d_texformats[i];
        kind = fmt->flags & TEXFORMAT_KIND;
        if (kind == TEXFORMAT_RGB16 || kind == TEXFORMAT_RGB32) {
            error = abs(fmt->r_bits - 8) + abs(fmt->g_bits - 8) + abs(fmt->b_bits - 8) + 32;
            if (error < min_error) {
                mini = i;
                min_error = error;
            }
        } else if (kind == TEXFORMAT_PAL4 || kind == TEXFORMAT_PAL8) {
            error = abs(fmt->r_bits - 8) + abs(fmt->g_bits - 8) + abs(fmt->b_bits - 8);
            if (error <= min_error && (error != min_error || kind == TEXFORMAT_PAL4)) {
                mini = i;
                min_error = error;
            }
        }
    }
    if (mini == 0xffff) {
        _assert("mini!=0xFFFF", "d3d_texture.c", 1728);
    }
    hal_d3d_format_map[8] = mini;

    /* indexed with alpha or a colour key: a packed format with alpha */
    mini = 0xffff;
    min_error = 256;
    for (i = 0; i < hal_d3d_texformat_num; i++) {
        fmt = &hal_d3d_texformats[i];
        kind = fmt->flags & TEXFORMAT_KIND;
        if ((kind == TEXFORMAT_RGB16 || kind == TEXFORMAT_RGB32) && (fmt->flags & TEXFORMAT_ALPHA)) {
            error = abs(fmt->r_bits - 8) + abs(fmt->g_bits - 8) + abs(fmt->b_bits - 8)
                    + abs(fmt->a_bits - 8);
            if (error < min_error) {
                mini = i;
                min_error = error;
            }
        }
    }
    if (mini == 0xffff) {
        _assert("mini!=0xFFFF", "d3d_texture.c", 1760);
    }
    hal_d3d_format_map[3] = hal_d3d_format_map[7] = mini;

    /* 8-bit indexed */
    mini = 0xffff;
    min_error = 256;
    min_max_error = 256;
    for (i = 0; i < hal_d3d_texformat_num; i++) {
        fmt = &hal_d3d_texformats[i];
        kind = fmt->flags & TEXFORMAT_KIND;
        if (kind == TEXFORMAT_RGB16 || kind == TEXFORMAT_RGB32) {
            error = abs(fmt->r_bits - 8) + abs(fmt->g_bits - 8) + abs(fmt->b_bits - 8) + 32;
            if (error < min_error) {
                mini = i;
                min_error = error;
            }
        } else if (kind == TEXFORMAT_PAL8) {
            error = abs(fmt->r_bits - 8) + abs(fmt->g_bits - 8) + abs(fmt->b_bits - 8);
            if (error < min_error) {
                mini = i;
                min_error = error;
            }
        }
    }
    if (mini == 0xffff) {
        _assert("mini!=0xFFFF", "d3d_texture.c", 1805);
    }
    hal_d3d_format_map[2] = mini;

    /* 4-bit intensity */
    mini = 0xffff;
    min_error = 256;
    min_max_error = 256;
    for (i = 0; i < hal_d3d_texformat_num; i++) {
        fmt = &hal_d3d_texformats[i];
        kind = fmt->flags & TEXFORMAT_KIND;
        if (kind == TEXFORMAT_RGB16 || kind == TEXFORMAT_RGB32) {
            /* note: green counts twice and red not at all */
            error = abs(fmt->g_bits - 4) + abs(fmt->g_bits - 4) + abs(fmt->b_bits - 4) + 32;
            if (error < min_error) {
                mini = i;
                min_error = error;
            }
        } else if (kind == TEXFORMAT_LUMINANCE) {
            error = abs(fmt->g_bits - 4);
            if (error < min_error) {
                mini = i;
                min_error = error;
            }
        }
    }
    if (mini == 0xffff) {
        _assert("mini!=0xFFFF", "d3d_texture.c", 1850);
    }
    hal_d3d_format_map[9] = mini;

    /* 4-bit intensity with alpha */
    mini = 0xffff;
    min_error = 256;
    min_max_error = 256;
    for (i = 0; i < hal_d3d_texformat_num; i++) {
        fmt = &hal_d3d_texformats[i];
        if (fmt->flags & TEXFORMAT_ALPHA) {
            kind = fmt->flags & TEXFORMAT_KIND;
            if (kind == TEXFORMAT_RGB16 || kind == TEXFORMAT_RGB32) {
                /* note: green counts twice and red not at all */
                error = abs(fmt->g_bits - 4) + abs(fmt->g_bits - 4) + abs(fmt->b_bits - 4)
                        + abs(fmt->a_bits - 4) + 32;
                if (error < min_error) {
                    mini = i;
                    min_error = error;
                }
            } else if (kind == TEXFORMAT_LUMINANCE) {
                error = abs(fmt->g_bits - 4) + abs(fmt->a_bits - 4);
                if (error < min_error) {
                    mini = i;
                    min_error = error;
                }
            }
        }
    }
    if (mini == 0xffff) {
        _assert("mini!=0xFFFF", "d3d_texture.c", 1898);
    }
    hal_d3d_format_map[1] = mini;

    /* 8-bit intensity */
    mini = 0xffff;
    min_error = 256;
    min_max_error = 256;
    for (i = 0; i < hal_d3d_texformat_num; i++) {
        fmt = &hal_d3d_texformats[i];
        kind = fmt->flags & TEXFORMAT_KIND;
        if (kind == TEXFORMAT_RGB16 || kind == TEXFORMAT_RGB32) {
            hal_d3d_MatchTextureFormat(&mini, &min_error, &min_max_error, i, 8, 8, 8, 0);
        } else if (kind == TEXFORMAT_LUMINANCE) {
            error = abs(fmt->g_bits - 8);
            if (error < min_error) {
                mini = i;
                min_error = error;
                min_max_error = error;
            }
        }
    }
    if (mini == 0xffff) {
        _assert("mini!=0xFFFF", "d3d_texture.c", 1938);
    }
    hal_d3d_format_map[0] = mini;

    /* 8-bit intensity with alpha */
    mini = 0xffff;
    min_error = 256;
    min_max_error = 256;
    for (i = 0; i < hal_d3d_texformat_num; i++) {
        fmt = &hal_d3d_texformats[i];
        if (fmt->flags & TEXFORMAT_ALPHA) {
            kind = fmt->flags & TEXFORMAT_KIND;
            if (kind == TEXFORMAT_RGB16 || kind == TEXFORMAT_RGB32) {
                hal_d3d_MatchTextureFormat(&mini, &min_error, &min_max_error, i, 8, 8, 8, 8);
            } else if (kind == TEXFORMAT_LUMINANCE) {
                error = abs(fmt->g_bits - 8) + abs(fmt->a_bits - 8);
                if (error < min_error) {
                    mini = i;
                    min_error = error;
                    min_max_error = error;
                }
            }
        }
    }
    if (mini == 0xffff) {
        _assert("mini!=0xFFFF", "d3d_texture.c", 1981);
    }
    hal_d3d_format_map[6] = mini;
}

/* Looks up the display card in hal_d3d_card_modes and sets hal_d3d_texcoord_mode, the scheme
   hal_d3d_ChooseTextureFormat uses for texture-coordinate scales and biases (0 for a card that is
   not listed). */
void __cdecl hal_d3d_InitTexCoordMode(void)
{
    int i;

    hal_d3d_texcoord_mode = 0;
    for (i = 0; hal_d3d_card_modes[i].vendor_id != 0; i++) {
        if (hal_d3d_card_modes[i].vendor_id == hal_d3d_device_identifier.dwVendorId
            && hal_d3d_card_modes[i].device_id == hal_d3d_device_identifier.dwDeviceId) {
            hal_d3d_texcoord_mode = hal_d3d_card_modes[i].texcoord_mode;
            break;
        }
    }
}

/* IDirect3DDevice3::EnumTextureFormats callback: records each texture format the device offers
   (palettized 4 and 8 bit, 16- and 32-bit RGB with their channel masks, luminance) in
   hal_d3d_texformats until 16 are known. */
HRESULT __stdcall hal_d3d_EnumTextureFormatsCallback(LPDDPIXELFORMAT ddpf, LPVOID context)
{
    hal_d3d_texformat *fmt;

    if (hal_d3d_texformat_num == 16) {
        return D3DENUMRET_CANCEL;
    }

    if (ddpf->dwFlags & DDPF_LUMINANCE) {
        fmt = &hal_d3d_texformats[hal_d3d_texformat_num];
        hal_d3d_texformat_num++;
        fmt->flags = TEXFORMAT_LUMINANCE;
        hal_d3d_GetMaskShift(&fmt->g_shift, &fmt->g_bits, ddpf->field_0x10.dwLuminanceBitMask);
        hal_d3d_GetMaskShift(&fmt->a_shift, &fmt->a_bits, ddpf->field_0x1c.dwLuminanceAlphaBitMask);
        if (fmt->a_bits != 0) {
            fmt->flags |= TEXFORMAT_ALPHA;
        }
        fmt->ddpf = *ddpf;
        return D3DENUMRET_OK;
    }

    /* one card's 4-bit palettized format is passed over */
    if (!(hal_d3d_device_identifier.dwVendorId == 0x1163
          && hal_d3d_device_identifier.dwDeviceId == 0x2000)
        && (ddpf->dwFlags & DDPF_PALETTEINDEXED4)) {
        fmt = &hal_d3d_texformats[hal_d3d_texformat_num];
        fmt->flags = TEXFORMAT_PAL4;
        fmt->ddpf = *ddpf;
        hal_d3d_texformat_num++;
        return D3DENUMRET_OK;
    }

    if (ddpf->dwFlags & DDPF_PALETTEINDEXED8) {
        fmt = &hal_d3d_texformats[hal_d3d_texformat_num];
        fmt->flags = TEXFORMAT_PAL8;
        fmt->ddpf = *ddpf;
        hal_d3d_texformat_num++;
        return D3DENUMRET_OK;
    }

    if (ddpf->dwFlags & DDPF_RGB) {
        if (ddpf->field_0xc.dwRGBBitCount == 32) {
            fmt = &hal_d3d_texformats[hal_d3d_texformat_num];
            fmt->flags = TEXFORMAT_RGB32;
        } else if (ddpf->field_0xc.dwRGBBitCount == 16) {
            fmt = &hal_d3d_texformats[hal_d3d_texformat_num];
            fmt->flags = TEXFORMAT_RGB16;
        } else {
            return D3DENUMRET_OK;
        }
        hal_d3d_texformat_num++;
        hal_d3d_GetMaskShift(&fmt->r_shift, &fmt->r_bits, ddpf->field_0x10.dwRBitMask);
        hal_d3d_GetMaskShift(&fmt->g_shift, &fmt->g_bits, ddpf->field_0x14.dwGBitMask);
        hal_d3d_GetMaskShift(&fmt->b_shift, &fmt->b_bits, ddpf->field_0x18.dwBBitMask);
        hal_d3d_GetMaskShift(&fmt->a_shift, &fmt->a_bits, ddpf->field_0x1c.dwRGBAlphaBitMask);
        if (fmt->a_bits != 0) {
            fmt->flags |= TEXFORMAT_ALPHA;
        }
        fmt->ddpf = *ddpf;
    }
    return D3DENUMRET_OK;
}

/* Scores device texture format index against wanted channel depths (sum and largest of the
   per-channel bit differences, alpha only when wanted) and makes it the best match so far (*mini,
   *min_error, *min_max_error) when its sum is lower, or equal with a largest difference no
   higher. */
void __fastcall hal_d3d_MatchTextureFormat(int *mini, int *min_error, int *min_max_error, int index,
                                           uchar r_bits, uchar g_bits, uchar b_bits, uchar a_bits)
{
    int r_error;
    int g_error;
    int b_error;
    int a_error;
    int error;
    int max_error;

    r_error = abs(hal_d3d_texformats[index].r_bits - r_bits);
    g_error = abs(hal_d3d_texformats[index].g_bits - g_bits);
    b_error = abs(hal_d3d_texformats[index].b_bits - b_bits);
    if (a_bits != 0) {
        a_error = abs(hal_d3d_texformats[index].a_bits - a_bits);
    } else {
        a_error = 0;
    }
    if (r_error > g_error && r_error > b_error) {
        max_error = r_error;
    } else if (r_error <= g_error && g_error > b_error) {
        max_error = g_error;
    } else {
        max_error = b_error;
    }
    if (max_error <= a_error) {
        max_error = a_error;
    }
    error = r_error + g_error + b_error + a_error;
    if (error <= *min_error && (error != *min_error || max_error <= *min_max_error)) {
        *mini = index;
        *min_error = error;
        *min_max_error = max_error;
    }
}

/* Deletes all textures and palettes. */
void __cdecl hal_d3d_ExitTextures(void)
{
    int id;

    for (id = 0; id < 2048; id++) {
        hal_d3d_DeleteTexture((ushort)id);
    }
    for (id = 0; id < 2048; id++) {
        hal_d3d_DeletePalette((ushort)id);
    }
}
