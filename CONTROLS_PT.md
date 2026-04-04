# HCM Telemetry System v1.0 - Guia de Controles

## 🎮 Mapeamento de Entrada (Genesis/Mega Drive 6-Button)

### Rotação 3D do Cubo
| Botão | Ação |
|-------|------|
| **D-Pad ↑↓** | Rotação eixo **X** (pitch) |
| **D-Pad ←→** | Rotação eixo **Y** (yaw) |
| **Botão X** | Rotação eixo **Z** (roll) - Esquerda |
| **Botão Y** | Rotação eixo **Z** (roll) - Direita |

### Mudança de Modo Visual
| Botão | Modo | Descrição |
|-------|------|-----------|
| **Botão A** | 0 | Wireframe (apenas pontos) |
| **Botão B** | 1 | Solid + Parallax (preenchido + fundo animado) |

---

## 📊 Interface de Telemetria

```
┌─────────────────────────────────────────────┐
│ ANG X:123 Y:456 Z:789    [FPS]             │
│ MODE:0 [A=Wire B=Para]                     │
│ CTRL:D-Pad+XY Roll                         │
│ HCM TELEMETRY v1.0                         │
├─────────────────────────────────────────────┤
│                                             │
│   [Starfield 3D]                            │
│   [Cubo 3D]          ← Plane A (foreground)│
│   [Grid Biomecânico] ← Plane B (background)│
│                                             │
└─────────────────────────────────────────────┘
```

### Campos de Display
- **ANG X/Y/Z**: Ângulos atuais de rotação (0-1023)
- **MODE**: Modo visual atual (0=Wireframe, 1=Solid+Parallax)
- **FPS**: Taxa de quadros por segundo (no canto superior)
- **CTRL**: Dica de controles

---

## 🎬 Modos Visuais

### Modo 0: Wireframe
- ✓ Cubo exibido como pontos dos vértices
- ✓ Background estático (grid industrial simples)
- ✓ Ideal para análise de rotação
- ✓ Performance otimizada

### Modo 1: Solid + Parallax
- ✓ Cubo com faces coloridas e preenchidas
- ✓ Background animado com 3 camadas de parallax
- ✓ Efeito de profundidade visual
- ✓ Starfield sempre ativo

---

## 🎨 Paleta de Cores

| Cor | Hex | Uso |
|-----|-----|-----|
| Preto | #000000 | Fundo |
| Branco | #FFFFFF | Starfield, texto |
| Vermelho | #FF0000 | Face cubo |
| Verde | #00FF00 | Face cubo |
| Azul | #0000FF | Face cubo |
| Amarelo | #FFFF00 | Face cubo |
| Magenta | #FF00FF | Face cubo |
| Ciano | #00FFFF | Face cubo |
| Verde Escuro | #008000 | Grid horizontal |
| Roxo | #800080 | Pontos de energia (parallax) |

---

## ⚡ Resources & Otimizações

### Hardware do Mega Drive
- **VDP**: Bitmap mode (BG_A)
- **Sprites**: Limite 80 por scanline (respeitar)
- **RAM**: ~64KB disponível
- **CPU**: Motorola 68000 @ 7.67 MHz

### Implementação Atual
- ✓ Starfield em CPU (30 estrelas max)
- ✓ Cubo 3D com backface culling
- ✓ 2 camadas de background (Plane A/B)
- ✓ Parallax scrolling (3 camadas)
- ✓ ~18-20 FPS (aceitável para 3D em Mega Drive)

### Futuras Otimizações
1. Mover starfield para hardware VDP_setSprite
2. Implementar tile-based Plane B com mapas
3. Adicionar anti-aliasing suave
4. System Sound (PSG/YM2612) para feedback sonoro

---

## 🐛 Notas Técnicas

- Rotação automática contínua em X/Y para visualização
- Z começa em 0 e responde aos botões X/Y
- Parallax scroll incrementa continuamente no Modo 1
- Cubo centralizado em (128, 80) com profundidade 150 em Z

---

## 📱 Compatibilidade

- ✓ Emuladores: Gens/GS, BlastEm, Mednafen
- ✓ Hardware Real: Sega Genesis/Mega Drive (com adaptador 6-button)
- ✓ ROM Size: 128KB
- ✓ Paleta: 1 padrão (PAL1)

