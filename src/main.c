#include <genesis.h>
#include "resources.h"

/**
 * HCM TELEMETRY SYSTEM v1.2.2
 * Demo 3D com Cubo Rotativo, Starfield por Sprites,
 * Plane B tile-based, e uma HUD em Window layer.
 *
 * Hardware: Sega Mega Drive / Genesis
 * Modo: VDP / Sprites / Planes
 */

typedef struct { fix32 x, y, z; } Point3D;
typedef struct { s16 x, y; fix32 z; } PointProj;
typedef struct { u16 indices[4]; u8 color; } Face;
typedef struct { fix32 x, y, z; } Star3D;
typedef struct { fix32 x, y, vx, vy; u8 life; } Particle;
typedef struct { fix32 x, y, vx, vy; } Enemy;

#define MAX_STARS        20
#define MAX_PARTICLES    10
#define MAX_ENEMIES      4
#define STAR_SPRITE_SIZE 1
#define STAR_SPEED       FIX32(4)
#define STAR_RESET_Z     FIX32(220)
#define STAR_NEAR_Z      FIX32(12)
#define CUBE_SIZE        FIX32(40) // Aumentado de 35
#define CUBE_DISTANCE    FIX32(80) // Aproximado de 85
#define SCREEN_CX        128
#define SCREEN_CY        80

static Star3D stars[MAX_STARS];
static Particle particles[MAX_PARTICLES];
static Enemy enemies[MAX_ENEMIES];
static u16 angX = 0, angY = 0, angZ = 0;
static u8 effect_mode = 1; // 0: Wireframe, 1: Solid + Parallax
static u16 parallax_offset = 0;
static u16 starTileIndex = 0;

// Função auxiliar de clamping (travar valor entre min e max)
static inline s16 clamp_coord(s16 value, s16 min, s16 max) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

static const u32 spriteTileData[8] = {
    0x00000000,
    0x00000000,
    0x00000010,
    0x00000010,
    0x00000010,
    0x00000010,
    0x00000000,
    0x00000000
};

static void restartStar(u16 i) {
    stars[i].x = FIX32((random() % 220) - 110);
    stars[i].y = FIX32((random() % 180) - 90);
    stars[i].z = FIX32(random() % 160 + 80);
}

static void initEffects(void) {
    for (u16 i = 0; i < MAX_STARS; i++) {
        restartStar(i);
    }

    for (u16 i = 0; i < MAX_PARTICLES; i++) {
        particles[i].x = FIX32((random() % 220) - 110) + FIX32(128);
        particles[i].y = FIX32((random() % 140) - 70) + FIX32(80);
        particles[i].vx = FIX32((random() % 7) - 3);
        particles[i].vy = FIX32((random() % 7) - 3);
        particles[i].life = 30 + (random() % 60);
    }

    for (u16 i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].x = FIX32(40 + i * 40);
        enemies[i].y = FIX32(20 + (i & 1) * 60);
        enemies[i].vx = FIX32((random() % 5) - 2);
        enemies[i].vy = FIX32((random() % 5) - 2);
    }
}

static void updateStars(void) {
    for (u16 i = 0; i < MAX_STARS; i++) {
        stars[i].z -= STAR_SPEED;
        if (stars[i].z <= STAR_NEAR_Z) {
            restartStar(i);
        }
    }
}

static void updateParticles(void) {
    for (u16 i = 0; i < MAX_PARTICLES; i++) {
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;
        particles[i].life--;

        if (particles[i].life == 0
            || particles[i].x < FIX32(-16)
            || particles[i].x > FIX32(280)
            || particles[i].y < FIX32(-16)
            || particles[i].y > FIX32(176)) {
            particles[i].x = FIX32((random() % 136) + 60);
            particles[i].y = FIX32((random() % 96) + 32);
            particles[i].vx = FIX32((random() % 7) - 3);
            particles[i].vy = FIX32((random() % 7) - 3);
            particles[i].life = 25 + (random() % 35);
        }
    }
}

static void updateEnemies(void) {
    for (u16 i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].x += enemies[i].vx;
        enemies[i].y += enemies[i].vy;

        if (enemies[i].x < FIX32(16) || enemies[i].x > FIX32(240)) {
            enemies[i].vx = -enemies[i].vx;
        }
        if (enemies[i].y < FIX32(16) || enemies[i].y > FIX32(144)) {
            enemies[i].vy = -enemies[i].vy;
        }
    }
}

static void drawSpriteField(void) {
    u16 spriteAttr = TILE_ATTR_FULL(PAL0, FALSE, FALSE, FALSE, starTileIndex);
    u16 spriteCount = 0;
    u16 spriteIndices[MAX_STARS + MAX_PARTICLES + MAX_ENEMIES];

    // Primeiro, coletar quais sprites serão desenhados
    for (u16 i = 0; i < MAX_STARS; i++) {
        fix32 z = stars[i].z;
        if (z < FIX32(10)) z = FIX32(10); // Z-Clipping
        fix32 invZ = F32_div(FIX32(120), z);
        s16 sx = F32_toInt(F32_mul(stars[i].x, invZ)) + SCREEN_CX - 4;
        s16 sy = F32_toInt(F32_mul(stars[i].y, invZ)) + SCREEN_CY - 4;

        if (sx >= -8 && sx < 256 && sy >= -8 && sy < 160) {
            spriteIndices[spriteCount] = i | (0 << 8); // 0 para star
            spriteCount++;
        }
    }

    for (u16 i = 0; i < MAX_ENEMIES; i++) {
        spriteIndices[spriteCount] = i | (1 << 8); // 1 para enemy
        spriteCount++;
    }

    for (u16 i = 0; i < MAX_PARTICLES; i++) {
        spriteIndices[spriteCount] = i | (2 << 8); // 2 para particle
        spriteCount++;
    }

    // Agora, definir os sprites com links corretos
    for (u16 s = 0; s < spriteCount; s++) {
        u16 index = spriteIndices[s] & 0xFF;
        u8 type = spriteIndices[s] >> 8;
        u8 link = (s + 1 < spriteCount) ? s + 1 : 0;
        s16 x, y;

        if (type == 0) { // star
            fix32 z = stars[index].z;
            if (z < FIX32(10)) z = FIX32(10);
            fix32 invZ = F32_div(FIX32(120), z);
            x = F32_toInt(F32_mul(stars[index].x, invZ)) + SCREEN_CX - 4;
            y = F32_toInt(F32_mul(stars[index].y, invZ)) + SCREEN_CY - 4;
        } else if (type == 1) { // enemy
            x = F32_toInt(enemies[index].x) - 4;
            y = F32_toInt(enemies[index].y) - 4;
        } else { // particle
            x = F32_toInt(particles[index].x) - 4;
            y = F32_toInt(particles[index].y) - 4;
        }

        VDP_setSpriteFull(s, x, y, SPRITE_SIZE(STAR_SPRITE_SIZE, STAR_SPRITE_SIZE), spriteAttr, link);
    }

    if (spriteCount > 0) {
        VDP_updateSprites(spriteCount, DMA);
    }
}

static void drawCube(const Point3D world[8], const Face faces[6]) {
    Point3D rotated[8];
    PointProj projected[8];
    u16 order[6];
    fix32 depth[6];

    fix32 cosX = cosFix32(angX);
    fix32 sinX = sinFix32(angX);
    fix32 cosY = cosFix32(angY);
    fix32 sinY = sinFix32(angY);
    fix32 cosZ = cosFix32(angZ);
    fix32 sinZ = sinFix32(angZ);

    fix32 m00 = F32_mul(cosZ, cosY);
    fix32 m01 = F32_mul(F32_mul(cosZ, sinY), sinX) - F32_mul(sinZ, cosX);
    fix32 m02 = F32_mul(F32_mul(cosZ, sinY), cosX) + F32_mul(sinZ, sinX);
    fix32 m10 = F32_mul(sinZ, cosY);
    fix32 m11 = F32_mul(F32_mul(sinZ, sinY), sinX) + F32_mul(cosZ, cosX);
    fix32 m12 = F32_mul(F32_mul(sinZ, sinY), cosX) - F32_mul(cosZ, sinX);
    fix32 m20 = -sinY;
    fix32 m21 = F32_mul(cosY, sinX);
    fix32 m22 = F32_mul(cosY, cosX);

    for (u16 i = 0; i < 8; i++) {
        rotated[i].x = F32_mul(m00, world[i].x) + F32_mul(m01, world[i].y) + F32_mul(m02, world[i].z);
        rotated[i].y = F32_mul(m10, world[i].x) + F32_mul(m11, world[i].y) + F32_mul(m12, world[i].z);
        rotated[i].z = F32_mul(m20, world[i].x) + F32_mul(m21, world[i].y) + F32_mul(m22, world[i].z);
        rotated[i].z += CUBE_DISTANCE;
    }

    for (u16 i = 0; i < 8; i++) {
        fix32 z = rotated[i].z;
        if (z < FIX32(10)) z = FIX32(10); // Z-Clipping
        fix32 invZ = F32_div(FIX32(120), z);
        projected[i].x = F32_toInt(F32_mul(rotated[i].x, invZ)) + SCREEN_CX;
        projected[i].y = F32_toInt(F32_mul(rotated[i].y, invZ)) + SCREEN_CY;
        projected[i].z = z;
    }

    for (u16 i = 0; i < 6; i++) {
        order[i] = i;
        depth[i] = F32_div(rotated[faces[i].indices[0]].z + rotated[faces[i].indices[1]].z
                           + rotated[faces[i].indices[2]].z + rotated[faces[i].indices[3]].z,
                           FIX32(4));
    }

    for (u16 i = 0; i < 5; i++) {
        for (u16 j = i + 1; j < 6; j++) {
            if (depth[order[i]] < depth[order[j]]) {
                u16 tmp = order[i];
                order[i] = order[j];
                order[j] = tmp;
            }
        }
    }

    for (u16 i = 0; i < 6; i++) {
        const Face *face = &faces[order[i]];
        u16 color = effect_mode ? face->color : 15;
        Line line;

        for (u16 e = 0; e < 4; e++) {
            u16 a = face->indices[e];
            u16 b = face->indices[(e + 1) & 3];
            
            // AJUSTE CRÍTICO: Clamping de coordenadas antes do desenho
            line.pt1.x = clamp_coord(projected[a].x, 0, 255);
            line.pt1.y = clamp_coord(projected[a].y, 0, 159);
            line.pt2.x = clamp_coord(projected[b].x, 0, 255);
            line.pt2.y = clamp_coord(projected[b].y, 0, 159);
            line.col = color;
            BMP_drawLine(&line);
        }
    }
}

int main(bool hardReset) {
    JOY_init();
    BMP_init(TRUE, BG_A, PAL1, FALSE);

    u16 palette[16];
    palette[0] = RGB24_TO_VDPCOLOR(0x000000);
    palette[1] = RGB24_TO_VDPCOLOR(0xFFFFFF);
    palette[2] = RGB24_TO_VDPCOLOR(0xFF0000);
    palette[3] = RGB24_TO_VDPCOLOR(0x00FF00);
    palette[4] = RGB24_TO_VDPCOLOR(0x0000FF);
    palette[5] = RGB24_TO_VDPCOLOR(0xFFFF00);
    palette[6] = RGB24_TO_VDPCOLOR(0xFF00FF);
    palette[7] = RGB24_TO_VDPCOLOR(0x00FFFF);
    palette[8] = RGB24_TO_VDPCOLOR(0x800000);
    palette[9] = RGB24_TO_VDPCOLOR(0x008000);
    palette[10] = RGB24_TO_VDPCOLOR(0x000080);
    palette[11] = RGB24_TO_VDPCOLOR(0x808000);
    palette[12] = RGB24_TO_VDPCOLOR(0x800080);
    palette[13] = RGB24_TO_VDPCOLOR(0x008080);
    palette[14] = RGB24_TO_VDPCOLOR(0xC0C0C0);
    palette[15] = RGB24_TO_VDPCOLOR(0xFFFFFF);
    PAL_setPalette(PAL0, palette, CPU);
    PAL_setPalette(PAL1, palette, CPU);

    VDP_setScrollingMode(HSCROLL_LINE, VSCROLL_PLANE);
    VDP_setWindowOnTop(4);
    VDP_drawImageEx(BG_B, &bgb_metropole, TILE_ATTR_FULL(PAL0, FALSE, FALSE, FALSE, 64), 0, 0, FALSE, DMA);

    initEffects();
    starTileIndex = TILE_USER_MAX_INDEX - 16;
    VDP_loadTileData(spriteTileData, starTileIndex, 1, DMA);

    Point3D cube[8] = {
        {-CUBE_SIZE, -CUBE_SIZE,  CUBE_SIZE}, { CUBE_SIZE, -CUBE_SIZE,  CUBE_SIZE},
        { CUBE_SIZE,  CUBE_SIZE,  CUBE_SIZE}, {-CUBE_SIZE,  CUBE_SIZE,  CUBE_SIZE},
        {-CUBE_SIZE, -CUBE_SIZE, -CUBE_SIZE}, { CUBE_SIZE, -CUBE_SIZE, -CUBE_SIZE},
        { CUBE_SIZE,  CUBE_SIZE, -CUBE_SIZE}, {-CUBE_SIZE,  CUBE_SIZE, -CUBE_SIZE}
    };

    Face cubeFaces[6] = {
        {{0,1,2,3}, 8}, {{1,5,6,2}, 9},
        {{5,4,7,6}, 10}, {{4,0,3,7}, 11},
        {{3,2,6,7}, 12}, {{4,5,1,0}, 13}
    };

    // HUD FIXA (Desenha fora do loop)
    VDP_drawTextBG(WINDOW, "ANG X:      Y:      Z:     ", 0, 0);
    VDP_drawTextBG(WINDOW, "MODE:      ", 0, 1);
    VDP_drawTextBG(WINDOW, "A=Wire B=Solid", 0, 2);
    VDP_drawTextBG(WINDOW, "HCM TELEMETRY v1.2.2", 0, 3);

    // Limpeza de Buffer (Resolve o Cubo Duplo)
    BMP_clear();
    BMP_flip(1);
    BMP_clear();
    BMP_flip(1);

    while (1) {
        // 1. INPUT & LOGICA (Calcula tudo antes de desenhar)
        angX = (angX + 2) & 1023;
        angY = (angY + 3) & 1023;

        u16 joy = JOY_readJoypad(JOY_1);
        if (joy & BUTTON_UP)    angX = (angX - 10) & 1023;
        if (joy & BUTTON_DOWN)  angX = (angX + 10) & 1023;
        if (joy & BUTTON_LEFT)  angY = (angY - 10) & 1023;
        if (joy & BUTTON_RIGHT) angY = (angY + 10) & 1023;
        if (joy & BUTTON_X)     angZ = (angZ - 8) & 1023;
        if (joy & BUTTON_Z)     angZ = (angZ + 8) & 1023;

        if (joy & BUTTON_A) effect_mode = 0; // Wireframe
        if (joy & BUTTON_B) effect_mode = 1; // Solid

        // Atualiza lógica de efeitos (Stars, Enemies, Particles)
        updateStars();
        updateEnemies();
        updateParticles();

        // 2. DESENHO NO BITMAP (Cubo)
        BMP_clear(); // Garante que o buffer atual seja limpo
        drawCube(cube, cubeFaces);
        
        // MOVA O FPS PARA O RODAPÉ (Evita o "H20.0este")
        BMP_showFPS(1, 1, 18); 

        // 3. COMANDOS VDP (Sprites e Background)
        drawSpriteField();

        if (effect_mode == 1) {
            static s16 lines[160];
            parallax_offset++; // INCREMENTO ÚNICO AQUI
            for (u16 i = 0; i < 160; i++) {
                lines[i] = (parallax_offset * i) >> 5;
            }
            VDP_setHorizontalScrollLine(BG_B, 0, lines, 160, DMA);
        }

        // 4. HUD FIXA (Escreve apenas os valores)
        char str[16];
        intToStr(angX, str, 4); VDP_drawTextBG(WINDOW, str, 7, 0);
        intToStr(angY, str, 4); VDP_drawTextBG(WINDOW, str, 15, 0);
        intToStr(angZ, str, 4); VDP_drawTextBG(WINDOW, str, 23, 0);
        VDP_drawTextBG(WINDOW, effect_mode ? "SOLID" : "WIRE ", 6, 1);

        // 5. FLIP FINAL
        BMP_flip(1); // O '1' faz o VSync e troca os buffers de forma limpa
    }
    return 0;
}
