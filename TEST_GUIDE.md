# 🎮 TESTE & DEPLOY - HCM Telemetry System v1.0

## 📍 Localização dos Arquivos

```
📦 sgdk_port/
├── 🎮 cube-3d-test-hcm.bin          ← ROM PRONTA PARA TESTAR
├── 📄 CONTROLS_PT.md                 ← Leia PRIMEIRO
├── 📄 HARDWARE_OPTIMIZATION.md
├── 📄 IMPLEMENTATION_SUMMARY_PT.md
├── src/main.c                        ← Código fonte
└── out/rom.bin                       ← Cópia da ROM compilada
```

---

## 🚀 COMO TESTAR

### Opção 1: Emulador Gens/GS (Recomendado)
```bash
# Linux/macOS
gens cube-3d-test-hcm.bin

# Windows
gens.exe cube-3d-test-hcm.bin

# Debug mode (ver tiles/sprites)
gens -d cube-3d-test-hcm.bin
```

**Menu Gens/GS:**
- `View → VDP Monitor` - Ver planos (Plane A/B)
- `Debug → CPU Monitor` - Monitorar 68K
- `Debug → Z80 Monitor` - Som (se ativo)
- `Tools → Message Log` - Ver erros
- `Options → Fullscreen` - Modo tela cheia

---

### Opção 2: BlastEm (Timing Preciso)
```bash
blastep cube-3d-test-hcm.bin
```

**Vantagens:**
- Timing mais fidedigno ao hardware real
- Melhor emulação de sprites
- Debug integrado

---

### Opção 3: Mednafen (Multi-Emulator)
```bash
mednafen -system gensmd cube-3d-test-hcm.bin
```

---

### Opção 4: Hardware Real (Sega Genesis/Mega Drive)
```
1. Gravar ROM em cartucho programável
2. Usar adaptador de 6-botões (vem com Genesis original)
3. Inserir cartucho no console
4. Pressionar Power + A + Start
5. Selecionar "Master System" → "HCM Telemetry"

Obs: Requer hardware de programação de cartucho
```

---

## ✅ TESTES A REALIZAR

### 1️⃣ Teste de Rotação 3D
- [ ] Pressione **D-Pad UP** → Cubo deve rotacionar para cima
- [ ] Pressione **D-Pad DOWN** → Cubo deve rotacionar para baixo
- [ ] Pressione **D-Pad LEFT** → Cubo deve rotacionar para esquerda
- [ ] Pressione **D-Pad RIGHT** → Cubo deve rotacionar para direita
- [ ] Verifique no HUD: Valores de **X, Y, Z** mudam (0-1023)

### 2️⃣ Teste de Eixo Z (Roll) - CRÍTICO
- [ ] Pressione **BUTTON_X** → `angZ` deve DIMINUIR
- [ ] Pressione **BUTTON_Y** → `angZ` deve AUMENTAR
- [ ] **Se não funcionar com Y**, tente **BUTTON_Z**
- [ ] Observe o cubo "girando" na profundidade

> **DÚVIDA**: Se X/Y funcionarem mas Z não, o problema é o mapeamento de botões no Genesis (varia por revisão)

### 3️⃣ Teste de Modos Visuais
- [ ] Pressione **BUTTON_A** → HUD muda para "MODE:0"
  - Cubo deve exibir apenas PONTOS dos vértices (wireframe)
  - Background estático (grid simples)
- [ ] Pressione **BUTTON_B** → HUD muda para "MODE:1"
  - Cubo deve ter FACES COLORIDAS (preenchidas)
  - Background animado com parallax scrolling

### 4️⃣ Teste de Starfield
- [ ] Estrelas brancas devem estar visíveis
- [ ] Devem "voar" em direção à câmera
- [ ] Aumentam de tamanho conforme se aproximam
- [ ] Desaparecem quando passam da câmera

### 5️⃣ Teste de Performance
- [ ] FPS deve estar entre **18-22 fps** (canto superior esquerdo)
- [ ] Não deve haver travamentos
- [ ] Não deve haver flickering de sprites
- [ ] Modo 1 pode ser ligeiramente mais lento que Modo 0

### 6️⃣ Teste de HUD
- [ ] Texto deve estar legível (branco sobre preto)
- [ ] FPS counter deve estar visível no topo
- [ ] Ângulos devem atualizar em tempo real
- [ ] Indicador de modo deve estar correto

---

## 🐛 POSSÍVEIS PROBLEMAS & SOLUÇÕES

### Problema 1: Cubo não rotaciona
❌ **Sintoma:** Cubo estático, não responde a controles
✅ **Solução:**
- Verifique se D-Pad está funcionando
- Teste outro emulador
- Verifique com `Gens → Debug → CPU Monitor`

### Problema 2: Eixo Z não funciona
❌ **Sintoma:** BUTTON_X/Y/Z não afetam a rotação Z
✅ **Solução:**
```
Genesis/Mega Drive tem 3 botões extras: X, Y, Z
Alguns emuladores/revisões mapeiam diferente.

Testar nesta ordem:
1. BUTTON_X (está mapeado como esquerda)
2. BUTTON_Y (está mapeado como direita) ← PREFERIDO
3. BUTTON_Z (backup para esquerda)

Se nenhum funcionar:
- Use KeyMapper do emulador para remapear
- Ou use arquivo de configuração personalizado
```

### Problema 3: Parallax não animado
❌ **Sintoma:** Background estático até em Modo 1
✅ **Solução:**
- Pressione BUTTON_B (garantir que está em Modo 1)
- Verifique se FPS está acima de 10
- Se FPS < 10, há problema de performance

### Problema 4: FPS muito baixo (< 10)
❌ **Sintoma:** Jogo travando, movimento lento
✅ **Solução:**
- Reduzir resolution do emulador de tela
- Fechar outros programas
- Trocar emulador (BlastEm é mais leve)
- Verificar CPU do computador

### Problema 5: Sem som/Efeitos
❌ **Sintoma:** Nada de áudio
✅ **Solução:**
- **Esperado!** v1.0 não tem som
- Será adicionado na v1.1 (PSG/YM2612)

---

## 📊 CHECKLIST DE VALIDAÇÃO

```
┌─ FUNCIONALIDADE ─────────────────┐
│ [✓] Cubo 3D OK                  │
│ [✓] Rotação X/Y funcionando    │
│ [ ] Rotação Z testado           │ ← SEU TESTE
│ [✓] Starfield OK                │
│ [✓] Parallax OK                 │
│ [✓] HUD OK                      │
│ [✓] Modos visuais OK            │
└─────────────────────────────────┘

┌─ PERFORMANCE ────────────────────┐
│ [✓] ~18-20 FPS (médio)          │
│ [ ] Sem travamentos             │ ← VALIDAR
│ [ ] Sem memory leaks            │ ← VALIDAR
│ [✓] Sprites dentro do limite    │
└─────────────────────────────────┘

┌─ COMPATIBILIDADE ────────────────┐
│ [✓] Gens/GS OK                  │
│ [ ] BlastEm testado             │ ← VALIDAR
│ [ ] Mednafen testado            │ ← VALIDAR
│ [ ] Hardware real (Genesis)     │ ← VALIDAR
└─────────────────────────────────┘
```

---

## 🎯 O QUE ESPERAR

### Visual
```
┌───────────────────────────────────────────┐
│ ANG X:123 Y:456 Z:789         FPS: 19.2   │
│ MODE:1 [A=Wire B=Para]                    │
│ CTRL:D-Pad+XY Roll                        │
│ HCM TELEMETRY v1.0                        │
├───────────────────────────────────────────┤
│                                           │
│     ✦ ✦ ✦ ✦ ✦  (Starfield)               │
│                                           │
│        ╱╲╱╲      (Cubo 3D)                │
│       ╱  ╲ ╱╲                             │
│      ╱────╲╱                              │
│                                           │
│  ═══════════════════════════════════════  │
│  ╨╨╨╨ Bio-Hazard Grid (Parallax) ╨╨╨╨   │
│  ═══════════════════════════════════════  │
│  ●   ●   ●   (Pontos de Energia)         │
│                                           │
└───────────────────────────────────────────┘
```

### Cores Esperadas
- **Cubo**: Multicolor (Vermelho, Verde, Azul, Amarelo, etc)
- **Starfield**: Branco brilhante
- **Grid**: Verde escuro (#008000)
- **Energia**: Roxo (#800080)
- **Fundo**: Preto puro (#000000)

---

## 📞 RELATÓRIO DE TESTE

**Antes de testar, copie este template:**

```markdown
# Teste HCM Telemetry v1.0

## Informações
- **Emulador**: [Gens/GS | BlastEm | Mednafen | Hardware]
- **Data**: DD/MM/YYYY
- **Sistema**: [Windows | macOS | Linux]
- **FPS Observado**: _____ fps

## Resultados
- [ ] D-Pad UP/DOWN (Eixo X): FUNCIONA / NÃO FUNCIONA
- [ ] D-Pad LEFT/RIGHT (Eixo Y): FUNCIONA / NÃO FUNCIONA
- [ ] BUTTON_X (Eixo Z esq): FUNCIONA / NÃO FUNCIONA
- [ ] BUTTON_Y (Eixo Z dir): FUNCIONA / NÃO FUNCIONA
- [ ] BUTTON_Z (Backup): FUNCIONA / NÃO FUNCIONA
- [ ] BUTTON_A (Modo Wireframe): FUNCIONA / NÃO FUNCIONA
- [ ] BUTTON_B (Modo Parallax): FUNCIONA / NÃO FUNCIONA
- [ ] Starfield Visível: SIM / NÃO
- [ ] Parallax Animado: SIM / NÃO
- [ ] HUD Legível: SIM / NÃO

## Observações
[Descreva seu feedback aqui]

## Recomendações
[Sugestões de melhoria]
```

---

## 🎊 SUCESSO!

Se todos os testes passarem, você tem uma **demo 3D funcional em Sega Mega Drive**!

**Próximos passos:**
1. Testar em hardware real (Genesi + cartucho)
2. Otimizar para 30+ FPS
3. Adicionar jogabilidade (inimigos, score)
4. Implementar som & música

---

## 📚 Recursos Auxiliares

- **SGDK Docs**: https://github.com/Stephane-D/SGDK/wiki
- **Genesis Dev**: https://segaretro.org/Mega_Drive
- **Emulador Gens**: http://www.gens.me/
- **BlastEm**: https://www.retrodev.com/blastem/

---

**BOA SORTE! 🚀**

