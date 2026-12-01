#ifndef INCLUDE_TEXT_FONTSHARED_H
#define INCLUDE_TEXT_FONTSHARED_H

// Declarations shared by the game logic and its Windows backend.

#define ReadStringTextChar(code, text, pos)                                                        \
    ReadTextChar((code), reinterpret_cast<const u8*>(text), (pos))

#define TITLE_MENU_NEW_GAME_AREA 0x1e

#define TITLE_MENU_CONTINUE_AREA 0x1f

#define GetHotspotAreaImage(area, state) (s_hotspotImages[s_hotspotAreas[(area)].images][(state)])

#define MAP_CELL 16

#define GAUGE_LEFT 56

#define GAUGE_WIDTH 80

#define PARTY_PANEL_WIDTH 192

#define PARTY_PANEL_HEIGHT 64

#define LAYER_HIT(layer, px, py)                                                                   \
    ((layer)->visible && (layer)->x <= (px) && (layer)->x + (layer)->source.right > (px)           \
     && (layer)->y <= (py) && (layer)->y + (layer)->source.bottom > (py))

extern POINT s_layerOrigin[SCREEN_LAYER_COUNT];
void SetTextPlaneCursor(i16 plane, i16 x, i16 y);
i16 GetActiveTextPlaneIndent(i16 plane);
void ScrollTextPlaneSurface(i16 plane);
void EraseTextPlaneText(i16 plane);
void ClearTextPlane(i16 plane);
i16 FindTextPlaneByKind(i16 kind);
extern HotspotArea s_hotspotAreas[88];
void HighlightHotspot(i16 plane, i16 id, i16 on);
b32 PaintLayer(GZ_ENUM_PARAM(ScreenLayerSlot, i32) slot, ScreenLayer* layer);

#endif // INCLUDE_TEXT_FONTSHARED_H
