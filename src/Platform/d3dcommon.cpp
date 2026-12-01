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

LPDIRECTDRAWSURFACE g_zBuffer;

IDirectDraw* g_ddraw;

LPDIRECTSOUND g_directSound;

IDirect3DDevice2* g_screenDevice;

IUnknown* g_roomObject = NULL;

LPDIRECTSOUNDBUFFER g_shortSoundBuffer = NULL;

LPDIRECTSOUNDBUFFER g_longSoundBuffer = NULL;

LPDIRECT3D2 g_d3d = NULL;

LPDIRECTDRAW2 g_ddraw2 = NULL;

DDBLTFX g_clearBltFx = {0};

IDirect3DViewport2* g_screenViewport = NULL;

IDirect3DViewport2* g_viewport = NULL;

LPDIRECTDRAWSURFACE g_primarySurface = NULL;

LPDIRECTDRAWSURFACE g_renderTarget = NULL;

IDirect3DDevice2* g_d3dDevice = NULL;

void SetZeroMatrix(D3DMATRIX& m) {
    int i;
    int j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            m(i, j) = 0.0f;
        }
    }
}

void SetTranslateMatrix(D3DMATRIX& m, D3DVALUE x, D3DVALUE y, D3DVALUE z) {
    m = g_identityMatrix;
    m(3, 0) = x;
    m(3, 1) = y;
    m(3, 2) = z;
}

void SetScaleMatrix(D3DMATRIX& m, D3DVALUE x, D3DVALUE y, D3DVALUE z) {
    m = g_identityMatrix;
    m(0, 0) = x;
    m(1, 1) = y;
    m(2, 2) = z;
}

void SetRotateXMatrix(D3DMATRIX& m, D3DVALUE degrees) {
    D3DVALUE c = D3DVAL(cos(degrees * DEGREES_TO_RADIANS));
    D3DVALUE s = D3DVAL(sin(degrees * DEGREES_TO_RADIANS));

    m = g_identityMatrix;
    m(1, 1) = c;
    m(1, 2) = s;
    s = -s;
    m(2, 1) = s;
    m(2, 2) = c;
}

void SetRotateYMatrix(D3DMATRIX& m, D3DVALUE degrees) {
    D3DVALUE c = D3DVAL(cos(degrees * DEGREES_TO_RADIANS));
    D3DVALUE s = D3DVAL(sin(degrees * DEGREES_TO_RADIANS));
    D3DVALUE ns = -s;

    m = g_identityMatrix;
    m(0, 0) = c;
    m(0, 2) = ns;
    m(2, 0) = s;
    m(2, 2) = c;
}

void SetRotateZMatrix(D3DMATRIX& m, D3DVALUE degrees) {
    D3DVALUE c = D3DVAL(cos(degrees * DEGREES_TO_RADIANS));
    D3DVALUE s = D3DVAL(sin(degrees * DEGREES_TO_RADIANS));

    m = g_identityMatrix;
    m(0, 0) = c;
    m(0, 1) = s;
    s = -s;
    m(1, 0) = s;
    m(1, 1) = c;
}

void ProjectVector(D3DMATRIX* matrix, D3DVECTOR* in, D3DVECTOR* out) {
    D3DVALUE w;
    D3DVALUE yz;

    yz = in->y * (*matrix)(1, 0);
    yz += in->z * (*matrix)(2, 0);
    yz += in->x * (*matrix)(0, 0);
    const D3DVALUE& translationX = (*matrix)(3, 0);
    out->x = yz + translationX;
    yz = in->y * (*matrix)(1, 1);
    yz += in->z * (*matrix)(2, 1);
    yz += in->x * (*matrix)(0, 1);
    const D3DVALUE& translationY = (*matrix)(3, 1);
    out->y = yz + translationY;
    yz = in->y * (*matrix)(1, 2);
    yz += in->z * (*matrix)(2, 2);
    yz += in->x * (*matrix)(0, 2);
    const D3DVALUE& translationZ = (*matrix)(3, 2);
    out->z = yz + translationZ;
    yz = in->y * (*matrix)(1, 3);
    w = (yz + in->z * (*matrix)(2, 3)) + in->x * (*matrix)(0, 3) + (*matrix)(3, 3);
    out->x /= w;
    out->y /= w;
    out->z /= w;
    out->x = out->x * 160.0f / out->z * 2.0f - -320.0f;
    out->y = 164.0f - out->y * 160.0f / out->z * 2.0f;
}

void MultiplyMatrix(D3DMATRIX& a, D3DMATRIX& b, D3DMATRIX& product) {
    int i;
    int j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            product(i, j) =
                a(i, 0) * b(0, j) + a(i, 1) * b(1, j) + a(i, 2) * b(2, j) + a(i, 3) * b(3, j);
        }
    }
}

void SetViewMatrix(D3DMATRIX& m, D3DVECTOR& from, D3DVECTOR& at) {
    D3DVECTOR up;
    D3DVECTOR right;
    D3DVECTOR view;
    D3DVECTOR worldUp(0.0f, 1.0f, 0.0f);

    m = g_identityMatrix;
    view = Normalize(at - from);
    right = CrossProduct(worldUp, view);
    up = CrossProduct(view, right);
    right = Normalize(right);
    up = Normalize(up);
    m(0, 0) = right.x;
    m(1, 0) = right.y;
    m(2, 0) = right.z;
    m(0, 1) = up.x;
    m(1, 1) = up.y;
    m(2, 1) = up.z;
    m(0, 2) = view.x;
    m(1, 2) = view.y;
    m(2, 2) = view.z;
    m(3, 0) = -DotProduct(right, from);
    m(3, 1) = -DotProduct(up, from);
    m(3, 2) = -DotProduct(view, from);
}

void SetProjectionMatrix(D3DMATRIX& m, D3DVALUE nearPlane, D3DVALUE scale, D3DVALUE farPlane) {
    m(0, 0) = 1.0f;
    m(0, 1) = 0.0f;
    m(0, 2) = 0.0f;
    m(0, 3) = 0.0f;
    m(1, 0) = 0.0f;
    m(1, 1) = 1.0f;
    m(1, 2) = 0.0f;
    m(1, 3) = 0.0f;
    m(2, 0) = 0.0f;
    m(2, 1) = 0.0f;
    m(2, 2) = farPlane * scale / (nearPlane * (farPlane - nearPlane));
    m(2, 3) = scale / nearPlane;
    m(3, 0) = 0.0f;
    m(3, 1) = 0.0f;
    m(3, 2) = -(farPlane * scale) / (farPlane - nearPlane);
    m(3, 3) = 0.0f;
}

void ReleaseDirectX(void) {
    ReleaseDirectInput();
    ReleaseComObject(g_shortSoundBuffer);
    ReleaseComObject(g_longSoundBuffer);
    ReleaseComObject(g_directSound);
    ReleaseComObject(g_screenViewport);
    ReleaseComObject(g_screenDevice);
    ReleaseComObject(g_viewport);
    ReleaseComObject(g_d3dDevice);
    ReleaseComObject(g_d3d);
    ReleaseComObject(g_zBuffer);
    ReleaseComObject(g_renderTarget);
    ReleaseComObject(g_roomObject);
    ReleaseComObject(g_primarySurface);
    ReleaseComObject(g_ddraw2);
    ReleaseComObject(g_ddraw);
}

i16 MapEffectSoundId(i16 id) {
    if (id == 11) {
        return 25;
    }
    if (id == 19) {
        return 17;
    }
    if (id == 23) {
        return 52;
    }
    if (id == 30) {
        return 10;
    }
    if (id == 32) {
        return 10;
    }
    if (id == 59) {
        return 100;
    }
    if (id == 62) {
        return 60;
    }
    if (id == 63) {
        return 50;
    }
    if (id == 64 || id == 80) {
        return 39;
    }
    if (id == 83) {
        return 61;
    }
    if (id == 86) {
        return 45;
    }
    if (id == 103) {
        return 107;
    }
    if (id == 99) {
        return 83;
    }
    if (id == 106) {
        return 88;
    }
    return id;
}

i16 MapSoundEffectId(i16 id) {
    if (id == 11) {
        return 25;
    }
    if (id == 19) {
        return 17;
    }
    if (id == 23) {
        return 52;
    }
    if (id == 30) {
        return 10;
    }
    if (id == 32) {
        return 10;
    }
    if (id == 59) {
        return 5;
    }
    if (id == 62) {
        return 60;
    }
    if (id == 63) {
        return 50;
    }
    if (id == 64 || id == 80) {
        return 39;
    }
    if (id == 83) {
        return 61;
    }
    if (id == 86) {
        return 45;
    }
    if (id == 103) {
        return 107;
    }
    if (id == 99) {
        return 83;
    }
    if (id == 106) {
        return 88;
    }
    return id;
}
