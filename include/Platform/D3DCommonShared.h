#ifndef INCLUDE_PLATFORM_D3DCOMMONSHARED_H
#define INCLUDE_PLATFORM_D3DCOMMONSHARED_H

// Declarations shared by the game logic and its Windows backend.

#define DEGREES_TO_RADIANS 0.017453292519944444

extern LPDIRECTDRAWSURFACE g_zBuffer;
extern IDirectDraw* g_ddraw;
extern LPDIRECTSOUND g_directSound;
extern IDirect3DDevice2* g_screenDevice;
extern LPDIRECTSOUNDBUFFER g_shortSoundBuffer;
extern LPDIRECTSOUNDBUFFER g_longSoundBuffer;
extern LPDIRECT3D2 g_d3d;
extern LPDIRECTDRAW2 g_ddraw2;
extern IDirect3DViewport2* g_screenViewport;
extern IDirect3DViewport2* g_viewport;
extern LPDIRECTDRAWSURFACE g_primarySurface;
extern LPDIRECTDRAWSURFACE g_renderTarget;
extern IDirect3DDevice2* g_d3dDevice;
extern D3DMATRIX g_identityMatrix;
void SetViewMatrix(D3DMATRIX& m, D3DVECTOR& from, D3DVECTOR& at);
void SetProjectionMatrix(D3DMATRIX& m, D3DVALUE nearPlane, D3DVALUE scale, D3DVALUE farPlane);
void ReleaseDirectInput(void);

#endif // INCLUDE_PLATFORM_D3DCOMMONSHARED_H
