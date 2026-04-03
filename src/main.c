#include <genesis.h>

typedef struct { fix32 x, y, z; } Point3D;
typedef struct { u16 indices[4]; u8 color; } Face;

typedef struct {
    u16 x, y, speed;
} Star;

#define NUM_STARS 50
#define BITMAP_WIDTH 256
#define BITMAP_HEIGHT 160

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

    // Setup do Starfield
    Star stars[NUM_STARS];
    for (u16 i = 0; i < NUM_STARS; i++) {
        stars[i].x = random() % BITMAP_WIDTH;
        stars[i].y = random() % BITMAP_HEIGHT;
        stars[i].speed = (random() % 3) + 1; // Velocidade entre 1 e 3
    }

    // Setup do Texto em Scroll
    char *scroll_text = "HCM teste - Tech Demo Sega Mega Drive";
    s16 scroll_x = 32;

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

    u16 angX = 0;
    u16 angY = 0;

    while(1) {
        // 1. Rotação Automática (Adicionado)
        // Incrementa um valor fixo a cada frame para manter o movimento constante
        angX = (angX + 2) & 1023; 
        angY = (angY + 3) & 1023;

        // 2. Leitura de Input (Manual Override)
        u16 joy = JOY_readJoypad(JOY_1);
        if(joy & BUTTON_LEFT)  angY = (angY - 10) & 1023;
        if(joy & BUTTON_RIGHT) angY = (angY + 10) & 1023;
        if(joy & BUTTON_UP)    angX = (angX - 10) & 1023;
        if(joy & BUTTON_DOWN)  angX = (angX + 10) & 1023;

        BMP_clear();

        // 1. Renderizar Starfield (fundo)
        for (u16 i = 0; i < NUM_STARS; i++) {
            if (stars[i].x <= stars[i].speed) stars[i].x = BITMAP_WIDTH - 1;
            else stars[i].x -= stars[i].speed;
            BMP_setPixel(stars[i].x, stars[i].y, 15); // Branco
        }

        // 2. Texto em Scroll (Topo)
        BMP_drawText(scroll_text, scroll_x, 1);
        static u16 sub_pixel = 0;
        if (++sub_pixel > 2) {
            scroll_x--;
            if (scroll_x < -40) scroll_x = 32;
            sub_pixel = 0;
        }

        // 3. Renderizar Cubo 3D
        Point3D pv[8];
        fix32 sY = sinFix32(angY), cY = cosFix32(angY);
        fix32 sX = sinFix32(angX), cX = cosFix32(angX);

        for(u16 i = 0; i < 8; i++) {
            fix32 x = v[i].x, y = v[i].y, z = v[i].z;
            fix32 nx = F32_mul(x, cY) + F32_mul(z, sY);
            fix32 nz = F32_mul(-x, sY) + F32_mul(z, cY);
            fix32 ny = F32_mul(y, cX) - F32_mul(nz, sX);
            nz = F32_mul(y, sX) + F32_mul(nz, cX);

            fix32 f = F32_div(FIX32(180), nz + FIX32(150));
            pv[i].x = F32_mul(nx, f) + FIX32(128);
            pv[i].y = F32_mul(ny, f) + FIX32(80);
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
                BMP_drawPolygon(pts, 4, faces[i].color);
            }
        }

        // 3. Ajuste de Layout (Evita sobreposição no topo)
        // Movemos o FPS para a linha 18 (parte inferior da tela de bitmap)
        BMP_showFPS(1, 1, 18); 
        
        BMP_flip(1);
    }
    return 0;
}