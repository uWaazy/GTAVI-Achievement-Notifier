# GTAVI Achievement Notifier · 1.4.0

**Idiomas:** [English](../../README.md) · [Português (BR)](README.pt-BR.md) · **Español**

Mod independiente en C++17 (cero dependencias externas) que intercepta eventos reales de logros en tiempo real en los runners/ports **GTA 6**, muestra notificaciones con el estilo y animaciones de **GTAVI · Maré** (predeterminado), **Mirage**, **Radio 99**, **Xbox Series**, **PlayStation 5** o **Steam**, incluye un menú in-game con la tecla **`F2`** (personalizable) con la lista completa de 55 logros y exporta `rage9-achievements-events.json` (compatible opcionalmente con el plugin **Local Achievements** de Playnite).

---

## Vistas previas

<p align="center">
  <img src="../previews/preview-animations.gif" alt="Vista previa animada de overlays" />
</p>

| Panel `F2` — Configuración | Panel `F2` — Logros (`X / 55`) |
| :---: | :---: |
| ![Overlay Configuración](../previews/f2-settings.png) | ![Overlay Logros](../previews/f2-achievements.png) |

---

## Características

- **Cero dependencias**: un único archivo `rage9_ach_notifier.dll` en la carpeta `mods\` del runner (funciona de forma independiente sin requerir `VISE` ni Playnite abierto).
- **6 estilos configurables in-game (`F2` / tecla personalizable)**:
  - **GTAVI · Maré (Predeterminado)**: tarjeta superior central con foto polaroid inclinada, título en Georgia cursiva, sol poniente con palmera y barra de marea animada.
  - **GTAVI · Mirage**: marco art déco escalonado con rayos solares dorados, retrato centrado con doble borde y variantes rara/mítica.
  - **GTAVI · Radio 99**: tarjeta biselada en la esquina inferior izquierda con bloque de señal `VI`, barras de ecualizador animadas y dial de sintonía.
  - **Xbox Series (Visual Refresh 2026)**: píldora expansiva en la base central con ramas de laurel, icono estilizado (Trofeo estándar / Diamante raro / Estrella Mítica al 100%), insignia `G`, arte del logro y anillo de pulso animado.
  - **PlayStation 5**: tarjeta oscura compacta deslizándose en la esquina superior derecha con arte `52x52`, minitrofeo de color (**Bronce / Plata / Oro / Platino**) y contador `X / 55`.
  - **Steam**: tarjeta deslizándose en la esquina inferior derecha con arte `56x56`, **brillo dorado radiante** en logros raros/míticos y barra de progreso en avance parcial.
- **Audio original por plataforma y rareza**: síntesis PCM 44.1 kHz integrada para estándar, raro/oro, platino/mítico y progreso — con soporte opcional de archivos `.wav` en `mods\sounds\` (`mare.wav`, `mirage.wav`, `radio.wav`, `xbox.wav`, `ps5.wav`, `steam.wav`, más variantes `_rare`/`_mythic`/`_gold`/`_platinum` y `progress.wav`).
- **Progreso en tiempo real (`1%..99%`) sin falsos positivos**: solo notifica cuando el porcentaje avanza estrictamente (`percent > anterior`), guarda el progreso separado de los desbloqueos (`100%`) y suprime silenciosamente la ráfaga inicial al cargar partida (configurable con **Notificar al cargar partida** en `F2`).
- **3 idiomas completos**: **Auto** (juego o Windows), **Português (BR)**, **English** y **Español** — traduce toda la interfaz `F2`, las notificaciones y los **55 logros** (títulos y descripciones).
- **Panel `F2` inteligente y modal**:
  - Bloquea clics, cámara y controles del juego mientras está abierto (`ESC`, `F2` o clic fuera devuelven el control).
  - Nunca se superpone a otras aplicaciones fuera del juego (anclado a la ventana del runner; se oculta automáticamente al hacer Alt+Tab).
  - Pestaña **LOGROS (`X/55`)** con filtros (**Todos / Desbloqueados / En progreso / Bloqueados**), resumen de Gamerscore/Tier, barra general, marcas de tiempo y desplazamiento por ratón/teclado.
- **Overlay sin conflictos (Win32 Layered + GDI+)**: no intercepta `IDXGISwapChain::Present`, evitando cierres con **DLSS Frame Generation**, **XeSS FG**, **OptiScaler** y **MFG Unlocker**.

---

## Instalación y actualización

Cierra el juego antes de instalar o actualizar. Conserva tus archivos `rage9_ach_notifier.ini`, `rage9-achievements-events.json`, `mods\icons\` y `mods\sounds\`. Si compilaste localmente, usa `dist\` como origen en lugar del ZIP.

### 1. Independiente (overlay `F2` + notificaciones + JSON, sin VISE)
1. Copia `mods\rage9_ach_notifier.dll` en la carpeta `mods\` del cargador activo de tu runner (ej.: `<runner>\mods\`).
2. Inicia el juego y pulsa **`F2`** (personalizable en Ajustes) para elegir estilos, idioma, sonido y seguir los 55 logros.

### 2. Menú de pausa nativo (**Start → Logros**, requiere [VISE 1.2.0+](https://github.com/letilav0/VISE/tree/v1.2.0))
1. Instala el archivo `mods\rage9_ach_notifier.dll` de esta versión en la carpeta `mods\` del runner.
2. Localiza la **carpeta raíz activa de VISE** — la carpeta que contiene `vise_core.dll` (puedes confirmarlo revisando `root=...` en la 1.ª línea del `vise.log` activo).
3. Copia `plugins\gtavi_achievements.asi` en `<raíz_VISE>\plugins\` y `scripts\gtavi_notifier.luau` en `<raíz_VISE>\scripts\` (junto a `lib\`, conservando el nombre exacto del archivo).
4. Reinicia el juego.

> **Importante (Tequila Native y launchers como ViceLauncher):** Si VISE está instalado dentro de la subcarpeta `native\` del runner (`native\vise_core.dll` / `native\vise.log` mostrando `root=<runner>\native`), extraer el ZIP solo en la raíz del runner cargará `mods\rage9_ach_notifier.dll` (`F2` funciona), **pero NO cargará el plugin ni el script del menú de pausa**. En ese caso, copia `gtavi_achievements.asi` a `<runner>\native\plugins\` y `gtavi_notifier.luau` a `<runner>\native\scripts\`.

> **Suspect Native y vodka-continued Native:** `gtavi_achievements.asi` solo funciona si VISE (`vise_core.dll`) se carga activamente en modo Native (con un espacio libre en la lista principal de pausa). Sin VISE, el mod funciona normalmente mediante **`F2`**.

La página nativa **Start → Logros** agrupa los 55 logros por estado; al enfocar un elemento muestra su descripción, progreso y Gamerscore. Si la API de página nativa no está disponible, el botón abre la lista de `F2`. El archivo `scripts\gtavi_notifier.luau` también habilita la detección automática del idioma del juego (cuando `F2` está en **Auto**; sin él usa el idioma de Windows) y añade accesos en Opciones.

### Validación rápida en los logs
- `logs\rage9-ach-notifier.log` → `Hooked rlAchievementWriteTask::Start`
- `vise.log` (en la carpeta activa de VISE) → `loaded plugin 'gtavi_achievements.asi'` y `[GTAVI] Logros (ok)` (o `[GTAVI] Achievements (ok)` en inglés; si falta la DLL o está desactualizada, registra `Waiting for matching notifier DLL`).

### Cómo usar
1. *(Opcional)* Si deseas mostrar artes personalizadas en las notificaciones y en la lista, coloca imágenes cuadradas de `1.png` a `55.png` en `mods\icons\` (no incluidas en este repositorio).
2. Inicia el juego normalmente y pulsa **`F2`** (personalizable en Ajustes) durante la partida para:
   - Elegir **Maré**, **Mirage**, **Radio 99**, **Xbox Series**, **PS5** o **Steam**;
   - Cambiar la **Tecla del menú**, idioma (**Auto / PT-BR / EN / ES**), sonido, progreso en tiempo real y notificación al cargar partida;
   - Usar **PROBAR NOTIFICACIÓN** (alterna Estándar → Progreso → Raro → Mítico/Platino);
   - Seguir los 55 logros en la pestaña **LOGROS**.

---

## Archivos generados en ejecución
- `rage9_ach_notifier.ini` — preferencias guardadas automáticamente al cambiar en `F2`.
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
