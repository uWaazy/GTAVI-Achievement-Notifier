# GTAVI Achievement Notifier · 1.3.0

**Idiomas:** [English](../../README.md) · **Português (BR)** · [Español](README.es.md)

Mod standalone em C++17 (zero dependências externas) que intercepta eventos reais de conquistas em tempo real nos runners/ports **GTA 6**, exibe notificações com o visual e animações de **GTAVI · Maré** (padrão), **Mirage**, **Radio 99**, **Xbox Series**, **PlayStation 5** ou **Steam**, inclui menu in-game na tecla **`F7`** (personalizável) com lista completa das 55 conquistas e exporta `rage9-achievements-events.json` (compatível opcionalmente com o plugin **Local Achievements** do Playnite).

---

## Previews

![Preview Animado dos Overlays](../previews/preview-animations.gif)

| Painel `F7` — Configurações | Painel `F7` — Conquistas (`X / 55`) |
| :---: | :---: |
| ![Overlay Configurações](../previews/f7-settings.png) | ![Overlay Conquistas](../previews/f7-achievements.png) |

---

## Recursos

- **Zero dependências**: apenas um arquivo `rage9_ach_notifier.dll` na pasta `mods\` do runner (não depende de `bbc_mods`, `VISE` ou Playnite aberto).
- **6 estilos configuráveis in-game (`F7` / tecla personalizável)**:
  - **GTAVI · Maré (Padrão)**: cartão no topo central com foto polaroid inclinada, título em Georgia itálico, sol poente com palmeira e barra de maré animada na base.
  - **GTAVI · Mirage**: moldura art déco escalonada com raios solares dourados, retrato centralizado com borda dupla e variações rara/mítica.
  - **GTAVI · Radio 99**: cartão chanfrado no canto inferior esquerdo com bloco de sinal `VI`, barras de equalizador animadas e mostrador de sintonia.
  - **Xbox Series (Visual Refresh 2026)**: pílula expansiva na base central com ramos de louro, ícone estilizado (Troféu padrão / Diamante raro / Estrela Mítica no 100%), selo `G`, arte da conquista e anel de pulso animado.
  - **PlayStation 5**: cartão escuro compacto deslizando no canto superior direito com arte `52x52`, mini troféu colorido (**Bronze / Prata / Ouro / Platina**) e contador `X / 55`.
  - **Steam**: cartão deslizando no canto inferior direito com arte `56x56`, **brilho dourado radiante** nas conquistas raras/míticas e barra de progresso em avanço parcial.
- **Sons autorais por plataforma e raridade**: síntese PCM 44.1 kHz embutida para padrão, rara/ouro, platina/mítica e progresso — com suporte a override opcional em `mods\sounds\` (`mare.wav`, `mirage.wav`, `radio.wav`, `xbox.wav`, `ps5.wav`, `steam.wav`, além de variantes `_rare`/`_mythic`/`_gold`/`_platinum` e `progress.wav`).
- **Progresso em tempo real (`1%..99%`) sem falsos positivos**: só notifica quando o percentual avança estritamente (`percent > anterior`), persiste progresso separado de desbloqueios (`100%`) e suprime silenciosamente a rajada inicial ao carregar save (com opção **Notificar ao carregar save** no `F7`).
- **3 idiomas completos**: **Auto** (jogo ou Windows), **Português (BR)**, **English** e **Español** — traduz toda a interface `F7`, notificações e todas as **55 conquistas** (títulos e descrições).
- **Painel `F7` inteligente e modal**:
  - Bloqueia cliques, câmera e comandos do jogo enquanto está aberto (`ESC`, `F7` ou clique fora devolvem o controle).
  - Nunca sobrepõe outros aplicativos fora do jogo (ancorado à janela do runner; fecha/oculta automaticamente ao dar Alt+Tab).
  - Aba **CONQUISTAS (`X/55`)** com filtros (**Todas / Feitas / Progresso / Bloqueadas**), Gamerscore/Tier, barra geral, timestamps e rolagem por mouse/teclado.
- **Overlay anti-conflito (Win32 Layered + GDI+)**: não faz hook em `IDXGISwapChain::Present`, evitando crashes com **DLSS Frame Generation**, **XeSS FG**, **OptiScaler** e **MFG Unlocker**.

---

## Instalação e atualização

Feche o jogo. Copie `mods\rage9_ach_notifier.dll` do ZIP para a pasta `mods` do carregador ativo. Se compilou localmente, use `dist\mods` como origem. Preserve seu INI, ícones e sons.

O Tequila compartilha a pasta de mods nos modos clássico e nativo. No vodka-continued e no Suspect, confira o carregador do modo escolhido. Cada modo precisa de teste em jogo.

### Menu de pausa

Para usar **Start → Conquistas**, coloque a DLL desta versão em `mods/` e `gtavi_achievements.asi` em `plugins/` no mesmo runner. Reinicie o jogo. O plugin opcional usa o [VISE 1.2.0](https://github.com/letilav0/VISE/tree/v1.2.0) e precisa de uma vaga na lista principal da pausa. O script Luau sozinho só adiciona atalhos em Opções.

A página nativa agrupa as 55 conquistas por estado. Selecione uma para ver descrição, progresso e Gamerscore. Se a página estiver indisponível, o botão abre a lista do F7. Sem VISE, use F7. O registro e a montagem da página foram testados com uma simulação do VISE. Falta validar no jogo.

Para seguir o idioma do jogo e ter os atalhos em Opções, copie `scripts/gtavi_notifier.luau` para a pasta de scripts do VISE ao lado de `lib/`. Mantenha o nome do arquivo. O botão e a lista seguem o idioma escolhido no F7. Em Auto, usam o idioma do jogo com o script e o do Windows sem ele. Há suporte a português, inglês e espanhol.

Procure `[GTAVI] Conquistas (ok)` no `vise.log` em português. Se a DLL estiver ausente ou desatualizada, o plugin registra `Waiting for matching notifier DLL`.

### Como usar
1. *(Opcional)* Se quiser usar artes personalizadas nas notificações e na lista, coloque imagens quadradas `1.png` até `55.png` em `mods\icons\` (não incluídas no repositório por segurança).
2. Abra o jogo normalmente e pressione **`F7`** (reconfigurável em Configurações) dentro do gameplay para:
   - Escolher **Maré**, **Mirage**, **Radio 99**, **Xbox Series**, **PS5** ou **Steam**;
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

Arquivos gerados

- `dist\mods\rage9_ach_notifier.dll`
- `dist\plugins\gtavi_achievements.asi`
