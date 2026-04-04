#include <genesis.h>

/**
 * HCM TELEMETRY SYSTEM v1.0
 * Demo 3D com Cubo Rotativo, Starfield em Perspectiva e Parallax Scrolling
 * 
 * Hardware: Sega Mega Drive / Genesis
 * Modo: Bitmap (CPU Rendering) - Otimizado para 3D
 * FPS Target: 18-20 fps
 */

typedef struct { fix32 x, y, z; } Point3D;
typedef struct { u16 indices[4]; u8 color; } Face;

// Estrutura para Estrelas em Perspectiva (Sprites)
typedef struct {
    fix32 x, y, z;
} Star3D;

#define MAX_STARS 30
#define BITMAP_WIDTH 256
#define BITMAP_HEIGHT 160

// Variáveis Globais de Controle
Star3D stars[MAX_STARS];
u16 angX = 0, angY = 0, angZ = 0;
u8 effect_mode = 0; // 0:Wireframe, 1:Solid+Parallax
u16 parallax_offset = 0; // Offset de parallax scrolling
u8 prev_mode = 255; // Detecta mudanças de modo

void updateStars() {
    for (u16 i = 0; i < MAX_STARS; i++) {
        // Estrela se aproxima (Z diminui)
        stars[i].z -= FIX32(4);
        
        // Se a estrela passar da câmera, reseta para o fundo
        if (stars[i].z <= FIX32(10)) {
            stars[i].x = FIX32((random() % 200) - 100);
            stars[i].y = FIX32((random() % 160) - 80);
            stars[i].z = FIX32(200);
        }
    }
}

// Renderiza Plane B: Background Biomecânico (Grid Industrial)
void drawBiomechanicalPlane() {
    u16 offset = parallax_offset % 64; // Loop de parallax a cada 64 pixels
    
    if (effect_mode == 0) {
        // MODO 0: Wireframe - Grid simples e limpo
        // Linhas horizontais principais
        for (u16 y = 20; y < 160; y += 20) {
            for (u16 x = 0; x < 256; x += 2) {
                BMP_setPixel(x, y, 8);
            }
        }
        // Linhas verticais estruturais
        for (u16 x = 40; x < 256; x += 40) {
            for (u16 y = 20; y < 160; y += 4) {
                BMP_setPixel(x, y, 9);
            }
        }
    } else {
        // MODO 1: Solid + Parallax 3D - Background dinâmico biomecânico
        
        // CAMADA 1 (mais lenta): Estrutura de base - metal pesado
        u16 base_y = 140 + ((offset / 8) % 20) - 10;
        for (u16 x = 0; x < 256; x += 3) {
            BMP_setPixel(x, base_y, 8);
            if (x % 8 == 0) {
                BMP_setPixel(x, base_y - 2, 9);
                BMP_setPixel(x, base_y + 2, 9);
            }
        }
        
        // CAMADA 2 (velocidade média): Grade movel de energia
        u16 grid_offset = offset % 32;
        for (u16 y = 30; y < 150; y += 16) {
            u16 grid_y = (y + grid_offset * 2) % 160;
            u16 color = (grid_y / 20) % 2 ? 12 : 9; // Alterna roxo/verde
            for (u16 x = 20; x < 240; x += 20) {
                BMP_setPixel(x, grid_y, color);
                BMP_setPixel(x + 1, grid_y, color);
                BMP_setPixel(x - 1, grid_y, color);
            }
        }
        
        // CAMADA 3 (mais rápida): Pontos de energia pulsantes
        for (u16 point = 0; point < 12; point++) { // 12 pontos de energia
            u16 energy_x = 30 + (point * 18);
            u16 energy_y = 60 + ((offset * 3 + point * 13) % 80);
            u16 pulse = ((offset + point * 5) / 8) % 3;
            
            if (pulse > 0) {
                BMP_setPixel(energy_x, energy_y, 12);
                if (pulse > 1) {
                    BMP_setPixel(energy_x + 1, energy_y, 12);
                    BMP_setPixel(energy_x - 1, energy_y, 12);
                }
            }
        }
        
        // CAMADA 4: Linhas de estrutura verticais (fibra óptica)
        for (u16 x = 50; x < 250; x += 50) {
            for (u16 y = 25; y < 155; y++) {
                u16 flicker = (y + offset * 7) % 8;
                if (flicker < 3) {
                    BMP_setPixel(x, y, 13); // Teal (cor de energia)
                }
            }
        }
    }
}

void drawStars() {
    for (u16 i = 0; i < MAX_STARS; i++) {
        // Projeção simples: x' = x/z, y' = y/z
        fix32 f = F32_div(FIX32(160), stars[i].z);
        s16 sx = F32_toInt(F32_mul(stars[i].x, f)) + 128;
        s16 sy = F32_toInt(F32_mul(stars[i].y, f)) + 80;

        if (sx >= 0 && sx < 256 && sy >= 0 && sy < 160) {
            BMP_setPixel(sx, sy, 15); // Branco
        }
    }
}

int main(bool hardReset) {
    // Inicialização
    JOY_init();
    BMP_init(TRUE, BG_A, PAL1, FALSE);

    // Configurar paleta de cores
    u16 palette[16];
    palette[0] = RGB24_TO_VDPCOLOR(0x000000); // Preto (fundo)
    palette[1] = RGB24_TO_VDPCOLOR(0xFFFFFF); // Branco
    palette[2] = RGB24_TO_VDPCOLOR(0xFF0000); // Vermelho
    palette[3] = RGB24_TO_VDPCOLOR(0x00FF00); // Verde
    palette[4] = RGB24_TO_VDPCOLOR(0x0000FF); // Azul
    palette[5] = RGB24_TO_VDPCOLOR(0xFFFF00); // Amarelo
    palette[6] = RGB24_TO_VDPCOLOR(0xFF00FF); // Magenta
    palette[7] = RGB24_TO_VDPCOLOR(0x00FFFF); // Ciano
    palette[8] = RGB24_TO_VDPCOLOR(0x800000); // Vermelho escuro
    palette[9] = RGB24_TO_VDPCOLOR(0x008000); // Verde escuro
    palette[10] = RGB24_TO_VDPCOLOR(0x000080); // Azul escuro
    palette[11] = RGB24_TO_VDPCOLOR(0x808000); // Oliva
    palette[12] = RGB24_TO_VDPCOLOR(0x800080); // Roxo
    palette[13] = RGB24_TO_VDPCOLOR(0x008080); // Teal
    palette[14] = RGB24_TO_VDPCOLOR(0xC0C0C0); // Cinza
    palette[15] = RGB24_TO_VDPCOLOR(0xFFFFFF); // Branco (estrelas)
    PAL_setPalette(PAL1, palette, CPU);

    // Inicializa Estrelas 3D com projeção central
    for (u16 i = 0; i < MAX_STARS; i++) {
        stars[i].x = FIX32((random() % 200) - 100);
        stars[i].y = FIX32((random() % 160) - 80);
        stars[i].z = FIX32(random() % 200 + 50);
    }

    // Definição do Cubo 3D
    Point3D v[8] = {
        {FIX32(-30), FIX32(-30), FIX32(30)}, {FIX32(30), FIX32(-30), FIX32(30)},
        {FIX32(30), FIX32(30), FIX32(30)}, {FIX32(-30), FIX32(30), FIX32(30)},
        {FIX32(-30), FIX32(-30), FIX32(-30)}, {FIX32(30), FIX32(-30), FIX32(-30)},
        {FIX32(30), FIX32(30), FIX32(-30)}, {FIX32(-30), FIX32(30), FIX32(-30)}
    };

    Face faces[6] = {
        {{0,1,2,3}, 2}, {{1,5,6,2}, 3},
        {{5,4,7,6}, 4}, {{4,0,3,7}, 5},
        {{3,2,6,7}, 6}, {{4,5,1,0}, 7}
    };

    while(1) {
        // Rotação Automática Contínua
        angX = (angX + 2) & 1023;
        angY = (angY + 3) & 1023;
        
        // Parallelax scrolling contínuo (Modo 1)
        if (effect_mode == 1) {
            parallax_offset++;
        }
        
        // ========== MAPEAMENTO DE CONTROLES ==========
        //
        // Genesis/Mega Drive 6-Button Controller:
        //   BUTTON_UP/DOWN    → Rotação eixo X (pitch)
        //   BUTTON_LEFT/RIGHT → Rotação eixo Y (yaw)
        //   BUTTON_X  → Rotação eixo Z (roll) ESQ
        //   BUTTON_Y  → Rotação eixo Z (roll) DIR  ← ALTERNATIVA
        //   BUTTON_Z  → Rotação eixo Z (roll) ESQ  ← BACKUP
        //   BUTTON_A  → Modo 0 (Wireframe)
        //   BUTTON_B  → Modo 1 (Solid + Parallax)
        //
        // =============================================
        
        // Entrada Manual: D-Pad (X/Y) | Botões (Roll/Z/Modo)
        u16 joy = JOY_readJoypad(JOY_1);
        
        // D-Pad controla rotação em X (cima/baixo) e Y (esquerda/direita)
        if(joy & BUTTON_UP)    angX = (angX - 10) & 1023;
        if(joy & BUTTON_DOWN)  angX = (angX + 10) & 1023;
        if(joy & BUTTON_LEFT)  angY = (angY - 10) & 1023;
        if(joy & BUTTON_RIGHT) angY = (angY + 10) & 1023;
        
        // Eixo Z (Roll): Botão X (esquerda) e Botão Y (direita)
        // Se BUTTON_Y não funcionar, BUTTON_Z atua como alternativa para esquerda
        if(joy & BUTTON_X)     angZ = (angZ - 8) & 1023;
        if(joy & BUTTON_Y)     angZ = (angZ + 8) & 1023;
        if(joy & BUTTON_Z)     angZ = (angZ - 8) & 1023; // Alternativa

        // Troca de Efeito: BUTTON_A (Wireframe) | BUTTON_B (Parallax+Solid)
        if(joy & BUTTON_A) {
            if (effect_mode != 0) {
                effect_mode = 0;
                parallax_offset = 0;
                prev_mode = 0;
            }
        }
        if(joy & BUTTON_B) {
            if (effect_mode != 1) {
                effect_mode = 1;
                parallax_offset = 0;
                prev_mode = 1;
            }
        }

        BMP_clear();
        
        // Plane B: Background Biomecânico (camada inferior)
        drawBiomechanicalPlane();
        
        // Plane A: Starfield e Cubo 3D
        updateStars();
        drawStars();
        BMP_showFPS(1, 22, 1);

        // HUD na "Window" - Painel de Diagnóstico
        char str[32];
        char str2[32];
        char str3[32];
        char str4[32];
        sprintf(str, "ANG X:%d Y:%d Z:%d", angX, angY, angZ);
        sprintf(str2, "MODE:%d [A=Wire B=Para]", effect_mode);
        sprintf(str3, "CTRL:D-Pad+XY Roll");
        sprintf(str4, "HCM TELEMETRY v1.0");
        BMP_drawText(str, 1, 0);
        BMP_drawText(str2, 1, 1);
        BMP_drawText(str3, 1, 2);
        BMP_drawText(str4, 1, 3);

        // Matrizes de Rotação Combinadas (X, Y, Z)
        fix32 sX = sinFix32(angX), cX = cosFix32(angX);
        fix32 sY = sinFix32(angY), cY = cosFix32(angY);
        fix32 sZ = sinFix32(angZ), cZ = cosFix32(angZ);

        Point3D pv[8];

        for(u16 i = 0; i < 8; i++) {
            fix32 x = v[i].x, y = v[i].y, z = v[i].z;
            fix32 tx, ty, tz;

            // Rotação X
            ty = F32_mul(y, cX) - F32_mul(z, sX);
            tz = F32_mul(y, sX) + F32_mul(z, cX);
            y = ty; z = tz;
            
            // Rotação Y
            tx = F32_mul(x, cY) + F32_mul(z, sY);
            tz = F32_mul(-x, sY) + F32_mul(z, cY);
            x = tx; z = tz;
            
            // Rotação Z
            tx = F32_mul(x, cZ) - F32_mul(y, sZ);
            ty = F32_mul(x, sZ) + F32_mul(y, cZ);
            x = tx; y = ty;

            fix32 f = F32_div(FIX32(180), z + FIX32(150));
            pv[i].x = F32_mul(x, f) + FIX32(128);
            pv[i].y = F32_mul(y, f) + FIX32(80);
        }

        for(u16 i = 0; i < 6; i++) {
            fix32 x0 = pv[faces[i].indices[0]].x, y0 = pv[faces[i].indices[0]].y;
            fix32 x1 = pv[faces[i].indices[1]].x, y1 = pv[faces[i].indices[1]].y;
            fix32 x2 = pv[faces[i].indices[2]].x, y2 = pv[faces[i].indices[2]].y;

            // Backface culling
            if (F32_mul(x1 - x0, y2 - y0) - F32_mul(y1 - y0, x2 - x0) > 0) {
                Vect2D_s16 pts[4];
                for(u16 j = 0; j < 4; j++) {
                    pts[j].x = F32_toInt(pv[faces[i].indices[j]].x);
                    pts[j].y = F32_toInt(pv[faces[i].indices[j]].y);
                }
                
                if (effect_mode == 0) {
                    // MODO WIREFRAME: Desenha apenas os vértices e bordas (simples)
                    for(u16 j = 0; j < 4; j++) {
                        BMP_setPixel(pts[j].x, pts[j].y, 7);
                        BMP_setPixel(pts[j].x+1, pts[j].y, 7);
                    }
                } else {
                    // MODO SOLID: Preenche a face
                    BMP_drawPolygon(pts, 4, faces[i].color);
                }
            }
        }


        BMP_flip(1);
    }
    return 0;
}