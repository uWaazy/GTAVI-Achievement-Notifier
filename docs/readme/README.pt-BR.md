# RAGE9 Achievement Notifier

**Idiomas:** [English](../../README.md) · **Português (BR)** · [Español](README.es.md)

Mod standalone em C++17 (zero dependências externas) que intercepta eventos reais de conquistas em tempo real nos runners/ports **RAGE9**, exibe notificações com o visual e animações **2026** de **Vice Neon**, **Xbox Series**, **PlayStation 5** ou **Steam**, inclui menu in-game na tecla **`F7`** (personalizável) com lista completa das 55 conquistas e exporta `rage9-achievements-events.json` (compatível opcionalmente com o plugin **Local Achievements** do Playnite).

---

## Previews

![Preview Animado dos Overlays](../previews/preview-animations.gif)

| Painel `F7` — Configurações | Painel `F7` — Conquistas (`X / 55`) |
| :---: | :---: |
| ![Overlay Configurações](../previews/overlay-config.png) | ![Overlay Conquistas](../previews/overlay-lista.png) |

---

## Recursos

- **Zero dependências**: apenas um arquivo `rage9_ach_notifier.dll` na pasta `mods\` do runner (não depende de `bbc_mods`, `VISE` ou Playnite aberto).
- **4 estilos 2026 configuráveis in-game (`F7` / tecla personalizável)**:
  - **Vice Neon (2026)**: cartão escuro neon deslizando no topo central com barra superior em degradê rosa/roxo, varredura luminosa animada, destaques ciano/dourado nas raras e chime synthwave exclusivo.
  - **Xbox Series (Visual Refresh 2026)**: pílula expansiva na base central com ramos de louro, ícone estilizado (Troféu padrão / Diamante raro / Estrela Mítica no 100%), selo `G`, arte da conquista e anel de pulso animado.
  - **PlayStation 5 (2026)**: cartão escuro compacto deslizando no canto superior direito com arte `52x52`, mini troféu colorido (**Bronze / Prata / Ouro / Platina**) e contador `X / 55`.
  - **Steam (2026)**: cartão deslizando no canto inferior direito com arte `56x56`, **brilho dourado radiante** nas conquistas raras/míticas e barra de progresso em avanço parcial.
- **Sons nativos por plataforma e raridade**: síntese PCM 44.1 kHz embutida para padrão, rara/ouro, platina/mítica e progresso — com suporte a override opcional em `mods\sounds\` (`vice.wav`, `vice_rare.wav`, `vice_mythic.wav`, `xbox.wav`, `xbox_rare.wav`, `ps5.wav`, `ps5_gold.wav`, `ps5_platinum.wav`, `steam.wav`, `steam_rare.wav`, `progress.wav`).
- **Progresso em tempo real (`1%..99%`) sem falsos positivos**: só notifica quando o percentual avança estritamente (`percent > anterior`), persiste progresso separado de desbloqueios (`100%`) e suprime silenciosamente a rajada inicial ao carregar save (com opção **Notificar ao carregar save** no `F7`).
- **3 idiomas completos**: **Auto** (detecta idioma do Windows), **Português (BR)**, **English** e **Español** — traduz toda a interface `F7`, notificações e todas as **55 conquistas** (títulos e descrições).
- **Painel `F7` inteligente e modal**:
  - Bloqueia cliques, câmera e comandos do jogo enquanto está aberto (`ESC`, `F7` ou clique fora devolvem o controle).
  - Nunca sobrepõe outros aplicativos fora do jogo (ancorado à janela do runner; fecha/oculta automaticamente ao dar Alt+Tab).
  - Aba **CONQUISTAS (`X/55`)** com filtros (**Todas / Feitas / Progresso / Bloqueadas**), Gamerscore/Tier, barra geral, timestamps e rolagem por mouse/teclado.
- **Overlay anti-conflito (Win32 Layered + GDI+)**: não faz hook em `IDXGISwapChain::Present`, evitando crashes com **DLSS Frame Generation**, **XeSS FG**, **OptiScaler** e **MFG Unlocker**.

---

## Instalação nos Runners e Ports

Copie `dist\mods\rage9_ach_notifier.dll` para a pasta `mods\` correta de acordo com a estrutura do seu runner/port:

| Runner / Port | Onde colocar a DLL | Onde colocar ícones opcionais (`1.png..55.png`) |
| :--- | :--- | :--- |
| **Vodka** | `Vodka\mods\rage9_ach_notifier.dll` | `Vodka\mods\icons\` |
| **Clancy** | `Clancy\bin\mods\rage9_ach_notifier.dll` | `Clancy\bin\mods\icons\` |
| **LarpNeo** | `LarpNeo\bin\mods\rage9_ach_notifier.dll` | `LarpNeo\bin\mods\icons\` |
| **LarpCity** | `LarpCity\bin\mods\rage9_ach_notifier.dll` | `LarpCity\bin\mods\icons\` |
| **Doomsday / Outros** | `<PastaDoExecutavel>\mods\rage9_ach_notifier.dll` | `<PastaDoExecutavel>\mods\icons\` |

> **Regra geral:** se o executável principal do port fica dentro de uma subpasta `bin\`, a pasta é `bin\mods\`. Se o executável fica na raiz do runner, a pasta é `mods\`.

### Como usar
1. Com o jogo fechado, copie `rage9_ach_notifier.dll` para a pasta `mods\` do runner.
2. *(Opcional)* Se quiser usar artes personalizadas nas notificações e na lista, coloque imagens quadradas `1.png` até `55.png` em `mods\icons\` (não incluídas no repositório por segurança).
3. Abra o jogo normalmente e pressione **`F7`** (reconfigurável em Configurações) dentro do gameplay para:
   - Escolher **Vice Neon**, **Xbox Series**, **PS5** ou **Steam**;
   - Alterar a **Tecla do menu**, idioma (**Auto / PT-BR / EN / ES**), som, progresso em tempo real e notificação ao carregar save;
   - Usar **TESTAR NOTIFICAÇÃO** (alterna Padrão → Progresso → Rara → Mítica/Platina);
   - Acompanhar todas as 55 conquistas na aba **CONQUISTAS**.

---

## Arquivos gerados em execução
- `rage9_ach_notifier.ini` — preferências salvas automaticamente ao alterar no `F7`.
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
Saída gerada: `dist\mods\rage9_ach_notifier.dll`.
