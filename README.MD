# cube-3d-test-hcm

Um experimento de renderização 3D para Sega Mega Drive usando SGDK.

## Objetivo

Este repositório explora uma implementação mínima de pipeline 3D no Mega Drive, com:

- Cubo 3D rotativo com transformações de rotação em X, Y e Z
- Projeção perspectiva manual em fixed-point
- Starfield por sprites e Plane B com parallax scroll
- HUD de telemetria em camada Window
- Gerenciamento de buffers BMP e VDP

## Status atual

- Versão: `v1.2.2`
- Build compilada com SGDK
- ROM gerada em `out/rom.bin`
- Principais problemas de visualização resolvidos: clipping de linha, conflito de VRAM e ghosting de buffer

## Como compilar

O projeto usa SGDK via Docker:

```bash
cd '/home/hibran/Área de trabalho/vscode/sgdk_port'
docker run --rm -v "$PWD":/src -u $(id -u):$(id -g) ghcr.io/stephane-d/sgdk:latest release
```

A ROM será gerada em `out/rom.bin`.

## Controles

- D-Pad ↑/↓: rotaciona o cubo no eixo X
- D-Pad ←/→: rotaciona o cubo no eixo Y
- Button X: rotaciona o cubo no eixo Z (roll)
- Button Z: rotaciona o cubo no eixo Z (roll)
- Button A: modo wireframe
- Button B: modo solid + parallax

## Arquitetura atual

O código principal está em `src/main.c` e inclui:

- inicialização do VDP e das paletas
- gerenciamento de HUD e sprites
- rotinas de atualização para estrelas, partículas e inimigos
- cálculo de rotação 3D, projeção e renderização de faces do cubo

## Documentação complementar

- `CONTROLS_PT.md` - guia de controles do demo
- `HARDWARE_OPTIMIZATION.md` - notas sobre otimização no Mega Drive
- `IMPLEMENTATION_SUMMARY_PT.md` - sumário da implementação atual

## Próximos passos sugeridos

- modularizar `src/main.c` em componentes menores (`math3d`, `render`, `cube`)
- estruturar pipeline `model → world → camera → projection`
- adicionar backface culling e ordenação de faces
- migrar starfield para hardware de sprites completo
- criar README mais completo com roadmap e status de testes


This is My Awesome 16 Bit Cartridge game for mega Drive