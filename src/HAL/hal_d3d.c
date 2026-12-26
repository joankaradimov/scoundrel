#include "rs3d_platform.h"
#include "rs3d_decls.h"

/* hal_d3d: the HAL's Direct3D back end, which hal.c drives where hal_driver is 1; a second back end does the
   same work for Glide. It keeps the surfaces, the device and the viewport of the display mode that is set,
   and carries out the display list hal.c builds for each frame, with the textures d3d_texture.c makes.
   Vertices are transformed, lit (by hal_light) and clipped in software: Direct3D gets finished screen
   vertices (D3DTLVERTEX), a triangle, a quad or a clipped fan at a time. A vertex keeps a bit for each of
   the six clip planes it lies outside of; a face with such a vertex goes through the clipper, and one wholly
   outside one plane is dropped. It also lists the display devices and their modes for boot.c at the
   program's start. */

/* DirectDraw and Direct3D error codes (ddraw.h, d3d.h); the names are the program's own strings */
#ifndef DDERR_UNSUPPORTED
#define DDERR_UNSUPPORTED ((HRESULT)0x80004001)
#endif
#ifndef DDERR_GENERIC
#define DDERR_GENERIC ((HRESULT)0x80004005)
#endif
#ifndef DDERR_NOTINITIALIZED
#define DDERR_NOTINITIALIZED ((HRESULT)0x800401f0)
#endif
#ifndef DDERR_OUTOFMEMORY
#define DDERR_OUTOFMEMORY ((HRESULT)0x8007000e)
#endif
#ifndef DDERR_INVALIDPARAMS
#define DDERR_INVALIDPARAMS ((HRESULT)0x80070057)
#endif
#ifndef DDERR_ALREADYINITIALIZED
#define DDERR_ALREADYINITIALIZED ((HRESULT)0x88760005)
#endif
#ifndef DDERR_CANNOTATTACHSURFACE
#define DDERR_CANNOTATTACHSURFACE ((HRESULT)0x8876000a)
#endif
#ifndef DDERR_CANNOTDETACHSURFACE
#define DDERR_CANNOTDETACHSURFACE ((HRESULT)0x88760014)
#endif
#ifndef DDERR_CURRENTLYNOTAVAIL
#define DDERR_CURRENTLYNOTAVAIL ((HRESULT)0x88760028)
#endif
#ifndef DDERR_EXCEPTION
#define DDERR_EXCEPTION ((HRESULT)0x88760037)
#endif
#ifndef DDERR_HEIGHTALIGN
#define DDERR_HEIGHTALIGN ((HRESULT)0x8876005a)
#endif
#ifndef DDERR_INCOMPATIBLEPRIMARY
#define DDERR_INCOMPATIBLEPRIMARY ((HRESULT)0x8876005f)
#endif
#ifndef DDERR_INVALIDCAPS
#define DDERR_INVALIDCAPS ((HRESULT)0x88760064)
#endif
#ifndef DDERR_INVALIDCLIPLIST
#define DDERR_INVALIDCLIPLIST ((HRESULT)0x8876006e)
#endif
#ifndef DDERR_INVALIDMODE
#define DDERR_INVALIDMODE ((HRESULT)0x88760078)
#endif
#ifndef DDERR_INVALIDOBJECT
#define DDERR_INVALIDOBJECT ((HRESULT)0x88760082)
#endif
#ifndef DDERR_INVALIDPIXELFORMAT
#define DDERR_INVALIDPIXELFORMAT ((HRESULT)0x88760091)
#endif
#ifndef DDERR_INVALIDRECT
#define DDERR_INVALIDRECT ((HRESULT)0x88760096)
#endif
#ifndef DDERR_LOCKEDSURFACES
#define DDERR_LOCKEDSURFACES ((HRESULT)0x887600a0)
#endif
#ifndef DDERR_NO3D
#define DDERR_NO3D ((HRESULT)0x887600aa)
#endif
#ifndef DDERR_NOALPHAHW
#define DDERR_NOALPHAHW ((HRESULT)0x887600b4)
#endif
#ifndef DDERR_NOCLIPLIST
#define DDERR_NOCLIPLIST ((HRESULT)0x887600cd)
#endif
#ifndef DDERR_NOCOLORCONVHW
#define DDERR_NOCOLORCONVHW ((HRESULT)0x887600d2)
#endif
#ifndef DDERR_NOCOOPERATIVELEVELSET
#define DDERR_NOCOOPERATIVELEVELSET ((HRESULT)0x887600d4)
#endif
#ifndef DDERR_NOCOLORKEY
#define DDERR_NOCOLORKEY ((HRESULT)0x887600d7)
#endif
#ifndef DDERR_NOCOLORKEYHW
#define DDERR_NOCOLORKEYHW ((HRESULT)0x887600dc)
#endif
#ifndef DDERR_NODIRECTDRAWSUPPORT
#define DDERR_NODIRECTDRAWSUPPORT ((HRESULT)0x887600de)
#endif
#ifndef DDERR_NOEXCLUSIVEMODE
#define DDERR_NOEXCLUSIVEMODE ((HRESULT)0x887600e1)
#endif
#ifndef DDERR_NOFLIPHW
#define DDERR_NOFLIPHW ((HRESULT)0x887600e6)
#endif
#ifndef DDERR_NOGDI
#define DDERR_NOGDI ((HRESULT)0x887600f0)
#endif
#ifndef DDERR_NOMIRRORHW
#define DDERR_NOMIRRORHW ((HRESULT)0x887600fa)
#endif
#ifndef DDERR_NOTFOUND
#define DDERR_NOTFOUND ((HRESULT)0x887600ff)
#endif
#ifndef DDERR_NOOVERLAYHW
#define DDERR_NOOVERLAYHW ((HRESULT)0x88760104)
#endif
#ifndef DDERR_OVERLAPPINGRECTS
#define DDERR_OVERLAPPINGRECTS ((HRESULT)0x8876010e)
#endif
#ifndef DDERR_NORASTEROPHW
#define DDERR_NORASTEROPHW ((HRESULT)0x88760118)
#endif
#ifndef DDERR_NOROTATIONHW
#define DDERR_NOROTATIONHW ((HRESULT)0x88760122)
#endif
#ifndef DDERR_NOSTRETCHHW
#define DDERR_NOSTRETCHHW ((HRESULT)0x88760136)
#endif
#ifndef DDERR_NOT4BITCOLOR
#define DDERR_NOT4BITCOLOR ((HRESULT)0x8876013c)
#endif
#ifndef DDERR_NOT4BITCOLORINDEX
#define DDERR_NOT4BITCOLORINDEX ((HRESULT)0x8876013d)
#endif
#ifndef DDERR_NOT8BITCOLOR
#define DDERR_NOT8BITCOLOR ((HRESULT)0x88760140)
#endif
#ifndef DDERR_NOTEXTUREHW
#define DDERR_NOTEXTUREHW ((HRESULT)0x8876014a)
#endif
#ifndef DDERR_NOVSYNCHW
#define DDERR_NOVSYNCHW ((HRESULT)0x8876014f)
#endif
#ifndef DDERR_NOZBUFFERHW
#define DDERR_NOZBUFFERHW ((HRESULT)0x88760154)
#endif
#ifndef DDERR_NOZOVERLAYHW
#define DDERR_NOZOVERLAYHW ((HRESULT)0x8876015e)
#endif
#ifndef DDERR_OUTOFCAPS
#define DDERR_OUTOFCAPS ((HRESULT)0x88760168)
#endif
#ifndef DDERR_OUTOFVIDEOMEMORY
#define DDERR_OUTOFVIDEOMEMORY ((HRESULT)0x8876017c)
#endif
#ifndef DDERR_OVERLAYCANTCLIP
#define DDERR_OVERLAYCANTCLIP ((HRESULT)0x8876017e)
#endif
#ifndef DDERR_OVERLAYCOLORKEYONLYONEACTIVE
#define DDERR_OVERLAYCOLORKEYONLYONEACTIVE ((HRESULT)0x88760180)
#endif
#ifndef DDERR_PALETTEBUSY
#define DDERR_PALETTEBUSY ((HRESULT)0x88760183)
#endif
#ifndef DDERR_COLORKEYNOTSET
#define DDERR_COLORKEYNOTSET ((HRESULT)0x88760190)
#endif
#ifndef DDERR_SURFACEALREADYATTACHED
#define DDERR_SURFACEALREADYATTACHED ((HRESULT)0x8876019a)
#endif
#ifndef DDERR_SURFACEALREADYDEPENDENT
#define DDERR_SURFACEALREADYDEPENDENT ((HRESULT)0x887601a4)
#endif
#ifndef DDERR_SURFACEBUSY
#define DDERR_SURFACEBUSY ((HRESULT)0x887601ae)
#endif
#ifndef DDERR_CANTLOCKSURFACE
#define DDERR_CANTLOCKSURFACE ((HRESULT)0x887601b3)
#endif
#ifndef DDERR_SURFACEISOBSCURED
#define DDERR_SURFACEISOBSCURED ((HRESULT)0x887601b8)
#endif
#ifndef DDERR_SURFACELOST
#define DDERR_SURFACELOST ((HRESULT)0x887601c2)
#endif
#ifndef DDERR_SURFACENOTATTACHED
#define DDERR_SURFACENOTATTACHED ((HRESULT)0x887601cc)
#endif
#ifndef DDERR_TOOBIGHEIGHT
#define DDERR_TOOBIGHEIGHT ((HRESULT)0x887601d6)
#endif
#ifndef DDERR_TOOBIGSIZE
#define DDERR_TOOBIGSIZE ((HRESULT)0x887601e0)
#endif
#ifndef DDERR_TOOBIGWIDTH
#define DDERR_TOOBIGWIDTH ((HRESULT)0x887601ea)
#endif
#ifndef DDERR_UNSUPPORTEDFORMAT
#define DDERR_UNSUPPORTEDFORMAT ((HRESULT)0x887601fe)
#endif
#ifndef DDERR_UNSUPPORTEDMASK
#define DDERR_UNSUPPORTEDMASK ((HRESULT)0x88760208)
#endif
#ifndef DDERR_INVALIDSTREAM
#define DDERR_INVALIDSTREAM ((HRESULT)0x88760209)
#endif
#ifndef DDERR_VERTICALBLANKINPROGRESS
#define DDERR_VERTICALBLANKINPROGRESS ((HRESULT)0x88760219)
#endif
#ifndef DDERR_WASSTILLDRAWING
#define DDERR_WASSTILLDRAWING ((HRESULT)0x8876021c)
#endif
#ifndef DDERR_XALIGN
#define DDERR_XALIGN ((HRESULT)0x88760230)
#endif
#ifndef DDERR_INVALIDDIRECTDRAWGUID
#define DDERR_INVALIDDIRECTDRAWGUID ((HRESULT)0x88760231)
#endif
#ifndef DDERR_DIRECTDRAWALREADYCREATED
#define DDERR_DIRECTDRAWALREADYCREATED ((HRESULT)0x88760232)
#endif
#ifndef DDERR_NODIRECTDRAWHW
#define DDERR_NODIRECTDRAWHW ((HRESULT)0x88760233)
#endif
#ifndef DDERR_PRIMARYSURFACEALREADYEXISTS
#define DDERR_PRIMARYSURFACEALREADYEXISTS ((HRESULT)0x88760234)
#endif
#ifndef DDERR_NOEMULATION
#define DDERR_NOEMULATION ((HRESULT)0x88760235)
#endif
#ifndef DDERR_REGIONTOOSMALL
#define DDERR_REGIONTOOSMALL ((HRESULT)0x88760236)
#endif
#ifndef DDERR_CLIPPERISUSINGHWND
#define DDERR_CLIPPERISUSINGHWND ((HRESULT)0x88760237)
#endif
#ifndef DDERR_NOCLIPPERATTACHED
#define DDERR_NOCLIPPERATTACHED ((HRESULT)0x88760238)
#endif
#ifndef DDERR_NOHWND
#define DDERR_NOHWND ((HRESULT)0x88760239)
#endif
#ifndef DDERR_HWNDSUBCLASSED
#define DDERR_HWNDSUBCLASSED ((HRESULT)0x8876023a)
#endif
#ifndef DDERR_HWNDALREADYSET
#define DDERR_HWNDALREADYSET ((HRESULT)0x8876023b)
#endif
#ifndef DDERR_NOPALETTEATTACHED
#define DDERR_NOPALETTEATTACHED ((HRESULT)0x8876023c)
#endif
#ifndef DDERR_NOPALETTEHW
#define DDERR_NOPALETTEHW ((HRESULT)0x8876023d)
#endif
#ifndef DDERR_BLTFASTCANTCLIP
#define DDERR_BLTFASTCANTCLIP ((HRESULT)0x8876023e)
#endif
#ifndef DDERR_NOBLTHW
#define DDERR_NOBLTHW ((HRESULT)0x8876023f)
#endif
#ifndef DDERR_NODDROPSHW
#define DDERR_NODDROPSHW ((HRESULT)0x88760240)
#endif
#ifndef DDERR_OVERLAYNOTVISIBLE
#define DDERR_OVERLAYNOTVISIBLE ((HRESULT)0x88760241)
#endif
#ifndef DDERR_NOOVERLAYDEST
#define DDERR_NOOVERLAYDEST ((HRESULT)0x88760242)
#endif
#ifndef DDERR_INVALIDPOSITION
#define DDERR_INVALIDPOSITION ((HRESULT)0x88760243)
#endif
#ifndef DDERR_NOTAOVERLAYSURFACE
#define DDERR_NOTAOVERLAYSURFACE ((HRESULT)0x88760244)
#endif
#ifndef DDERR_EXCLUSIVEMODEALREADYSET
#define DDERR_EXCLUSIVEMODEALREADYSET ((HRESULT)0x88760245)
#endif
#ifndef DDERR_NOTFLIPPABLE
#define DDERR_NOTFLIPPABLE ((HRESULT)0x88760246)
#endif
#ifndef DDERR_CANTDUPLICATE
#define DDERR_CANTDUPLICATE ((HRESULT)0x88760247)
#endif
#ifndef DDERR_NOTLOCKED
#define DDERR_NOTLOCKED ((HRESULT)0x88760248)
#endif
#ifndef DDERR_CANTCREATEDC
#define DDERR_CANTCREATEDC ((HRESULT)0x88760249)
#endif
#ifndef DDERR_NODC
#define DDERR_NODC ((HRESULT)0x8876024a)
#endif
#ifndef DDERR_WRONGMODE
#define DDERR_WRONGMODE ((HRESULT)0x8876024b)
#endif
#ifndef DDERR_IMPLICITLYCREATED
#define DDERR_IMPLICITLYCREATED ((HRESULT)0x8876024c)
#endif
#ifndef DDERR_NOTPALETTIZED
#define DDERR_NOTPALETTIZED ((HRESULT)0x8876024d)
#endif
#ifndef DDERR_UNSUPPORTEDMODE
#define DDERR_UNSUPPORTEDMODE ((HRESULT)0x8876024e)
#endif
#ifndef DDERR_NOMIPMAPHW
#define DDERR_NOMIPMAPHW ((HRESULT)0x8876024f)
#endif
#ifndef DDERR_INVALIDSURFACETYPE
#define DDERR_INVALIDSURFACETYPE ((HRESULT)0x88760250)
#endif
#ifndef DDERR_NOOPTIMIZEHW
#define DDERR_NOOPTIMIZEHW ((HRESULT)0x88760258)
#endif
#ifndef DDERR_NOTLOADED
#define DDERR_NOTLOADED ((HRESULT)0x88760259)
#endif
#ifndef DDERR_NOFOCUSWINDOW
#define DDERR_NOFOCUSWINDOW ((HRESULT)0x8876025a)
#endif
#ifndef DDERR_DCALREADYCREATED
#define DDERR_DCALREADYCREATED ((HRESULT)0x8876026c)
#endif
#ifndef DDERR_NONONLOCALVIDMEM
#define DDERR_NONONLOCALVIDMEM ((HRESULT)0x88760276)
#endif
#ifndef DDERR_CANTPAGELOCK
#define DDERR_CANTPAGELOCK ((HRESULT)0x88760280)
#endif
#ifndef DDERR_CANTPAGEUNLOCK
#define DDERR_CANTPAGEUNLOCK ((HRESULT)0x88760294)
#endif
#ifndef DDERR_NOTPAGELOCKED
#define DDERR_NOTPAGELOCKED ((HRESULT)0x887602a8)
#endif
#ifndef DDERR_MOREDATA
#define DDERR_MOREDATA ((HRESULT)0x887602b2)
#endif
#ifndef DDERR_EXPIRED
#define DDERR_EXPIRED ((HRESULT)0x887602b3)
#endif
#ifndef DDERR_VIDEONOTACTIVE
#define DDERR_VIDEONOTACTIVE ((HRESULT)0x887602b7)
#endif
#ifndef DDERR_DEVICEDOESNTOWNSURFACE
#define DDERR_DEVICEDOESNTOWNSURFACE ((HRESULT)0x887602bb)
#endif
#ifndef D3DERR_BADMAJORVERSION
#define D3DERR_BADMAJORVERSION ((HRESULT)0x887602bc)
#endif
#ifndef D3DERR_BADMINORVERSION
#define D3DERR_BADMINORVERSION ((HRESULT)0x887602bd)
#endif
#ifndef D3DERR_INVALID_DEVICE
#define D3DERR_INVALID_DEVICE ((HRESULT)0x887602c1)
#endif
#ifndef D3DERR_INITFAILED
#define D3DERR_INITFAILED ((HRESULT)0x887602c2)
#endif
#ifndef D3DERR_DEVICEAGGREGATED
#define D3DERR_DEVICEAGGREGATED ((HRESULT)0x887602c3)
#endif
#ifndef D3DERR_EXECUTE_CREATE_FAILED
#define D3DERR_EXECUTE_CREATE_FAILED ((HRESULT)0x887602c6)
#endif
#ifndef D3DERR_EXECUTE_DESTROY_FAILED
#define D3DERR_EXECUTE_DESTROY_FAILED ((HRESULT)0x887602c7)
#endif
#ifndef D3DERR_EXECUTE_LOCK_FAILED
#define D3DERR_EXECUTE_LOCK_FAILED ((HRESULT)0x887602c8)
#endif
#ifndef D3DERR_EXECUTE_UNLOCK_FAILED
#define D3DERR_EXECUTE_UNLOCK_FAILED ((HRESULT)0x887602c9)
#endif
#ifndef D3DERR_EXECUTE_LOCKED
#define D3DERR_EXECUTE_LOCKED ((HRESULT)0x887602ca)
#endif
#ifndef D3DERR_EXECUTE_NOT_LOCKED
#define D3DERR_EXECUTE_NOT_LOCKED ((HRESULT)0x887602cb)
#endif
#ifndef D3DERR_EXECUTE_FAILED
#define D3DERR_EXECUTE_FAILED ((HRESULT)0x887602cc)
#endif
#ifndef D3DERR_EXECUTE_CLIPPED_FAILED
#define D3DERR_EXECUTE_CLIPPED_FAILED ((HRESULT)0x887602cd)
#endif
#ifndef D3DERR_TEXTURE_NO_SUPPORT
#define D3DERR_TEXTURE_NO_SUPPORT ((HRESULT)0x887602d0)
#endif
#ifndef D3DERR_TEXTURE_CREATE_FAILED
#define D3DERR_TEXTURE_CREATE_FAILED ((HRESULT)0x887602d1)
#endif
#ifndef D3DERR_TEXTURE_DESTROY_FAILED
#define D3DERR_TEXTURE_DESTROY_FAILED ((HRESULT)0x887602d2)
#endif
#ifndef D3DERR_TEXTURE_LOCK_FAILED
#define D3DERR_TEXTURE_LOCK_FAILED ((HRESULT)0x887602d3)
#endif
#ifndef D3DERR_TEXTURE_UNLOCK_FAILED
#define D3DERR_TEXTURE_UNLOCK_FAILED ((HRESULT)0x887602d4)
#endif
#ifndef D3DERR_TEXTURE_LOAD_FAILED
#define D3DERR_TEXTURE_LOAD_FAILED ((HRESULT)0x887602d5)
#endif
#ifndef D3DERR_TEXTURE_SWAP_FAILED
#define D3DERR_TEXTURE_SWAP_FAILED ((HRESULT)0x887602d6)
#endif
#ifndef D3DERR_TEXTURE_LOCKED
#define D3DERR_TEXTURE_LOCKED ((HRESULT)0x887602d7)
#endif
#ifndef D3DERR_TEXTURE_NOT_LOCKED
#define D3DERR_TEXTURE_NOT_LOCKED ((HRESULT)0x887602d8)
#endif
#ifndef D3DERR_TEXTURE_GETSURF_FAILED
#define D3DERR_TEXTURE_GETSURF_FAILED ((HRESULT)0x887602d9)
#endif
#ifndef D3DERR_MATRIX_CREATE_FAILED
#define D3DERR_MATRIX_CREATE_FAILED ((HRESULT)0x887602da)
#endif
#ifndef D3DERR_MATRIX_DESTROY_FAILED
#define D3DERR_MATRIX_DESTROY_FAILED ((HRESULT)0x887602db)
#endif
#ifndef D3DERR_MATRIX_SETDATA_FAILED
#define D3DERR_MATRIX_SETDATA_FAILED ((HRESULT)0x887602dc)
#endif
#ifndef D3DERR_MATRIX_GETDATA_FAILED
#define D3DERR_MATRIX_GETDATA_FAILED ((HRESULT)0x887602dd)
#endif
#ifndef D3DERR_SETVIEWPORTDATA_FAILED
#define D3DERR_SETVIEWPORTDATA_FAILED ((HRESULT)0x887602de)
#endif
#ifndef D3DERR_INVALIDCURRENTVIEWPORT
#define D3DERR_INVALIDCURRENTVIEWPORT ((HRESULT)0x887602df)
#endif
#ifndef D3DERR_INVALIDPRIMITIVETYPE
#define D3DERR_INVALIDPRIMITIVETYPE ((HRESULT)0x887602e0)
#endif
#ifndef D3DERR_INVALIDVERTEXTYPE
#define D3DERR_INVALIDVERTEXTYPE ((HRESULT)0x887602e1)
#endif
#ifndef D3DERR_TEXTURE_BADSIZE
#define D3DERR_TEXTURE_BADSIZE ((HRESULT)0x887602e2)
#endif
#ifndef D3DERR_INVALIDRAMPTEXTURE
#define D3DERR_INVALIDRAMPTEXTURE ((HRESULT)0x887602e3)
#endif
#ifndef D3DERR_MATERIAL_CREATE_FAILED
#define D3DERR_MATERIAL_CREATE_FAILED ((HRESULT)0x887602e4)
#endif
#ifndef D3DERR_MATERIAL_DESTROY_FAILED
#define D3DERR_MATERIAL_DESTROY_FAILED ((HRESULT)0x887602e5)
#endif
#ifndef D3DERR_MATERIAL_SETDATA_FAILED
#define D3DERR_MATERIAL_SETDATA_FAILED ((HRESULT)0x887602e6)
#endif
#ifndef D3DERR_MATERIAL_GETDATA_FAILED
#define D3DERR_MATERIAL_GETDATA_FAILED ((HRESULT)0x887602e7)
#endif
#ifndef D3DERR_INVALIDPALETTE
#define D3DERR_INVALIDPALETTE ((HRESULT)0x887602e8)
#endif
#ifndef D3DERR_ZBUFF_NEEDS_SYSTEMMEMORY
#define D3DERR_ZBUFF_NEEDS_SYSTEMMEMORY ((HRESULT)0x887602e9)
#endif
#ifndef D3DERR_ZBUFF_NEEDS_VIDEOMEMORY
#define D3DERR_ZBUFF_NEEDS_VIDEOMEMORY ((HRESULT)0x887602ea)
#endif
#ifndef D3DERR_SURFACENOTINVIDMEM
#define D3DERR_SURFACENOTINVIDMEM ((HRESULT)0x887602eb)
#endif
#ifndef D3DERR_LIGHT_SET_FAILED
#define D3DERR_LIGHT_SET_FAILED ((HRESULT)0x887602ee)
#endif
#ifndef D3DERR_LIGHTHASVIEWPORT
#define D3DERR_LIGHTHASVIEWPORT ((HRESULT)0x887602ef)
#endif
#ifndef D3DERR_LIGHTNOTINTHISVIEWPORT
#define D3DERR_LIGHTNOTINTHISVIEWPORT ((HRESULT)0x887602f0)
#endif
#ifndef D3DERR_SCENE_IN_SCENE
#define D3DERR_SCENE_IN_SCENE ((HRESULT)0x887602f8)
#endif
#ifndef D3DERR_SCENE_NOT_IN_SCENE
#define D3DERR_SCENE_NOT_IN_SCENE ((HRESULT)0x887602f9)
#endif
#ifndef D3DERR_SCENE_BEGIN_FAILED
#define D3DERR_SCENE_BEGIN_FAILED ((HRESULT)0x887602fa)
#endif
#ifndef D3DERR_SCENE_END_FAILED
#define D3DERR_SCENE_END_FAILED ((HRESULT)0x887602fb)
#endif
#ifndef D3DERR_INBEGIN
#define D3DERR_INBEGIN ((HRESULT)0x88760302)
#endif
#ifndef D3DERR_NOTINBEGIN
#define D3DERR_NOTINBEGIN ((HRESULT)0x88760303)
#endif
#ifndef D3DERR_NOVIEWPORTS
#define D3DERR_NOVIEWPORTS ((HRESULT)0x88760304)
#endif
#ifndef D3DERR_VIEWPORTDATANOTSET
#define D3DERR_VIEWPORTDATANOTSET ((HRESULT)0x88760305)
#endif
#ifndef D3DERR_VIEWPORTHASNODEVICE
#define D3DERR_VIEWPORTHASNODEVICE ((HRESULT)0x88760306)
#endif
#ifndef D3DERR_NOCURRENTVIEWPORT
#define D3DERR_NOCURRENTVIEWPORT ((HRESULT)0x88760307)
#endif
#ifndef D3DERR_INVALIDVERTEXFORMAT
#define D3DERR_INVALIDVERTEXFORMAT ((HRESULT)0x88760800)
#endif
#ifndef D3DERR_COLORKEYATTACHED
#define D3DERR_COLORKEYATTACHED ((HRESULT)0x88760802)
#endif
#ifndef D3DERR_VERTEXBUFFEROPTIMIZED
#define D3DERR_VERTEXBUFFEROPTIMIZED ((HRESULT)0x8876080c)
#endif
#ifndef D3DERR_VBUF_CREATE_FAILED
#define D3DERR_VBUF_CREATE_FAILED ((HRESULT)0x8876080d)
#endif
#ifndef D3DERR_VERTEXBUFFERLOCKED
#define D3DERR_VERTEXBUFFERLOCKED ((HRESULT)0x8876080e)
#endif
#ifndef D3DERR_ZBUFFER_NOTPRESENT
#define D3DERR_ZBUFFER_NOTPRESENT ((HRESULT)0x88760816)
#endif
#ifndef D3DERR_STENCILBUFFER_NOTPRESENT
#define D3DERR_STENCILBUFFER_NOTPRESENT ((HRESULT)0x88760817)
#endif
#ifndef D3DERR_WRONGTEXTUREFORMAT
#define D3DERR_WRONGTEXTUREFORMAT ((HRESULT)0x88760818)
#endif
#ifndef D3DERR_UNSUPPORTEDCOLOROPERATION
#define D3DERR_UNSUPPORTEDCOLOROPERATION ((HRESULT)0x88760819)
#endif
#ifndef D3DERR_UNSUPPORTEDCOLORARG
#define D3DERR_UNSUPPORTEDCOLORARG ((HRESULT)0x8876081a)
#endif
#ifndef D3DERR_UNSUPPORTEDALPHAOPERATION
#define D3DERR_UNSUPPORTEDALPHAOPERATION ((HRESULT)0x8876081b)
#endif
#ifndef D3DERR_UNSUPPORTEDALPHAARG
#define D3DERR_UNSUPPORTEDALPHAARG ((HRESULT)0x8876081c)
#endif
#ifndef D3DERR_TOOMANYOPERATIONS
#define D3DERR_TOOMANYOPERATIONS ((HRESULT)0x8876081d)
#endif
#ifndef D3DERR_CONFLICTINGTEXTUREFILTER
#define D3DERR_CONFLICTINGTEXTUREFILTER ((HRESULT)0x8876081e)
#endif
#ifndef D3DERR_UNSUPPORTEDFACTORVALUE
#define D3DERR_UNSUPPORTEDFACTORVALUE ((HRESULT)0x8876081f)
#endif
#ifndef D3DERR_CONFLICTINGRENDERSTATE
#define D3DERR_CONFLICTINGRENDERSTATE ((HRESULT)0x88760821)
#endif
#ifndef D3DERR_UNSUPPORTEDTEXTUREFILTER
#define D3DERR_UNSUPPORTEDTEXTUREFILTER ((HRESULT)0x88760822)
#endif
#ifndef D3DERR_TOOMANYPRIMITIVES
#define D3DERR_TOOMANYPRIMITIVES ((HRESULT)0x88760823)
#endif
#ifndef D3DERR_INVALIDMATRIX
#define D3DERR_INVALIDMATRIX ((HRESULT)0x88760824)
#endif
#ifndef D3DERR_TOOMANYVERTICES
#define D3DERR_TOOMANYVERTICES ((HRESULT)0x88760825)
#endif
#ifndef D3DERR_CONFLICTINGTEXTUREPALETTE
#define D3DERR_CONFLICTINGTEXTUREPALETTE ((HRESULT)0x88760826)
#endif

/* winerror.h */
#ifndef S_FALSE
#define S_FALSE ((HRESULT)1)
#endif

/* DirectDraw and Direct3D constants (ddraw.h, d3dtypes.h, d3dcaps.h) */
#ifndef DDFLIP_WAIT
#define DDFLIP_WAIT 0x1
#endif
#ifndef DDFLIP_NOVSYNC
#define DDFLIP_NOVSYNC 0x8
#endif
#ifndef D3DFVF_TLVERTEX
#define D3DFVF_TLVERTEX 0x1c4
#endif
#ifndef D3DDP_DONOTCLIP
#define D3DDP_DONOTCLIP 0x4
#endif
#ifndef D3DDP_DONOTUPDATEEXTENTS
#define D3DDP_DONOTUPDATEEXTENTS 0x8
#endif
#ifndef D3DDP_DONOTLIGHT
#define D3DDP_DONOTLIGHT 0x10
#endif
#ifndef D3DTFG_POINT
#define D3DTFG_POINT 1
#endif
#ifndef D3DTFG_LINEAR
#define D3DTFG_LINEAR 2
#endif
#ifndef D3DTFP_NONE
#define D3DTFP_NONE 1
#endif
#ifndef D3DTFP_POINT
#define D3DTFP_POINT 2
#endif
#ifndef D3DTADDRESS_WRAP
#define D3DTADDRESS_WRAP 1
#endif
#ifndef D3DTADDRESS_CLAMP
#define D3DTADDRESS_CLAMP 3
#endif
#ifndef D3DTA_DIFFUSE
#define D3DTA_DIFFUSE 0
#endif
#ifndef D3DTA_TEXTURE
#define D3DTA_TEXTURE 2
#endif
#ifndef D3DTOP_SELECTARG1
#define D3DTOP_SELECTARG1 2
#endif
#ifndef D3DTOP_MODULATE
#define D3DTOP_MODULATE 4
#endif
#ifndef D3DBLEND_ONE
#define D3DBLEND_ONE 2
#endif
#ifndef D3DCULL_NONE
#define D3DCULL_NONE 1
#endif
#ifndef D3DCULL_CW
#define D3DCULL_CW 2
#endif
#ifndef D3DCMP_GREATER
#define D3DCMP_GREATER 5
#endif
#ifndef D3DCMP_ALWAYS
#define D3DCMP_ALWAYS 8
#endif
#ifndef D3DSHADE_GOURAUD
#define D3DSHADE_GOURAUD 2
#endif
#ifndef D3DZB_TRUE
#define D3DZB_TRUE 1
#endif
#ifndef D3DZB_USEW
#define D3DZB_USEW 2
#endif
#ifndef D3DPRASTERCAPS_WBUFFER
#define D3DPRASTERCAPS_WBUFFER 0x40000
#endif
#ifndef D3DPTADDRESSCAPS_INDEPENDENTUV
#define D3DPTADDRESSCAPS_INDEPENDENTUV 0x10
#endif

/* display-list opcodes */
#ifndef HAL_DL_END
#define HAL_DL_END 0x00
#endif
#ifndef HAL_DL_JUMP
#define HAL_DL_JUMP 0x01
#endif
#ifndef HAL_DL_CALL
#define HAL_DL_CALL 0x02
#endif
#ifndef HAL_DL_CLEAR
#define HAL_DL_CLEAR 0x03
#endif
#ifndef HAL_DL_VIEWPORT
#define HAL_DL_VIEWPORT 0x04
#endif
#ifndef HAL_DL_MATRIX
#define HAL_DL_MATRIX 0x05
#endif
#ifndef HAL_DL_PROJECTION
#define HAL_DL_PROJECTION 0x06
#endif
#ifndef HAL_DL_RENDER_STATE
#define HAL_DL_RENDER_STATE 0x07
#endif
#ifndef HAL_DL_ITERATED_COLOR
#define HAL_DL_ITERATED_COLOR 0x08
#endif
#ifndef HAL_DL_DEPTH_MODE
#define HAL_DL_DEPTH_MODE 0x09
#endif
#ifndef HAL_DL_MATERIAL
#define HAL_DL_MATERIAL 0x0a
#endif
#ifndef HAL_DL_VERTICES
#define HAL_DL_VERTICES 0x0b
#endif
#ifndef HAL_DL_VIEW_BOX
#define HAL_DL_VIEW_BOX 0x0c
#endif
#ifndef HAL_DL_CULL
#define HAL_DL_CULL 0x0d
#endif
#ifndef HAL_DL_BLEND
#define HAL_DL_BLEND 0x0e
#endif
#ifndef HAL_DL_TEX_MATERIAL
#define HAL_DL_TEX_MATERIAL 0x0f
#endif
#ifndef HAL_DL_TEX_COMBINE
#define HAL_DL_TEX_COMBINE 0x10
#endif
#ifndef HAL_DL_BEGIN_VIEW
#define HAL_DL_BEGIN_VIEW 0x11
#endif
#ifndef HAL_DL_TRI
#define HAL_DL_TRI 0x20
#endif
#ifndef HAL_DL_TEX_TRI
#define HAL_DL_TEX_TRI 0x21
#endif
#ifndef HAL_DL_FLAT_TRI
#define HAL_DL_FLAT_TRI 0x22
#endif
#ifndef HAL_DL_FLAT_TEX_TRI
#define HAL_DL_FLAT_TEX_TRI 0x23
#endif
#ifndef HAL_DL_QUAD
#define HAL_DL_QUAD 0x30
#endif
#ifndef HAL_DL_TEX_QUAD
#define HAL_DL_TEX_QUAD 0x31
#endif
#ifndef HAL_DL_FLAT_QUAD
#define HAL_DL_FLAT_QUAD 0x32
#endif
#ifndef HAL_DL_FLAT_TEX_QUAD
#define HAL_DL_FLAT_TEX_QUAD 0x33
#endif
#ifndef HAL_DL_FLATTEXRECT
#define HAL_DL_FLATTEXRECT 0x40
#endif
#ifndef HAL_DL_HEIGHTMAP_TILE
#define HAL_DL_HEIGHTMAP_TILE 0x41
#endif
#ifndef HAL_DL_LIGHT
#define HAL_DL_LIGHT 0x50
#endif
#ifndef HAL_DL_FREE_LOCAL_LIGHTS
#define HAL_DL_FREE_LOCAL_LIGHTS 0x51
#endif
#ifndef HAL_DL_LIGHTING
#define HAL_DL_LIGHTING 0x52
#endif
#ifndef HAL_DL_LIGHT_MATRIX
#define HAL_DL_LIGHT_MATRIX 0x53
#endif
#ifndef HAL_DL_NEXT_CHUNK
#define HAL_DL_NEXT_CHUNK 0xff
#endif

/* the flags of HAL_DL_RENDER_STATE */
#ifndef HAL_DL_STATE_POINT_FILTER
#define HAL_DL_STATE_POINT_FILTER 0x1
#endif
#ifndef HAL_DL_STATE_FIXED_DEPTH
#define HAL_DL_STATE_FIXED_DEPTH 0x2
#endif
#ifndef HAL_DL_STATE_FOG
#define HAL_DL_STATE_FOG 0x4
#endif

/* flags of a texture's HAL format: it repeats along v or along u, a separate alpha map of 8 or of 4 bits
   a texel, a texel's value is its alpha too, texels of the colour key are transparent, the data has an
   alpha of its own */
#ifndef HAL_FORMAT_WRAP_V
#define HAL_FORMAT_WRAP_V 0x100
#endif
#ifndef HAL_FORMAT_WRAP_U
#define HAL_FORMAT_WRAP_U 0x200
#endif
#ifndef HAL_FORMAT_ALPHA_MAP8
#define HAL_FORMAT_ALPHA_MAP8 0x400
#endif
#ifndef HAL_FORMAT_ALPHA_MAP4
#define HAL_FORMAT_ALPHA_MAP4 0x800
#endif
#ifndef HAL_FORMAT_VALUE_ALPHA
#define HAL_FORMAT_VALUE_ALPHA 0x2000
#endif
#ifndef HAL_FORMAT_COLORKEY
#define HAL_FORMAT_COLORKEY 0x4000
#endif
#ifndef HAL_FORMAT_ALPHA
#define HAL_FORMAT_ALPHA 0x8000
#endif

#ifndef DEVICE_DRIVER_D3D
#define DEVICE_DRIVER_D3D 2
#endif
#ifndef DDLOCK_WAIT
#define DDLOCK_WAIT 0x1
#endif
#ifndef HAL_TEXFORM_RGBA
#define HAL_TEXFORM_RGBA 0x4
#endif

/* The names of the DirectDraw and Direct3D headers for the values below. */
#ifndef DDSD_CAPS
#define DDSD_CAPS 0x1
#endif
#ifndef DDSD_HEIGHT
#define DDSD_HEIGHT 0x2
#endif
#ifndef DDSD_WIDTH
#define DDSD_WIDTH 0x4
#endif
#ifndef DDSD_BACKBUFFERCOUNT
#define DDSD_BACKBUFFERCOUNT 0x20
#endif
#ifndef DDSD_PIXELFORMAT
#define DDSD_PIXELFORMAT 0x1000
#endif
#ifndef DDSD_ALL
#define DDSD_ALL 0x1ff9ee
#endif
#ifndef DDSCAPS_BACKBUFFER
#define DDSCAPS_BACKBUFFER 0x4
#endif
#ifndef DDSCAPS_COMPLEX
#define DDSCAPS_COMPLEX 0x8
#endif
#ifndef DDSCAPS_FLIP
#define DDSCAPS_FLIP 0x10
#endif
#ifndef DDSCAPS_PRIMARYSURFACE
#define DDSCAPS_PRIMARYSURFACE 0x200
#endif
#ifndef DDSCAPS_3DDEVICE
#define DDSCAPS_3DDEVICE 0x2000
#endif
#ifndef DDSCAPS_VIDEOMEMORY
#define DDSCAPS_VIDEOMEMORY 0x4000
#endif
#ifndef DDSCAPS_ZBUFFER
#define DDSCAPS_ZBUFFER 0x20000
#endif
#ifndef DDPF_ALPHAPIXELS
#define DDPF_ALPHAPIXELS 0x1
#endif
#ifndef DDPF_RGB
#define DDPF_RGB 0x40
#endif
#ifndef DDPF_ZBUFFER
#define DDPF_ZBUFFER 0x400
#endif
#ifndef DDPF_ZPIXELS
#define DDPF_ZPIXELS 0x2000
#endif
#ifndef DDCAPS_3D
#define DDCAPS_3D 0x1
#endif
#ifndef DDCAPS2_CANCALIBRATEGAMMA
#define DDCAPS2_CANCALIBRATEGAMMA 0x100000
#endif
#ifndef DDSCL_FULLSCREEN
#define DDSCL_FULLSCREEN 0x1
#endif
#ifndef DDSCL_NORMAL
#define DDSCL_NORMAL 0x8
#endif
#ifndef DDSCL_EXCLUSIVE
#define DDSCL_EXCLUSIVE 0x10
#endif
#ifndef DDSCL_MULTITHREADED
#define DDSCL_MULTITHREADED 0x400
#endif
#ifndef DDSCL_FPUSETUP
#define DDSCL_FPUSETUP 0x800
#endif
#ifndef DDENUM_NONDISPLAYDEVICES
#define DDENUM_NONDISPLAYDEVICES 0x4
#endif
#ifndef DDENUMRET_CANCEL
#define DDENUMRET_CANCEL 0
#endif
#ifndef DDENUMRET_OK
#define DDENUMRET_OK 1
#endif
#ifndef D3DCLEAR_TARGET
#define D3DCLEAR_TARGET 0x1
#endif
#ifndef D3DCLEAR_ZBUFFER
#define D3DCLEAR_ZBUFFER 0x2
#endif
#ifndef D3DCMP_LESS
#define D3DCMP_LESS 2
#endif
#ifndef D3DCMP_LESSEQUAL
#define D3DCMP_LESSEQUAL 4
#endif
#ifndef D3DBLEND_SRCALPHA
#define D3DBLEND_SRCALPHA 5
#endif
#ifndef D3DBLEND_INVSRCALPHA
#define D3DBLEND_INVSRCALPHA 6
#endif
#ifndef D3DFOG_LINEAR
#define D3DFOG_LINEAR 3
#endif
#ifndef D3DPCMPCAPS_NEVER
#define D3DPCMPCAPS_NEVER 0x1
#endif
#ifndef D3DPCMPCAPS_LESSEQUAL
#define D3DPCMPCAPS_LESSEQUAL 0x8
#endif
#ifndef D3DPCMPCAPS_ALWAYS
#define D3DPCMPCAPS_ALWAYS 0x80
#endif
#ifndef D3DPBLENDCAPS_SRCALPHA
#define D3DPBLENDCAPS_SRCALPHA 0x10
#endif
#ifndef D3DPBLENDCAPS_INVSRCALPHA
#define D3DPBLENDCAPS_INVSRCALPHA 0x20
#endif
#ifndef D3DPBLENDCAPS_BOTHSRCALPHA
#define D3DPBLENDCAPS_BOTHSRCALPHA 0x800
#endif
#ifndef D3DPBLENDCAPS_BOTHINVSRCALPHA
#define D3DPBLENDCAPS_BOTHINVSRCALPHA 0x1000
#endif

/* The flags of every DrawPrimitive call here: the vertices are clipped, lit and transformed already. */
#ifndef HAL_D3D_DRAW_FLAGS
#define HAL_D3D_DRAW_FLAGS (D3DDP_DONOTCLIP | D3DDP_DONOTUPDATEEXTENTS | D3DDP_DONOTLIGHT)
#endif

/* Bits of a primitive command's flags, which are the flags of the face it was made from. */
#ifndef HAL_FACE_TRANSPARENT
#define HAL_FACE_TRANSPARENT 0x2
#endif
#ifndef HAL_FACE_QUAD
#define HAL_FACE_QUAD 0x8
#endif
#ifndef HAL_FACE_LIT
#define HAL_FACE_LIT 0x40
#endif

/* The entries of the vertex buffers. */
#ifndef HAL_D3D_MAX_VERTS
#define HAL_D3D_MAX_VERTS 4096
#endif

/* what every primitive is drawn with: the vertices are lit, projected and clipped already */
#define DRAW_FLAGS (D3DDP_DONOTCLIP | D3DDP_DONOTUPDATEEXTENTS | D3DDP_DONOTLIGHT)

/* a float's bits as a signed integer: two floats that are not both negative order as their bits do */
#define FLOAT_BITS(f) (*(int *)&(f))
/* the bits of -f */
#define NEG_FLOAT_BITS(f) ((int)(FLOAT_BITS(f) ^ 0x80000000))

/* the four bytes of a D3DCOLOR: blue, green, red, alpha */
#define COLOR_BYTES(c) ((uchar *)&(c))

/* Logs a DirectX failure as "Error while <action> : <name>", the code in hex for a value
   without a name. */
void __fastcall hal_d3d_LogError(char *action, HRESULT error)
{
    char *error_name;
    char buf[40];

    switch (error) {
    case DDERR_UNSUPPORTED:
        error_name = "\"DDERR_UNSUPPORTED\"";
        break;
    case DDERR_GENERIC:
        error_name = "\"DDERR_GENERIC\"";
        break;
    case DDERR_NOTINITIALIZED:
        error_name = "\"DDERR_NOTINITIALIZED\"";
        break;
    case DDERR_OUTOFMEMORY:
        error_name = "\"DDERR_OUTOFMEMORY\"";
        break;
    case DDERR_INVALIDPARAMS:
        error_name = "\"DDERR_INVALIDPARAMS\"";
        break;
    case DDERR_ALREADYINITIALIZED:
        error_name = "\"DDERR_ALREADYINITIALIZED\"";
        break;
    case DDERR_CANNOTATTACHSURFACE:
        error_name = "\"DDERR_CANNOTATTACHSURFACE\"";
        break;
    case DDERR_CANNOTDETACHSURFACE:
        error_name = "\"DDERR_CANNOTDETACHSURFACE\"";
        break;
    case DDERR_CURRENTLYNOTAVAIL:
        error_name = "\"DDERR_CURRENTLYNOTAVAIL\"";
        break;
    case DDERR_EXCEPTION:
        error_name = "\"DDERR_EXCEPTION\"";
        break;
    case DDERR_HEIGHTALIGN:
        error_name = "\"DDERR_HEIGHTALIGN\"";
        break;
    case DDERR_INCOMPATIBLEPRIMARY:
        error_name = "\"DDERR_INCOMPATIBLEPRIMARY\"";
        break;
    case DDERR_INVALIDCAPS:
        error_name = "\"DDERR_INVALIDCAPS\"";
        break;
    case DDERR_INVALIDCLIPLIST:
        error_name = "\"DDERR_INVALIDCLIPLIST\"";
        break;
    case DDERR_INVALIDMODE:
        error_name = "\"DDERR_INVALIDMODE\"";
        break;
    case DDERR_INVALIDOBJECT:
        error_name = "\"DDERR_INVALIDOBJECT\"";
        break;
    case DDERR_INVALIDPIXELFORMAT:
        error_name = "\"DDERR_INVALIDPIXELFORMAT\"";
        break;
    case DDERR_INVALIDRECT:
        error_name = "\"DDERR_INVALIDRECT\"";
        break;
    case DDERR_LOCKEDSURFACES:
        error_name = "\"DDERR_LOCKEDSURFACES\"";
        break;
    case DDERR_NO3D:
        error_name = "\"DDERR_NO3D\"";
        break;
    case DDERR_NOALPHAHW:
        error_name = "\"DDERR_NOALPHAHW\"";
        break;
    case DDERR_NOCLIPLIST:
        error_name = "\"DDERR_NOCLIPLIST\"";
        break;
    case DDERR_NOCOLORCONVHW:
        error_name = "\"DDERR_NOCOLORCONVHW\"";
        break;
    case DDERR_NOCOOPERATIVELEVELSET:
        error_name = "\"DDERR_NOCOOPERATIVELEVELSET\"";
        break;
    case DDERR_NOCOLORKEY:
        error_name = "\"DDERR_NOCOLORKEY\"";
        break;
    case DDERR_NOCOLORKEYHW:
        error_name = "\"DDERR_NOCOLORKEYHW\"";
        break;
    case DDERR_NODIRECTDRAWSUPPORT:
        error_name = "\"DDERR_NODIRECTDRAWSUPPORT\"";
        break;
    case DDERR_NOEXCLUSIVEMODE:
        error_name = "\"DDERR_NOEXCLUSIVEMODE\"";
        break;
    case DDERR_NOFLIPHW:
        error_name = "\"DDERR_NOFLIPHW\"";
        break;
    case DDERR_NOGDI:
        error_name = "\"DDERR_NOGDI\"";
        break;
    case DDERR_NOMIRRORHW:
        error_name = "\"DDERR_NOMIRRORHW\"";
        break;
    case DDERR_NOTFOUND:
        error_name = "\"DDERR_NOTFOUND\"";
        break;
    case DDERR_NOOVERLAYHW:
        error_name = "\"DDERR_NOOVERLAYHW\"";
        break;
    case DDERR_OVERLAPPINGRECTS:
        error_name = "\"DDERR_OVERLAPPINGRECTS\"";
        break;
    case DDERR_NORASTEROPHW:
        error_name = "\"DDERR_NORASTEROPHW\"";
        break;
    case DDERR_NOROTATIONHW:
        error_name = "\"DDERR_NOROTATIONHW\"";
        break;
    case DDERR_NOSTRETCHHW:
        error_name = "\"DDERR_NOSTRETCHHW\"";
        break;
    case DDERR_NOT4BITCOLOR:
        error_name = "\"DDERR_NOT4BITCOLOR\"";
        break;
    case DDERR_NOT4BITCOLORINDEX:
        error_name = "\"DDERR_NOT4BITCOLORINDEX\"";
        break;
    case DDERR_NOT8BITCOLOR:
        error_name = "\"DDERR_NOT8BITCOLOR\"";
        break;
    case DDERR_NOTEXTUREHW:
        error_name = "\"DDERR_NOTEXTUREHW\"";
        break;
    case DDERR_NOVSYNCHW:
        error_name = "\"DDERR_NOVSYNCHW\"";
        break;
    case DDERR_NOZBUFFERHW:
        error_name = "\"DDERR_NOZBUFFERHW\"";
        break;
    case DDERR_NOZOVERLAYHW:
        error_name = "\"DDERR_NOZOVERLAYHW\"";
        break;
    case DDERR_OUTOFCAPS:
        error_name = "\"DDERR_OUTOFCAPS\"";
        break;
    case DDERR_OUTOFVIDEOMEMORY:
        error_name = "\"DDERR_OUTOFVIDEOMEMORY\"";
        break;
    case DDERR_OVERLAYCANTCLIP:
        error_name = "\"DDERR_OVERLAYCANTCLIP\"";
        break;
    case DDERR_OVERLAYCOLORKEYONLYONEACTIVE:
        error_name = "\"DDERR_OVERLAYCOLORKEYONLYONEACTIVE\"";
        break;
    case DDERR_PALETTEBUSY:
        error_name = "\"DDERR_PALETTEBUSY\"";
        break;
    case DDERR_COLORKEYNOTSET:
        error_name = "\"DDERR_COLORKEYNOTSET\"";
        break;
    case DDERR_SURFACEALREADYATTACHED:
        error_name = "\"DDERR_SURFACEALREADYATTACHED\"";
        break;
    case DDERR_SURFACEALREADYDEPENDENT:
        error_name = "\"DDERR_SURFACEALREADYDEPENDENT\"";
        break;
    case DDERR_SURFACEBUSY:
        error_name = "\"DDERR_SURFACEBUSY\"";
        break;
    case DDERR_CANTLOCKSURFACE:
        error_name = "\"DDERR_CANTLOCKSURFACE\"";
        break;
    case DDERR_SURFACEISOBSCURED:
        error_name = "\"DDERR_SURFACEISOBSCURED\"";
        break;
    case DDERR_SURFACELOST:
        error_name = "\"DDERR_SURFACELOST\"";
        break;
    case DDERR_SURFACENOTATTACHED:
        error_name = "\"DDERR_SURFACENOTATTACHED\"";
        break;
    case DDERR_TOOBIGHEIGHT:
        error_name = "\"DDERR_TOOBIGHEIGHT\"";
        break;
    case DDERR_TOOBIGSIZE:
        error_name = "\"DDERR_TOOBIGSIZE\"";
        break;
    case DDERR_TOOBIGWIDTH:
        error_name = "\"DDERR_TOOBIGWIDTH\"";
        break;
    case DDERR_UNSUPPORTEDFORMAT:
        error_name = "\"DDERR_UNSUPPORTEDFORMAT\"";
        break;
    case DDERR_UNSUPPORTEDMASK:
        error_name = "\"DDERR_UNSUPPORTEDMASK\"";
        break;
    case DDERR_INVALIDSTREAM:
        error_name = "\"DDERR_INVALIDSTREAM\"";
        break;
    case DDERR_VERTICALBLANKINPROGRESS:
        error_name = "\"DDERR_VERTICALBLANKINPROGRESS\"";
        break;
    case DDERR_WASSTILLDRAWING:
        error_name = "\"DDERR_WASSTILLDRAWING\"";
        break;
    case DDERR_XALIGN:
        error_name = "\"DDERR_XALIGN\"";
        break;
    case DDERR_INVALIDDIRECTDRAWGUID:
        error_name = "\"DDERR_INVALIDDIRECTDRAWGUID\"";
        break;
    case DDERR_DIRECTDRAWALREADYCREATED:
        error_name = "\"DDERR_DIRECTDRAWALREADYCREATED\"";
        break;
    case DDERR_NODIRECTDRAWHW:
        error_name = "\"DDERR_NODIRECTDRAWHW\"";
        break;
    case DDERR_PRIMARYSURFACEALREADYEXISTS:
        error_name = "\"DDERR_PRIMARYSURFACEALREADYEXISTS\"";
        break;
    case DDERR_NOEMULATION:
        error_name = "\"DDERR_NOEMULATION\"";
        break;
    case DDERR_REGIONTOOSMALL:
        error_name = "\"DDERR_REGIONTOOSMALL\"";
        break;
    case DDERR_CLIPPERISUSINGHWND:
        error_name = "\"DDERR_CLIPPERISUSINGHWND\"";
        break;
    case DDERR_NOCLIPPERATTACHED:
        error_name = "\"DDERR_NOCLIPPERATTACHED\"";
        break;
    case DDERR_NOHWND:
        error_name = "\"DDERR_NOHWND\"";
        break;
    case DDERR_HWNDSUBCLASSED:
        error_name = "\"DDERR_HWNDSUBCLASSED\"";
        break;
    case DDERR_HWNDALREADYSET:
        error_name = "\"DDERR_HWNDALREADYSET\"";
        break;
    case DDERR_NOPALETTEATTACHED:
        error_name = "\"DDERR_NOPALETTEATTACHED\"";
        break;
    case DDERR_NOPALETTEHW:
        error_name = "\"DDERR_NOPALETTEHW\"";
        break;
    case DDERR_BLTFASTCANTCLIP:
        error_name = "\"DDERR_BLTFASTCANTCLIP\"";
        break;
    case DDERR_NOBLTHW:
        error_name = "\"DDERR_NOBLTHW\"";
        break;
    case DDERR_NODDROPSHW:
        error_name = "\"DDERR_NODDROPSHW\"";
        break;
    case DDERR_OVERLAYNOTVISIBLE:
        error_name = "\"DDERR_OVERLAYNOTVISIBLE\"";
        break;
    case DDERR_NOOVERLAYDEST:
        error_name = "\"DDERR_NOOVERLAYDEST\"";
        break;
    case DDERR_INVALIDPOSITION:
        error_name = "\"DDERR_INVALIDPOSITION\"";
        break;
    case DDERR_NOTAOVERLAYSURFACE:
        error_name = "\"DDERR_NOTAOVERLAYSURFACE\"";
        break;
    case DDERR_EXCLUSIVEMODEALREADYSET:
        error_name = "\"DDERR_EXCLUSIVEMODEALREADYSET\"";
        break;
    case DDERR_NOTFLIPPABLE:
        error_name = "\"DDERR_NOTFLIPPABLE\"";
        break;
    case DDERR_CANTDUPLICATE:
        error_name = "\"DDERR_CANTDUPLICATE\"";
        break;
    case DDERR_NOTLOCKED:
        error_name = "\"DDERR_NOTLOCKED\"";
        break;
    case DDERR_CANTCREATEDC:
        error_name = "\"DDERR_CANTCREATEDC\"";
        break;
    case DDERR_NODC:
        error_name = "\"DDERR_NODC\"";
        break;
    case DDERR_WRONGMODE:
        error_name = "\"DDERR_WRONGMODE\"";
        break;
    case DDERR_IMPLICITLYCREATED:
        error_name = "\"DDERR_IMPLICITLYCREATED\"";
        break;
    case DDERR_NOTPALETTIZED:
        error_name = "\"DDERR_NOTPALETTIZED\"";
        break;
    case DDERR_UNSUPPORTEDMODE:
        error_name = "\"DDERR_UNSUPPORTEDMODE\"";
        break;
    case DDERR_NOMIPMAPHW:
        error_name = "\"DDERR_NOMIPMAPHW\"";
        break;
    case DDERR_INVALIDSURFACETYPE:
        error_name = "\"DDERR_INVALIDSURFACETYPE\"";
        break;
    case DDERR_NOOPTIMIZEHW:
        error_name = "\"DDERR_NOOPTIMIZEHW\"";
        break;
    case DDERR_NOTLOADED:
        error_name = "\"DDERR_NOTLOADED\"";
        break;
    case DDERR_NOFOCUSWINDOW:
        error_name = "\"DDERR_NOFOCUSWINDOW\"";
        break;
    case DDERR_DCALREADYCREATED:
        error_name = "\"DDERR_DCALREADYCREATED\"";
        break;
    case DDERR_NONONLOCALVIDMEM:
        error_name = "\"DDERR_NONONLOCALVIDMEM\"";
        break;
    case DDERR_CANTPAGELOCK:
        error_name = "\"DDERR_CANTPAGELOCK\"";
        break;
    case DDERR_CANTPAGEUNLOCK:
        error_name = "\"DDERR_CANTPAGEUNLOCK\"";
        break;
    case DDERR_NOTPAGELOCKED:
        error_name = "\"DDERR_NOTPAGELOCKED\"";
        break;
    case DDERR_MOREDATA:
        error_name = "\"DDERR_MOREDATA\"";
        break;
    case DDERR_EXPIRED:
        error_name = "\"DDERR_EXPIRED\"";
        break;
    case DDERR_VIDEONOTACTIVE:
        error_name = "\"DDERR_VIDEONOTACTIVE\"";
        break;
    case DDERR_DEVICEDOESNTOWNSURFACE:
        error_name = "\"DDERR_DEVICEDOESNTOWNSURFACE\"";
        break;
    case D3DERR_BADMAJORVERSION:
        error_name = "\"D3DERR_BADMAJORVERSION\"";
        break;
    case D3DERR_BADMINORVERSION:
        error_name = "\"D3DERR_BADMINORVERSION\"";
        break;
    case D3DERR_INVALID_DEVICE:
        error_name = "\"D3DERR_INVALID_DEVICE\"";
        break;
    case D3DERR_INITFAILED:
        error_name = "\"D3DERR_INITFAILED\"";
        break;
    case D3DERR_DEVICEAGGREGATED:
        error_name = "\"D3DERR_DEVICEAGGREGATED\"";
        break;
    case D3DERR_EXECUTE_CREATE_FAILED:
        error_name = "\"D3DERR_EXECUTE_CREATE_FAILED\"";
        break;
    case D3DERR_EXECUTE_DESTROY_FAILED:
        error_name = "\"D3DERR_EXECUTE_DESTROY_FAILED\"";
        break;
    case D3DERR_EXECUTE_LOCK_FAILED:
        error_name = "\"D3DERR_EXECUTE_LOCK_FAILED\"";
        break;
    case D3DERR_EXECUTE_UNLOCK_FAILED:
        error_name = "\"D3DERR_EXECUTE_UNLOCK_FAILED\"";
        break;
    case D3DERR_EXECUTE_LOCKED:
        error_name = "\"D3DERR_EXECUTE_LOCKED\"";
        break;
    case D3DERR_EXECUTE_NOT_LOCKED:
        error_name = "\"D3DERR_EXECUTE_NOT_LOCKED\"";
        break;
    case D3DERR_EXECUTE_FAILED:
        error_name = "\"D3DERR_EXECUTE_FAILED\"";
        break;
    case D3DERR_EXECUTE_CLIPPED_FAILED:
        error_name = "\"D3DERR_EXECUTE_CLIPPED_FAILED\"";
        break;
    case D3DERR_TEXTURE_NO_SUPPORT:
        error_name = "\"D3DERR_TEXTURE_NO_SUPPORT\"";
        break;
    case D3DERR_TEXTURE_CREATE_FAILED:
        error_name = "\"D3DERR_TEXTURE_CREATE_FAILED\"";
        break;
    case D3DERR_TEXTURE_DESTROY_FAILED:
        error_name = "\"D3DERR_TEXTURE_DESTROY_FAILED\"";
        break;
    case D3DERR_TEXTURE_LOCK_FAILED:
        error_name = "\"D3DERR_TEXTURE_LOCK_FAILED\"";
        break;
    case D3DERR_TEXTURE_UNLOCK_FAILED:
        error_name = "\"D3DERR_TEXTURE_UNLOCK_FAILED\"";
        break;
    case D3DERR_TEXTURE_LOAD_FAILED:
        error_name = "\"D3DERR_TEXTURE_LOAD_FAILED\"";
        break;
    case D3DERR_TEXTURE_SWAP_FAILED:
        error_name = "\"D3DERR_TEXTURE_SWAP_FAILED\"";
        break;
    case D3DERR_TEXTURE_LOCKED:
        error_name = "\"D3DERR_TEXTURE_LOCKED\"";
        break;
    case D3DERR_TEXTURE_NOT_LOCKED:
        error_name = "\"D3DERR_TEXTURE_NOT_LOCKED\"";
        break;
    case D3DERR_TEXTURE_GETSURF_FAILED:
        error_name = "\"D3DERR_TEXTURE_GETSURF_FAILED\"";
        break;
    case D3DERR_MATRIX_CREATE_FAILED:
        error_name = "\"D3DERR_MATRIX_CREATE_FAILED\"";
        break;
    case D3DERR_MATRIX_DESTROY_FAILED:
        error_name = "\"D3DERR_MATRIX_DESTROY_FAILED\"";
        break;
    case D3DERR_MATRIX_SETDATA_FAILED:
        error_name = "\"D3DERR_MATRIX_SETDATA_FAILED\"";
        break;
    case D3DERR_MATRIX_GETDATA_FAILED:
        error_name = "\"D3DERR_MATRIX_GETDATA_FAILED\"";
        break;
    case D3DERR_SETVIEWPORTDATA_FAILED:
        error_name = "\"D3DERR_SETVIEWPORTDATA_FAILED\"";
        break;
    case D3DERR_INVALIDCURRENTVIEWPORT:
        error_name = "\"D3DERR_INVALIDCURRENTVIEWPORT\"";
        break;
    case D3DERR_INVALIDPRIMITIVETYPE:
        error_name = "\"D3DERR_INVALIDPRIMITIVETYPE\"";
        break;
    case D3DERR_INVALIDVERTEXTYPE:
        error_name = "\"D3DERR_INVALIDVERTEXTYPE\"";
        break;
    case D3DERR_TEXTURE_BADSIZE:
        error_name = "\"D3DERR_TEXTURE_BADSIZE\"";
        break;
    case D3DERR_INVALIDRAMPTEXTURE:
        error_name = "\"D3DERR_INVALIDRAMPTEXTURE\"";
        break;
    case D3DERR_MATERIAL_CREATE_FAILED:
        error_name = "\"D3DERR_MATERIAL_CREATE_FAILED\"";
        break;
    case D3DERR_MATERIAL_DESTROY_FAILED:
        error_name = "\"D3DERR_MATERIAL_DESTROY_FAILED\"";
        break;
    case D3DERR_MATERIAL_SETDATA_FAILED:
        error_name = "\"D3DERR_MATERIAL_SETDATA_FAILED\"";
        break;
    case D3DERR_MATERIAL_GETDATA_FAILED:
        error_name = "\"D3DERR_MATERIAL_GETDATA_FAILED\"";
        break;
    case D3DERR_INVALIDPALETTE:
        error_name = "\"D3DERR_INVALIDPALETTE\"";
        break;
    case D3DERR_ZBUFF_NEEDS_SYSTEMMEMORY:
        error_name = "\"D3DERR_ZBUFF_NEEDS_SYSTEMMEMORY\"";
        break;
    case D3DERR_ZBUFF_NEEDS_VIDEOMEMORY:
        error_name = "\"D3DERR_ZBUFF_NEEDS_VIDEOMEMORY\"";
        break;
    case D3DERR_SURFACENOTINVIDMEM:
        error_name = "\"D3DERR_SURFACENOTINVIDMEM\"";
        break;
    case D3DERR_LIGHT_SET_FAILED:
        error_name = "\"D3DERR_LIGHT_SET_FAILED\"";
        break;
    case D3DERR_LIGHTHASVIEWPORT:
        error_name = "\"D3DERR_LIGHTHASVIEWPORT\"";
        break;
    case D3DERR_LIGHTNOTINTHISVIEWPORT:
        error_name = "\"D3DERR_LIGHTNOTINTHISVIEWPORT\"";
        break;
    case D3DERR_SCENE_IN_SCENE:
        error_name = "\"D3DERR_SCENE_IN_SCENE\"";
        break;
    case D3DERR_SCENE_NOT_IN_SCENE:
        error_name = "\"D3DERR_SCENE_NOT_IN_SCENE\"";
        break;
    case D3DERR_SCENE_BEGIN_FAILED:
        error_name = "\"D3DERR_SCENE_BEGIN_FAILED\"";
        break;
    case D3DERR_SCENE_END_FAILED:
        error_name = "\"D3DERR_SCENE_END_FAILED\"";
        break;
    case D3DERR_INBEGIN:
        error_name = "\"D3DERR_INBEGIN\"";
        break;
    case D3DERR_NOTINBEGIN:
        error_name = "\"D3DERR_NOTINBEGIN\"";
        break;
    case D3DERR_NOVIEWPORTS:
        error_name = "\"D3DERR_NOVIEWPORTS\"";
        break;
    case D3DERR_VIEWPORTDATANOTSET:
        error_name = "\"D3DERR_VIEWPORTDATANOTSET\"";
        break;
    case D3DERR_VIEWPORTHASNODEVICE:
        error_name = "\"D3DERR_VIEWPORTHASNODEVICE\"";
        break;
    case D3DERR_NOCURRENTVIEWPORT:
        error_name = "\"D3DERR_NOCURRENTVIEWPORT\"";
        break;
    case D3DERR_INVALIDVERTEXFORMAT:
        error_name = "\"D3DERR_INVALIDVERTEXFORMAT\"";
        break;
    case D3DERR_COLORKEYATTACHED:
        error_name = "\"D3DERR_COLORKEYATTACHED\"";
        break;
    case D3DERR_VERTEXBUFFEROPTIMIZED:
        error_name = "\"D3DERR_VERTEXBUFFEROPTIMIZED\"";
        break;
    case D3DERR_VBUF_CREATE_FAILED:
        error_name = "\"D3DERR_VBUF_CREATE_FAILED\"";
        break;
    case D3DERR_VERTEXBUFFERLOCKED:
        error_name = "\"D3DERR_VERTEXBUFFERLOCKED\"";
        break;
    case D3DERR_ZBUFFER_NOTPRESENT:
        error_name = "\"D3DERR_ZBUFFER_NOTPRESENT\"";
        break;
    case D3DERR_STENCILBUFFER_NOTPRESENT:
        error_name = "\"D3DERR_STENCILBUFFER_NOTPRESENT\"";
        break;
    case D3DERR_WRONGTEXTUREFORMAT:
        error_name = "\"D3DERR_WRONGTEXTUREFORMAT\"";
        break;
    case D3DERR_UNSUPPORTEDCOLOROPERATION:
        error_name = "\"D3DERR_UNSUPPORTEDCOLOROPERATION\"";
        break;
    case D3DERR_UNSUPPORTEDCOLORARG:
        error_name = "\"D3DERR_UNSUPPORTEDCOLORARG\"";
        break;
    case D3DERR_UNSUPPORTEDALPHAOPERATION:
        error_name = "\"D3DERR_UNSUPPORTEDALPHAOPERATION\"";
        break;
    case D3DERR_UNSUPPORTEDALPHAARG:
        error_name = "\"D3DERR_UNSUPPORTEDALPHAARG\"";
        break;
    case D3DERR_TOOMANYOPERATIONS:
        error_name = "\"D3DERR_TOOMANYOPERATIONS\"";
        break;
    case D3DERR_CONFLICTINGTEXTUREFILTER:
        error_name = "\"D3DERR_CONFLICTINGTEXTUREFILTER\"";
        break;
    case D3DERR_UNSUPPORTEDFACTORVALUE:
        error_name = "\"D3DERR_UNSUPPORTEDFACTORVALUE\"";
        break;
    case D3DERR_CONFLICTINGRENDERSTATE:
        error_name = "\"D3DERR_CONFLICTINGRENDERSTATE\"";
        break;
    case D3DERR_UNSUPPORTEDTEXTUREFILTER:
        error_name = "\"D3DERR_UNSUPPORTEDTEXTUREFILTER\"";
        break;
    case D3DERR_TOOMANYPRIMITIVES:
        error_name = "\"D3DERR_TOOMANYPRIMITIVES\"";
        break;
    case D3DERR_INVALIDMATRIX:
        error_name = "\"D3DERR_INVALIDMATRIX\"";
        break;
    case D3DERR_TOOMANYVERTICES:
        error_name = "\"D3DERR_TOOMANYVERTICES\"";
        break;
    case D3DERR_CONFLICTINGTEXTUREPALETTE:
        error_name = "\"D3DERR_CONFLICTINGTEXTUREPALETTE\"";
        break;
    default:
        error_name = buf;
        sprintf(buf, "unknown 0x%08x", error);
        break;
    }
    log_printf("Error while %s : %s\n", action, error_name);
}

/* Sets the world and view transforms to the identity and the projection to one whose depth is
   0 where w is near_z and 1 where w is far_z; S_FALSE, with nothing set, where far_z does not exceed
   near_z, else the first failure or the last call's result. */
HRESULT __fastcall hal_d3d_SetProjection(IDirect3DDevice3 *device, float near_z, float far_z)
{
    D3DMATRIX world;
    D3DMATRIX view;
    D3DMATRIX proj;
    HRESULT hr;

    world._12 = world._13 = world._14 = world._21 = world._23 = world._24 = 0.0f;
    world._31 = world._32 = world._34 = world._41 = world._42 = world._43 = 0.0f;
    world._11 = world._22 = world._33 = world._44 = 1.0f;

    view._12 = view._13 = view._14 = view._21 = view._23 = view._24 = 0.0f;
    view._31 = view._32 = view._34 = view._41 = view._42 = view._43 = 0.0f;
    view._11 = view._22 = view._33 = view._44 = 1.0f;

    proj._12 = proj._13 = proj._14 = proj._21 = proj._23 = proj._24 = 0.0f;
    proj._31 = proj._32 = proj._34 = proj._41 = proj._42 = proj._43 = 0.0f;
    proj._11 = proj._22 = proj._33 = proj._44 = 1.0f;

    if (far_z <= near_z) {
        return S_FALSE;
    }

    hr = device->lpVtbl->SetTransform(device, D3DTRANSFORMSTATE_WORLD, &world);
    if (hr != 0) {
        return hr;
    }
    hr = device->lpVtbl->SetTransform(device, D3DTRANSFORMSTATE_VIEW, &view);
    if (hr != 0) {
        return hr;
    }

    proj._33 = near_z / (far_z - near_z) + 1.0f;
    proj._34 = 1.0f;
    proj._43 = 0.0f;
    proj._44 = near_z;
    return device->lpVtbl->SetTransform(device, D3DTRANSFORMSTATE_PROJECTION, &proj);
}

/* Flips the primary surface chain, waiting for the vertical blank where the state asks
   for it, and restores every surface when they were lost. */
void __cdecl hal_d3d_FlipBuffers(void)
{
    HRESULT hr;

    if (d3d.primary == NULL) {   /* not in the original: hal_d3d_RestoreScreen failed before */
        hal_d3d_RestoreScreen();
        return;
    }
    if (d3d.state & HAL_D3D_VSYNC) {
        hr = d3d.primary->lpVtbl->Flip(d3d.primary, NULL, DDFLIP_WAIT);
    } else {
        hr = d3d.primary->lpVtbl->Flip(d3d.primary, NULL, DDFLIP_WAIT | DDFLIP_NOVSYNC);
    }
    if (hr == DDERR_SURFACELOST) {
        hal_d3d_RestoreScreen();   /* the original only calls RestoreAllSurfaces and does not look whether it worked */
    }
}

/* Renders a display list. */
bool __fastcall hal_d3d_RenderDisplayList(uchar *dl)
{
    return hal_d3d_ExecuteDisplayList(dl);
}

/* Runs a display list in a scene of its own; false when the scene does not begin. A
   command is an opcode byte, up to three bytes of operands, then the longer ones, a multiple of four
   bytes in all. */
bool __fastcall hal_d3d_ExecuteDisplayList(uchar *dl)
{
    struct {
        uchar *dl;
        hal_dl_chunk *chunk;
    } ret_stack[8];
    byte depth;
    hal_dl_chunk *chunk;
    byte bilinear;
    DWORD filter;

    hal_StartRenderTimer();
    if (d3d.device == NULL) {   /* not in the original: hal_d3d_RestoreScreen failed */
        return false;
    }
    if (d3d.device->lpVtbl->BeginScene(d3d.device) != 0) {
        d3d.device->lpVtbl->EndScene(d3d.device);
        return false;
    }

    chunk = hal_dl_GetChunk(dl);
    depth = 0;
    for (;;) {
        switch (*dl) {
        case HAL_DL_END:   /* the list's end: return to the calling list, or end the scene */
            if (depth == 0) {
                d3d.device->lpVtbl->EndScene(d3d.device);
                hal_StopRenderTimer();
                return true;
            }
            depth--;
            chunk = ret_stack[depth].chunk;
            dl = ret_stack[depth].dl;
            break;

        case HAL_DL_CALL:   /* call a list */
            ret_stack[depth].chunk = chunk;
            ret_stack[depth].dl = dl + 8;
            depth++;
            /* fall through */
        case HAL_DL_JUMP:   /* go on in another list */
            dl = *(uchar **)(dl + 4);
            chunk = hal_dl_GetChunk(dl);
            break;

        case HAL_DL_CLEAR:   /* clear the buffers */
            hal_d3d_ClearBuffers(dl);
            dl += 8;
            break;

        case HAL_DL_VIEWPORT:   /* the viewport */
            hal_d3d_SetViewport(dl);
            hal_d3d_ApplyFog();
            dl += 0x14;
            break;

        case HAL_DL_MATRIX:   /* the model's matrix */
            hal_mtx_Multiply4x4(hal_d3d_projmatrix, *(hal_matrix **)(dl + 4), hal_d3d_xform);
            dl += 8;
            break;

        case HAL_DL_PROJECTION:   /* the projection matrix */
            hal_d3d_projmatrix = *(float **)(dl + 4);
            dl += 8;
            break;

        case HAL_DL_RENDER_STATE:   /* the render state: fixed depth, filter, fog, dithering */
            if (dl[2] & HAL_DL_STATE_FIXED_DEPTH) {
                if (*(float *)(dl + 4) < 0.0f) {
                    d3d.fixed_z = 0.0f;
                    d3d.fixed_rhw = 1.0f;
                } else {
                    d3d.fixed_z = *(float *)(dl + 4);
                    d3d.fixed_rhw = *(float *)(dl + 8) / *(float *)(dl + 0xc) * d3d.near_z;
                    if (d3d.fixed_rhw < d3d.near_z / d3d.far_z) {
                        d3d.fixed_rhw = d3d.near_z / d3d.far_z;
                    }
                }
                d3d.state |= HAL_D3D_FIXED_DEPTH;
            } else {
                d3d.state &= ~HAL_D3D_FIXED_DEPTH;
            }

            bilinear = ~dl[2] & HAL_DL_STATE_POINT_FILTER;
            filter = bilinear ? D3DTFG_LINEAR : D3DTFG_POINT;
            d3d.device->lpVtbl->SetTextureStageState(d3d.device, 0, D3DTSS_MAGFILTER, filter);
            d3d.device->lpVtbl->SetTextureStageState(d3d.device, 0, D3DTSS_MINFILTER, filter);
            if (bilinear) {
                d3d.state |= HAL_D3D_BILINEAR;
            } else {
                d3d.state &= ~HAL_D3D_BILINEAR;
            }

            if (dl[2] & HAL_DL_STATE_FOG) {
                d3d.state |= HAL_D3D_FOG;
                d3d.device->lpVtbl->SetRenderState(d3d.device, D3DRENDERSTATE_FOGENABLE, 1);
            } else {
                d3d.state &= ~HAL_D3D_FOG;
                d3d.device->lpVtbl->SetRenderState(d3d.device, D3DRENDERSTATE_FOGENABLE, 0);
            }

            switch (dl[1]) {
            case 0:
                d3d.device->lpVtbl->SetRenderState(d3d.device, D3DRENDERSTATE_DITHERENABLE, 0);
                break;
            case 1:
            case 2:
            case 3:
                d3d.device->lpVtbl->SetRenderState(d3d.device, D3DRENDERSTATE_DITHERENABLE, 1);
                break;
            }
            dl += 0x14;
            break;

        case HAL_DL_ITERATED_COLOR:   /* colours per vertex or constant */
            if (dl[1]) {
                d3d.state |= HAL_D3D_ITERATED_COLOR;
            } else {
                d3d.state &= ~HAL_D3D_ITERATED_COLOR;
            }
            dl += 4;
            break;

        case HAL_DL_DEPTH_MODE:   /* the depth test and depth writes */
            hal_d3d_SetDepthMode(dl[2], dl[1]);
            dl += 4;
            break;

        case HAL_DL_MATERIAL:   /* a material without a texture */
            d3d.device->lpVtbl->SetTexture(d3d.device, 0, NULL);
            if (d3d.has_alpha_test) {
                d3d.device->lpVtbl->SetRenderState(d3d.device, D3DRENDERSTATE_ALPHATESTENABLE, 0);
            } else {
                hal_d3d_DisableBlend();
                d3d.state &= ~HAL_D3D_ALPHA_BLEND;
            }
            d3d.cur_material = &hal_materials[*(ushort *)(dl + 2)];
            if (d3d.lighting) {
                hal_SetLightParams(d3d.cur_material);
            }
            dl += 4;
            break;

        case HAL_DL_VERTICES:   /* the vertex positions, with the normals to light them by */
            hal_d3d_TransformVertices(*(void **)(dl + 4), *(uint *)(dl + 0xc), dl[1]);
            if (d3d.lighting && *(uint *)(dl + 0x10) != 0) {
                hal_SetLightArrays(*(void **)(dl + 4), *(uint *)(dl + 0xc), dl[1],
                                   *(void **)(dl + 8), *(uint *)(dl + 0x10), dl[2]);
            }
            dl += 0x14;
            break;

        case HAL_DL_VIEW_BOX:   /* the view's centre and size on the screen */
            d3d.center_x = *(float *)(dl + 4);
            d3d.center_y = *(float *)(dl + 8);
            d3d.scale_x = *(float *)(dl + 0xc) * 0.5f;
            d3d.scale_y = *(float *)(dl + 0x10) * 0.5f;
            dl += 0x14;
            break;

        case HAL_DL_CULL:   /* back-face culling */
            if (dl[1]) {
                d3d.device->lpVtbl->SetRenderState(d3d.device, D3DRENDERSTATE_CULLMODE, D3DCULL_CW);
                d3d.state |= HAL_D3D_CULL;
            } else {
                d3d.device->lpVtbl->SetRenderState(d3d.device, D3DRENDERSTATE_CULLMODE, D3DCULL_NONE);
                d3d.state &= ~HAL_D3D_CULL;
            }
            dl += 4;
            break;

        case HAL_DL_BLEND:   /* the blend mode: none, by alpha, additive */
            switch (dl[1]) {
            case 0:
                if (!(d3d.state & HAL_D3D_ALPHA_BLEND)) {
                    hal_d3d_DisableBlend();
                }
                if (!d3d.has_alpha_test) { /* not in the original: the test that case 1 turns on; the material's
                                              command does it where has_alpha_test is set */
                    d3d.device->lpVtbl->SetRenderState(d3d.device, D3DRENDERSTATE_ALPHATESTENABLE, 0);
                }
                break;
            case 1:
                hal_d3d_EnableBlend();
                /* Not in the original: leaves out the dots that are fully transparent. Blending in software makes
                   even those one step of 16-bit colour darker. has_alpha_test is not asked: the software device
                   says it cannot do the test, but does it. With invert_alpha, 0 is opaque. */
                if (!d3d.invert_alpha) {
                    d3d.device->lpVtbl->SetRenderState(d3d.device, D3DRENDERSTATE_ALPHAFUNC, D3DCMP_GREATER);
                    d3d.device->lpVtbl->SetRenderState(d3d.device, D3DRENDERSTATE_ALPHATESTENABLE, 1);
                }
                break;
            case 2:
                if (!d3d.no_blend_factors) {
                    d3d.device->lpVtbl->SetRenderState(d3d.device, D3DRENDERSTATE_SRCBLEND, D3DBLEND_ONE);
                    d3d.device->lpVtbl->SetRenderState(d3d.device, D3DRENDERSTATE_DESTBLEND, D3DBLEND_ONE);
                    d3d.device->lpVtbl->SetRenderState(d3d.device, D3DRENDERSTATE_ALPHABLENDENABLE, 1);
                }
                break;
            }
            dl += 4;
            break;

        case HAL_DL_TEX_MATERIAL:   /* a material with a texture */
            d3d.cur_texture = hal_d3d_textures[hal_materials[*(ushort *)(dl + 2)].tex_id];
            if (d3d.device->lpVtbl->SetTexture(d3d.device, 0, d3d.cur_texture->texture) == 0) {
                if (d3d.hal_caps.dpcTriCaps.dwTextureAddressCaps & D3DPTADDRESSCAPS_INDEPENDENTUV) {
                    d3d.device->lpVtbl->SetTextureStageState(d3d.device, 0, D3DTSS_ADDRESSU,
                        (d3d.cur_texture->format & HAL_FORMAT_WRAP_U) ? D3DTADDRESS_WRAP : D3DTADDRESS_CLAMP);
                    d3d.device->lpVtbl->SetTextureStageState(d3d.device, 0, D3DTSS_ADDRESSV,
                        (d3d.cur_texture->format & HAL_FORMAT_WRAP_V) ? D3DTADDRESS_WRAP : D3DTADDRESS_CLAMP);
                } else {
                    d3d.device->lpVtbl->SetTextureStageState(d3d.device, 0, D3DTSS_ADDRESS,
                        (d3d.cur_texture->format & (HAL_FORMAT_WRAP_U | HAL_FORMAT_WRAP_V))
                            ? D3DTADDRESS_WRAP : D3DTADDRESS_CLAMP);
                }

                if (d3d.cur_texture->format & HAL_FORMAT_COLORKEY) {
                    if (d3d.has_alpha_test) {
                        d3d.device->lpVtbl->SetRenderState(d3d.device, D3DRENDERSTATE_ALPHAFUNC, D3DCMP_GREATER);
                        d3d.device->lpVtbl->SetRenderState(d3d.device, D3DRENDERSTATE_ALPHATESTENABLE, 1);
                    } else {
                        hal_d3d_EnableBlend();
                        d3d.state |= HAL_D3D_ALPHA_BLEND;
                    }
                } else {
                    if (d3d.has_alpha_test) {
                        d3d.device->lpVtbl->SetRenderState(d3d.device, D3DRENDERSTATE_ALPHAFUNC, D3DCMP_ALWAYS);
                        d3d.device->lpVtbl->SetRenderState(d3d.device, D3DRENDERSTATE_ALPHATESTENABLE, 0);
                    } else {
                        hal_d3d_DisableBlend();
                        d3d.state &= ~HAL_D3D_ALPHA_BLEND;
                    }
                }

                if (d3d.cur_texture->num_mipmaps == 1) {
                    d3d.device->lpVtbl->SetTextureStageState(d3d.device, 0, D3DTSS_MIPFILTER, D3DTFP_NONE);
                } else {
                    d3d.device->lpVtbl->SetTextureStageState(d3d.device, 0, D3DTSS_MIPFILTER, D3DTFP_POINT);
                }

                if (d3d.state & HAL_D3D_BILINEAR) {
                    d3d.u_bias = d3d.cur_texture->u_bias[1];
                    d3d.v_bias = d3d.cur_texture->v_bias[1];
                    d3d.u_scale = d3d.cur_texture->u_scale[1];
                    d3d.v_scale = d3d.cur_texture->v_scale[1];
                } else {
                    d3d.u_bias = d3d.cur_texture->u_bias[0];
                    d3d.v_bias = d3d.cur_texture->v_bias[0];
                    d3d.u_scale = d3d.cur_texture->u_scale[0];
                    d3d.v_scale = d3d.cur_texture->v_scale[0];
                }

                d3d.cur_material = &hal_materials[*(ushort *)(dl + 2)];
                if (d3d.lighting) {
                    hal_SetLightParams(d3d.cur_material);
                }
            }
            dl += 4;
            break;

        case HAL_DL_TEX_COMBINE:   /* how the texture combines with the colour: replaces or modulates it */
            switch (dl[1]) {
            case 0:
                d3d.device->lpVtbl->SetTextureStageState(d3d.device, 0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                d3d.device->lpVtbl->SetTextureStageState(d3d.device, 0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
                if (d3d.cur_texture->format & HAL_FORMAT_COLORKEY) {
                    d3d.device->lpVtbl->SetTextureStageState(d3d.device, 0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                    d3d.device->lpVtbl->SetTextureStageState(d3d.device, 0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
                } else if (dl[2]) {
                    d3d.device->lpVtbl->SetTextureStageState(d3d.device, 0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                    d3d.device->lpVtbl->SetTextureStageState(d3d.device, 0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
                }
                break;
            case 1:
                d3d.device->lpVtbl->SetTextureStageState(d3d.device, 0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                d3d.device->lpVtbl->SetTextureStageState(d3d.device, 0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                d3d.device->lpVtbl->SetTextureStageState(d3d.device, 0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                if (d3d.cur_texture->format & HAL_FORMAT_COLORKEY) {
                    d3d.device->lpVtbl->SetTextureStageState(d3d.device, 0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                    d3d.device->lpVtbl->SetTextureStageState(d3d.device, 0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
                } else if (dl[2]) {
                    if (d3d.cur_texture->format & (HAL_FORMAT_ALPHA | HAL_FORMAT_VALUE_ALPHA | HAL_FORMAT_ALPHA_MAP4
                                                      | HAL_FORMAT_ALPHA_MAP8)) {
                        d3d.device->lpVtbl->SetTextureStageState(d3d.device, 0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                        d3d.device->lpVtbl->SetTextureStageState(d3d.device, 0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                        d3d.device->lpVtbl->SetTextureStageState(d3d.device, 0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                    } else {
                        d3d.device->lpVtbl->SetTextureStageState(d3d.device, 0, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE);
                        d3d.device->lpVtbl->SetTextureStageState(d3d.device, 0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
                    }
                }
                break;
            }
            dl += 4;
            break;

        case HAL_DL_BEGIN_VIEW:   /* a view's start: no lights, black borders and the state every view begins with */
            hal_ResetLights();
            d3d.lighting = 0;
            if (d3d.border_top != 0) {
                hal_d3d_ClearRect(0, 0, hal_screen_width, d3d.border_top);
            }
            if (d3d.border_bottom != 0) {
                hal_d3d_ClearRect(0, hal_display_height - d3d.border_bottom - 1, hal_screen_width, hal_display_height);
            }
            if (d3d.has_zbuffer) {
                d3d.device->lpVtbl->SetRenderState(d3d.device, D3DRENDERSTATE_ZENABLE,
                    (d3d.hal_caps.dpcTriCaps.dwRasterCaps & D3DPRASTERCAPS_WBUFFER) ? D3DZB_USEW : D3DZB_TRUE);
            }
            hal_d3d_SetDepthMode(1, 1);
            d3d.device->lpVtbl->SetRenderState(d3d.device, D3DRENDERSTATE_TEXTUREPERSPECTIVE, 1);
            d3d.device->lpVtbl->SetRenderState(d3d.device, D3DRENDERSTATE_SHADEMODE, D3DSHADE_GOURAUD);
            dl += 4;
            break;

        case HAL_DL_TRI:
            hal_d3d_DrawTriangle(dl);
            dl += 0x20;
            break;

        case HAL_DL_TEX_TRI:
            hal_d3d_DrawTexTriangle(dl);
            dl += 0x38;
            break;

        case HAL_DL_FLAT_TRI:
            /* note: the command has one normal and one colour, but is drawn as a HAL_DL_TRI, with three of
               each: they are read past its two, from the colour and the next command */
            hal_d3d_DrawTriangle(dl);
            dl += 0x14;
            break;

        case HAL_DL_FLAT_TEX_TRI:
            hal_d3d_DrawFlatTexTriangle(dl);
            dl += 0x2c;
            break;

        case HAL_DL_QUAD:
            hal_d3d_DrawQuad(dl);
            dl += 0x28;
            break;

        case HAL_DL_TEX_QUAD:
            hal_d3d_DrawTexQuad(dl);
            dl += 0x48;
            break;

        case HAL_DL_FLAT_QUAD:
            hal_d3d_DrawFlatQuad(dl);
            dl += 0x14;
            break;

        case HAL_DL_FLAT_TEX_QUAD:
            hal_d3d_DrawFlatTexQuad(dl);
            dl += 0x34;
            break;

        case HAL_DL_FLATTEXRECT:
            hal_d3d_DrawFlatTexRect(dl + 0x24, *(float *)(dl + 4), *(float *)(dl + 8), *(float *)(dl + 0xc),
                                    *(float *)(dl + 0x10), *(float *)(dl + 0x14), *(float *)(dl + 0x18),
                                    *(float *)(dl + 0x1c), *(float *)(dl + 0x20));
            dl += 0x28;
            break;

        case HAL_DL_HEIGHTMAP_TILE:
            hal_d3d_DrawHeightMap((hal_hmtile *)(dl + 4), dl[1]);
            dl += 0x34;
            break;

        case HAL_DL_LIGHT:   /* add a light */
            hal_AddLight((hal_light *)(dl + 4), dl[1]);
            dl += 0x5c;
            break;

        case HAL_DL_FREE_LOCAL_LIGHTS:   /* drop the mesh's own lights */
            hal_FreeLocalLights();
            dl += 4;
            break;

        case HAL_DL_LIGHTING:   /* lighting on or off */
            d3d.lighting = dl[1];
            if (d3d.lighting) {
                hal_TransformLights();
            }
            dl += 4;
            break;

        case HAL_DL_LIGHT_MATRIX:   /* the matrix the lights are transformed by */
            hal_SetLightMatrix(*(hal_matrix **)(dl + 4));
            dl += 8;
            break;

        case HAL_DL_NEXT_CHUNK:   /* the chunk's end: go on in the next one */
            chunk = chunk->next;
            dl = chunk->data;
            break;
        }
        /* note: an unknown opcode does not advance dl, and the loop never ends */
    }
}

/* Transforms count positions by hal_d3d_xform into d3d.xverts and projects each into
   d3d.verts; a position is three floats, or three 8.8 fixed-point shorts and a fourth unused. */
void __cdecl hal_d3d_TransformVertices(void *positions, uint count, byte is_float)
{
    hal_xvertex *xvert;
    D3DTLVERTEX *vert;
    uint n;
    float x;
    float y;
    float z;

    /* note: both loops run once before they test, so a count of 0 would run 2^32 times */
    if (is_float) {
        float *pos = positions;

        xvert = d3d.xverts;
        vert = d3d.verts;
        n = count;
        do {
            z = pos[2];
            y = pos[1];
            x = pos[0];
            pos += 3;
            xvert->x = (hal_d3d_xform[0] * x + hal_d3d_xform[1] * y) + (hal_d3d_xform[2] * z + hal_d3d_xform[3]);
            xvert->y = (hal_d3d_xform[4] * x + hal_d3d_xform[5] * y) + (hal_d3d_xform[6] * z + hal_d3d_xform[7]);
            xvert->z = (hal_d3d_xform[8] * x + hal_d3d_xform[9] * y) + (hal_d3d_xform[10] * z + hal_d3d_xform[11]);
            xvert->w = (hal_d3d_xform[12] * x + hal_d3d_xform[15]) + (hal_d3d_xform[13] * y + hal_d3d_xform[14] * z);
            hal_d3d_ProjectVertex(vert, xvert);
            xvert++;
            vert++;
            n--;
        } while (n != 0);
    } else {
        short *pos = positions;

        xvert = d3d.xverts;
        vert = d3d.verts;
        n = count;
        do {
            x = pos[0] * hal_d3d_posscale;
            y = pos[1] * hal_d3d_posscale;
            z = pos[2] * hal_d3d_posscale;
            pos += 4;
            xvert->x = (hal_d3d_xform[0] * x + hal_d3d_xform[1] * y) + (hal_d3d_xform[2] * z + hal_d3d_xform[3]);
            xvert->y = (hal_d3d_xform[4] * x + hal_d3d_xform[5] * y) + (hal_d3d_xform[6] * z + hal_d3d_xform[7]);
            xvert->z = (hal_d3d_xform[8] * x + hal_d3d_xform[9] * y) + (hal_d3d_xform[10] * z + hal_d3d_xform[11]);
            xvert->w = (hal_d3d_xform[12] * x + hal_d3d_xform[15]) + (hal_d3d_xform[13] * y + hal_d3d_xform[14] * z);
            hal_d3d_ProjectVertex(vert, xvert);
            xvert++;
            vert++;
            n--;
        } while (n != 0);
    }
    d3d.vtx_num = count;
}

/* Sets a transformed vertex's clip bits and, when there are none, projects it onto the
   screen and works out its fog. */
void __cdecl hal_d3d_ProjectVertex(D3DTLVERTEX *vert, hal_xvertex *xvert)
{
    int w;
    byte clip;
    float oow;
    float px;
    float py;
    byte fog_alpha;

    w = FLOAT_BITS(xvert->w);
    if (FLOAT_BITS(xvert->z) > FLOAT_BITS(hal_d3d_one)) {
        clip = 1;
    } else if (FLOAT_BITS(xvert->z) < 0) {
        clip = 0x20;
    } else {
        clip = 0;
    }
    /* note: a vertex before the near plane is not tested against the four sides */
    if (clip != 0x20) {
        if (FLOAT_BITS(xvert->x) > w) {
            clip |= 2;
        } else if (NEG_FLOAT_BITS(xvert->x) > w) {
            clip |= 4;
        }
        if (FLOAT_BITS(xvert->y) > w) {
            clip |= 8;
        } else if (NEG_FLOAT_BITS(xvert->y) > w) {
            clip |= 0x10;
        }
    }
    xvert->clip = clip;
    if (clip != 0) {
        return;
    }

    oow = hal_d3d_one / xvert->w;
    px = oow * xvert->x;
    py = oow * xvert->y;
    xvert->px = px;
    xvert->py = py;
    vert->field_0x0.sx = px * d3d.scale_x + d3d.center_x;
    vert->field_0x4.sy = py * d3d.scale_y + d3d.center_y;
    if (d3d.state & HAL_D3D_FIXED_DEPTH) {
        vert->field_0xc.rhw = d3d.fixed_rhw;
        vert->field_0x8.sz = d3d.fixed_z;
    } else {
        vert->field_0xc.rhw = oow;
        vert->field_0x8.sz = xvert->z;
    }
    xvert->oow = oow;

    if ((d3d.state & HAL_D3D_FOG) && d3d.vertex_fog) {
        if (FLOAT_BITS(d3d.fog_start_z) > FLOAT_BITS(vert->field_0x8.sz)) {
            fog_alpha = 0xff;
        } else if (FLOAT_BITS(d3d.fog_end_z) < FLOAT_BITS(vert->field_0x8.sz)) {
            fog_alpha = 0;
        } else {
            fog_alpha = (byte)lrintf(hal_d3d_maxalpha
                                     - (vert->field_0x8.sz - d3d.fog_start_z) * d3d.fog_scale);
        }
        COLOR_BYTES(vert->field_0x14.specular)[3] = fog_alpha;
    }
}

/* Draws a textured rectangle of one colour on the screen, clipped to it at one edge per
   axis. */
void __fastcall hal_d3d_DrawFlatTexRect(uchar *color, float x1, float y1, float x2, float y2,
                                        float u0, float v0, float u1, float v1)
{
    float x_max;
    float y_max;
    int i;

    /* note: a rectangle that passes the left edge is not clipped at the right one, nor one that
       passes the top at the bottom */
    if (x1 < 0.0f) {
        if (x2 < 0.0f) {
            return;
        }
        u0 = (u1 - u0) * (1.0f - x2 / (x2 - x1)) + u0;
        x1 = 0.0f;
    } else {
        x_max = hal_screen_width;
        if (x2 > x_max) {
            if (x1 > x_max) {
                return;
            }
            u1 = (u1 - u0) * (x_max - x1) / (x2 - x1) + u0;
            x2 = x_max;
        }
    }
    if (y1 < 0.0f) {
        if (y2 < 0.0f) {
            return;
        }
        v0 = (v1 - v0) * (1.0f - y2 / (y2 - y1)) + v0;
        y1 = 0.0f;
    } else {
        y_max = hal_screen_height;
        if (y2 > y_max) {
            if (y1 > y_max) {
                return;
            }
            v1 = (v1 - v0) * (y_max - y1) / (y2 - y1) + v0;
            y2 = y_max;
        }
    }

    hal_d3d_rectverts[0].field_0x0.sx = x1;
    hal_d3d_rectverts[1].field_0x0.sx = x2;
    hal_d3d_rectverts[2].field_0x0.sx = x2;
    hal_d3d_rectverts[3].field_0x0.sx = x1;
    hal_d3d_rectverts[1].field_0x4.sy = hal_d3d_rectverts[0].field_0x4.sy = hal_border_top + y1;
    hal_d3d_rectverts[3].field_0x4.sy = hal_d3d_rectverts[2].field_0x4.sy = hal_border_top + y2;
    hal_d3d_rectverts[3].field_0x18.tu = hal_d3d_rectverts[0].field_0x18.tu = (d3d.u_bias + u0) * d3d.u_scale;
    hal_d3d_rectverts[1].field_0x1c.tv = hal_d3d_rectverts[0].field_0x1c.tv = (d3d.v_bias + v0) * d3d.v_scale;
    hal_d3d_rectverts[2].field_0x18.tu = hal_d3d_rectverts[1].field_0x18.tu = (d3d.u_bias + u1) * d3d.u_scale;
    hal_d3d_rectverts[3].field_0x1c.tv = hal_d3d_rectverts[2].field_0x1c.tv = (d3d.v_bias + v1) * d3d.v_scale;
    for (i = 0; i < 4; i++) {
        hal_d3d_rectverts[i].field_0x8.sz = d3d.fixed_z;
        hal_d3d_rectverts[i].field_0xc.rhw = d3d.fixed_rhw;
    }

    COLOR_BYTES(hal_d3d_rectverts[1].field_0x10.color)[2] =
        COLOR_BYTES(hal_d3d_rectverts[2].field_0x10.color)[2] =
        COLOR_BYTES(hal_d3d_rectverts[3].field_0x10.color)[2] =
        COLOR_BYTES(hal_d3d_rectverts[0].field_0x10.color)[2] = color[0];
    COLOR_BYTES(hal_d3d_rectverts[1].field_0x10.color)[1] =
        COLOR_BYTES(hal_d3d_rectverts[2].field_0x10.color)[1] =
        COLOR_BYTES(hal_d3d_rectverts[3].field_0x10.color)[1] =
        COLOR_BYTES(hal_d3d_rectverts[0].field_0x10.color)[1] = color[1];
    COLOR_BYTES(hal_d3d_rectverts[1].field_0x10.color)[0] =
        COLOR_BYTES(hal_d3d_rectverts[2].field_0x10.color)[0] =
        COLOR_BYTES(hal_d3d_rectverts[3].field_0x10.color)[0] =
        COLOR_BYTES(hal_d3d_rectverts[0].field_0x10.color)[0] = color[2];
    COLOR_BYTES(hal_d3d_rectverts[1].field_0x10.color)[3] =
        COLOR_BYTES(hal_d3d_rectverts[2].field_0x10.color)[3] =
        COLOR_BYTES(hal_d3d_rectverts[3].field_0x10.color)[3] =
        COLOR_BYTES(hal_d3d_rectverts[0].field_0x10.color)[3] = d3d.invert_alpha ? 0xff - color[3] : color[3];

    d3d.device->lpVtbl->DrawPrimitive(d3d.device, D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, hal_d3d_rectverts, 4,
                                          DRAW_FLAGS);
}

/* Draws an untextured triangle from its display-list command: the flags at +4, the three
   vertex indices at +8, the normals' indices at +0xe and the colours at +0x14. */
void __fastcall hal_d3d_DrawTriangle(uchar *cmd)
{
    ushort *positions = (ushort *)(cmd + 8);
    D3DTLVERTEX *verts[3];

    verts[0] = &d3d.verts[positions[0]];
    verts[1] = &d3d.verts[positions[1]];
    verts[2] = &d3d.verts[positions[2]];
    hal_d3d_SetVertexColors(verts, cmd + 0x14, *(uint *)(cmd + 4), positions, (ushort *)(cmd + 0xe));
    hal_d3d_DrawIndexedTriangle(positions[0], positions[1], positions[2], 0, 1);
}

/* Draws the triangle of three transformed vertices, through the clipper where one of them
   is outside the view and not at all where all three are outside the same plane. */
void __fastcall hal_d3d_DrawIndexedTriangle(ushort v0, ushort v1, ushort v2, byte textured, byte colored)
{
    hal_xvertex *xvert0 = &d3d.xverts[v0];
    hal_xvertex *xvert1 = &d3d.xverts[v1];
    hal_xvertex *xvert2 = &d3d.xverts[v2];

    hal_tri_num++;
    if (xvert0->clip | xvert1->clip | xvert2->clip) {
        if (!(xvert0->clip & xvert1->clip & xvert2->clip)) {
            hal_d3d_cliplist_a[0] = v0;
            hal_d3d_cliplist_a[1] = v1;
            hal_d3d_cliplist_a[2] = v2;
            hal_d3d_DrawClippedPolygon(textured, colored);
        }
        return;
    }

    hal_d3d_primverts[0] = d3d.verts[v0];
    hal_d3d_primverts[1] = d3d.verts[v1];
    hal_d3d_primverts[2] = d3d.verts[v2];
    if (textured) {
        hal_d3d_primverts[0].field_0x18.tu = (d3d.u_bias + xvert0->s) * d3d.u_scale;
        hal_d3d_primverts[0].field_0x1c.tv = (d3d.v_bias + xvert0->t) * d3d.v_scale;
        hal_d3d_primverts[1].field_0x18.tu = (d3d.u_bias + xvert1->s) * d3d.u_scale;
        hal_d3d_primverts[1].field_0x1c.tv = (d3d.v_bias + xvert1->t) * d3d.v_scale;
        hal_d3d_primverts[2].field_0x18.tu = (d3d.u_bias + xvert2->s) * d3d.u_scale;
        hal_d3d_primverts[2].field_0x1c.tv = (d3d.v_bias + xvert2->t) * d3d.v_scale;
    }
    if (!colored) {
        hal_d3d_primverts[0].field_0x10.color = d3d.const_color;
        hal_d3d_primverts[1].field_0x10.color = d3d.const_color;
        hal_d3d_primverts[2].field_0x10.color = d3d.const_color;
    }
    d3d.device->lpVtbl->DrawPrimitive(d3d.device, D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, hal_d3d_primverts, 3,
                                          DRAW_FLAGS);
}

/* The bytes of a packed D3DCOLOR. */
#ifndef HAL_D3D_COLOR_BYTES
#define HAL_D3D_COLOR_BYTES(packed) ((uchar *)&(packed))
#define HAL_D3D_BLUE 0
#define HAL_D3D_GREEN 1
#define HAL_D3D_RED 2
#define HAL_D3D_ALPHA 3
#endif

/* Clips the polygon that hal_d3d_cliplist_a's first three entries name against the six clip planes and draws what is
   left as a triangle fan. Each plane reads one of the two index lists and writes the other. */
void __fastcall hal_d3d_DrawClippedPolygon(byte textured, byte colored)
{
    int vtx = d3d.vtx_num;
    int *src_list;
    int *dst_list;
    int num;
    int plane;
    int i;

    hal_d3d_cliplist_a[3] = -1;
    plane = 0;
    do {
        byte planebit = hal_d3d_clipbits[plane];
        int *src;
        int *dst;
        D3DTLVERTEX *cur_v;
        hal_xvertex *xcur;

        if (plane & 1) {
            src_list = hal_d3d_cliplist_b;
            dst_list = hal_d3d_cliplist_a;
        } else {
            src_list = hal_d3d_cliplist_a;
            dst_list = hal_d3d_cliplist_b;
        }
        if (src_list[0] == -1) {
            return;
        }
        num = 0;
        src = src_list;
        dst = dst_list;
        cur_v = &d3d.verts[src_list[0]];
        xcur = &d3d.xverts[src_list[0]];
        do {
            D3DTLVERTEX *next_v;
            hal_xvertex *xnext;

            if ((xcur->clip & planebit) == 0) {
                *dst++ = *src;
                num++;
            }
            src++;
            if (*src == -1) {
                next_v = &d3d.verts[src_list[0]];
                xnext = &d3d.xverts[src_list[0]];
            } else {
                next_v = &d3d.verts[*src];
                xnext = &d3d.xverts[*src];
            }
            if ((xnext->clip ^ xcur->clip) & planebit) {
                D3DTLVERTEX *vert = &d3d.verts[vtx];
                hal_xvertex *xvert = &d3d.xverts[vtx];
                D3DTLVERTEX *inside_v;
                D3DTLVERTEX *outside_v;
                hal_xvertex *inside;
                hal_xvertex *outside;
                float t;

                *dst++ = vtx;
                num++;
                vtx++;
                if (xcur->clip & planebit) {
                    inside_v = next_v;
                    inside = xnext;
                    outside_v = cur_v;
                    outside = xcur;
                } else {
                    inside_v = cur_v;
                    inside = xcur;
                    outside_v = next_v;
                    outside = xnext;
                }
                /* note: t would stay unset for any other bit; hal_d3d_clipbits holds these six */
                switch (planebit) {
                case 0x01:
                    t = (1.0f - inside->z) / (outside->z - inside->z);
                    xvert->x = (outside->x - inside->x) * t + inside->x;
                    xvert->y = (outside->y - inside->y) * t + inside->y;
                    xvert->z = 1.0f;
                    xvert->w = (outside->w - inside->w) * t + inside->w;
                    break;
                case 0x02:
                    t = (inside->w - inside->x) / ((outside->x - inside->x) - (outside->w - inside->w));
                    xvert->w = (outside->w - inside->w) * t + inside->w;
                    xvert->x = xvert->w;
                    xvert->y = (outside->y - inside->y) * t + inside->y;
                    xvert->z = (outside->z - inside->z) * t + inside->z;
                    break;
                case 0x04:
                    t = (inside->w + inside->x) / ((inside->x - outside->x) - (outside->w - inside->w));
                    xvert->w = (outside->w - inside->w) * t + inside->w;
                    xvert->x = -xvert->w;
                    xvert->y = (outside->y - inside->y) * t + inside->y;
                    xvert->z = (outside->z - inside->z) * t + inside->z;
                    break;
                case 0x08:
                    t = (inside->w - inside->y) / ((outside->y - inside->y) - (outside->w - inside->w));
                    xvert->x = (outside->x - inside->x) * t + inside->x;
                    xvert->w = (outside->w - inside->w) * t + inside->w;
                    xvert->y = xvert->w;
                    xvert->z = (outside->z - inside->z) * t + inside->z;
                    break;
                case 0x10:
                    t = (inside->w + inside->y) / ((inside->y - outside->y) - (outside->w - inside->w));
                    xvert->x = (outside->x - inside->x) * t + inside->x;
                    xvert->w = (outside->w - inside->w) * t + inside->w;
                    xvert->y = -xvert->w;
                    xvert->z = (outside->z - inside->z) * t + inside->z;
                    break;
                case 0x20:
                    t = -inside->z / (outside->z - inside->z);
                    xvert->x = (outside->x - inside->x) * t + inside->x;
                    xvert->y = (outside->y - inside->y) * t + inside->y;
                    xvert->z = 0.0f;
                    xvert->w = (outside->w - inside->w) * t + inside->w;
                    break;
                }
                if (colored) {
                    uchar *in_color = HAL_D3D_COLOR_BYTES(inside_v->field_0x10.color);
                    uchar *out_color = HAL_D3D_COLOR_BYTES(outside_v->field_0x10.color);
                    uchar *color = HAL_D3D_COLOR_BYTES(vert->field_0x10.color);
                    int dr;
                    int dg;
                    int db;
                    int da;

                    da = lrint((double)(out_color[HAL_D3D_ALPHA] - in_color[HAL_D3D_ALPHA]) * t);
                    dr = lrint((double)(out_color[HAL_D3D_RED] - in_color[HAL_D3D_RED]) * t);
                    dg = lrint((double)(out_color[HAL_D3D_GREEN] - in_color[HAL_D3D_GREEN]) * t);
                    db = lrint((double)(out_color[HAL_D3D_BLUE] - in_color[HAL_D3D_BLUE]) * t);
                    color[HAL_D3D_RED] = (uchar)(in_color[HAL_D3D_RED] + dr);
                    color[HAL_D3D_GREEN] = (uchar)(in_color[HAL_D3D_GREEN] + dg);
                    color[HAL_D3D_BLUE] = (uchar)(in_color[HAL_D3D_BLUE] + db);
                    color[HAL_D3D_ALPHA] = (uchar)(in_color[HAL_D3D_ALPHA] + da);
                }
                if (textured) {
                    xvert->s = (outside->s - inside->s) * t + inside->s;
                    xvert->t = (outside->t - inside->t) * t + inside->t;
                }
                hal_d3d_ProjectVertex(vert, xvert);
            }
            cur_v = next_v;
            xcur = xnext;
        } while (*src != -1);
        dst_list[num] = -1;
        plane++;
    } while (plane < 6);

    if (num == 0) {
        return;
    }
    if (textured) {
        for (i = 0; i < num; i++) {
            D3DTLVERTEX *vert = &d3d.verts[dst_list[i]];
            hal_xvertex *xvert = &d3d.xverts[dst_list[i]];

            vert->field_0x18.tu = (d3d.u_bias + xvert->s) * d3d.u_scale;
            vert->field_0x1c.tv = (d3d.v_bias + xvert->t) * d3d.v_scale;
            if (!colored) {
                d3d.verts[dst_list[i]].field_0x10.color = d3d.const_color;
            }
        }
    } else if (!colored) {
        for (i = 0; i < num; i++) {
            d3d.verts[dst_list[i]].field_0x10.color = d3d.const_color;
        }
    }
    for (i = 0; i < num; i++) {
        hal_d3d_clipverts[i] = d3d.verts[dst_list[i]];
    }
    d3d.device->lpVtbl->DrawPrimitive(d3d.device, D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, hal_d3d_clipverts, num,
                                          HAL_D3D_DRAW_FLAGS);
}

/* Sets the diffuse colour of a face's three or four vertices: from the lights when the face is lit, else from the
   command's own colours, whose alpha is taken only for a transparent face. */
void __fastcall hal_d3d_SetVertexColors(D3DTLVERTEX **verts, uchar *vertex_colors, uint flags, ushort *positions,
                                        ushort *normals)
{
    float lit_colors[4][4];
    int i;

    if (d3d.lighting && (flags & HAL_FACE_LIT)) {
        hal_LightVertices(lit_colors[0], positions, vertex_colors, normals, flags);
        if (d3d.invert_alpha) {
            for (i = ((flags & HAL_FACE_QUAD) | 0x10) >> 3; i >= 0; i--) {
                HAL_D3D_COLOR_BYTES(verts[i]->field_0x10.color)[HAL_D3D_RED] = (uchar)(int)lit_colors[i][0];
                HAL_D3D_COLOR_BYTES(verts[i]->field_0x10.color)[HAL_D3D_GREEN] = (uchar)(int)lit_colors[i][1];
                HAL_D3D_COLOR_BYTES(verts[i]->field_0x10.color)[HAL_D3D_BLUE] = (uchar)(int)lit_colors[i][2];
                HAL_D3D_COLOR_BYTES(verts[i]->field_0x10.color)[HAL_D3D_ALPHA] =
                    (uchar)(int)(255.0f - lit_colors[i][3]);
            }
        } else {
            for (i = ((flags & HAL_FACE_QUAD) | 0x10) >> 3; i >= 0; i--) {
                HAL_D3D_COLOR_BYTES(verts[i]->field_0x10.color)[HAL_D3D_RED] = (uchar)(int)lit_colors[i][0];
                HAL_D3D_COLOR_BYTES(verts[i]->field_0x10.color)[HAL_D3D_GREEN] = (uchar)(int)lit_colors[i][1];
                HAL_D3D_COLOR_BYTES(verts[i]->field_0x10.color)[HAL_D3D_BLUE] = (uchar)(int)lit_colors[i][2];
                HAL_D3D_COLOR_BYTES(verts[i]->field_0x10.color)[HAL_D3D_ALPHA] = (uchar)(int)lit_colors[i][3];
            }
        }
    } else if (flags & HAL_FACE_QUAD) {
        if (flags & HAL_FACE_TRANSPARENT) {
            if (d3d.invert_alpha) {
                HAL_D3D_COLOR_BYTES(verts[0]->field_0x10.color)[HAL_D3D_ALPHA] = (uchar)(255 - vertex_colors[3]);
                HAL_D3D_COLOR_BYTES(verts[1]->field_0x10.color)[HAL_D3D_ALPHA] = (uchar)(255 - vertex_colors[7]);
                HAL_D3D_COLOR_BYTES(verts[2]->field_0x10.color)[HAL_D3D_ALPHA] = (uchar)(255 - vertex_colors[11]);
                HAL_D3D_COLOR_BYTES(verts[3]->field_0x10.color)[HAL_D3D_ALPHA] = (uchar)(255 - vertex_colors[15]);
            } else {
                HAL_D3D_COLOR_BYTES(verts[0]->field_0x10.color)[HAL_D3D_ALPHA] = vertex_colors[3];
                HAL_D3D_COLOR_BYTES(verts[1]->field_0x10.color)[HAL_D3D_ALPHA] = vertex_colors[7];
                HAL_D3D_COLOR_BYTES(verts[2]->field_0x10.color)[HAL_D3D_ALPHA] = vertex_colors[11];
                HAL_D3D_COLOR_BYTES(verts[3]->field_0x10.color)[HAL_D3D_ALPHA] = vertex_colors[15];
            }
        }
        HAL_D3D_COLOR_BYTES(verts[0]->field_0x10.color)[HAL_D3D_RED] = vertex_colors[0];
        HAL_D3D_COLOR_BYTES(verts[0]->field_0x10.color)[HAL_D3D_GREEN] = vertex_colors[1];
        HAL_D3D_COLOR_BYTES(verts[0]->field_0x10.color)[HAL_D3D_BLUE] = vertex_colors[2];
        HAL_D3D_COLOR_BYTES(verts[1]->field_0x10.color)[HAL_D3D_RED] = vertex_colors[4];
        HAL_D3D_COLOR_BYTES(verts[1]->field_0x10.color)[HAL_D3D_GREEN] = vertex_colors[5];
        HAL_D3D_COLOR_BYTES(verts[1]->field_0x10.color)[HAL_D3D_BLUE] = vertex_colors[6];
        HAL_D3D_COLOR_BYTES(verts[2]->field_0x10.color)[HAL_D3D_RED] = vertex_colors[8];
        HAL_D3D_COLOR_BYTES(verts[2]->field_0x10.color)[HAL_D3D_GREEN] = vertex_colors[9];
        HAL_D3D_COLOR_BYTES(verts[2]->field_0x10.color)[HAL_D3D_BLUE] = vertex_colors[10];
        HAL_D3D_COLOR_BYTES(verts[3]->field_0x10.color)[HAL_D3D_RED] = vertex_colors[12];
        HAL_D3D_COLOR_BYTES(verts[3]->field_0x10.color)[HAL_D3D_GREEN] = vertex_colors[13];
        HAL_D3D_COLOR_BYTES(verts[3]->field_0x10.color)[HAL_D3D_BLUE] = vertex_colors[14];
    } else {
        if (flags & HAL_FACE_TRANSPARENT) {
            if (d3d.invert_alpha) {
                HAL_D3D_COLOR_BYTES(verts[0]->field_0x10.color)[HAL_D3D_ALPHA] = (uchar)(255 - vertex_colors[3]);
                HAL_D3D_COLOR_BYTES(verts[1]->field_0x10.color)[HAL_D3D_ALPHA] = (uchar)(255 - vertex_colors[7]);
                HAL_D3D_COLOR_BYTES(verts[2]->field_0x10.color)[HAL_D3D_ALPHA] = (uchar)(255 - vertex_colors[11]);
            } else {
                HAL_D3D_COLOR_BYTES(verts[0]->field_0x10.color)[HAL_D3D_ALPHA] = vertex_colors[3];
                HAL_D3D_COLOR_BYTES(verts[1]->field_0x10.color)[HAL_D3D_ALPHA] = vertex_colors[7];
                HAL_D3D_COLOR_BYTES(verts[2]->field_0x10.color)[HAL_D3D_ALPHA] = vertex_colors[11];
            }
        }
        HAL_D3D_COLOR_BYTES(verts[0]->field_0x10.color)[HAL_D3D_RED] = vertex_colors[0];
        HAL_D3D_COLOR_BYTES(verts[0]->field_0x10.color)[HAL_D3D_GREEN] = vertex_colors[1];
        HAL_D3D_COLOR_BYTES(verts[0]->field_0x10.color)[HAL_D3D_BLUE] = vertex_colors[2];
        HAL_D3D_COLOR_BYTES(verts[1]->field_0x10.color)[HAL_D3D_RED] = vertex_colors[4];
        HAL_D3D_COLOR_BYTES(verts[1]->field_0x10.color)[HAL_D3D_GREEN] = vertex_colors[5];
        HAL_D3D_COLOR_BYTES(verts[1]->field_0x10.color)[HAL_D3D_BLUE] = vertex_colors[6];
        HAL_D3D_COLOR_BYTES(verts[2]->field_0x10.color)[HAL_D3D_RED] = vertex_colors[8];
        HAL_D3D_COLOR_BYTES(verts[2]->field_0x10.color)[HAL_D3D_GREEN] = vertex_colors[9];
        HAL_D3D_COLOR_BYTES(verts[2]->field_0x10.color)[HAL_D3D_BLUE] = vertex_colors[10];
    }
}

/* Draws a textured triangle command with a colour for each vertex. */
void __fastcall hal_d3d_DrawTexTriangle(uchar *cmd)
{
    hal_dl_textri *tri = (hal_dl_textri *)cmd;
    D3DTLVERTEX *verts[3];
    int i;

    verts[0] = &d3d.verts[tri->verts[0]];
    verts[1] = &d3d.verts[tri->verts[1]];
    verts[2] = &d3d.verts[tri->verts[2]];
    hal_d3d_SetVertexColors(verts, (uchar *)tri->colors, tri->flags, tri->verts, tri->normals);
    for (i = 0; i < 3; i++) {
        hal_xvertex *xvert = &d3d.xverts[tri->verts[i]];

        xvert->s = tri->uvs[i * 2];
        xvert->t = tri->uvs[i * 2 + 1];
    }
    hal_d3d_DrawIndexedTriangle(tri->verts[0], tri->verts[1], tri->verts[2], true, true);
}

/* Draws a textured triangle command with one colour. */
void __fastcall hal_d3d_DrawFlatTexTriangle(uchar *cmd)
{
    hal_dl_flattextri *tri = (hal_dl_flattextri *)cmd;
    int i;

    hal_d3d_SetConstantColor((uchar *)&tri->color, tri->flags, tri->verts, &tri->normal);
    for (i = 0; i < 3; i++) {
        hal_xvertex *xvert = &d3d.xverts[tri->verts[i]];

        xvert->s = tri->uvs[i * 2];
        xvert->t = tri->uvs[i * 2 + 1];
    }
    hal_d3d_DrawIndexedTriangle(tri->verts[0], tri->verts[1], tri->verts[2], true, false);
}

/* Sets the constant colour of a flat-shaded face: from the lights when the face is lit, else from the command's own
   colour. */
void __fastcall hal_d3d_SetConstantColor(uchar *vertex_colors, uint flags, ushort *positions, ushort *normals)
{
    float lit_color[4];

    if (d3d.lighting && (flags & HAL_FACE_LIT)) {
        hal_LightVertices(lit_color, positions, vertex_colors, normals, flags);
        HAL_D3D_COLOR_BYTES(d3d.const_color)[HAL_D3D_RED] = (uchar)(int)lit_color[0];
        HAL_D3D_COLOR_BYTES(d3d.const_color)[HAL_D3D_GREEN] = (uchar)(int)lit_color[1];
        HAL_D3D_COLOR_BYTES(d3d.const_color)[HAL_D3D_BLUE] = (uchar)(int)lit_color[2];
        if (d3d.invert_alpha) {
            HAL_D3D_COLOR_BYTES(d3d.const_color)[HAL_D3D_ALPHA] = (uchar)(255 - (int)lit_color[3]);
        } else {
            HAL_D3D_COLOR_BYTES(d3d.const_color)[HAL_D3D_ALPHA] = (uchar)(int)lit_color[3];
        }
    } else {
        HAL_D3D_COLOR_BYTES(d3d.const_color)[HAL_D3D_RED] = vertex_colors[0];
        HAL_D3D_COLOR_BYTES(d3d.const_color)[HAL_D3D_GREEN] = vertex_colors[1];
        HAL_D3D_COLOR_BYTES(d3d.const_color)[HAL_D3D_BLUE] = vertex_colors[2];
        if (d3d.invert_alpha) {
            HAL_D3D_COLOR_BYTES(d3d.const_color)[HAL_D3D_ALPHA] = (uchar)(int)(255.0f - (float)vertex_colors[3]);
        } else {
            HAL_D3D_COLOR_BYTES(d3d.const_color)[HAL_D3D_ALPHA] = vertex_colors[3];
        }
    }
}

/* Draws an untextured quad command with a colour for each vertex. */
void __fastcall hal_d3d_DrawQuad(uchar *cmd)
{
    hal_dl_quad *quad = (hal_dl_quad *)cmd;
    D3DTLVERTEX *verts[4];

    verts[0] = &d3d.verts[quad->verts[0]];
    verts[1] = &d3d.verts[quad->verts[1]];
    verts[2] = &d3d.verts[quad->verts[2]];
    verts[3] = &d3d.verts[quad->verts[3]];
    hal_d3d_SetVertexColors(verts, (uchar *)quad->colors, quad->flags, quad->verts, quad->normals);
    hal_d3d_DrawIndexedQuad(quad->verts[0], quad->verts[1], quad->verts[2], quad->verts[3], false, true);
}

/* Draws one quad of the vertex buffers by index: whole where no vertex is clipped, as two clipped triangles where one
   is, and not at all where all four lie outside the same plane. */
void __fastcall hal_d3d_DrawIndexedQuad(ushort v0, ushort v1, ushort v2, ushort v3, byte textured, byte colored)
{
    hal_xvertex *x0 = &d3d.xverts[v0];
    hal_xvertex *x1 = &d3d.xverts[v1];
    hal_xvertex *x2 = &d3d.xverts[v2];
    hal_xvertex *x3 = &d3d.xverts[v3];

    hal_tri_num += 2;
    if ((x3->clip | x2->clip | x1->clip | x0->clip) == 0) {
        hal_d3d_primverts[0] = d3d.verts[v0];
        hal_d3d_primverts[1] = d3d.verts[v1];
        hal_d3d_primverts[2] = d3d.verts[v2];
        hal_d3d_primverts[3] = d3d.verts[v3];
        if (textured) {
            hal_d3d_primverts[0].field_0x18.tu = (d3d.u_bias + x0->s) * d3d.u_scale;
            hal_d3d_primverts[0].field_0x1c.tv = (d3d.v_bias + x0->t) * d3d.v_scale;
            hal_d3d_primverts[1].field_0x18.tu = (d3d.u_bias + x1->s) * d3d.u_scale;
            hal_d3d_primverts[1].field_0x1c.tv = (d3d.v_bias + x1->t) * d3d.v_scale;
            hal_d3d_primverts[2].field_0x18.tu = (d3d.u_bias + x2->s) * d3d.u_scale;
            hal_d3d_primverts[2].field_0x1c.tv = (d3d.v_bias + x2->t) * d3d.v_scale;
            hal_d3d_primverts[3].field_0x18.tu = (d3d.u_bias + x3->s) * d3d.u_scale;
            hal_d3d_primverts[3].field_0x1c.tv = (d3d.v_bias + x3->t) * d3d.v_scale;
        }
        if (!colored) {
            hal_d3d_primverts[0].field_0x10.color = d3d.const_color;
            hal_d3d_primverts[1].field_0x10.color = d3d.const_color;
            hal_d3d_primverts[2].field_0x10.color = d3d.const_color;
            hal_d3d_primverts[3].field_0x10.color = d3d.const_color;
        }
        d3d.device->lpVtbl->DrawPrimitive(d3d.device, D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, hal_d3d_primverts, 4,
                                              HAL_D3D_DRAW_FLAGS);
    } else if ((x3->clip & x2->clip & x1->clip & x0->clip) == 0) {
        hal_d3d_cliplist_a[0] = v0;
        hal_d3d_cliplist_a[1] = v1;
        hal_d3d_cliplist_a[2] = v2;
        hal_d3d_DrawClippedPolygon(textured, colored);
        hal_d3d_cliplist_a[0] = v0;
        hal_d3d_cliplist_a[1] = v2;
        hal_d3d_cliplist_a[2] = v3;
        hal_d3d_DrawClippedPolygon(textured, colored);
    }
}

/* Draws an untextured quad command with one colour. */
void __fastcall hal_d3d_DrawFlatQuad(uchar *cmd)
{
    hal_dl_flatquad *quad = (hal_dl_flatquad *)cmd;

    hal_d3d_SetConstantColor((uchar *)&quad->color, quad->flags, quad->verts, &quad->normal);
    hal_d3d_DrawIndexedQuad(quad->verts[0], quad->verts[1], quad->verts[2], quad->verts[3], false, false);
}

/* Draws a textured quad command with a colour for each vertex. */
void __fastcall hal_d3d_DrawTexQuad(uchar *cmd)
{
    hal_dl_texquad *quad = (hal_dl_texquad *)cmd;
    D3DTLVERTEX *verts[4];
    int i;

    verts[0] = &d3d.verts[quad->verts[0]];
    verts[1] = &d3d.verts[quad->verts[1]];
    verts[2] = &d3d.verts[quad->verts[2]];
    verts[3] = &d3d.verts[quad->verts[3]];
    hal_d3d_SetVertexColors(verts, (uchar *)quad->colors, quad->flags, quad->verts, quad->normals);
    for (i = 0; i < 4; i++) {
        hal_xvertex *xvert = &d3d.xverts[quad->verts[i]];

        xvert->s = quad->uvs[i * 2];
        xvert->t = quad->uvs[i * 2 + 1];
    }
    hal_d3d_DrawIndexedQuad(quad->verts[0], quad->verts[1], quad->verts[2], quad->verts[3], true, true);
}

/* Draws a textured quad command with one colour. */
void __fastcall hal_d3d_DrawFlatTexQuad(uchar *cmd)
{
    hal_dl_flattexquad *quad = (hal_dl_flattexquad *)cmd;
    int i;

    hal_d3d_SetConstantColor((uchar *)&quad->color, quad->flags, quad->verts, &quad->normal);
    for (i = 0; i < 4; i++) {
        hal_xvertex *xvert = &d3d.xverts[quad->verts[i]];

        xvert->s = quad->uvs[i * 2];
        xvert->t = quad->uvs[i * 2 + 1];
    }
    hal_d3d_DrawIndexedQuad(quad->verts[0], quad->verts[1], quad->verts[2], quad->verts[3], true, false);
}

/* Draws one height-map patch: builds and transforms its grid, sorts two triangles for each cell by depth, adds the
   triangles that close the gaps to neighbours of another detail level, and draws the list. */
void __fastcall hal_d3d_DrawHeightMap(hal_hmtile *tile, byte textured)
{
    float fracs[5];
    uint count;
    int idx;
    int row;
    int col;
    int i;
    int x;
    int y;

    for (i = 0; i < 5; i++) {
        fracs[i] = (float)tile->blends[i] * (1.0f / 65536.0f);
    }
    hal_hm_BuildGrid(tile->heights, tile->colors, tile->lods, fracs, tile->color_shift, tile->size);
    count = hal_hm_BuildPoints(tile->step, (float)tile->x * (1.0f / 256.0f), (float)tile->y * (1.0f / 256.0f),
                               (float)tile->z * (1.0f / 256.0f));
    hal_d3d_TransformVertices(hal_hm_points, count, true);

    idx = 0;
    for (y = hal_hm_dim - 1; y >= 0; y--) {
        for (x = 0; x < hal_hm_dim; x++) {
            uchar *color = HAL_D3D_COLOR_BYTES(d3d.verts[idx].field_0x10.color);
            int r;
            int g;
            int b;
            int a;

            a = lrintf(hal_hm_colors[idx].a);
            b = lrintf(hal_hm_colors[idx].b);
            g = lrintf(hal_hm_colors[idx].g);
            r = lrintf(hal_hm_colors[idx].r);
            color[HAL_D3D_ALPHA] = (uchar)a;
            color[HAL_D3D_BLUE] = (uchar)b;
            color[HAL_D3D_GREEN] = (uchar)g;
            color[HAL_D3D_RED] = (uchar)r;
            if (textured) {
                hal_xvertex *xvert = &d3d.xverts[idx];

                xvert->s = ((float)x / (float)(hal_hm_dim - 1) + d3d.u_bias) * d3d.u_scale;
                xvert->t = ((float)y / (float)(hal_hm_dim - 1) + d3d.v_bias) * d3d.v_scale;
            }
            idx++;
        }
    }

    hal_d3d_sorttri_order = ~tile->flags & 1;
    hal_d3d_sorttri_cur = -1;
    hal_d3d_sorttri_num = 0;
    for (row = 0; row < hal_hm_dim - 1; row++) {
        for (col = 0; col < hal_hm_dim - 1; col++) {
            idx = hal_hm_dim * row + col;
            hal_d3d_AddSortedTriangle(idx, idx + 1, hal_hm_dim + idx + 1, false);
            hal_d3d_AddSortedTriangle(idx, hal_hm_dim + idx + 1, hal_hm_dim + idx, false);
        }
    }
    if (tile->lods[0] != tile->lods[3]) {
        for (i = 1; i < hal_hm_dim - 1; i += 2) {
            hal_d3d_AddSortedTriangle(i - 1, i + 1, i, true);
        }
    }
    if (tile->lods[0] != tile->lods[4]) {
        idx = (hal_hm_dim - 1) * hal_hm_dim + 1;
        for (i = 1; i < hal_hm_dim - 1; i += 2) {
            hal_d3d_AddSortedTriangle(idx, idx + 1, idx - 1, true);
            idx += 2;
        }
    }
    if (tile->lods[0] != tile->lods[1]) {
        idx = hal_hm_dim;
        for (i = 1; i < hal_hm_dim - 1; i += 2) {
            hal_d3d_AddSortedTriangle(idx - hal_hm_dim, idx, hal_hm_dim + idx, true);
            idx += hal_hm_dim * 2;
        }
    }
    if (tile->lods[0] != tile->lods[2]) {
        idx = hal_hm_dim * 2 - 1;
        for (i = 1; i < hal_hm_dim - 1; i += 2) {
            hal_d3d_AddSortedTriangle(idx, hal_hm_dim + idx, idx - hal_hm_dim, true);
            idx += hal_hm_dim * 2;
        }
    }

    hal_d3d_sorttri_cur = hal_d3d_sorttri_head;
    if (d3d.state & HAL_D3D_CULL) {
        byte culling = true;

        do {
            if (hal_d3d_sorttris[hal_d3d_sorttri_cur].nocull) {
                if (culling) {
                    d3d.device->lpVtbl->SetRenderState(d3d.device, D3DRENDERSTATE_CULLMODE, D3DCULL_NONE);
                    culling = false;
                }
            } else if (!culling) {
                d3d.device->lpVtbl->SetRenderState(d3d.device, D3DRENDERSTATE_CULLMODE, D3DCULL_CW);
                culling = true;
            }
            hal_d3d_DrawIndexedTriangle((ushort)hal_d3d_sorttris[hal_d3d_sorttri_cur].v0,
                                        (ushort)hal_d3d_sorttris[hal_d3d_sorttri_cur].v1,
                                        (ushort)hal_d3d_sorttris[hal_d3d_sorttri_cur].v2, textured, true);
            hal_d3d_sorttri_cur = hal_d3d_sorttris[hal_d3d_sorttri_cur].next;
        } while (hal_d3d_sorttri_cur != -1);
        if (!culling) {
            d3d.device->lpVtbl->SetRenderState(d3d.device, D3DRENDERSTATE_CULLMODE, D3DCULL_CW);
        }
    } else {
        do {
            hal_d3d_DrawIndexedTriangle((ushort)hal_d3d_sorttris[hal_d3d_sorttri_cur].v0,
                                        (ushort)hal_d3d_sorttris[hal_d3d_sorttri_cur].v1,
                                        (ushort)hal_d3d_sorttris[hal_d3d_sorttri_cur].v2, textured, true);
            hal_d3d_sorttri_cur = hal_d3d_sorttris[hal_d3d_sorttri_cur].next;
        } while (hal_d3d_sorttri_cur != -1);
    }
}

/* Links a triangle into the depth-sorted list by the mean depth of its vertices, walking from the entry added last. */
void __fastcall hal_d3d_AddSortedTriangle(uint v0, uint v1, uint v2, byte nocull)
{
    float depth = (d3d.xverts[v0].z + d3d.xverts[v1].z + d3d.xverts[v2].z) * (1.0f / 3.0f);
    short cur = hal_d3d_sorttri_cur;

    if (cur == -1) {
        hal_d3d_sorttris[0].depth = depth;
        hal_d3d_sorttris[0].v0 = v0;
        hal_d3d_sorttris[0].v1 = v1;
        hal_d3d_sorttris[0].v2 = v2;
        hal_d3d_sorttris[0].nocull = nocull;
        hal_d3d_sorttris[0].next = -1;
        hal_d3d_sorttris[0].prev = -1;
        hal_d3d_sorttri_head = 0;
    } else if (hal_d3d_sorttri_order ^ (depth < hal_d3d_sorttris[cur].depth)) {
        do {
            hal_d3d_sorttri_prev = cur;
            cur = hal_d3d_sorttris[cur].prev;
        } while (cur != -1 && (hal_d3d_sorttri_order ^ (depth < hal_d3d_sorttris[cur].depth)));
        hal_d3d_sorttris[hal_d3d_sorttri_num].depth = depth;
        hal_d3d_sorttris[hal_d3d_sorttri_num].v0 = v0;
        hal_d3d_sorttris[hal_d3d_sorttri_num].v1 = v1;
        hal_d3d_sorttris[hal_d3d_sorttri_num].v2 = v2;
        hal_d3d_sorttris[hal_d3d_sorttri_num].nocull = nocull;
        hal_d3d_sorttris[hal_d3d_sorttri_num].next = hal_d3d_sorttri_prev;
        hal_d3d_sorttris[hal_d3d_sorttri_num].prev = cur;
        if (cur != -1) {
            hal_d3d_sorttris[cur].next = hal_d3d_sorttri_num;
        } else {
            hal_d3d_sorttri_head = hal_d3d_sorttri_num;
        }
        hal_d3d_sorttris[hal_d3d_sorttri_prev].prev = hal_d3d_sorttri_num;
    } else {
        do {
            hal_d3d_sorttri_prev = cur;
            cur = hal_d3d_sorttris[cur].next;
        } while (cur != -1 && (hal_d3d_sorttri_order ^ (depth >= hal_d3d_sorttris[cur].depth)));
        hal_d3d_sorttris[hal_d3d_sorttri_num].depth = depth;
        hal_d3d_sorttris[hal_d3d_sorttri_num].v0 = v0;
        hal_d3d_sorttris[hal_d3d_sorttri_num].v1 = v1;
        hal_d3d_sorttris[hal_d3d_sorttri_num].v2 = v2;
        hal_d3d_sorttris[hal_d3d_sorttri_num].nocull = nocull;
        hal_d3d_sorttris[hal_d3d_sorttri_num].prev = hal_d3d_sorttri_prev;
        hal_d3d_sorttris[hal_d3d_sorttri_num].next = cur;
        if (cur != -1) {
            hal_d3d_sorttris[cur].prev = hal_d3d_sorttri_num;
        }
        hal_d3d_sorttris[hal_d3d_sorttri_prev].next = hal_d3d_sorttri_num;
    }
    hal_d3d_sorttri_cur = hal_d3d_sorttri_num;
    hal_d3d_sorttri_num++;
}

/* Runs the view command: sets the viewport to its rectangle, or to the whole screen (written back into the command)
   where the rectangle is not usable, and the projection from its near and far distances. */
void __fastcall hal_d3d_SetViewport(uchar *cmd)
{
    hal_dl_viewport *view = (hal_dl_viewport *)cmd;
    D3DVIEWPORT2 vp;

    if ((short)view->x0 < 0 || (short)view->y0 < 0 || view->x1 >= hal_screen_width ||
        view->y1 >= hal_display_height || view->x0 > view->x1 || view->y0 > view->y1) {
        view->x0 = view->y0 = 0;
        view->x1 = hal_screen_width - 1;
        view->y1 = hal_display_height - 1;
    }
    d3d.near_z = view->near_clip;
    d3d.far_z = view->far_clip;
    vp.dwSize = sizeof(vp);
    vp.dwX = view->x0;
    vp.dwY = view->y0;
    vp.dwWidth = view->x1 - view->x0 + 1;
    vp.dwHeight = view->y1 - view->y0 + 1;
    vp.dvClipX = 0.0f;
    vp.dvClipY = 0.0f;
    vp.dvClipWidth = (float)(view->x1 - view->x0 + 1);
    vp.dvClipHeight = (float)(view->y1 - view->y0 + 1);
    vp.dvMinZ = 0.0f;
    vp.dvMaxZ = 1.0f;
    d3d.viewport->lpVtbl->SetViewport2(d3d.viewport, &vp);
    hal_d3d_SetProjection(d3d.device, 1.0f, d3d.far_z / d3d.near_z);
}

/* Clears one rectangle of the screen to black through a viewport of the whole display, and puts the viewport back. */
void __fastcall hal_d3d_ClearRect(ushort x1, ushort y1, ushort x2, ushort y2)
{
    D3DVIEWPORT2 saved;
    D3DVIEWPORT2 vp;
    D3DRECT rect;

    saved.dwSize = sizeof(saved);
    d3d.viewport->lpVtbl->GetViewport2(d3d.viewport, &saved);
    vp = saved;
    vp.dwX = 0;
    vp.dwY = 0;
    vp.dwWidth = d3d.width;
    vp.dwHeight = d3d.height;
    vp.dvClipWidth = (float)d3d.width;
    vp.dvClipHeight = (float)d3d.height;
    d3d.viewport->lpVtbl->SetViewport2(d3d.viewport, &vp);
    rect.field_0x0.x1 = x1;
    rect.field_0x4.y1 = y1;
    rect.field_0x8.x2 = x2 + 1;
    rect.field_0xc.y2 = y2 + 1;
    d3d.viewport->lpVtbl->Clear2(d3d.viewport, 1, &rect, D3DCLEAR_TARGET, 0, 1.0f, 0);
    d3d.viewport->lpVtbl->SetViewport2(d3d.viewport, &saved);
}

/* Runs the clear command: clears the colour target, the z-buffer or both over the whole display. */
void __fastcall hal_d3d_ClearBuffers(uchar *cmd)
{
    D3DRECT rect;
    uint flags;

    rect.field_0x0.x1 = 0;
    rect.field_0x4.y1 = 0;
    rect.field_0x8.x2 = d3d.width;
    rect.field_0xc.y2 = d3d.height;
    flags = cmd[1] ? D3DCLEAR_TARGET : 0;
    if (cmd[2] && d3d.has_zbuffer) {
        flags |= D3DCLEAR_ZBUFFER;
    }
    d3d.viewport->lpVtbl->Clear2(d3d.viewport, 1, &rect, flags,
                                     ((((uint)cmd[7] << 8 | cmd[4]) << 8 | cmd[5]) << 8) | cmd[6], 1.0f, 0);
}

/* Sets the depth comparison and the depth write flag, where there is a z-buffer. */
void __fastcall hal_d3d_SetDepthMode(byte z_test, byte z_write)
{
    if (d3d.has_zbuffer) {
        /* note: a comparison capability tested on dwRasterCaps, not on dwZCmpCaps */
        if (d3d.hal_caps.dpcTriCaps.dwRasterCaps & D3DPCMPCAPS_LESSEQUAL) {
            d3d.device->lpVtbl->SetRenderState(d3d.device, D3DRENDERSTATE_ZFUNC,
                                                   z_test ? D3DCMP_LESSEQUAL : D3DCMP_ALWAYS);
        } else {
            d3d.device->lpVtbl->SetRenderState(d3d.device, D3DRENDERSTATE_ZFUNC,
                                                   z_test ? D3DCMP_LESS : D3DCMP_ALWAYS);
        }
        d3d.device->lpVtbl->SetRenderState(d3d.device, D3DRENDERSTATE_ZWRITEENABLE, z_write != 0);
    }
}

/* Turns alpha blending off. */
void __cdecl hal_d3d_DisableBlend(void)
{
    d3d.device->lpVtbl->SetRenderState(d3d.device, D3DRENDERSTATE_ALPHABLENDENABLE, false);
}

/* Turns alpha blending on, with the blend factors where the device takes them. */
void __cdecl hal_d3d_EnableBlend(void)
{
    if (!d3d.no_blend_factors) {
        d3d.device->lpVtbl->SetRenderState(d3d.device, D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
        d3d.device->lpVtbl->SetRenderState(d3d.device, D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
    }
    d3d.device->lpVtbl->SetRenderState(d3d.device, D3DRENDERSTATE_ALPHABLENDENABLE, true);
}

/* Sets the device's fog colour, opaque. */
void __fastcall hal_d3d_SetFogColor(uchar r, uchar g, uchar b)
{
    d3d.device->lpVtbl->SetRenderState(d3d.device, D3DRENDERSTATE_FOGCOLOR,
                                           ((0xffffff00 | r) << 8 | g) << 8 | b);
}

/* Keeps the fog range: from start to 32 / density beyond it. */
void __stdcall hal_d3d_SetFogRange(float start, float density)
{
    d3d.fog_start = start;
    d3d.fog_end = 32.0f / density + start;
}

/* Puts the fog range into effect: as the ramp of the per-vertex fog, or through the device's linear fog table. */
void __cdecl hal_d3d_ApplyFog(void)
{
    if (d3d.vertex_fog) {
        d3d.fog_start_z = hal_d3d_GetDepthFraction(d3d.fog_start);
        d3d.fog_end_z = hal_d3d_GetDepthFraction(d3d.fog_end);
        d3d.fog_scale = 255.0f / (d3d.fog_end_z - d3d.fog_start_z);
    } else {
        d3d.device->lpVtbl->SetRenderState(d3d.device, D3DRENDERSTATE_FOGTABLEMODE, D3DFOG_LINEAR);
        /* the two distances go as the bits of a float */
        d3d.device->lpVtbl->SetRenderState(d3d.device, D3DRENDERSTATE_FOGTABLESTART,
                                               *(DWORD *)&d3d.fog_start);
        d3d.device->lpVtbl->SetRenderState(d3d.device, D3DRENDERSTATE_FOGTABLEEND,
                                               *(DWORD *)&d3d.fog_end);
    }
}

/* Returns where a distance falls between the near and the far clip distance, as a fraction. */
float __stdcall hal_d3d_GetDepthFraction(float z)
{
    return (z - d3d.near_z) / (d3d.far_z - d3d.near_z);
}

/* Returns 1 for a card of PCI vendor 0x104c and device 0x3d07, 2 for one of 0x12d2 and 0x18, else 0. */
uint __cdecl hal_d3d_GetCardType(void)
{
    if (hal_d3d_device_identifier.dwVendorId == 0x104c) {
        if (hal_d3d_device_identifier.dwDeviceId == 0x3d07) {
            return 1;
        }
    } else if (hal_d3d_device_identifier.dwVendorId == 0x12d2) {
        if (hal_d3d_device_identifier.dwDeviceId == 0x18) {
            return 2;
        }
    }
    return 0;
}

/* Enumerates the DirectDraw devices into the caller's list. */
HRESULT __fastcall hal_d3d_EnumDevices(boot_device_list *devices)
{
    hal_d3d_device_num = 0;
    hal_d3d_AllowLargeScreens();   /* not in the original */
    return DirectDrawEnumerateExA(hal_d3d_EnumDevicesCallback, devices, DDENUM_NONDISPLAYDEVICES);
}

/* The DirectDrawEnumerateExA callback: adds the driver to the device list where it comes without a monitor handle, does
   3D and has a usable mode, stopping at four. */
WINBOOL __stdcall hal_d3d_EnumDevicesCallback(GUID *guid, LPSTR driver_desc, LPSTR driver_name, LPVOID context,
                                              HMONITOR monitor)
{
    boot_device_list *devices = context;
    IDirectDraw *ddraw1;
    IDirectDraw4 *ddraw4;
    DDCAPS hw_caps;
    DDCAPS hel_caps;
    DDSURFACEDESC2 mode_desc;
    DDDEVICEIDENTIFIER device_id;

    if (monitor != NULL) {
        return DDENUMRET_OK;
    }
    if (devices->count == 4 || hal_d3d_device_num == 4) {
        return DDENUMRET_CANCEL;
    }
    devices->modes[devices->count] = hal_d3d_modes[hal_d3d_device_num];
    hal_d3d_modelist = devices->modes[devices->count];
    if (hal_window_DirectDrawCreate(guid, &ddraw1, NULL) != 0) {   /* not in the original, see hal_InitDirectDraw */
        return DDENUMRET_OK;
    }
    if (ddraw1->lpVtbl->QueryInterface(ddraw1, &IID_IDirectDraw4, (void **)&ddraw4) == 0) {
        devices->mode_count[devices->count] = 0;
        hw_caps.dwSize = sizeof(hw_caps);
        hel_caps.dwSize = sizeof(hel_caps);
        if (ddraw4->lpVtbl->GetCaps(ddraw4, &hw_caps, &hel_caps) == 0) {
            hal_d3d_enumcaps = &hw_caps;
            if (hw_caps.dwCaps & DDCAPS_3D) {
                memset(&mode_desc, 0, sizeof(mode_desc));
                mode_desc.dwSize = sizeof(mode_desc);
                mode_desc.dwFlags = DDSD_CAPS | DDSD_BACKBUFFERCOUNT | DDSD_PIXELFORMAT;
                mode_desc.ddsCaps.dwCaps = DDSCAPS_COMPLEX | DDSCAPS_FLIP | DDSCAPS_PRIMARYSURFACE | DDSCAPS_3DDEVICE |
                                           DDSCAPS_VIDEOMEMORY;
                mode_desc.field_0x14.dwBackBufferCount = 1;
                mode_desc.field_0x48.ddpfPixelFormat.dwFlags = DDPF_ZPIXELS;
                mode_desc.field_0x48.ddpfPixelFormat.field_0xc.dwRGBBitCount = 16;
                if (ddraw4->lpVtbl->EnumDisplayModes(ddraw4, 0, &mode_desc, &devices->mode_count[devices->count],
                                                     hal_d3d_EnumDisplayModesCallback) == 0) {
                    if (devices->mode_count[devices->count] == 0) {
                        /* none of that pixel format: any will do */
                        mode_desc.dwFlags = DDSD_CAPS | DDSD_BACKBUFFERCOUNT;
                        if (ddraw4->lpVtbl->EnumDisplayModes(ddraw4, 0, &mode_desc,
                                                             &devices->mode_count[devices->count],
                                                             hal_d3d_EnumDisplayModesCallback) != 0 ||
                            devices->mode_count[devices->count] == 0) {
                            goto release;
                        }
                    }
                    strncpy(devices->name[devices->count], driver_desc, 255);
                    devices->name[devices->count][255] = '\0';
                    devices->driver[devices->count] = DEVICE_DRIVER_D3D;
                    if (ddraw4->lpVtbl->GetDeviceIdentifier(ddraw4, &device_id, 0) == 0) {
                        devices->guid[devices->count] = device_id.guidDeviceIdentifier;
                        devices->driver_index[devices->count] = hal_d3d_device_num;
                        devices->count++;
                        hal_d3d_device_num++;
                    }
                }
            }
        }
    release:
        ddraw4->lpVtbl->Release(ddraw4);
    }
    ddraw1->lpVtbl->Release(ddraw1);
    return DDENUMRET_OK;
}

/* Not in the original. Direct3D 6 refuses to draw on a surface of more than 2048 pixels in width or height. The limit is
   only a number in d3dim.dll: "mov eax, 0x800; cmp [ebp - x], eax", once for the width and once for the height. This
   puts 0x4000 in its place, in this program's memory, not in the file, and hal_d3d_max_screen says so. Where the two
   places are not found, in another version of the library, nothing is changed and no larger size is offered. */
void __cdecl hal_d3d_AllowLargeScreens(void)
{
    enum { OLD_LIMIT = 0x800, NEW_LIMIT = 0x4000, PAGE_EXECUTE_READWRITE = 0x40 };
    uchar *image = (uchar *)LoadLibraryA("d3dim.dll");
    uchar *headers;
    uchar *section;
    uchar *code;
    uchar *end;
    uchar *places[2];
    DWORD protect;
    int num = 0;
    int i;

    if (image == NULL || hal_d3d_max_screen != OLD_LIMIT) {
        return;
    }
    headers = image + *(int *)(image + 0x3c);                      /* IMAGE_DOS_HEADER.e_lfanew */
    section = headers + 0x18 + *(ushort *)(headers + 0x14);        /* the first section, behind the optional header */
    code = image + *(uint *)(section + 0xc);                       /* its VirtualAddress and VirtualSize */
    end = code + *(uint *)(section + 8) - 7;
    for (; code < end; code++) {
        if (code[0] == 0xb8 && *(uint *)(code + 1) == OLD_LIMIT && code[5] == 0x39 && (code[6] == 0x45 || code[6] == 0x85)) {
            if (num < 2) {
                places[num] = code + 1;
            }
            num++;
        }
    }
    if (num != 2) {
        return;
    }
    for (i = 0; i < 2; i++) {
        if (!VirtualProtect(places[i], 4, PAGE_EXECUTE_READWRITE, &protect)) {
            return;
        }
        *(uint *)places[i] = NEW_LIMIT;
        VirtualProtect(places[i], 4, protect, &protect);
    }
    hal_d3d_max_screen = NEW_LIMIT;
}

/* The EnumDisplayModes callback: keeps an RGB mode of 15 bits or more whose two colour buffers and 16-bit z-buffer fit
   the driver's video memory, up to 255 of them. */
HRESULT __stdcall hal_d3d_EnumDisplayModesCallback(LPDDSURFACEDESC2 desc, LPVOID context)
{
    byte *mode_num = context;

    if (*mode_num == 255) {   /* 32 in the original: today's displays have more, and the large ones come last */
        return DDENUMRET_CANCEL;
    }
    /* not in the original: a size that Direct3D would refuse later */
    if (desc->dwWidth > hal_d3d_max_screen || desc->dwHeight > hal_d3d_max_screen) {
        return DDENUMRET_OK;
    }
    if (desc->field_0x48.ddpfPixelFormat.dwFlags & DDPF_RGB) {
        uint depth = desc->field_0x48.ddpfPixelFormat.field_0xc.dwRGBBitCount;

        if (depth >= 15) {
            uint pixels = desc->dwHeight * desc->dwWidth;

            if (((depth + 7) & 0xfff8) * pixels * 2 / 8 + pixels * 2 <= hal_d3d_enumcaps->dwVidMemTotal) {
                hal_d3d_modelist[*mode_num].width = (ushort)desc->dwWidth;
                hal_d3d_modelist[*mode_num].height = (ushort)desc->dwHeight;
                hal_d3d_modelist[*mode_num].depth = (byte)desc->field_0x48.ddpfPixelFormat.field_0xc.dwRGBBitCount;
                (*mode_num)++;
            }
        }
    }
    return DDENUMRET_OK;
}

/* Switches to a display mode and creates every object drawing needs: the surfaces, the z-buffer, the device and the
   viewport. Returns true at once, with the borders and the vsync flag stored, where the mode is set already.
   note: a failure keeps the new mode as the one set, so that a second call for it returns true with nothing created. */
bool __fastcall hal_d3d_SetResolution(short width, short height, ushort depth, short border_top, short border_bottom,
                                      uint flags)
{
    DDSURFACEDESC2 desc;
    DDSCAPS2 caps;
    HRESULT hr;

    d3d.border_top = border_top;
    d3d.border_bottom = border_bottom;
    d3d.view_height = height;
    d3d.state = (flags & 1) << 1;   /* HAL_D3D_VSYNC */
    if (width == d3d.width && height + border_top + border_bottom == d3d.height && d3d.depth == depth) {
        return true;
    }
    if (d3d.width != -1) {
        hal_d3d_ReleaseObjects();
    }
    d3d.width = width;
    d3d.height = height + border_top + border_bottom;
    d3d.depth = (byte)depth;
    hr = hal_d3d_ddraw->lpVtbl->SetDisplayMode(hal_d3d_ddraw, d3d.width, d3d.height, d3d.depth, 0, 0);
    if (hr != 0) {
        hal_d3d_LogError("changing resolution", hr);
        goto failed;
    }

    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DDSD_CAPS | DDSD_BACKBUFFERCOUNT;
    desc.ddsCaps.dwCaps =
        DDSCAPS_COMPLEX | DDSCAPS_FLIP | DDSCAPS_PRIMARYSURFACE | DDSCAPS_3DDEVICE | DDSCAPS_VIDEOMEMORY;
    desc.field_0x14.dwBackBufferCount = 1;
    hr = hal_d3d_ddraw->lpVtbl->CreateSurface(hal_d3d_ddraw, &desc, &d3d.primary, NULL);
    if (hr != 0) {
        hal_d3d_LogError("creating surface", hr);
        hal_d3d_ddraw->lpVtbl->RestoreDisplayMode(hal_d3d_ddraw);
        goto failed;
    }
    hr = hal_d3d_ddraw->lpVtbl->QueryInterface(hal_d3d_ddraw, &IID_IDirect3D3, (void **)&d3d.direct3d);
    if (hr != 0) {
        hal_d3d_LogError("querying interface", hr);
        goto release;
    }
    caps.dwCaps = DDSCAPS_BACKBUFFER | DDSCAPS_3DDEVICE;
    caps.dwCaps2 = 0;
    caps.dwCaps3 = 0;
    caps.field_0xc.dwCaps4 = 0;
    hr = d3d.primary->lpVtbl->GetAttachedSurface(d3d.primary, &caps, &d3d.backbuffer);
    if (hr != 0) {
        hal_d3d_LogError("getting backbuffer surface", hr);
        goto release;
    }

    /* a device on the primary surface, only to learn whether a z-buffer is needed */
    d3d.has_zbuffer = true;
    hr = d3d.direct3d->lpVtbl->CreateDevice(d3d.direct3d, &IID_IDirect3DHALDevice, d3d.primary,
                                                &d3d.device, NULL);
    if (hr == 0) {
        d3d.hal_caps.dwSize = sizeof(d3d.hal_caps);
        d3d.hel_caps.dwSize = sizeof(d3d.hel_caps);
        hr = d3d.device->lpVtbl->GetCaps(d3d.device, &d3d.hal_caps, &d3d.hel_caps);
        if (hr == 0) {
            d3d.has_zbuffer = ~(d3d.hal_caps.dpcTriCaps.dwRasterCaps >> 15) & 1;   /* D3DPRASTERCAPS_ZBUFFERLESSHSR */
            d3d.device->lpVtbl->Release(d3d.device);
        } else {
            hal_d3d_LogError("temporarely getting device capabilities", hr);
            d3d.device->lpVtbl->Release(d3d.device);
        }
        d3d.device = NULL;   /* for hal_d3d_ReleaseObjects */
    } else {
        hal_d3d_LogError("temporarely creating D3D device", hr);
    }

    if (d3d.has_zbuffer) {
        if (hal_d3d_device_identifier.dwVendorId == 0x10de &&
            (hal_d3d_device_identifier.dwDeviceId == 0x20 || hal_d3d_device_identifier.dwDeviceId == 0x28 ||
             hal_d3d_device_identifier.dwDeviceId == 0x2c)) {
            d3d.state |= HAL_D3D_MATCH_ZDEPTH;
        }
        d3d.z_depth = 0;
        hr = d3d.direct3d->lpVtbl->EnumZBufferFormats(d3d.direct3d, &IID_IDirect3DHALDevice,
                                                          hal_d3d_EnumZBufferFormatsCallback,
                                                          &desc.field_0x48.ddpfPixelFormat);
        if (hr != 0) {
            hal_d3d_LogError("enumerating z-buffer formats", hr);
            goto release;
        }
        if (d3d.z_depth == 0) {
            goto release;
        }
        desc.dwSize = sizeof(desc);
        desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
        desc.ddsCaps.dwCaps = DDSCAPS_ZBUFFER | DDSCAPS_3DDEVICE | DDSCAPS_VIDEOMEMORY;
        desc.dwWidth = d3d.width;
        desc.dwHeight = d3d.height;
        hr = hal_d3d_ddraw->lpVtbl->CreateSurface(hal_d3d_ddraw, &desc, &d3d.zbuffer, NULL);
        if (hr != 0) {
            hal_d3d_LogError("creating z-buffer surface", hr);
            goto release;
        }
        /* note: the primary surface's method table, called on the back buffer */
        hr = d3d.primary->lpVtbl->AddAttachedSurface(d3d.backbuffer, d3d.zbuffer);
        if (hr != 0) {
            hal_d3d_LogError("attaching z-buffer", hr);
            goto release;
        }
    } else {
        d3d.zbuffer = NULL;
        log_Print("Note: Device supports z-buffer less hidden surface removal.");
    }

    hr = d3d.direct3d->lpVtbl->CreateDevice(d3d.direct3d, &IID_IDirect3DHALDevice, d3d.backbuffer,
                                                &d3d.device, NULL);
    if (hr != 0) {
        hal_d3d_LogError("creating device", hr);
        goto release;
    }
    d3d.hal_caps.dwSize = sizeof(d3d.hal_caps);
    d3d.hel_caps.dwSize = sizeof(d3d.hel_caps);
    hr = d3d.device->lpVtbl->GetCaps(d3d.device, &d3d.hal_caps, &d3d.hel_caps);
    if (hr != 0) {
        hal_d3d_LogError("getting final device capabilities", hr);
        goto release;
    }
    hr = d3d.direct3d->lpVtbl->CreateViewport(d3d.direct3d, &d3d.viewport, NULL);
    if (hr != 0) {
        hal_d3d_LogError("creating viewport", hr);
        goto release;
    }
    hr = d3d.device->lpVtbl->AddViewport(d3d.device, d3d.viewport);
    if (hr != 0) {
        hal_d3d_LogError("adding viewport to device", hr);
        goto release;
    }
    hr = d3d.device->lpVtbl->SetCurrentViewport(d3d.device, d3d.viewport);
    if (hr != 0) {
        hal_d3d_LogError("setting current viewport", hr);
        goto release;
    }

    d3d.invert_alpha = false;
    d3d.no_blend_factors = false;
    if ((d3d.hal_caps.dpcTriCaps.dwSrcBlendCaps & D3DPBLENDCAPS_SRCALPHA) &&
        (d3d.hal_caps.dpcTriCaps.dwDestBlendCaps & D3DPBLENDCAPS_INVSRCALPHA)) {
        d3d.invert_alpha = false;
    } else if ((d3d.hal_caps.dpcTriCaps.dwSrcBlendCaps & D3DPBLENDCAPS_INVSRCALPHA) &&
               (d3d.hal_caps.dpcTriCaps.dwDestBlendCaps & D3DPBLENDCAPS_SRCALPHA)) {
        d3d.invert_alpha = true;
    } else if (d3d.hal_caps.dpcTriCaps.dwSrcBlendCaps & (D3DPBLENDCAPS_BOTHSRCALPHA | D3DPBLENDCAPS_BOTHINVSRCALPHA)) {
        d3d.invert_alpha = true;
        d3d.no_blend_factors = true;
    }
    d3d.vertex_fog = true;
    d3d.has_alpha_test = d3d.hal_caps.dpcTriCaps.dwAlphaCmpCaps != D3DPCMPCAPS_ALWAYS &&
                           d3d.hal_caps.dpcTriCaps.dwAlphaCmpCaps != D3DPCMPCAPS_NEVER &&
                           d3d.hal_caps.dpcTriCaps.dwAlphaCmpCaps != 0;
    return true;

release:
    hal_d3d_ReleaseObjects();   /* the original leaves the z-buffer, the device and the viewport */
    hal_d3d_ddraw->lpVtbl->RestoreDisplayMode(hal_d3d_ddraw);
failed:
    log_Print("*** D3D could not beinitialized due to an error.");
    return false;
}

/* The EnumZBufferFormats callback: keeps the deepest z-buffer format, of the display's own depth where the state asks
   for that. */
HRESULT __stdcall hal_d3d_EnumZBufferFormatsCallback(LPDDPIXELFORMAT ddpf, LPVOID context)
{
    DDPIXELFORMAT *best = context;

    if ((ddpf->dwFlags & DDPF_ZBUFFER) && ddpf->field_0xc.dwZBufferBitDepth > d3d.z_depth) {
        if (!(d3d.state & HAL_D3D_MATCH_ZDEPTH) || d3d.depth == ddpf->field_0xc.dwZBufferBitDepth) {
            d3d.z_depth = ddpf->field_0xc.dwZBufferBitDepth;
            *best = *ddpf;
        }
    }
    return DDENUMRET_OK;
}

/* Releases the viewport, the device, the Direct3D interface, the z-buffer and the primary surface with its back buffer.
   The original leaves the z-buffer. It then stays until the game ends, and because it belongs to another display mode,
   RestoreAllSurfaces fails for all surfaces. Objects that are not there are left out, also not in the original. */
void __cdecl hal_d3d_ReleaseObjects(void)
{
    if (d3d.viewport != NULL) {
        d3d.viewport->lpVtbl->Release(d3d.viewport);
        d3d.viewport = NULL;
    }
    if (d3d.device != NULL) {
        d3d.device->lpVtbl->Release(d3d.device);
        d3d.device = NULL;
    }
    if (d3d.direct3d != NULL) {
        d3d.direct3d->lpVtbl->Release(d3d.direct3d);
        d3d.direct3d = NULL;
    }
    if (d3d.zbuffer != NULL) {
        d3d.zbuffer->lpVtbl->Release(d3d.zbuffer);
        d3d.zbuffer = NULL;
    }
    d3d.backbuffer = NULL;   /* it goes with the primary surface */
    if (d3d.primary != NULL) {
        d3d.primary->lpVtbl->Release(d3d.primary);
        d3d.primary = NULL;
    }
}

/* Not in the original. Gets the surfaces back after another program had the screen. Where RestoreAllSurfaces cannot do
   it, the game makes all of the screen's objects anew, as for a new size. While another program still has the screen
   nothing happens: the next flip tries again. */
bool __cdecl hal_d3d_RestoreScreen(void)
{
    if (d3d.primary != NULL && hal_d3d_ddraw->lpVtbl->RestoreAllSurfaces(hal_d3d_ddraw) == 0) {
        hal_restored = true;
        return true;
    }
    if (hal_d3d_ddraw->lpVtbl->TestCooperativeLevel(hal_d3d_ddraw) != 0) {
        return false;
    }
    log_Print("The surfaces could not be restored: making them anew.");
    {
        short width = d3d.width;

        hal_d3d_ReleaseObjects();
        d3d.width = -1;   /* so that hal_d3d_SetResolution does not take the mode for set */
        if (!hal_d3d_SetResolution(width, d3d.view_height, d3d.depth, d3d.border_top, d3d.border_bottom,
                                   (d3d.state & HAL_D3D_VSYNC) >> 1)) {
            Sleep(250);   /* not again in every frame */
            return false;
        }
    }
    hal_restored = true;
    return true;
}

/* Starts the Direct3D back end: allocates the vertex buffers, starts the height maps and sets the display mode. */
bool __fastcall hal_InitD3D(ushort width, ushort height, ushort depth, ushort border_top, ushort border_bottom,
                            uint flags, uint device)
{
    d3d.xverts = gsys_malloc(HAL_D3D_MAX_VERTS * sizeof(hal_xvertex), 0x80);
    if (d3d.xverts != NULL) {
        d3d.verts = gsys_malloc(HAL_D3D_MAX_VERTS * sizeof(D3DTLVERTEX), 0x80);
        if (d3d.verts != NULL) {
            if (!hal_hm_Init()) {
                log_Print("Fatal: Could not initialize heightmap subsystem.");
                return false;
            }
            d3d.width = -1;
            if (hal_d3d_SetResolution(width, height, depth, border_top, border_bottom, flags)) {
                return true;
            }
            return false;
        }
        gsys_free(d3d.xverts);
    }
    log_Print("Fatal: Could not allocate memory.");
    return false;
}

/* Stops the Direct3D back end and frees its buffers. */
void __cdecl hal_ExitD3D(void)
{
    hal_d3d_ReleaseObjects();
    hal_d3d_ddraw->lpVtbl->RestoreDisplayMode(hal_d3d_ddraw);
    hal_hm_Exit();
    gsys_free(d3d.xverts);
    gsys_free(d3d.verts);
}

/* Leaves full-screen mode: the desktop's display mode and the normal cooperative level. */
void __cdecl hal_d3d_RestoreDisplayMode(void)
{
    hal_d3d_ddraw->lpVtbl->RestoreDisplayMode(hal_d3d_ddraw);
    hal_d3d_ddraw->lpVtbl->SetCooperativeLevel(hal_d3d_ddraw, boot_hWnd,
                                               DDSCL_NORMAL | DDSCL_MULTITHREADED | DDSCL_FPUSETUP);
}

/* Takes full-screen exclusive mode, sets the current display mode again and restores the surfaces. */
void __cdecl hal_d3d_SetDisplayMode(void)
{
    hal_d3d_ddraw->lpVtbl->SetCooperativeLevel(
        hal_d3d_ddraw, boot_hWnd, DDSCL_FULLSCREEN | DDSCL_EXCLUSIVE | DDSCL_MULTITHREADED | DDSCL_FPUSETUP);
    hal_d3d_ddraw->lpVtbl->SetDisplayMode(hal_d3d_ddraw, d3d.width, d3d.height, d3d.depth, 0, 0);
    hal_d3d_RestoreScreen();   /* not in the original, which leaves it to the next flip */
}

/* Loads a gamma ramp of the exponent 1 / gamma; false where the driver has no gamma control or refuses the ramp. */
bool __stdcall hal_d3d_SetGamma(float gamma)
{
    IDirectDrawGammaControl *gamma_control;
    DDGAMMARAMP ramp;
    bool ok = false;

    if ((hal_d3d_ddhwcaps.dwCaps2 & DDCAPS2_CANCALIBRATEGAMMA) &&
        hal_d3d_ddraw->lpVtbl->QueryInterface(hal_d3d_ddraw, &IID_IDirectDrawGammaControl, (void **)&gamma_control) ==
            0) {
        float inv_gamma = 1.0f / gamma;
        int i;

        /* note: the entries go up to 255, where DirectDraw's 16-bit ones go up to 65535 */
        for (i = 0; i < 256; i++) {
            ramp.red[i] = ramp.green[i] = ramp.blue[i] = (WORD)(int)(pow((float)i * (1.0f / 255.0f), inv_gamma) * 255.0);
        }
        if (gamma_control->lpVtbl->SetGammaRamp(gamma_control, 0, &ramp) == 0) {
            ok = true;
        }
        gamma_control->lpVtbl->Release(gamma_control);
    }
    return ok;
}

/* Locks the primary surface, or the back buffer where mode is set, and describes it to the caller, without the top
   border. */
bool __fastcall hal_d3d_LockFrameBuffer(byte mode, hal_lock_info *info)
{
    LPDIRECTDRAWSURFACE4 surface = mode ? d3d.backbuffer : d3d.primary;
    DDSURFACEDESC2 desc;

    desc.dwSize = sizeof(desc);
    if (surface == NULL) {   /* not in the original: hal_d3d_RestoreScreen failed */
        return false;
    }
    if (surface->lpVtbl->Lock(surface, NULL, &desc, DDLOCK_WAIT, NULL) != 0) {
        return false;
    }
    info->width = hal_screen_width;
    info->height = hal_screen_height;
    info->format.flags = HAL_TEXFORM_RGBA;
    info->format.bpp = (uchar)desc.field_0x48.ddpfPixelFormat.field_0xc.dwRGBBitCount;
    hal_d3d_GetMaskShift(&info->format.r_shift, &info->format.r_bits,
                         desc.field_0x48.ddpfPixelFormat.field_0x10.dwRBitMask);
    hal_d3d_GetMaskShift(&info->format.g_shift, &info->format.g_bits,
                         desc.field_0x48.ddpfPixelFormat.field_0x14.dwGBitMask);
    hal_d3d_GetMaskShift(&info->format.b_shift, &info->format.b_bits,
                         desc.field_0x48.ddpfPixelFormat.field_0x18.dwBBitMask);
    if (desc.field_0x48.ddpfPixelFormat.dwFlags & DDPF_ALPHAPIXELS) {
        hal_d3d_GetMaskShift(&info->format.a_shift, &info->format.a_bits,
                             desc.field_0x48.ddpfPixelFormat.field_0x1c.dwRGBAlphaBitMask);
    } else {
        info->format.a_shift = info->format.a_bits = 0;
    }
    /* note: any member's flag passes the test, not only the pitch's */
    if (desc.dwFlags & DDSD_ALL) {
        info->pitch = desc.field_0x10.lPitch;
    } else {
        info->pitch = info->width * info->format.bpp / 8;
    }
    info->base = (uchar *)desc.lpSurface + d3d.border_top * info->pitch;
    hal_d3d_lockmode = mode;
    return true;
}

/* Unlocks the surface hal_d3d_LockFrameBuffer locked. */
bool __cdecl hal_d3d_UnlockFrameBuffer(void)
{
    LPDIRECTDRAWSURFACE4 surface = hal_d3d_lockmode ? d3d.backbuffer : d3d.primary;

    return surface->lpVtbl->Unlock(surface, NULL) == 0;
}
