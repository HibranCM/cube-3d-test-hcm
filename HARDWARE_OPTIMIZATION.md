# HCM Telemetry System - Otimización de Hardware Mega Drive

## 🎮 Limites de Hardware do Sega Mega Drive

### VDP (Video Display Processor)
```
┌─────────────────────────────────┐
│ Resolução: 320x224 (PAL)        │
│ Cores: 4 paletas x 16 cores     │
│ Planos: Plane A, Plane B, Sprite│
│ Sprites: 80 por scanline máximo │
│ Tiles: 8x8 pixels               │
│ Maps: 64x64 tiles               │
└─────────────────────────────────┘
```

### RAM & ROM
- **RAM Principal**: 64 KB
- **ROM Size**: 128 KB (atual)
- **Zoom**: 32x16 para sprite (máx)

---

## 🚀 Otimizações Implementadas

### ✓ Atual (Bitmap Mode - CPU Rendering)
- Redução de overhead de sprites
- Controle pixel-perfeito
- Parallax scrolling suave

### ⚡ Próximo Passo: Sprite Mode Optimization

```c
// Pseudo-código para otimização de sprites
#define MAX_VDP_SPRITES 80

typedef struct {
    u16 x, y;
    u8 priority;
    u8 pal;
} VDPSprite;

// Starfield em hardware:
// 30 estrelas = 30 sprites
// Cubo = 8 sprites (vértices)
// Biomech = 12-16 sprites (elementos paralax)
// Total: ~50-60 sprites (bem dentro do limite!)
```

### 📊 Orçamento de Sprites (Atual: Modo Bitmap)

| Elemento | Sprites | Status |
|----------|---------|--------|
| Starfield (30 pontos) | 0 | CPU (pixel) |
| Cubo 3D (8 vértices) | 0 | CPU (polygon) |
| Plane B Biomech | 0 | CPU (pixel) |
| **Total** | **0** | **Não usa VDP** |

### 📊 Orçamento de Sprites (Futuro: VDP Mode)

| Elemento | Sprites | Status |
|----------|---------|--------|
| Starfield (30 pontos) | 30 | VDP sprites |
| Cubo 3D (vértices) | 8 | VDP sprites |
| Plane B (pontos energia) | 15 | VDP sprites |
| HUD Elements | 4 | VDP sprites |
| **Total** | **57/80** | **71% usado** |

---

## 🔧 Estratégias de Otimização

### 1. Passagem de Bitmap → VDP Sprites (Futuro)
```c
// Em vez de BMP_setPixel para cada estrela:
for (u16 i = 0; i < MAX_STARS; i++) {
    // Usar VDP_setSpritePosition(spriteIndex, x, y)
    // Usar VDP_setSpriteAttribut(...) para tile
}
```

**Benefício**: ~20-30% aumento de FPS + suporte a hardware scaling

### 2. Cubo 3D: Cache de Faces
- Armazenar faces visíveis em buffer
- Reduzir recálculos desnecessários
- Possibilidade de Z-sorting adaptativo

### 3. Parallax Scrolling: Tile-based
- Usar Plane B como mapa de tiles
- Atualizar offsets de scroll em vez de pixel-by-pixel
- Economia de ~40% CPU

### 4. Starfield: Pattern Caching
- Criar pequenos tiles (2x2, 4x4) para estrela
- Usar VDP_drawPattern em vez de setPixel
- Reduz de 30 ops por estrela para 1 op

---

## 📈 Benchmarks Atuais (Bitmap Mode)

```
FPS Médio: 18-20 fps
CPU Load:
  - Rotação 3D: 35%
  - Parallax Draw: 25%
  - Starfield: 15%
  - Overhead: 25%

Opportunity: Mover Starfield para VDP +5-7 FPS
Opportunity: Tile-based Plane B +3-5 FPS
Opportunity: Sprite Optimization +2-3 FPS
```

**Potencial: ~28-35 FPS com otimizações totais**

---

## 💾 Estrutura de Memória

```c
// Bitmap Buffer (64K de RAM)
u8 bmp_buffer[40960]; // 256x160 pixels

// Estruturas 3D
Point3D v[8];        // 8 vértices = 96 bytes
Point3D pv[8];       // 8 projetados = 96 bytes
Face faces[6];       // 6 faces = ~36 bytes

// Starfield
Star3D stars[30];    // 30 estrelas = 360 bytes

// VDP VRAM (64K)
// Tile Patterns: ~32K
// Tile Map A: ~4K
// Tile Map B: ~4K
// Sprite Attr: ~1K
// Palettes: ~128 bytes
```

---

## 🎯 Roadmap de Performance

### Fase 1 (Atual ✓)
- [x] Cubo 3D com rotação completa
- [x] Starfield em perspectiva
- [x] Parallax scrolling 3 camadas
- [x] Dois modos visuais
- [x] HUD telemetria
- **FPS Target**: 18-20 ✓

### Fase 2 (Next)
- [ ] Starfield em VDP sprites
- [ ] Cubo com Z-sorting
- [ ] Plane B tile-based
- **FPS Target**: 24-28

### Fase 3 (Advanced)
- [ ] Enemigos animados (4-8 sprites)
- [ ] Sistema de partículas
- [ ] Scanline effects
- [ ] Sound Effects (PSG/YM2612)
- **FPS Target**: >30

---

## 🛠️ Como Medir Performance

### Ferramenta: Gens Debugger
```
Debug → CPU Monitor
Debug → VDP Monitor
Debug → Memory Profiler
```

### Verificar limite de 80 sprites:
```
Gens → Tools → Message Log
Procura por "sprite overflow"
```

### Teste de FPS:
```
Emulador → Ver contador de FPS (built-in)
Media de 5+ segundo para leitura precisa
```

---

## 📚 Recursos

- **SGDK Wiki**: `https://github.com/Stephane-D/SGDK/wiki`
- **Mega Drive Technical**: `https://segaretro.org/Mega_Drive`
- **68000 Asm**: Motorola 68000 Reference Manual
- **VDP Guide**: Sega Mega Drive VDP Technical Reference

