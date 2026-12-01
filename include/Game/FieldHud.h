#ifndef GITEN_GAME_FIELDHUD_H
#define GITEN_GAME_FIELDHUD_H

#include <rva.h>

#include <EnumDomain.h>
#include <Game/GameState.h>
#include <Game/SceneHotspotKind.h>
#include <Game/ViewDirection.h>
#include <Ints.h>
#include <Ui/Panel.h>

b16 CanOpenAutomap(void);

void RevealAutomapCells(i16 x, i16 y);

MapCoord GetAreaSize(i16 level);

i16 GetWorldBlock(void);

MapCoord GetWorldViewOrigin(void);

i16 CommandRowHandler(PanelRow* row, i16 value, i16 op);
i16 ReorderRowHandler(PanelRow* row, i16 value, i16 op);
i16 StatusRowHandler(PanelRow* row, i16 value, i16 op);
i16 SkillRowHandler(PanelRow* row, i16 value, i16 op);
i16 ItemRowHandler(PanelRow* row, i16 value, i16 op);
b16 CanHumanMemberAct(void);
i16 DdsRowHandler(PanelRow* row, i16 value, i16 op);
i16 FightRowHandler(PanelRow* row, i16 value, i16 op);
i16 TalkRowHandler(PanelRow* row, i16 value, i16 op);
i16 MappingRowHandler(PanelRow* row, i16 value, i16 op);
i16 MenuRowHandler(PanelRow* row, i16 value, i16 op);
void SetFieldPanelImage(u32 image);
b32 RunFieldPanelRow(i16 row, i32 op, u16 clear, u16 set);
b32 SetFieldPanelRowChecked(i16 row, i16 on);
b32 IsFieldPanelRowChecked(i16 row);
void TalkCommand(void);
void FightCommand(i16 id);
void GunCommand(i16 id);
void SkillCommand(i16 id);
void ItemCommand(i16 id);
b16 CanMemberAct(i16 id);
void DefenceCommand(i16 id);
void ReturnCommand(i16 id);
void DdsCommand(void);
void StatusCommand(void);
i16 WorldRowHandler(PanelRow* row, i16 value, i16 op);

u32 LoadMenuImage(i16 id);

MapCoord GetPanelSize(Panel* panel);

void FlushPlaneUpdates(void);

void RedrawFieldAt(i16 x, i16 y, GZ_ENUM_PARAM(ViewDirection, i16) direction);

i16 CountHotspotsOfKind(GZ_ENUM_PARAM(SceneHotspotKind, i16) kind, b16 consume);

i16 RequestTalk(void);

void RefreshStatusPanel(i16 force);

extern i16 g_viewX;
extern i16 g_viewY;
extern i16 g_viewReset;

b16 PrepareFieldRedraw(i16 force);

void ResetWorldCursorCell(void);
void FreeFieldImage(void);
b16 RebuildFieldView(void);

void InitWorldPanel(void);

#endif
