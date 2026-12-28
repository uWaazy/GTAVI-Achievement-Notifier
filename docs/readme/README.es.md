# GTAVI Achievement Notifier · 1.3.0

**Idiomas:** [English](../../README.md) · [Português (BR)](README.pt-BR.md) · **Español**

Mod independiente en C++17 (cero dependencias externas) que intercepta eventos reales de logros en tiempo real en los runners/ports **GTA 6**, muestra notificaciones con el estilo y animaciones de **GTAVI · Maré** (predeterminado), **Mirage**, **Radio 99**, **Xbox Series**, **PlayStation 5** o **Steam**, incluye un menú in-game con la tecla **`F7`** (personalizable) con la lista completa de 55 logros y exporta `rage9-achievements-events.json` (compatible opcionalmente con el plugin **Local Achievements** de Playnite).

---

## Vistas previas

![Vista previa animada de overlays](../previews/preview-animations.gif)

| Panel `F7` — Configuración | Panel `F7` — Logros (`X / 55`) |
| :---: | :---: |
| ![Overlay Configuración](../previews/f7-settings.png) | ![Overlay Logros](../previews/f7-achievements.png) |

---

## Características

- **Cero dependencias**: un único archivo `rage9_ach_notifier.dll` en la carpeta `mods\` del runner (no requiere `bbc_mods`, `VISE` ni tener Playnite abierto).
- **6 estilos configurables in-game (`F7` / tecla personalizable)**:
  - **GTAVI · Maré (Predeterminado)**: tarjeta superior central con foto polaroid inclinada, título en Georgia cursiva, sol poniente con palmera y barra de marea animada.
  - **GTAVI · Mirage**: marco art déco escalonado con rayos solares dorados, retrato centrado con doble borde y variantes rara/mítica.
  - **GTAVI · Radio 99**: tarjeta biselada en la esquina inferior izquierda con bloque de señal `VI`, barras de ecualizador animadas y dial de sintonía.
  - **Xbox Series (Visual Refresh 2026)**: píldora expansiva en la base central con ramas de laurel, icono estilizado (Trofeo estándar / Diamante raro / Estrella Mítica al 100%), insignia `G`, arte del logro y anillo de pulso animado.
  - **PlayStation 5**: tarjeta oscura compacta deslizándose en la esquina superior derecha con arte `52x52`, minitrofeo de color (**Bronce / Plata / Oro / Platino**) y contador `X / 55`.
  - **Steam**: tarjeta deslizándose en la esquina inferior derecha con arte `56x56`, **brillo dorado radiante** en logros raros/míticos y barra de progreso en avance parcial.
- **Audio original por plataforma y rareza**: síntesis PCM 44.1 kHz integrada para estándar, raro/oro, platino/mítico y progreso — con soporte opcional de archivos `.wav` en `mods\sounds\` (`mare.wav`, `mirage.wav`, `radio.wav`, `xbox.wav`, `ps5.wav`, `steam.wav`, más variantes `_rare`/`_mythic`/`_gold`/`_platinum` y `progress.wav`).
- **Progreso en tiempo real (`1%..99%`) sin falsos positivos**: solo notifica cuando el porcentaje avanza estrictamente (`percent > anterior`), guarda el progreso separado de los desbloqueos (`100%`) y suprime silenciosamente la ráfaga inicial al cargar partida (configurable con **Notificar al cargar partida** en `F7`).
- **3 idiomas completos**: **Auto** (juego o Windows), **Português (BR)**, **English** y **Español** — traduce toda la interfaz `F7`, las notificaciones y los **55 logros** (títulos y descripciones).
- **Panel `F7` inteligente y modal**:
  - Bloquea clics, cámara y controles del juego mientras está abierto (`ESC`, `F7` o clic fuera devuelven el control).
  - Nunca se superpone a otras aplicaciones fuera del juego (anclado a la ventana del runner; se oculta automáticamente al hacer Alt+Tab).
  - Pestaña **LOGROS (`X/55`)** con filtros (**Todos / Desbloqueados / En progreso / Bloqueados**), resumen de Gamerscore/Tier, barra general, marcas de tiempo y desplazamiento por ratón/teclado.
- **Overlay sin conflictos (Win32 Layered + GDI+)**: no intercepta `IDXGISwapChain::Present`, evitando cierres con **DLSS Frame Generation**, **XeSS FG**, **OptiScaler** y **MFG Unlocker**.

---

## Instalación y actualización

Cierra el juego. Copia `mods\rage9_ach_notifier.dll` del ZIP en la carpeta `mods` del cargador activo. Para una compilación local, utiliza `dist\mods` como origen. Conserva tu INI, iconos y sonidos.

Tequila comparte la carpeta de mods en modo clásico y nativo. En vodka-continued y Suspect, comprueba el cargador del modo elegido. Cada modo requiere una prueba en el juego.

### Menú de pausa

Para usar **Start → Logros**, coloca la DLL de esta versión en `mods/` y `gtavi_achievements.asi` en `plugins/` del mismo runner. Reinicia el juego. El plugin opcional usa [VISE 1.2.0](https://github.com/letilav0/VISE/tree/v1.2.0) y necesita un espacio libre en la lista principal de pausa. El script Luau por sí solo añade accesos en Opciones.

La página nativa agrupa los 55 logros por estado. Selecciona uno para ver la descripción, el progreso y el Gamerscore. Si la página no está disponible, el botón abre la lista de F7. Sin VISE, usa F7. El registro y la creación de la página se probaron en una simulación de VISE. Falta verificarlos en el juego.

Para seguir el idioma del juego y añadir accesos en Opciones, copia `scripts/gtavi_notifier.luau` a la carpeta de scripts de VISE junto a `lib/`. Conserva el nombre del archivo. El botón y la lista usan el idioma elegido en F7. En Auto, usan el idioma del juego con el script y el de Windows sin él. Se admiten español, portugués e inglés.

Busca `[GTAVI] Logros (ok)` en `vise.log` en español. Si falta la DLL o está desactualizada, el plugin registra `Waiting for matching notifier DLL`.

### Cómo usar
1. *(Opcional)* Si deseas mostrar artes personalizadas en las notificaciones y en la lista, coloca imágenes cuadradas de `1.png` a `55.png` en `mods\icons\` (no incluidas en este repositorio).
2. Inicia el juego normalmente y pulsa **`F7`** (personalizable en Ajustes) durante la partida para:
   - Elegir **Maré**, **Mirage**, **Radio 99**, **Xbox Series**, **PS5** o **Steam**;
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

Archivos generados

- `dist\mods\rage9_ach_notifier.dll`
- `dist\plugins\gtavi_achievements.asi`
