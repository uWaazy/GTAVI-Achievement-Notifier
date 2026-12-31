# GTAVI Achievement Notifier · 1.4.1

**Idiomas:** [English](../../README.md) · **Português (BR)** · [Español](README.es.md)

Mod standalone em C++17 (zero dependências externas) que intercepta eventos reais de conquistas em tempo real nos runners/ports **GTA 6**, exibe notificações com o visual e animações de **GTAVI · Maré** (padrão), **Mirage**, **Radio 99**, **Xbox Series**, **PlayStation 5** ou **Steam**, inclui menu in-game na tecla **`F2`** (personalizável) com lista completa das 55 conquistas e exporta `rage9-achievements-events.json` (compatível opcionalmente com o plugin **Local Achievements** do Playnite).

---

## Previews

<p align="center">
  <img src="../previews/preview-animations.gif" alt="Preview Animado dos Overlays" />
</p>

| Painel `F2` — Configurações | Painel `F2` — Conquistas (`X / 55`) |
| :---: | :---: |
| ![Overlay Configurações](../previews/f2-settings.png) | ![Overlay Conquistas](../previews/f2-achievements.png) |

---

## Recursos

- **Zero dependências**: apenas um arquivo `rage9_ach_notifier.dll` na pasta `mods\` do runner (funciona de forma independente, sem exigir `VISE` ou Playnite aberto).
- **6 estilos configuráveis in-game (`F2` / tecla personalizável)**:
  - **GTAVI · Maré (Padrão)**: cartão no topo central com foto polaroid inclinada, título em Georgia itálico, sol poente com palmeira e barra de maré animada na base.
  - **GTAVI · Mirage**: moldura art déco escalonada com raios solares dourados, retrato centralizado com borda dupla e variações rara/mítica.
  - **GTAVI · Radio 99**: cartão chanfrado no canto inferior esquerdo com bloco de sinal `VI`, barras de equalizador animadas e mostrador de sintonia.
  - **Xbox Series (Visual Refresh 2026)**: pílula expansiva na base central com ramos de louro, ícone estilizado (Troféu padrão / Diamante raro / Estrela Mítica no 100%), selo `G`, arte da conquista e anel de pulso animado.
  - **PlayStation 5**: cartão escuro compacto deslizando no canto superior direito com arte `52x52`, mini troféu colorido (**Bronze / Prata / Ouro / Platina**) e contador `X / 55`.
  - **Steam**: cartão deslizando no canto inferior direito com arte `56x56`, **brilho dourado radiante** nas conquistas raras/míticas e barra de progresso em avanço parcial.
- **Sons autorais por plataforma e raridade**: síntese PCM 44.1 kHz embutida para padrão, rara/ouro, platina/mítica e progresso — com suporte a override opcional em `mods\sounds\` (`mare.wav`, `mirage.wav`, `radio.wav`, `xbox.wav`, `ps5.wav`, `steam.wav`, além de variantes `_rare`/`_mythic`/`_gold`/`_platinum` e `progress.wav`).
- **Progresso em tempo real (`1%..99%`) sem falsos positivos**: só notifica quando o percentual avança estritamente (`percent > anterior`), persiste progresso separado de desbloqueios (`100%`) e suprime silenciosamente a rajada inicial ao carregar save (com opção **Notificar ao carregar save** no `F2`).
- **3 idiomas completos**: **Auto** (jogo ou Windows), **Português (BR)**, **English** e **Español** — traduz toda a interface `F2`, notificações e todas as **55 conquistas** (títulos e descrições).
- **Painel `F2` inteligente e modal**:
  - Bloqueia cliques, câmera e comandos do jogo enquanto está aberto (`ESC`, `F2` ou clique fora devolvem o controle).
  - Nunca sobrepõe outros aplicativos fora do jogo (ancorado à janela do runner; fecha/oculta automaticamente ao dar Alt+Tab).
  - Aba **CONQUISTAS (`X/55`)** com filtros (**Todas / Feitas / Progresso / Bloqueadas**), Gamerscore/Tier, barra geral, timestamps e rolagem por mouse/teclado.
- **Overlay anti-conflito (Win32 Layered + GDI+)**: não faz hook em `IDXGISwapChain::Present`, evitando crashes com **DLSS Frame Generation**, **XeSS FG**, **OptiScaler** e **MFG Unlocker**.

---

## Instalação e atualização

Feche o jogo antes de instalar ou atualizar. Preserve seus arquivos `rage9_ach_notifier.ini`, `rage9-achievements-events.json`, `mods\icons\` e `mods\sounds\`. Se compilou localmente, use `dist\` como origem no lugar do ZIP.

### 1. Standalone (overlay `F2` + notificações + JSON, sem VISE)
1. Copie `mods\rage9_ach_notifier.dll` para a pasta `mods\` do carregador ativo do seu runner (ex.: `<runner>\mods\`).
2. Abra o jogo e pressione **`F2`** (reconfigurável em Configurações) para escolher estilos, idioma, som e acompanhar todas as 55 conquistas.

### 2. Menu de pausa nativo (**Start → Conquistas**, requer [VISE 1.2.0+](https://github.com/letilav0/VISE/tree/v1.2.0))
1. Instale o `mods\rage9_ach_notifier.dll` desta versão na pasta `mods\` do runner.
2. Localize a **pasta raiz ativa do VISE** — a pasta onde está o `vise_core.dll` (você pode confirmar conferindo `root=...` na 1ª linha do `vise.log` ativo).
3. Copie `plugins\gtavi_achievements.asi` para `<raiz_VISE>\plugins\` e `scripts\gtavi_notifier.luau` para `<raiz_VISE>\scripts\` (ao lado de `lib\`, mantendo o nome exato do arquivo).
4. Reinicie o jogo.

> **Importante (Tequila Native e launchers como ViceLauncher):** Se o VISE estiver instalado dentro da subpasta `native\` do runner (`native\vise_core.dll` / `native\vise.log` mostrando `root=<runner>\native`), extrair o ZIP apenas na raiz do runner faz `mods\rage9_ach_notifier.dll` carregar (`F2` funciona), **mas NÃO carrega o plugin nem o script do menu de pausa**. Nesse caso, copie `gtavi_achievements.asi` para `<runner>\native\plugins\` e `gtavi_notifier.luau` para `<runner>\native\scripts\`.

> **Suspect Native e vodka-continued Native:** `gtavi_achievements.asi` só funciona se o VISE (`vise_core.dll`) estiver sendo carregado no modo Native (com uma vaga livre na lista principal da pausa). Sem VISE, o mod funciona normalmente pelo **`F2`**.

A página nativa **Start → Conquistas** agrupa todas as 55 conquistas por estado; ao focar um item, exibe descrição, progresso e Gamerscore. Se a API da página nativa não estiver disponível, o botão abre a lista do `F2`. O arquivo `scripts\gtavi_notifier.luau` também ativa a detecção automática do idioma do jogo (quando o `F2` está em **Auto**; sem ele, usa o idioma do Windows) e adiciona atalhos em Opções.

### Validação rápida nos logs
- `logs\rage9-ach-notifier.log` → `Hooked rlAchievementWriteTask::Start`
- `vise.log` (na pasta ativa do VISE) → `loaded plugin 'gtavi_achievements.asi'` e `[GTAVI] Conquistas (ok)` (ou `[GTAVI] Achievements (ok)` em inglês; se a DLL estiver ausente ou desatualizada, registra `Waiting for matching notifier DLL`).

### Como usar
1. *(Opcional)* Se quiser usar artes personalizadas nas notificações e na lista, coloque imagens quadradas `1.png` até `55.png` em `mods\icons\` (não incluídas no repositório por segurança).
2. Abra o jogo normalmente e pressione **`F2`** (reconfigurável em Configurações) dentro do gameplay para:
   - Escolher **Maré**, **Mirage**, **Radio 99**, **Xbox Series**, **PS5** ou **Steam**;
   - Alterar a **Tecla do menu**, idioma (**Auto / PT-BR / EN / ES**), som, progresso em tempo real e notificação ao carregar save;
   - Usar **TESTAR NOTIFICAÇÃO** (alterna Padrão → Progresso → Rara → Mítica/Platina);
   - Acompanhar todas as 55 conquistas na aba **CONQUISTAS**.

---

## Arquivos gerados em execução
- `rage9_ach_notifier.ini` — preferências salvas automaticamente ao alterar no `F2`.
- `rage9-achievements-events.json` — registro de `unlocked` e `progress` usado pelo overlay e 100% compatível com o plugin **[Local Achievements](https://github.com/uWaazy/Local-Achievements/)** do Playnite.
- `logs\rage9-ach-notifier.log` — log de inicialização, hook e eventos capturados.

---

## Projetos relacionados (Playnite)
- **[Local Achievements](https://github.com/uWaazy/Local-Achievements/)** — plugin para Playnite 100% compatível que lê `rage9-achievements-events.json` para acompanhar desbloqueios e progresso na sua biblioteca.
- **[Dune Crimson](https://github.com/uWaazy/dune-crimson)** — tema para Playnite criado para combinar com este projeto.

---

## Compilação (MSVC x64)
Requer Visual Studio 2022 / Build Tools C++ (`vcvars64.bat`):
```bat
build.bat
```

Arquivos gerados

- `dist\mods\rage9_ach_notifier.dll`
- `dist\plugins\gtavi_achievements.asi`
