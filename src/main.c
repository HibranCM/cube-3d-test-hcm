#include <genesis.h>

/**
 * HCM PURE 3D ENGINE v1.3
 * Foco exclusivo em renderização de polígonos 3D.
 * Resolução Máxima: 320x224
 */

typedef struct { fix32 x, y, z; } Point3D;
typedef struct { s16 x, y; fix32 z; } PointProj;
typedef struct { u16 indices[4]; u8 color; } Face;

// Ajuste para 320x224
#define SCREEN_W         320
#define SCREEN_H         224
#define SCREEN_CX        160
#define SCREEN_CY        112

#define CUBE_SIZE        FIX32(50) 
#define CUBE_DISTANCE    FIX32(100)

static u16 angX = 0, angY = 0, angZ = 0;
static u8 effect_mode = 1; // 0: Wireframe, 1: Solid

// Clipping para 320x224
static inline s16 clamp_coord(s16 value, s16 min, s16 max) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

// Rasterizador de Triângulos Otimizado (DDA)
static void drawTriangle(PointProj v0, PointProj v1, PointProj v2, u16 color) {
    if (v1.y < v0.y) { PointProj t = v0; v0 = v1; v1 = t; }
    if (v2.y < v0.y) { PointProj t = v0; v0 = v2; v2 = t; }
    if (v2.y < v1.y) { PointProj t = v1; v1 = v2; v2 = t; }

    if (v2.y == v0.y) return;

    fix32 dx_long = F32_div(FIX32(v2.x - v0.x), FIX32(v2.y - v0.y));
    fix32 dx_top = (v1.y != v0.y) ? F32_div(FIX32(v1.x - v0.x), FIX32(v1.y - v0.y)) : 0;
    fix32 dx_bottom = (v2.y != v1.y) ? F32_div(FIX32(v2.x - v1.x), FIX32(v2.y - v1.y)) : 0;

    fix32 xl = FIX32(v0.x);
    fix32 xr = FIX32(v0.x);
    bool left_is_long = (dx_long < dx_top);

    Line l; l.col = color;
    s16 y;

    for (y = v0.y; y < v1.y; y++) {
        if (y >= 0 && y < SCREEN_H) {
            l.pt1.x = clamp_coord(F32_toInt(xl), 0, SCREEN_W - 1);
            l.pt2.x = clamp_coord(F32_toInt(xr), 0, SCREEN_W - 1);
            l.pt1.y = l.pt2.y = y;
            BMP_drawLine(&l);
        }
        xl += left_is_long ? dx_long : dx_top;
        xr += left_is_long ? dx_top : dx_long;
    }

    if (left_is_long) xr = FIX32(v1.x); else xl = FIX32(v1.x);

    for (y = v1.y; y <= v2.y; y++) {
        if (y >= 0 && y < SCREEN_H) {
            l.pt1.x = clamp_coord(F32_toInt(xl), 0, SCREEN_W - 1);
            l.pt2.x = clamp_coord(F32_toInt(xr), 0, SCREEN_W - 1);
            l.pt1.y = l.pt2.y = y;
            BMP_drawLine(&l);
        }
        xl += left_is_long ? dx_long : dx_bottom;
        xr += left_is_long ? dx_bottom : dx_long;
    }
}

static void drawCube(const Point3D world[8], const Face faces[6]) {
    PointProj projected[8];
    Point3D rotated[8];
    u16 order[6];
    fix32 depth[6];

    // Pre-calculo da Matriz 3x3
    fix32 cX = cosFix32(angX), sX = sinFix32(angX);
    fix32 cY = cosFix32(angY), sY = sinFix32(angY);
    fix32 cZ = cosFix32(angZ), sZ = sinFix32(angZ);

    fix32 m00 = F32_mul(cZ, cY);
    fix32 m01 = F32_mul(F32_mul(cZ, sY), sX) - F32_mul(sZ, cX);
    fix32 m02 = F32_mul(F32_mul(cZ, sY), cX) + F32_mul(sZ, sX);
    fix32 m10 = F32_mul(sZ, cY);
    fix32 m11 = F32_mul(F32_mul(sZ, sY), sX) + F32_mul(cZ, cX);
    fix32 m12 = F32_mul(F32_mul(sZ, sY), cX) - F32_mul(cZ, sX);
    fix32 m20 = -sY;
    fix32 m21 = F32_mul(cY, sX);
    fix32 m22 = F32_mul(cY, cX);

    for (u16 i = 0; i < 8; i++) {
        rotated[i].x = F32_mul(m00, world[i].x) + F32_mul(m01, world[i].y) + F32_mul(m02, world[i].z);
        rotated[i].y = F32_mul(m10, world[i].x) + F32_mul(m11, world[i].y) + F32_mul(m12, world[i].z);
        rotated[i].z = F32_mul(m20, world[i].x) + F32_mul(m21, world[i].y) + F32_mul(m22, world[i].z) + CUBE_DISTANCE;

        fix32 z = rotated[i].z;
        if (z < FIX32(10)) z = FIX32(10); 
        fix32 invZ = F32_div(FIX32(160), z); // Focal adjust
        projected[i].x = F32_toInt(F32_mul(rotated[i].x, invZ)) + SCREEN_CX;
        projected[i].y = F32_toInt(F32_mul(rotated[i].y, invZ)) + SCREEN_CY;
    }

    // Z-Sorting (Bubble Sort)
    for (u16 i = 0; i < 6; i++) {
        order[i] = i;
        depth[i] = rotated[faces[i].indices[0]].z;
    }
    for (u16 i = 0; i < 5; i++) {
        for (u16 j = i + 1; j < 6; j++) {
            if (depth[order[i]] < depth[order[j]]) {
                u16 tmp = order[i]; order[i] = order[j]; order[j] = tmp;
            }
        }
    }

    // Renderização
    for (u16 i = 0; i < 6; i++) {
        const Face *f = &faces[order[i]];
        PointProj *p0 = &projected[f->indices[0]], *p1 = &projected[f->indices[1]], 
                  *p2 = &projected[f->indices[2]], *p3 = &projected[f->indices[3]];

        // Backface Culling
        if (F32_mul(p1->x - p0->x, p2->y - p0->y) - F32_mul(p1->y - p0->y, p2->x - p0->x) > 0) {
            if (effect_mode) {
                drawTriangle(*p0, *p1, *p2, f->color);
                drawTriangle(*p0, *p2, *p3, f->color);
            } else {
                Line l; l.col = 15;
                for(u16 e=0; e<4; e++) {
                    u16 a = f->indices[e], b = f->indices[(e+1)&3];
                    l.pt1.x = clamp_coord(projected[a].x, 0, SCREEN_W-1);
                    l.pt1.y = clamp_coord(projected[a].y, 0, SCREEN_H-1);
                    l.pt2.x = clamp_coord(projected[b].x, 0, SCREEN_W-1);
                    l.pt2.y = clamp_coord(projected[b].y, 0, SCREEN_H-1);
                    BMP_drawLine(&l);
                }
            }
        }
    }
}

int main(bool hardReset) {
    JOY_init();
    // Inicializa Bitmap na resolução máxima suportada pelo driver BMP do SGDK (ou próxima estável)
    BMP_init(TRUE, BG_A, PAL1, FALSE);

    Point3D cube[8] = {
        {-CUBE_SIZE, -CUBE_SIZE, CUBE_SIZE}, {CUBE_SIZE, -CUBE_SIZE, CUBE_SIZE},
        {CUBE_SIZE, CUBE_SIZE, CUBE_SIZE}, {-CUBE_SIZE, CUBE_SIZE, CUBE_SIZE},
        {-CUBE_SIZE, -CUBE_SIZE, -CUBE_SIZE}, {CUBE_SIZE, -CUBE_SIZE, -CUBE_SIZE},
        {CUBE_SIZE, CUBE_SIZE, -CUBE_SIZE}, {-CUBE_SIZE, CUBE_SIZE, -CUBE_SIZE}
    };
    Face faces[6] = {
        {{0,1,2,3}, 2}, {{1,5,6,2}, 3}, {{5,4,7,6}, 4},
        {{4,0,3,7}, 5}, {{3,2,6,7}, 6}, {{4,5,1,0}, 7}
    };

    while (1) {
        u16 joy = JOY_readJoypad(JOY_1);
        if (joy & BUTTON_UP)    angX = (angX - 8) & 1023;
        if (joy & BUTTON_DOWN)  angX = (angX + 8) & 1023;
        if (joy & BUTTON_LEFT)  angY = (angY - 8) & 1023;
        if (joy & BUTTON_RIGHT) angY = (angY + 8) & 1023;
        if (joy & BUTTON_X)     angZ = (angZ - 8) & 1023;
        if (joy & BUTTON_Z)     angZ = (angZ + 8) & 1023;
        if (joy & BUTTON_A)     effect_mode = 0;
        if (joy & BUTTON_B)     effect_mode = 1;

        BMP_clear();
        drawCube(cube, faces);
        BMP_showFPS(1, 1, 1);
        BMP_flip(1);
    }
    return 0;
}