#include <rva.h>

#include <Gfx/VramCell.h>

u8* BuildCellMask(const u8 (*planes)[4], u8* mask) {
    i16 i;
    i16 j;
    for (i = 0; i < 8; i++) {
        mask[i] = 0;
        for (j = 0; j < 4; j++) {
            mask[i] |= planes[i][j];
        }
    }
    return mask;
}

void AndCellMask(CellRow* cell, const u8* mask) {
    i16 i;
    for (i = 0; i < 8; i++) {
        cell[i].mask &= mask[i];
    }
}

void RemapCellPlanes(u8 (*planes)[4], const u8* entries) {}

void FillCell(CellRow* cell, i16 color) {}

void PackCell(CellRow* cell, const u8 (*planes)[4], const u8* mask) {
    i16 i;
    for (i = 0; i < 8; i++) {
        PackCellRow(&cell[i], planes[i], mask[i], 4);
    }
}

void PackCell3(CellRow3* cell, const u8 (*planes)[4], const u8* mask) {
    i16 i;
    for (i = 0; i < 8; i++) {
        PackCellRow(&cell[i], planes[i], mask[i], 3);
    }
}

void PackCell2(CellRow2* cell, const u8 (*planes)[4], const u8* mask) {
    i16 i;
    for (i = 0; i < 8; i++) {
        PackCellRow(&cell[i], planes[i], mask[i], 2);
    }
}

void PackCell1(CellRow1* cell, const u8 (*planes)[4], const u8* mask) {
    i16 i;
    for (i = 0; i < 8; i++) {
        PackCellRow(&cell[i], planes[i], mask[i], 1);
    }
}

b32 GetLegacyCellPackResult(void) {
    return false;
}

b32 GetLegacyCellMaskResult(void) {
    return false;
}

b16 GetLegacyCellWidthResult(void) {
    return false;
}

b16 GetLegacyCellHeightResult(void) {
    return false;
}

ub8 GetLegacyCellPixelResult(void) {
    return false;
}

b16 GetLegacyCellPlaneResult(void) {
    return false;
}
