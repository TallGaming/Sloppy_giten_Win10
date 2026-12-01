#include <rva.h>

#include <Math/Vec3.h>
#include <Util/Range.h>

#include <limits.h>

ScreenPoint ProjectPoint(i16 x, i16 y, i16 z) {
    ScreenPoint point;
    point.x = x * FOCAL_LENGTH / z + 320;
    point.y = (233 - y) * FOCAL_LENGTH / z + 114;
    return point;
}

ScreenPoint ProjectFloorPoint(i16 x, i16 z) {
    return ProjectPoint(x, 0, z);
}

b16 MoveBySubVelocity(Vec3* pos, const Vec3* velocity) {
    b16 moved = false;
    i16 before;
    before = pos->x;
    pos->x += ClampDelta(before, velocity->x >> 8, SHRT_MIN, SHRT_MAX);
    if (before != pos->x) {
        moved = true;
    }
    before = pos->y;
    pos->y += ClampDelta(before, velocity->y >> 8, SHRT_MIN, SHRT_MAX);
    if (before != pos->y) {
        moved = true;
    }
    before = pos->z;
    pos->z += ClampDelta(before, velocity->z >> 8, SHRT_MIN, SHRT_MAX);
    if (before != pos->z) {
        moved = true;
    }
    return moved;
}

void StepBody(Body* body) {
    body->pos.x += ClampDelta(body->pos.x, body->vel.x, SHRT_MIN, SHRT_MAX);
    body->pos.y += ClampDelta(body->pos.y, body->vel.y, SHRT_MIN, SHRT_MAX);
    body->pos.z += ClampDelta(body->pos.z, body->vel.z, SHRT_MIN, SHRT_MAX);
}

i16 CheckFieldBounds(i16 x, i16 y, i16 z) {
    if (x < FIELD_MIN_X || x > FIELD_MAX_X) {
        return FIELD_OUT_X;
    }
    if (y < FIELD_MIN_Y || y > FIELD_MAX_Y) {
        return FIELD_OUT_Y;
    }
    if (z < FIELD_MIN_Z || z > FIELD_MAX_Z) {
        return FIELD_OUT_Z;
    }
}

void ClearBody(Body* body) {
    body->vel.x = 0;
    body->pos.x = 0;
    body->vel.y = 0;
    body->pos.y = 0;
    body->vel.z = 0;
    body->pos.z = 0;
}

void ClampToField(Vec3* pos) {
    pos->x = ClampShort(pos->x, FIELD_MIN_X, FIELD_MAX_X);
    pos->y = ClampShort(pos->y, FIELD_MIN_Y, FIELD_MAX_Y);
    pos->z = ClampShort(pos->z, FIELD_MIN_Z, FIELD_MAX_Z);
}

Vec3* CellToField(i16 column, i16 row, i16 cell, Vec3* out) {
    out->x = (column * 6 + cell % 3) * 75 - 75;
    out->z = 356 - (row * 6 + cell / 3) * 75;
    return out;
}

Vec3* UnprojectPoint(i16 x, i16 y, i16 depth, Vec3* out) {
    out->z = depth;
    out->x = UnprojectAxis(x, depth);
    out->y = UnprojectAxis(y, depth);
    return out;
}

void RotateOffset(
    i16* x,
    i16* y,
    i16 originX,
    i16 originY,
    GZ_ENUM_PARAM(ViewDirection, i16) facing
) {
    *x -= originX;
    *y -= originY;
    switch (facing) {
        case VIEW_NORTH:
            originX = *x;
            originY = *y;
            break;
        case VIEW_EAST:
            originX = *y;
            originY = -*x;
            break;
        case VIEW_SOUTH:
            originX = -*x;
            originY = -*y;
            break;
        case VIEW_WEST:
            originX = -*y;
            originY = *x;
            break;
    }
    *x = originX;
    *y = originY;
}
