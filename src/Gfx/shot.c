#include <rva.h>
#include <Platform/ByteOrder.h>

#include <File/DataFile.h>
#include <File/DataFileKind.h>
#include <Game/GameState.h>
#include <Game/StateStack.h>
#include <Gfx/Motion.h>
#include <Gfx/Shot.h>

static ShotFile s_shotData = {0};

static Vec3 s_shotPos = {0};

static Body s_shotMotion = {0};

static Vec3 s_shotStart = {0};

static Vec3 s_shotTarget = {0};

static ShotTable s_shotTableData = {0};

static ShotTable* s_shotTable = NULL;

static double s_shotSlope = 0;

static i16 s_shotPower = 0;

void LoadShotTable(FILE* fp) {
    u16 i;
    s_shotTable = &s_shotTableData;
    ReadRawBlock(fp, &s_shotData);
    FixLe16Table(s_shotData.table);
#ifdef GITEN_N64
    // After the offset table come the shot kinds' Body records (x, y, z, then velocity, all
    // i16), little-endian on disc (ISSUES I-004). Bytes past the block read are zero.
    SwapLe16Array(
        s_shotData.bytes + 2 + 2 * s_shotData.table.count,
        (sizeof(s_shotData.bytes) - 2 - 2 * s_shotData.table.count) / 2
    );
#endif
    s_shotTable->count = s_shotData.table.count;
    for (i = 0; i < s_shotData.table.count; i++) {
        s_shotTable->kinds[i] = (Body*)(s_shotData.bytes + s_shotData.table.offsets[i]);
    }
}

i16 SetShotPath(i16 fromX, i16 fromY, i16 toX, i16 toY) {
    MapCoord origin = GetMapCoord();
    i16 distance;
    i16 dx, dz;
    double lateral;
    RotateOffset(&fromX, &fromY, origin.x, origin.y, g_party.field.pos.direction);
    RotateOffset(&toX, &toY, origin.x, origin.y, g_party.field.pos.direction);
    distance = toY - fromY;
    CellToField(fromX, fromY, 4, &s_shotStart);
    CellToField(toX, toY, 4, &s_shotTarget);
    s_shotStart.z++;
    s_shotTarget.z += 2;
    s_shotStart.z = s_shotStart.z == 0 ? 1 : s_shotStart.z;
    s_shotTarget.z = s_shotTarget.z == 0 ? 1 : s_shotTarget.z;
    dx = s_shotTarget.x - s_shotStart.x;
    dz = s_shotTarget.z - s_shotStart.z;
    lateral = dx;
    if (dz != 0) {
        s_shotSlope = lateral / dz;
    } else {
        s_shotSlope = 0;
    }
    return distance;
}

i16 StartShot(i16 kind, i16 strength, i16 height) {
    Body* motions;
    if (strength < 0) {
        strength = -strength;
    }
    motions = GetShotKindMotion(s_shotTable, kind);
    s_shotMotion = *motions;
    if (strength > 0) {
        s_shotMotion = GetShotKindMotion(s_shotTable, kind)[strength - 1];
    }
    s_shotPos.x = s_shotStart.x;
    s_shotPos.y = height;
    s_shotPos.z = s_shotStart.z;
    if (s_shotTarget.z <= s_shotStart.z) {
        s_shotMotion.pos.z = -s_shotMotion.pos.z;
        s_shotMotion.vel.z = -s_shotMotion.vel.z;
    }
    return strength;
}

i16 StepShot(void) {
    Vec3 before = s_shotPos;
    i16 result;
    MoveBySubVelocity(&s_shotPos, &s_shotMotion.pos);
    StepBody(&s_shotMotion);
    s_shotPos.x += (i16)((s_shotPos.z - before.z) * s_shotSlope);
    if (s_shotTarget.z - s_shotStart.z > 0) {
        if (s_shotPos.z < s_shotTarget.z) {
            goto moving;
        }
        goto arrived;
    } else if (s_shotPos.z <= s_shotTarget.z) {
        goto arrived;
    }
moving:
    result = CheckFieldBounds(s_shotPos.x, s_shotPos.y, s_shotPos.z);
    if (result == FIELD_OUT_X) {
        return result;
    }
    if (result == FIELD_OUT_Z) {
        goto arrived;
    }
    if (result == FIELD_OUT_Y) {
    arrived:
        ClampToField(&s_shotPos);
        s_shotPos.y = 0;
        return 0;
    }
    return 1;
}

Vec3* ShotRelativePoint(i16 x, i16 y, i16 depth, Vec3* out) {
    UnprojectPoint(x, y, depth, out);
    out->x += s_shotPos.x;
    out->y += s_shotPos.y;
    out->z = s_shotPos.z;
    return out;
}

void StopShot(void) {
    ClearBody(&s_shotMotion);
}

void GetShotScaledPosition(i16* x, i16* y, i16* z) {
    *x = s_shotPos.x * 450 / 320;
    *y = s_shotPos.y * 373 / 320;
    *z = s_shotPos.z * 450 / 320;
    if (*z == 0) {
        *z = 1;
    }
}

void GetShotPosition(i16* x, i16* y, i16* z) {
    *x = s_shotPos.x;
    *y = s_shotPos.y;
    *z = s_shotPos.z;
}

void SetShotPosition(i16 x, i16 y, i16 z) {
    s_shotPos.x = x;
    s_shotPos.y = y;
    s_shotPos.z = z;
}

void SetShotPower(i16 power) {
    if (power < 0) {
        power = -power;
    }
    s_shotPower = power;
}

i16 GetShotPower(void) {
    return s_shotPower;
}

void LoadEffectTables(void) {
    FILE* fp;
    InitEffectSlots();
    InitEffectImageSets();
    fp = OpenDataFile(0x10, DATA_FILE_EFFECT, 0);
    LoadMotionTable(fp);
    LoadShotTable(fp);
    LoadEffectPalettes(fp);
    CloseDataFile(fp);
}

void LaunchShot(i16 effect, i16 mode, i16 rise, i16 fromX, i16 fromY, i16 toX, i16 toY) {
    i16 strength;
    PushGameState(GAME_STATE_SHOT);
    strength = SetShotPath(fromX, fromY, toX, toY);
    StartEffect(effect, strength);
    SetShotPower(strength);
}

b16 RunShotState(void) {
    i16 result;
    if (GetGamePhase() == 0) {
        ExchangeEffectSkipping(false);
        NextGamePhase();
    }
    result = StepShot();
    if (result == 0) {
        CloseEffect();
        ReturnFromGameState();
        return false;
    }
    StepEffectScript();
    if (GetEffectScript() == NULL || result < 0) {
        ReturnFromGameState();
        StopEffectScript();
        ReleaseEffectPalettes();
    }
    return false;
}

b16 RunClosingEffectState(void) {
    if (GetEffectScript() != NULL) {
        ExchangeEffectSkipping(true);
        StepEffectScript();
        if (GetEffectScript() != NULL) {
            return false;
        }
    }
    FreeEffectImageSet(0);
    FreeEffectRecord(0);
    ReturnFromGameState();
    ReleaseEffectPalettes();
    return false;
}
