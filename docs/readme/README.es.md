# RAGE9 Achievement Notifier

**Idiomas:** [English](../../README.md) · [Português (BR)](README.pt-BR.md) · **Español**

Mod independiente en C++17 (cero dependencias externas) que intercepta eventos reales de logros en tiempo real en los runners/ports **RAGE9**, muestra notificaciones con el estilo y animaciones **2026** de **Vice Neon**, **Xbox Series**, **PlayStation 5** o **Steam**, incluye un menú in-game con la tecla **`F7`** (personalizable) con la lista completa de 55 logros y exporta `rage9-achievements-events.json` (compatible opcionalmente con el plugin **Local Achievements** de Playnite).

---

## Vistas previas

![Vista previa animada de overlays](../previews/preview-animations.gif)

| Panel `F7` — Configuración | Panel `F7` — Logros (`X / 55`) |
| :---: | :---: |
| ![Overlay Configuración](../previews/overlay-config.png) | ![Overlay Logros](../previews/overlay-lista.png) |

---

## Características

- **Cero dependencias**: un único archivo `rage9_ach_notifier.dll` en la carpeta `mods\` del runner (no requiere `bbc_mods`, `VISE` ni tener Playnite abierto).
- **4 estilos 2026 configurables in-game (`F7` / tecla personalizable)**:
  - **Vice Neon (2026)**: tarjeta oscura neón deslizándose en la parte superior central con barra degradada rosa/púrpura, barrido luminoso animado, acentos cian/dorado en logros raros y sonido synthwave.
  - **Xbox Series (Visual Refresh 2026)**: píldora expansiva en la base central con ramas de laurel, icono estilizado (Trofeo estándar / Diamante raro / Estrella Mítica al 100%), insignia `G`, arte del logro y anillo de pulso animado.
  - **PlayStation 5 (2026)**: tarjeta oscura compacta deslizándose en la esquina superior derecha con arte `52x52`, minitrofeo de color (**Bronce / Plata / Oro / Platino**) y contador `X / 55`.
  - **Steam (2026)**: tarjeta deslizándose en la esquina inferior derecha con arte `56x56`, **brillo dorado radiante** en logros raros/míticos y barra de progreso en avance parcial.
- **Audio nativo por plataforma y rareza**: síntesis PCM 44.1 kHz integrada para estándar, raro/oro, platino/mítico y progreso — con soporte opcional de archivos `.wav` en `mods\sounds\` (`vice.wav`, `vice_rare.wav`, `vice_mythic.wav`, `xbox.wav`, `xbox_rare.wav`, `ps5.wav`, `ps5_gold.wav`, `ps5_platinum.wav`, `steam.wav`, `steam_rare.wav`, `progress.wav`).
- **Progreso en tiempo real (`1%..99%`) sin falsos positivos**: solo notifica cuando el porcentaje avanza estrictamente (`percent > anterior`), guarda el progreso separado de los desbloqueos (`100%`) y suprime silenciosamente la ráfaga inicial al cargar partida (configurable con **Notificar al cargar partida** en `F7`).
- **3 idiomas completos**: **Auto** (detecta el idioma de Windows), **Português (BR)**, **English** y **Español** — traduce toda la interfaz `F7`, las notificaciones y los **55 logros** (títulos y descripciones).
- **Panel `F7` inteligente y modal**:
  - Bloquea clics, cámara y controles del juego mientras está abierto (`ESC`, `F7` o clic fuera devuelven el control).
  - Nunca se superpone a otras aplicaciones fuera del juego (anclado a la ventana del runner; se oculta automáticamente al hacer Alt+Tab).
  - Pestaña **LOGROS (`X/55`)** con filtros (**Todos / Desbloqueados / En progreso / Bloqueados**), resumen de Gamerscore/Tier, barra general, marcas de tiempo y desplazamiento por ratón/teclado.
- **Overlay sin conflictos (Win32 Layered + GDI+)**: no intercepta `IDXGISwapChain::Present`, evitando cierres con **DLSS Frame Generation**, **XeSS FG**, **OptiScaler** y **MFG Unlocker**.

---

## Instalación en Runners y Ports

Copia `dist\mods\rage9_ach_notifier.dll` a la carpeta `mods\` correspondiente según la estructura de tu runner/port:

| Runner / Port | Dónde colocar la DLL | Dónde colocar iconos opcionales (`1.png..55.png`) |
| :--- | :--- | :--- |
| **Vodka** | `Vodka\mods\rage9_ach_notifier.dll` | `Vodka\mods\icons\` |
| **Clancy** | `Clancy\bin\mods\rage9_ach_notifier.dll` | `Clancy\bin\mods\icons\` |
| **LarpNeo** | `LarpNeo\bin\mods\rage9_ach_notifier.dll` | `LarpNeo\bin\mods\icons\` |
| **LarpCity** | `LarpCity\bin\mods\rage9_ach_notifier.dll` | `LarpCity\bin\mods\icons\` |
| **Doomsday / Otros** | `<CarpetaDelEjecutable>\mods\rage9_ach_notifier.dll` | `<CarpetaDelEjecutable>\mods\icons\` |

> **Regla general:** si el ejecutable principal del port está dentro de una subcarpeta `bin\`, usa `bin\mods\`. Si el ejecutable está en la raíz del runner, usa `mods\`.

### Cómo usar
1. Con el juego cerrado, copia `rage9_ach_notifier.dll` en la carpeta `mods\` del runner.
2. *(Opcional)* Si deseas mostrar artes personalizadas en las notificaciones y en la lista, coloca imágenes cuadradas de `1.png` a `55.png` en `mods\icons\` (no incluidas en este repositorio).
3. Inicia el juego normalmente y pulsa **`F7`** (personalizable en Ajustes) durante la partida para:
   - Elegir **Vice Neon**, **Xbox Series**, **PS5** o **Steam**;
   - Cambiar la **Tecla del menú**, idioma (**Auto / PT-BR / EN / ES**), sonido, progreso en tiempo real y notificación al cargar partida;
   - Usar **PROBAR NOTIFICACIÓN** (alterna Estándar → Progreso → Raro → Mítico/Platino);
   - Seguir los 55 logros en la pestaña **LOGROS**.

---

## Archivos generados en ejecución
- `rage9_ach_notifier.ini` — preferencias guardadas automáticamente al cambiar en `F7`.
- `rage9-achievements-events.json` — registro de `unlocked` y `progress` usado por el overlay y 100% compatible con el plugin **[Local Achievements](https://github.com/uWaazy/Local-Achievements/)** de Playnite.
- `logs\rage9-ach-notifier.log` — registro de inicio, hook y eventos capturados.

---

## Proyectos relacionados (Playnite)
- **[Local Achievements](https://github.com/uWaazy/Local-Achievements/)** — plugin para Playnite 100% compatible que lee `rage9-achievements-events.json` para seguir tus desbloqueos y progreso en tu biblioteca.
- **[Dune Crimson](https://github.com/uWaazy/dune-crimson)** — tema para Playnite diseñado para complementar esta configuración.

---

## Compilación (MSVC x64)
Requiere Visual Studio 2022 / C++ Build Tools (`vcvars64.bat`):
```bat
build.bat
```
Binario generado: `dist\mods\rage9_ach_notifier.dll`.
