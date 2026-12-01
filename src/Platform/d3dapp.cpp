#include <rva.h>
#include <Win32.h>
#include <Gfx/DDError.h>
#include <Gfx/DisplayConfig.h>
#include <Giten/Resource.h>
#include <Platform/Com.h>
#include <Platform/D3DApp.h>
#include <Platform/D3DMath.h>
#include <Platform/GameApi.h>
#include <Platform/InputSound.h>
#include <Platform/Scene3D.h>
#include <Platform/WinMain.h>
#include <Sound/WaveResource.h>
#include <math.h>
#include <string.h>

#include <Platform/D3DCommonShared.h>

DDPIXELFORMAT g_textureFormat;

static DWORD s_shortBufferSize = 0;

static DWORD s_longBufferSize = 0;

static u8 s_leftButton = 0;

b32 g_soundEnabled = 0;

static u8 s_rightButton = 0;

D3DDeviceKind g_deviceType = D3D_DEVICE_HAL;

LPDIRECTINPUT g_directInput = NULL;

LPDIRECTINPUTDEVICE g_mouseDevice = NULL;

LPDIRECTINPUTDEVICE g_keyboardDevice = NULL;

DWORD g_redMask = 0;

DWORD g_greenMask = 0;

DWORD g_blueMask = 0;

u8 g_redShift = 0;

u8 g_greenShift = 0;

u8 g_blueShift = 0;

u8 g_redLoss = 0;

u8 g_greenLoss = 0;

u8 g_blueLoss = 0;

BOOL g_bilinearFiltering = 0;

static u16 s_soundResources[SOUND_COUNT - 1] = {
    IDR_SOUND_1,
    IDR_SOUND_2,
    IDR_SOUND_3,
    IDR_SOUND_4,
    IDR_SOUND_5,
    IDR_SOUND_6,
    IDR_SOUND_7,
    IDR_SOUND_8,
    IDR_SOUND_9,
    IDR_SOUND_10,
    IDR_SOUND_11,
    0,
    IDR_SOUND_13,
    IDR_SOUND_14,
    IDR_SOUND_15,
    IDR_SOUND_16,
    IDR_SOUND_17,
    IDR_SOUND_18,
    IDR_SOUND_19,
    IDR_SOUND_20,
    IDR_SOUND_21,
    IDR_SOUND_22,
    IDR_SOUND_23,
    IDR_SOUND_24,
    IDR_SOUND_25,
    IDR_SOUND_26,
    0,
    IDR_SOUND_28,
    IDR_SOUND_29,
    IDR_SOUND_30,
    IDR_SOUND_31,
    IDR_SOUND_32,
    IDR_SOUND_33,
    IDR_SOUND_34,
    IDR_SOUND_35,
    IDR_SOUND_36,
    IDR_SOUND_37,
    IDR_SOUND_38,
    IDR_SOUND_39,
    IDR_SOUND_40,
    IDR_SOUND_41,
    IDR_SOUND_42,
    IDR_SOUND_43,
    IDR_SOUND_44,
    IDR_SOUND_45,
    IDR_SOUND_46,
    IDR_SOUND_47,
    IDR_SOUND_48,
    IDR_SOUND_49,
    IDR_SOUND_50,
    IDR_SOUND_51,
    IDR_SOUND_52,
    IDR_SOUND_53,
    IDR_SOUND_54,
    IDR_SOUND_55,
    0,
    IDR_SOUND_57,
    IDR_SOUND_58,
    IDR_SOUND_59,
    IDR_SOUND_60,
    IDR_SOUND_61,
    IDR_SOUND_62,
    IDR_SOUND_63,
    IDR_SOUND_64,
    IDR_SOUND_65,
    IDR_SOUND_66,
    IDR_SOUND_67,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    IDR_SOUND_77,
    IDR_SOUND_78,
    IDR_SOUND_79,
    IDR_SOUND_80,
    IDR_SOUND_81,
    IDR_SOUND_82,
    IDR_SOUND_83,
    0,
    IDR_SOUND_85,
    IDR_SOUND_86,
    IDR_SOUND_87,
    IDR_SOUND_88,
    IDR_SOUND_89,
    IDR_SOUND_90,
    0,
    IDR_SOUND_92,
    IDR_SOUND_93,
    IDR_SOUND_94,
    IDR_SOUND_95,
    IDR_SOUND_96,
    IDR_SOUND_97,
    IDR_SOUND_98,
    IDR_SOUND_99,
    IDR_SOUND_100,
    IDR_SOUND_101,
    IDR_SOUND_102,
    IDR_SOUND_103,
    IDR_SOUND_104,
    0,
    IDR_SOUND_106,
    IDR_SOUND_107,
    IDR_SOUND_108,
    0,
    0,
    IDR_SOUND_111,
};

D3DMATRIX g_identityMatrix(
    1.0f,
    0.0f,
    0.0f,
    0.0f,
    0.0f,
    1.0f,
    0.0f,
    0.0f,
    0.0f,
    0.0f,
    1.0f,
    0.0f,
    0.0f,
    0.0f,
    0.0f,
    1.0f
);

HRESULT CALLBACK ChooseTextureFormat(LPDDSURFACEDESC desc, LPVOID context) {
    DDPIXELFORMAT format = desc->ddpfPixelFormat;

    if (format.dwFlags & (DDPF_ALPHAPIXELS | DDPF_ALPHA)) {
        return DDENUMRET_OK;
    }
    if (format.dwRGBBitCount <= 8
        && !(format.dwFlags & (DDPF_PALETTEINDEXED4 | DDPF_PALETTEINDEXED8))) {
        return DDENUMRET_OK;
    }
    if (format.dwRGBBitCount > 8 && !(format.dwFlags & DDPF_RGB)) {
        return DDENUMRET_OK;
    }
    if (format.dwRGBBitCount < 8) {
        return DDENUMRET_OK;
    }
    if (g_textureFormat.dwRGBBitCount != 0
        && format.dwRGBBitCount - 8 > g_textureFormat.dwRGBBitCount - 8) {
        return DDENUMRET_OK;
    }
    g_textureFormat = desc->ddpfPixelFormat;
    if (format.dwRGBBitCount == PIXEL_BITS_16 && format.dwRBitMask == g_redMask
        && format.dwGBitMask == g_greenMask && format.dwBBitMask == g_blueMask) {
        return DDENUMRET_CANCEL;
    }
    return DDENUMRET_OK;
}

void TraceDDrawError(HRESULT result) {
    switch (result) {
        case DDERR_ALREADYINITIALIZED:
            OutputDebugString("DDERR_ALREADYINITIALIZED");
            break;
        case DDERR_CANNOTATTACHSURFACE:
            OutputDebugString("DDERR_CANNOTATTACHSURFACE");
            break;
        case DDERR_CANNOTDETACHSURFACE:
            OutputDebugString("DDERR_CANNOTDETACHSURFACE");
            break;
        case DDERR_CURRENTLYNOTAVAIL:
            OutputDebugString("DDERR_CURRENTLYNOTAVAIL");
            break;
        case DDERR_EXCEPTION:
            OutputDebugString("DDERR_EXCEPTION");
            break;
        case DDERR_GENERIC:
            OutputDebugString("DDERR_GENERIC");
            break;
        case DDERR_HEIGHTALIGN:
            OutputDebugString("DDERR_HEIGHTALIGN");
            break;
        case DDERR_INCOMPATIBLEPRIMARY:
            OutputDebugString("DDERR_INCOMPATIBLEPRIMARY");
            break;
        case DDERR_INVALIDCAPS:
            OutputDebugString("DDERR_INVALIDCAPS");
            break;
        case DDERR_INVALIDCLIPLIST:
            OutputDebugString("DDERR_INVALIDCLIPLIST");
            break;
        case DDERR_INVALIDMODE:
            OutputDebugString("DDERR_INVALIDMODE");
            break;
        case DDERR_INVALIDOBJECT:
            OutputDebugString("DDERR_INVALIDOBJECT");
            break;
        case DDERR_INVALIDPARAMS:
            OutputDebugString("DDERR_INVALIDPARAMS");
            break;
        case DDERR_INVALIDPIXELFORMAT:
            OutputDebugString("DDERR_INVALIDPIXELFORMAT");
            break;
        case DDERR_INVALIDRECT:
            OutputDebugString("DDERR_INVALIDRECT");
            break;
        case DDERR_LOCKEDSURFACES:
            OutputDebugString("DDERR_LOCKEDSURFACES");
            break;
        case DDERR_NO3D:
            OutputDebugString("DDERR_NO3D");
            break;
        case DDERR_NOALPHAHW:
            OutputDebugString("DDERR_NOALPHAHW");
            break;
        case DDERR_NOCLIPLIST:
            OutputDebugString("DDERR_NOCLIPLIST");
            break;
        case DDERR_NOCOLORCONVHW:
            OutputDebugString("DDERR_NOCOLORCONVHW");
            break;
        case DDERR_NOCOOPERATIVELEVELSET:
            OutputDebugString("DDERR_NOCOOPERATIVELEVELSET");
            break;
        case DDERR_NOCOLORKEY:
            OutputDebugString("DDERR_NOCOLORKEY");
            break;
        case DDERR_NOCOLORKEYHW:
            OutputDebugString("DDERR_NOCOLORKEYHW");
            break;
        case DDERR_NODIRECTDRAWSUPPORT:
            OutputDebugString("DDERR_NODIRECTDRAWSUPPORT");
            break;
        case DDERR_NOEXCLUSIVEMODE:
            OutputDebugString("DDERR_NOEXCLUSIVEMODE");
            break;
        case DDERR_NOFLIPHW:
            OutputDebugString("DDERR_NOFLIPHW");
            break;
        case DDERR_NOGDI:
            OutputDebugString("DDERR_NOGDI");
            break;
        case DDERR_NOMIRRORHW:
            OutputDebugString("DDERR_NOMIRRORHW");
            break;
        case DDERR_NOTFOUND:
            OutputDebugString("DDERR_NOTFOUND");
            break;
        case DDERR_NOOVERLAYHW:
            OutputDebugString("DDERR_NOOVERLAYHW");
            break;
        case DDERR_NORASTEROPHW:
            OutputDebugString("DDERR_NORASTEROPHW");
            break;
        case DDERR_NOROTATIONHW:
            OutputDebugString("DDERR_NOROTATIONHW");
            break;
        case DDERR_NOSTRETCHHW:
            OutputDebugString("DDERR_NOSTRETCHHW");
            break;
        case DDERR_NOT4BITCOLOR:
            OutputDebugString("DDERR_NOT4BITCOLOR");
            break;
        case DDERR_NOT4BITCOLORINDEX:
            OutputDebugString("DDERR_NOT4BITCOLORINDEX");
            break;
        case DDERR_NOT8BITCOLOR:
            OutputDebugString("DDERR_NOT8BITCOLOR");
            break;
        case DDERR_NOTEXTUREHW:
            OutputDebugString("DDERR_NOTEXTUREHW");
            break;
        case DDERR_NOVSYNCHW:
            OutputDebugString("DDERR_NOVSYNCHW");
            break;
        case DDERR_NOZBUFFERHW:
            OutputDebugString("DDERR_NOZBUFFERHW");
            break;
        case DDERR_NOZOVERLAYHW:
            OutputDebugString("DDERR_NOZOVERLAYHW");
            break;
        case DDERR_OUTOFCAPS:
            OutputDebugString("DDERR_OUTOFCAPS");
            break;
        case DDERR_OUTOFMEMORY:
            OutputDebugString("DDERR_OUTOFMEMORY");
            break;
        case DDERR_OUTOFVIDEOMEMORY:
            OutputDebugString("DDERR_OUTOFVIDEOMEMORY");
            break;
        case DDERR_OVERLAYCANTCLIP:
            OutputDebugString("DDERR_OVERLAYCANTCLIP");
            break;
        case DDERR_OVERLAYCOLORKEYONLYONEACTIVE:
            OutputDebugString("DDERR_OVERLAYCOLORKEYONLYONEACTIVE");
            break;
        case DDERR_PALETTEBUSY:
            OutputDebugString("DDERR_PALETTEBUSY");
            break;
        case DDERR_COLORKEYNOTSET:
            OutputDebugString("DDERR_COLORKEYNOTSET");
            break;
        case DDERR_SURFACEALREADYATTACHED:
            OutputDebugString("DDERR_SURFACEALREADYATTACHED");
            break;
        case DDERR_SURFACEALREADYDEPENDENT:
            OutputDebugString("DDERR_SURFACEALREADYDEPENDENT");
            break;
        case DDERR_SURFACEBUSY:
            OutputDebugString("DDERR_SURFACEBUSY");
            break;
        case DDERR_CANTLOCKSURFACE:
            OutputDebugString("DDERR_CANTLOCKSURFACE");
            break;
        case DDERR_SURFACEISOBSCURED:
            OutputDebugString("DDERR_SURFACEISOBSCURED");
            break;
        case DDERR_SURFACELOST:
            OutputDebugString("DDERR_SURFACELOST");
            break;
        case DDERR_SURFACENOTATTACHED:
            OutputDebugString("DDERR_SURFACENOTATTACHED");
            break;
        case DDERR_TOOBIGHEIGHT:
            OutputDebugString("DDERR_TOOBIGHEIGHT");
            break;
        case DDERR_TOOBIGSIZE:
            OutputDebugString("DDERR_TOOBIGSIZE");
            break;
        case DDERR_TOOBIGWIDTH:
            OutputDebugString("DDERR_TOOBIGWIDTH");
            break;
        case DDERR_UNSUPPORTED:
            OutputDebugString("DDERR_UNSUPPORTED");
            break;
        case DDERR_UNSUPPORTEDFORMAT:
            OutputDebugString("DDERR_UNSUPPORTEDFORMAT");
            break;
        case DDERR_UNSUPPORTEDMASK:
            OutputDebugString("DDERR_UNSUPPORTEDMASK");
            break;
        case DDERR_VERTICALBLANKINPROGRESS:
            OutputDebugString("DDERR_VERTICALBLANKINPROGRESS");
            break;
        case DDERR_WASSTILLDRAWING:
            OutputDebugString("DDERR_WASSTILLDRAWING");
            break;
        case DDERR_XALIGN:
            OutputDebugString("DDERR_XALIGN");
            break;
        case DDERR_INVALIDDIRECTDRAWGUID:
            OutputDebugString("DDERR_INVALIDDIRECTDRAWGUID");
            break;
        case DDERR_DIRECTDRAWALREADYCREATED:
            OutputDebugString("DDERR_DIRECTDRAWALREADYCREATED");
            break;
        case DDERR_NODIRECTDRAWHW:
            OutputDebugString("DDERR_NODIRECTDRAWHW");
            break;
        case DDERR_PRIMARYSURFACEALREADYEXISTS:
            OutputDebugString("DDERR_PRIMARYSURFACEALREADYEXISTS");
            break;
        case DDERR_NOEMULATION:
            OutputDebugString("DDERR_NOEMULATION");
            break;
        case DDERR_REGIONTOOSMALL:
            OutputDebugString("DDERR_REGIONTOOSMALL");
            break;
        case DDERR_CLIPPERISUSINGHWND:
            OutputDebugString("DDERR_CLIPPERISUSINGHWND");
            break;
        case DDERR_NOCLIPPERATTACHED:
            OutputDebugString("DDERR_NOCLIPPERATTACHED");
            break;
        case DDERR_NOHWND:
            OutputDebugString("DDERR_NOHWND");
            break;
        case DDERR_HWNDSUBCLASSED:
            OutputDebugString("DDERR_HWNDSUBCLASSED");
            break;
        case DDERR_HWNDALREADYSET:
            OutputDebugString("DDERR_HWNDALREADYSET");
            break;
        case DDERR_NOPALETTEATTACHED:
            OutputDebugString("DDERR_NOPALETTEATTACHED");
            break;
        case DDERR_NOPALETTEHW:
            OutputDebugString("DDERR_NOPALETTEHW");
            break;
        case DDERR_BLTFASTCANTCLIP:
            OutputDebugString("DDERR_BLTFASTCANTCLIP");
            break;
        case DDERR_NOBLTHW:
            OutputDebugString("DDERR_NOBLTHW");
            break;
        case DDERR_NODDROPSHW:
            OutputDebugString("DDERR_NODDROPSHW");
            break;
        case DDERR_OVERLAYNOTVISIBLE:
            OutputDebugString("DDERR_OVERLAYNOTVISIBLE");
            break;
        case DDERR_NOOVERLAYDEST:
            OutputDebugString("DDERR_NOOVERLAYDEST");
            break;
        case DDERR_INVALIDPOSITION:
            OutputDebugString("DDERR_INVALIDPOSITION");
            break;
        case DDERR_NOTAOVERLAYSURFACE:
            OutputDebugString("DDERR_NOTAOVERLAYSURFACE");
            break;
        case DDERR_EXCLUSIVEMODEALREADYSET:
            OutputDebugString("DDERR_EXCLUSIVEMODEALREADYSET");
            break;
        case DDERR_NOTFLIPPABLE:
            OutputDebugString("DDERR_NOTFLIPPABLE");
            break;
        case DDERR_CANTDUPLICATE:
            OutputDebugString("DDERR_CANTDUPLICATE");
            break;
        case DDERR_NOTLOCKED:
            OutputDebugString("DDERR_NOTLOCKED");
            break;
        case DDERR_CANTCREATEDC:
            OutputDebugString("DDERR_CANTCREATEDC");
            break;
        case DDERR_NODC:
            OutputDebugString("DDERR_NODC");
            break;
        case DDERR_WRONGMODE:
            OutputDebugString("DDERR_WRONGMODE");
            break;
        case DDERR_IMPLICITLYCREATED:
            OutputDebugString("DDERR_IMPLICITLYCREATED");
            break;
        case DDERR_NOTPALETTIZED:
            OutputDebugString("DDERR_NOTPALETTIZED");
            break;
        case DDERR_UNSUPPORTEDMODE:
            OutputDebugString("DDERR_UNSUPPORTEDMODE");
            break;
        case DDERR_NOMIPMAPHW:
            OutputDebugString("DDERR_NOMIPMAPHW");
            break;
        case DDERR_INVALIDSURFACETYPE:
            OutputDebugString("DDERR_INVALIDSURFACETYPE");
            break;
        case DDERR_DCALREADYCREATED:
            OutputDebugString("DDERR_DCALREADYCREATED");
            break;
        case DDERR_CANTPAGELOCK:
            OutputDebugString("DDERR_CANTPAGELOCK");
            break;
        case DDERR_CANTPAGEUNLOCK:
            OutputDebugString("DDERR_CANTPAGEUNLOCK");
            break;
        case DDERR_NOTPAGELOCKED:
            OutputDebugString("DDERR_NOTPAGELOCKED");
            break;
        case DDERR_NOTINITIALIZED:
            OutputDebugString("DDERR_NOTINITIALIZED");
            break;
        default:
            OutputDebugString("Unknown Error");
            break;
    }
    OutputDebugString("\n");
}

void TraceD3DError(HRESULT result) {
    switch (result) {
        case D3DERR_BADMAJORVERSION:
            OutputDebugString("D3DERR_BADMAJORVERSION");
            break;
        case D3DERR_BADMINORVERSION:
            OutputDebugString("D3DERR_BADMINORVERSION");
            break;
        case D3DERR_EXECUTE_CREATE_FAILED:
            OutputDebugString("D3DERR_EXECUTE_CREATE_FAILED");
            break;
        case D3DERR_EXECUTE_DESTROY_FAILED:
            OutputDebugString("D3DERR_EXECUTE_DESTROY_FAILED");
            break;
        case D3DERR_EXECUTE_LOCK_FAILED:
            OutputDebugString("D3DERR_EXECUTE_LOCK_FAILED");
            break;
        case D3DERR_EXECUTE_UNLOCK_FAILED:
            OutputDebugString("D3DERR_EXECUTE_UNLOCK_FAILED");
            break;
        case D3DERR_EXECUTE_LOCKED:
            OutputDebugString("D3DERR_EXECUTE_LOCKED");
            break;
        case D3DERR_EXECUTE_NOT_LOCKED:
            OutputDebugString("D3DERR_EXECUTE_NOT_LOCKED");
            break;
        case D3DERR_EXECUTE_FAILED:
            OutputDebugString("D3DERR_EXECUTE_FAILED");
            break;
        case D3DERR_EXECUTE_CLIPPED_FAILED:
            OutputDebugString("D3DERR_EXECUTE_CLIPPED_FAILED");
            break;
        case D3DERR_TEXTURE_NO_SUPPORT:
            OutputDebugString("D3DERR_TEXTURE_NO_SUPPORT");
            break;
        case D3DERR_TEXTURE_CREATE_FAILED:
            OutputDebugString("D3DERR_TEXTURE_CREATE_FAILED");
            break;
        case D3DERR_TEXTURE_DESTROY_FAILED:
            OutputDebugString("D3DERR_TEXTURE_DESTROY_FAILED");
            break;
        case D3DERR_TEXTURE_LOCK_FAILED:
            OutputDebugString("D3DERR_TEXTURE_LOCK_FAILED");
            break;
        case D3DERR_TEXTURE_UNLOCK_FAILED:
            OutputDebugString("D3DERR_TEXTURE_UNLOCK_FAILED");
            break;
        case D3DERR_TEXTURE_LOAD_FAILED:
            OutputDebugString("D3DERR_TEXTURE_LOAD_FAILED");
            break;
        case D3DERR_TEXTURE_SWAP_FAILED:
            OutputDebugString("D3DERR_TEXTURE_SWAP_FAILED");
            break;
        case D3DERR_TEXTURE_LOCKED:
            OutputDebugString("D3DERR_TEXTURE_LOCKED");
            break;
        case D3DERR_TEXTURE_NOT_LOCKED:
            OutputDebugString("D3DERR_TEXTURE_NOT_LOCKED");
            break;
        case D3DERR_TEXTURE_GETSURF_FAILED:
            OutputDebugString("D3DERR_TEXTURE_GETSURF_FAILED");
            break;
        case D3DERR_MATRIX_CREATE_FAILED:
            OutputDebugString("D3DERR_MATRIX_CREATE_FAILED");
            break;
        case D3DERR_MATRIX_DESTROY_FAILED:
            OutputDebugString("D3DERR_MATRIX_DESTROY_FAILED");
            break;
        case D3DERR_MATRIX_SETDATA_FAILED:
            OutputDebugString("D3DERR_MATRIX_SETDATA_FAILED");
            break;
        case D3DERR_MATRIX_GETDATA_FAILED:
            OutputDebugString("D3DERR_MATRIX_GETDATA_FAILED");
            break;
        case D3DERR_SETVIEWPORTDATA_FAILED:
            OutputDebugString("D3DERR_SETVIEWPORTDATA_FAILED");
            break;
        case D3DERR_MATERIAL_CREATE_FAILED:
            OutputDebugString("D3DERR_MATERIAL_CREATE_FAILED");
            break;
        case D3DERR_MATERIAL_DESTROY_FAILED:
            OutputDebugString("D3DERR_MATERIAL_DESTROY_FAILED");
            break;
        case D3DERR_MATERIAL_SETDATA_FAILED:
            OutputDebugString("D3DERR_MATERIAL_SETDATA_FAILED");
            break;
        case D3DERR_MATERIAL_GETDATA_FAILED:
            OutputDebugString("D3DERR_MATERIAL_GETDATA_FAILED");
            break;
        case D3DERR_LIGHT_SET_FAILED:
            OutputDebugString("D3DERR_LIGHT_SET_FAILED");
            break;
        case D3DERR_SCENE_IN_SCENE:
            OutputDebugString("D3DERR_SCENE_IN_SCENE");
            break;
        case D3DERR_SCENE_NOT_IN_SCENE:
            OutputDebugString("D3DERR_SCENE_NOT_IN_SCENE");
            break;
        case D3DERR_SCENE_BEGIN_FAILED:
            OutputDebugString("D3DERR_SCENE_BEGIN_FAILED");
            break;
        case D3DERR_SCENE_END_FAILED:
            OutputDebugString("D3DERR_SCENE_END_FAILED");
            break;
        default:
            OutputDebugString("Unknown Error");
            break;
    }
    OutputDebugString("\n");
}

HRESULT CALLBACK KeepDeviceDesc(
    LPGUID guid,
    LPSTR description,
    LPSTR name,
    LPD3DDEVICEDESC hal,
    LPD3DDEVICEDESC hel,
    LPVOID context
) {
    D3DDeviceInfo* info = static_cast<D3DDeviceInfo*>(context);

    if (strcmp(name, "Direct3D HAL") == 0) {
        info->halDesc = *hal;
    } else if (strcmp(name, "MMX Emulation") == 0) {
        info->mmxDesc = *hel;
    } else if (strcmp(name, "Ramp Emulation") == 0) {
        info->rampDesc = *hel;
    }
    return D3DENUMRET_OK;
}

b32 InitDirectDraw(void) {
    DDSCAPS caps;
    DDSURFACEDESC desc;
    DWORD red;
    DWORD green;
    DWORD blue;
    u8 redShift;
    u8 greenShift;
    u8 blueShift;

    if (DirectDrawCreate(&g_displayConfig.driver, &g_ddraw, NULL) != DD_OK) {
        return false;
    }
    if (g_ddraw->QueryInterface(IID_IDirectDraw2, reinterpret_cast<void**>(&g_ddraw2)) != DD_OK) {
        return false;
    }
    if (g_deviceSettings.caps.hardwareOnly == true) {
        g_deviceType = D3D_DEVICE_HAL;
    } else {
        QueryD3DDevices();
        g_deviceType = D3D_DEVICE_RAMP;
    }
    if (g_ddraw->SetCooperativeLevel(g_mainWindow, DDSCL_EXCLUSIVE | DDSCL_FULLSCREEN) != DD_OK) {
        return false;
    }
    if (g_ddraw->SetDisplayMode(g_windowRect.right, g_windowRect.bottom, PIXEL_BITS_16) != DD_OK) {
        return false;
    }
    ZeroMemory(&desc, sizeof(desc));
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DDSD_CAPS | DDSD_BACKBUFFERCOUNT;
    desc.ddsCaps.dwCaps =
        DDSCAPS_PRIMARYSURFACE | DDSCAPS_FLIP | DDSCAPS_COMPLEX | DDSCAPS_3DDEVICE;
    desc.dwBackBufferCount = 1;
    if (g_ddraw->CreateSurface(&desc, &g_primarySurface, NULL) != DD_OK) {
        return false;
    }
    if (g_deviceType == D3D_DEVICE_HAL) {
        caps.dwCaps = DDSCAPS_BACKBUFFER;
        if (g_primarySurface->GetAttachedSurface(&caps, &g_renderTarget) != DD_OK) {
            return false;
        }
    }
    ZeroMemory(&desc, sizeof(desc));
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DDSD_PIXELFORMAT;
    g_ddraw->GetDisplayMode(&desc);
    g_redMask = desc.ddpfPixelFormat.dwRBitMask;
    g_greenMask = desc.ddpfPixelFormat.dwGBitMask;
    g_blueMask = desc.ddpfPixelFormat.dwBBitMask;
    if (g_redMask != 0 && g_greenMask != 0 && g_blueMask != 0) {
        red = g_redMask;
        green = g_greenMask;
        blue = g_blueMask;
        redShift = 0;
        greenShift = 0;
        blueShift = 0;
        while (!(red & 1)) {
            red >>= 1;
            redShift++;
        }
        while (!(green & 1)) {
            green >>= 1;
            greenShift++;
        }
        while (!(blue & 1)) {
            blue >>= 1;
            blueShift++;
        }
        g_redShift = redShift;
        g_greenShift = greenShift;
        g_blueShift = blueShift;
        if (desc.ddpfPixelFormat.dwRGBBitCount == PIXEL_BITS_16) {
            g_redLoss = red == CHANNEL_MASK_5BIT ? 3 : 2;
            g_greenLoss = green == CHANNEL_MASK_5BIT ? 3 : 2;
            g_blueLoss = blue == CHANNEL_MASK_5BIT ? 3 : 2;
        }
    }
    return true;
}

void QueryD3DDevices(void) {
    D3DDeviceInfo info;
    HRESULT result;

    memset(&info, 0, sizeof(info));
    info.helCaps.dwSize = info.driverCaps.dwSize = sizeof(DDCAPS);
    result = g_ddraw2->GetCaps(&info.driverCaps, &info.helCaps);
    if (result == DD_OK) {
        if (g_ddraw2->QueryInterface(IID_IDirect3D2, reinterpret_cast<void**>(&g_d3d)) == DD_OK) {
            result = g_d3d->EnumDevices(KeepDeviceDesc, &info);
            if (result == DD_OK) {
                ReleaseComObject(g_d3d);
                g_deviceSettings.caps.driverCaps = info.driverCaps.dwCaps;
                g_deviceSettings.caps.surfaceCaps = info.driverCaps.ddsCaps.dwCaps;
                if (info.halDesc.dwFlags & D3DDD_TRICAPS) {
                    g_deviceSettings.caps.primCaps[D3D_DEVICE_HAL] = info.halDesc.dpcTriCaps;
                } else if (info.halDesc.dwFlags & D3DDD_LINECAPS) {
                    g_deviceSettings.caps.primCaps[D3D_DEVICE_HAL] = info.halDesc.dpcLineCaps;
                }
                if (info.mmxDesc.dwFlags & D3DDD_TRICAPS) {
                    g_deviceSettings.caps.primCaps[D3D_DEVICE_MMX] = info.mmxDesc.dpcTriCaps;
                } else if (info.halDesc.dwFlags & D3DDD_LINECAPS) {
                    g_deviceSettings.caps.primCaps[D3D_DEVICE_MMX] = info.mmxDesc.dpcLineCaps;
                }
                if (info.rampDesc.dwFlags & D3DDD_TRICAPS) {
                    g_deviceSettings.caps.primCaps[D3D_DEVICE_RAMP] = info.rampDesc.dpcTriCaps;
                } else if (info.rampDesc.dwFlags & D3DDD_LINECAPS) {
                    g_deviceSettings.caps.primCaps[D3D_DEVICE_RAMP] = info.rampDesc.dpcLineCaps;
                }
                g_deviceSettings.caps.zBufferDepth[D3D_DEVICE_HAL] = ZBufferDepth(&info.halDesc);
                g_deviceSettings.caps.zBufferDepth[D3D_DEVICE_MMX] = ZBufferDepth(&info.mmxDesc);
                g_deviceSettings.caps.zBufferDepth[D3D_DEVICE_RAMP] = ZBufferDepth(&info.rampDesc);
            } else {
                TraceD3DCallError("lpD3D->EnumDevices() returns ", result);
            }
        }
    } else {
        TraceDDrawError(result);
    }
}

DWORD __fastcall ZBufferDepth(D3DDEVICEDESC* desc) {
    if (desc->dwDeviceZBufferBitDepth & DDBD_16) {
        return 16;
    }
    if (desc->dwDeviceZBufferBitDepth & DDBD_24) {
        return 24;
    }
    return desc->dwDeviceZBufferBitDepth & DDBD_32 ? 32 : 0;
}

b32 RestoreSurfaces(BOOL restore) {
    b32 ok = true;

    if (restore) {
        if (g_primarySurface != NULL && g_primarySurface->IsLost() == DDERR_SURFACELOST
            && g_primarySurface->Restore() != DD_OK) {
            ok = false;
        }
        if (g_renderTarget != NULL && g_renderTarget->IsLost() == DDERR_SURFACELOST
            && g_renderTarget->Restore() != DD_OK) {
            ok = false;
        }
        if (g_zBuffer != NULL && g_zBuffer->IsLost() == DDERR_SURFACELOST
            && g_zBuffer->Restore() != DD_OK) {
            ok = false;
        }
    }
    return ok;
}

u16 ReadSurfaceWord(LPDIRECTDRAWSURFACE surface, i32 x, i32 pitch, i32 y) {
    DDSURFACEDESC desc;
    u16 value;

    ZeroMemory(&desc, sizeof(desc));
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DDSD_CAPS;
    desc.ddsCaps.dwCaps = DDSCAPS_SYSTEMMEMORY;
    surface->Lock(NULL, &desc, DDLOCK_WAIT | DDLOCK_READONLY | DDLOCK_NOSYSLOCK, NULL);
    value = static_cast<u16*>(desc.lpSurface)[y * pitch + x];
    surface->Unlock(desc.lpSurface);
    return value;
}

#ifdef GITEN_WIN10
// D157: sets the 3D view's viewport again, with the same data InitDirect3D gives it (640x328
// at the top, the clip range 0.5125 high). On Direct3D this changes nothing. dxwrapper, which
// gives the windowed mode, resets a device's viewport to the whole 640x480 screen on that
// device's first ordinary call (BeginScene, SetTransform, a draw) after the viewport was set,
// and ignores SetCurrentViewport with the viewport already current; the 3D view was then
// drawn 480/328 times too tall. Called after each BeginScene of the 3D device.
void ReapplyViewViewport(void) {
    D3DVIEWPORT2 viewport;

    if (g_viewport == NULL) {
        return;
    }
    ZeroMemory(&viewport, sizeof(viewport));
    viewport.dwSize = sizeof(viewport);
    viewport.dwWidth = 640;
    viewport.dwHeight = 328;
    viewport.dvClipX = -1.0f;
    viewport.dvClipWidth = 2.0f;
    viewport.dvClipY = 0.5125f;
    viewport.dvClipHeight = 1.025f;
    viewport.dvMinZ = 0.0f;
    viewport.dvMaxZ = 1.0f;
    g_viewport->SetViewport2(&viewport);
}
#endif

b32 InitDirect3D(void) {
    LPDIRECT3DMATERIAL2 material;
    LPDIRECT3DMATERIAL2 lighting;
    D3DVIEWPORT2 viewport;
    D3DMATERIALHANDLE lightingHandle;
    D3DMATERIALHANDLE backgroundHandle;
    D3DVALUE fogStart;
    D3DVALUE fogEnd;
    DDSURFACEDESC desc;
    D3DMATERIAL materialDesc;
    D3DMATERIAL lightingDesc;
    HRESULT result;

    if (g_ddraw->QueryInterface(IID_IDirect3D2, reinterpret_cast<void**>(&g_d3d)) != DD_OK) {
        return false;
    }
    if (g_deviceType == D3D_DEVICE_HAL) {
        memset(&desc, sizeof(desc), 0);
        desc.dwSize = sizeof(desc);
        desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_ZBUFFERBITDEPTH;
        desc.dwWidth = 640;
        desc.dwHeight = 480;
        desc.ddsCaps.dwCaps = DDSCAPS_ZBUFFER | DDSCAPS_VIDEOMEMORY;
        desc.dwZBufferBitDepth = 16;
        if (g_ddraw->CreateSurface(&desc, &g_zBuffer, NULL) != DD_OK
            || g_renderTarget->AddAttachedSurface(g_zBuffer) != DD_OK) {
            return false;
        }
    }
    if (g_deviceType == D3D_DEVICE_HAL) {
        result = g_d3d->CreateDevice(IID_IDirect3DHALDevice, g_renderTarget, &g_d3dDevice);
        if (result != D3D_OK) {
            g_renderTarget->DeleteAttachedSurface(0, g_zBuffer);
            ReleaseComObject(g_primarySurface);
            memset(&desc, sizeof(desc), 0);
            desc.dwSize = sizeof(desc);
            desc.dwFlags = DDSD_CAPS;
            desc.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE;
            g_ddraw->CreateSurface(&desc, &g_primarySurface, NULL);
            g_deviceType = D3D_DEVICE_MMX;
        }
    } else {
        result = !D3D_OK;
    }
    if (result != D3D_OK) {
        memset(&desc, sizeof(desc), 0);
        desc.dwSize = sizeof(desc);
        desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH;
        desc.dwWidth = g_viewClearRect.x2;
        desc.dwHeight = g_viewClearRect.y2;
        desc.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY | DDSCAPS_3DDEVICE;
        if (g_ddraw->CreateSurface(&desc, &g_renderTarget, NULL) != DD_OK) {
            return false;
        }
        memset(&desc, sizeof(desc), 0);
        desc.dwSize = sizeof(desc);
        if (g_renderTarget->GetSurfaceDesc(&desc) != DD_OK) {
            return false;
        }
        desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_ZBUFFERBITDEPTH;
        desc.ddsCaps.dwCaps = DDSCAPS_ZBUFFER | DDSCAPS_SYSTEMMEMORY;
        desc.dwZBufferBitDepth = 16;
        if (g_ddraw->CreateSurface(&desc, &g_zBuffer, NULL) != DD_OK) {
            return false;
        }
        if (g_renderTarget->AddAttachedSurface(g_zBuffer) != DD_OK) {
            return false;
        }
        result = !D3D_OK;
        if (g_deviceType == D3D_DEVICE_MMX) {
            result = g_d3d->CreateDevice(IID_IDirect3DMMXDevice, g_renderTarget, &g_d3dDevice);
            if (result != D3D_OK) {
                TraceD3DCallError("lpD3D->CreateDevice()@D3DDT_MMX returns ", result);
                g_deviceType = D3D_DEVICE_RAMP;
            }
        }
        if (result != D3D_OK
            && g_d3d->CreateDevice(IID_IDirect3DRampDevice, g_renderTarget, &g_d3dDevice)
                   != D3D_OK) {
            return false;
        }
    }
    g_bilinearFiltering = g_deviceSettings.caps.bilinearFiltering[static_cast<i32>(g_deviceType)];
    if (g_deviceType == D3D_DEVICE_HAL) {
        if (g_d3d->CreateDevice(IID_IDirect3DHALDevice, g_renderTarget, &g_screenDevice)
            != D3D_OK) {
            return false;
        }
    } else if (g_deviceType == D3D_DEVICE_MMX) {
        if (g_d3d->CreateDevice(IID_IDirect3DMMXDevice, g_renderTarget, &g_screenDevice)
            != D3D_OK) {
            return false;
        }
    } else if (g_d3d->CreateDevice(IID_IDirect3DRGBDevice, g_renderTarget, &g_screenDevice)
               != D3D_OK) {
        return false;
    }
    if (g_d3d->CreateViewport(&g_viewport, NULL) != D3D_OK) {
        return false;
    }
    if (g_d3dDevice->AddViewport(g_viewport) != D3D_OK) {
        return false;
    }
    ZeroMemory(&viewport, sizeof(viewport));
    viewport.dwSize = sizeof(viewport);
    viewport.dwWidth = 640;
    viewport.dwHeight = 328;
    viewport.dvClipX = -1.0f;
    viewport.dvClipWidth = 2.0f;
    viewport.dvClipY = 0.5125f;
    viewport.dvClipHeight = 1.025f;
    viewport.dvMinZ = 0.0f;
    viewport.dvMaxZ = 1.0f;
    if (g_viewport->SetViewport2(&viewport) != D3D_OK) {
        return false;
    }
    if (g_d3dDevice->SetCurrentViewport(g_viewport) != D3D_OK) {
        return false;
    }
    if (g_d3d->CreateViewport(&g_screenViewport, NULL) != D3D_OK) {
        return false;
    }
    if (g_screenDevice->AddViewport(g_screenViewport) != D3D_OK) {
        return false;
    }
    ZeroMemory(&viewport, sizeof(viewport));
    viewport.dwSize = sizeof(viewport);
    viewport.dwWidth = g_viewClearRect.x2;
    viewport.dwHeight = g_viewClearRect.y2;
    viewport.dvClipX = -1.0f / 3.0f;
    viewport.dvClipWidth = 2.0f / 3.0f;
    viewport.dvMinZ = 0.0f;
    viewport.dvMaxZ = 1.0f;
    viewport.dvClipHeight = g_viewClearRect.x2 * 2.0 / g_viewClearRect.y2 * 1.0 / 3.0;
    viewport.dvClipY = viewport.dvClipHeight * 1.0f / 6.0f;
    if (g_screenViewport->SetViewport2(&viewport) != D3D_OK) {
        return false;
    }
    if (g_screenDevice->SetCurrentViewport(g_screenViewport) != D3D_OK) {
        return false;
    }
    g_d3d->CreateMaterial(&material, NULL);
    ZeroMemory(&materialDesc, sizeof(materialDesc));
    materialDesc.dwSize = sizeof(materialDesc);
    material->SetMaterial(&materialDesc);
    material->GetHandle(g_d3dDevice, &backgroundHandle);
    g_viewport->SetBackground(backgroundHandle);
    g_d3d->CreateMaterial(&lighting, NULL);
    ZeroMemory(&lightingDesc, sizeof(lightingDesc));
    lightingDesc.dwSize = sizeof(lightingDesc);
    lightingDesc.diffuse.r = 1.0f;
    lightingDesc.diffuse.g = 1.0f;
    lightingDesc.diffuse.b = 1.0f;
    lightingDesc.diffuse.a = 1.0f;
    lightingDesc.ambient.r = 1.0f;
    lightingDesc.ambient.g = 1.0f;
    lightingDesc.ambient.b = 1.0f;
    lightingDesc.ambient.a = 1.0f;
    lightingDesc.dwRampSize = 16;
    lightingDesc.power = 1.0f;
    lighting->SetMaterial(&lightingDesc);
    lighting->GetHandle(g_d3dDevice, &lightingHandle);
    g_d3dDevice->SetLightState(D3DLIGHTSTATE_MATERIAL, lightingHandle);
    fogStart = 800.5f;
    fogEnd = 1280.8f;
    g_d3dDevice->SetLightState(D3DLIGHTSTATE_FOGMODE, D3DFOG_LINEAR);
    g_d3dDevice->SetLightState(D3DLIGHTSTATE_FOGSTART, *reinterpret_cast<DWORD*>(&fogStart));
    g_d3dDevice->SetLightState(D3DLIGHTSTATE_FOGEND, *reinterpret_cast<DWORD*>(&fogEnd));
    g_d3dDevice->SetRenderState(D3DRENDERSTATE_FOGCOLOR, RGB_MAKE(0xff, 0xff, 0xff));
    SetViewMatrix(g_viewMatrix, g_cameraFrom, g_cameraAt);
    g_d3dDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, &g_viewMatrix);
    SetProjectionMatrix(g_projectionMatrix, 160.0f, 160.0f, 1281.0f);
    g_d3dDevice->SetTransform(D3DTRANSFORMSTATE_PROJECTION, &g_projectionMatrix);
    g_d3dDevice->SetRenderState(D3DRENDERSTATE_COLORKEYENABLE, true);
    g_d3dDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
    g_d3dDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
    if (g_deviceSettings.caps.blendMode[static_cast<i32>(g_deviceType)] == BLEND_MODE_ALPHA) {
        SetDeviceAlphaBlend(g_d3dDevice, true);
    } else {
        SetDeviceAlphaBlend(g_d3dDevice, false);
    }
    if (g_deviceType != D3D_DEVICE_MMX) {
        g_d3dDevice->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE);
    } else {
        g_d3dDevice->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_CCW);
    }
    g_d3dDevice->SetRenderState(D3DRENDERSTATE_ZENABLE, true);
    g_d3dDevice->SetRenderState(D3DRENDERSTATE_ZFUNC, D3DCMP_LESSEQUAL);
    g_d3dDevice->SetRenderState(D3DRENDERSTATE_ZVISIBLE, false);
    g_d3dDevice->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, true);
    g_d3dDevice->SetRenderState(D3DRENDERSTATE_SHADEMODE, D3DSHADE_GOURAUD);
    if (g_deviceSettings.caps.dither[static_cast<i32>(g_deviceType)]) {
        g_d3dDevice->SetRenderState(D3DRENDERSTATE_DITHERENABLE, true);
    } else {
        g_d3dDevice->SetRenderState(D3DRENDERSTATE_DITHERENABLE, false);
    }
    g_d3dDevice->SetRenderState(D3DRENDERSTATE_SPECULARENABLE, false);
    g_d3dDevice->SetRenderState(D3DRENDERSTATE_TEXTUREPERSPECTIVE, true);
    g_d3dDevice->SetRenderState(D3DRENDERSTATE_ANTIALIAS, false);
    if (g_bilinearFiltering) {
        SetTextureFiltering(D3DFILTER_LINEAR);
    } else {
        SetTextureFiltering(D3DFILTER_NEAREST);
    }
    g_d3dDevice->SetRenderState(D3DRENDERSTATE_TEXTUREMAPBLEND, D3DTBLEND_MODULATE);
    g_d3dDevice->SetRenderState(D3DRENDERSTATE_ALPHAFUNC, D3DCMP_NEVER);
    if (g_deviceType == D3D_DEVICE_HAL) {
        g_screenDevice->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE);
        g_screenDevice->SetRenderState(D3DRENDERSTATE_COLORKEYENABLE, true);
        g_screenDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
        g_screenDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
        if (g_deviceSettings.caps.blendMode[static_cast<i32>(g_deviceType)] == BLEND_MODE_ALPHA) {
            SetDeviceAlphaBlend(g_screenDevice, true);
        } else {
            SetDeviceAlphaBlend(g_screenDevice, false);
        }
    } else {
        g_screenDevice->SetRenderState(D3DRENDERSTATE_COLORKEYENABLE, true);
        g_screenDevice->SetRenderState(D3DRENDERSTATE_SHADEMODE, D3DSHADE_FLAT);
        g_screenDevice->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, false);
        g_screenDevice->SetRenderState(D3DRENDERSTATE_TEXTUREMAPBLEND, D3DTBLEND_DECAL);
        g_screenDevice->SetRenderState(D3DRENDERSTATE_ALPHAFUNC, D3DCMP_NEVER);
        g_screenDevice->SetRenderState(D3DRENDERSTATE_SPECULARENABLE, false);
    }
    ZeroMemory(&g_textureFormat, sizeof(g_textureFormat));
    g_d3dDevice->EnumTextureFormats(ChooseTextureFormat, &g_textureFormat);
    return true;
}

b32 InitDirectSound(void) {
    WAVEFORMATEX format;
    DSBUFFERDESC desc;

    if (DirectSoundCreate(NULL, &g_directSound, NULL) != DS_OK) {
        return false;
    }
    if (g_directSound->SetCooperativeLevel(g_mainWindow, DSSCL_NORMAL) != DS_OK) {
        g_directSound->Release();
        return false;
    }
    ZeroMemory(&format, sizeof(format));
    format.cbSize = 0;
    ZeroMemory(&desc, sizeof(desc));
    format.wFormatTag = WAVE_FORMAT_PCM;
    format.nChannels = 1;
    format.nSamplesPerSec = 22050;
    format.nBlockAlign = 2;
    format.wBitsPerSample = 16;
    format.nAvgBytesPerSec = 44100;
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DSBCAPS_CTRLDEFAULT;
    s_shortBufferSize = desc.dwBufferBytes = 0x204cc;
    desc.lpwfxFormat = &format;
    if (g_directSound->CreateSoundBuffer(&desc, &g_shortSoundBuffer, NULL) != DS_OK) {
        return false;
    }
    s_longBufferSize = desc.dwBufferBytes = format.nAvgBytesPerSec * 9;
    if (g_directSound->CreateSoundBuffer(&desc, &g_longSoundBuffer, NULL) != DS_OK) {
        return false;
    }
    g_shortSoundBuffer->SetVolume(-300);
    g_longSoundBuffer->SetVolume(-300);
    return true;
}

void PlaySoundEffect(i16 sound) {
    HRSRC resource;
    WaveResource* wave;
    DWORD size;
    DWORD flags;
    LPDIRECTSOUNDBUFFER buffer;
    DWORD capacity;
    DWORD status;
    void* data1;
    DWORD size1;
    void* data2;
    DWORD size2;

    if (!g_soundEnabled || sound < 1 || sound >= SOUND_COUNT) {
        return;
    }
    if (sound == SOUND_STOP) {
        g_shortSoundBuffer->Stop();
        g_longSoundBuffer->Stop();
        return;
    }
    if (s_soundResources[sound - 1] == 0) {
        return;
    }
    resource = FindResource(NULL, MAKEINTRESOURCE(s_soundResources[sound - 1]), "WAVE");
    if (resource == NULL) {
        return;
    }
    wave = static_cast<WaveResource*>(LockResource(LoadResource(NULL, resource)));
    if (wave == NULL) {
        return;
    }
    size = wave->dataSize;
    flags = 0;
    if (sound == SOUND_LOOP_FIRST || sound == SOUND_LOOP_SECOND) {
        flags = DSBPLAY_LOOPING;
    }
    buffer = g_shortSoundBuffer;
    capacity = s_shortBufferSize;
    if (size > 0x19000) {
        buffer = g_longSoundBuffer;
        capacity = s_longBufferSize;
    }
    buffer->GetStatus(&status);
    if (status & DSERR_BUFFERLOST) {
        buffer->Restore();
    }
    if (status & DSBSTATUS_PLAYING) {
        buffer->Stop();
    }
    if (buffer->Lock(0, size, &data1, &size1, &data2, &size2, 0) != DS_OK) {
        return;
    }
    memset(data1, 0, capacity);
    memcpy(data1, wave->samples, size1);
    buffer->Unlock(data1, size1, data2, size2);
    buffer->SetCurrentPosition(0);
    buffer->Play(0, 0, flags);
}

b32 InitDirectInput(void) {
    if (FAILED(DirectInputCreate(g_instance, DIRECTINPUT_VERSION, &g_directInput, NULL))) {
        return false;
    }
    if (FAILED(g_directInput->CreateDevice(GUID_SysMouse, &g_mouseDevice, NULL))) {
        return false;
    }
    if (FAILED(g_mouseDevice->SetDataFormat(&c_dfDIMouse))) {
        return false;
    }
    if (FAILED(
            g_mouseDevice->SetCooperativeLevel(g_mainWindow, DISCL_NONEXCLUSIVE | DISCL_FOREGROUND)
        )) {
        return false;
    }
    if (FAILED(g_directInput->CreateDevice(GUID_SysKeyboard, &g_keyboardDevice, NULL))) {
        return false;
    }
    if (FAILED(g_keyboardDevice->SetDataFormat(&c_dfDIKeyboard))) {
        return false;
    }
    return SUCCEEDED(
        g_keyboardDevice->SetCooperativeLevel(g_mainWindow, DISCL_NONEXCLUSIVE | DISCL_FOREGROUND)
    );
}

void ReleaseDirectInput(void) {
    ReleaseInputDevice(g_mouseDevice);
    ReleaseInputDevice(g_keyboardDevice);
    ReleaseComObject(g_directInput);
}

void AcquireInput(BOOL acquire) {
    SetInputDeviceAcquired(g_mouseDevice, acquire);
    SetInputDeviceAcquired(g_keyboardDevice, acquire);
}

GZ_ENUM_RETURN(MouseButtonBits, u8) PollMouseButtons(void) {
    DIMOUSESTATE state;
    u8 buttons = MOUSE_BUTTONS_NONE;
    u8 left;
    u8 right;

    if (g_mouseDevice != NULL) {
        HRESULT result;
        for (;;) {
            result = g_mouseDevice->GetDeviceState(sizeof(state), &state);
            if (result != DIERR_INPUTLOST && result != DIERR_NOTACQUIRED
                || SUCCEEDED(result = g_mouseDevice->Acquire())) {
                if (result == DIERR_INPUTLOST) {
                    continue;
                }
                left = state.rgbButtons[0];
                right = state.rgbButtons[1];
            } else {
                right = left = 0;
            }
            break;
        }
        if (FAILED(result)) {
            right = left = 0;
        }
    } else {
        right = left = 0;
    }
    left &= 0x80;
    right &= 0x80;
    if (left) {
        buttons = MOUSE_LEFT_DOWN;
    }
    RecordMouseButtonEdges(buttons, left, s_leftButton, 0);
    if (right) {
        buttons |= MOUSE_RIGHT_DOWN;
    }
    RecordMouseButtonEdges(buttons, right, s_rightButton, MOUSE_RIGHT_SHIFT);
    return static_cast<GZ_ENUM_RETURN(MouseButtonBits, u8)>(buttons);
}

void ClearScreenSurfaces(void) {
    DDBLTFX fx;

    ZeroMemory(&fx, sizeof(fx));
    fx.dwSize = sizeof(fx);
    fx.dwFillColor = 0;
    if (g_deviceType == D3D_DEVICE_HAL) {
        g_primarySurface->Blt(NULL, NULL, NULL, DDBLT_COLORFILL | DDBLT_WAIT, &fx);
        g_renderTarget->Blt(NULL, NULL, NULL, DDBLT_COLORFILL | DDBLT_WAIT, &fx);
    } else {
        g_primarySurface->Blt(NULL, NULL, NULL, DDBLT_COLORFILL | DDBLT_WAIT, &fx);
    }
}
