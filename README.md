<div align="center">

# 👾 Plaga Galáctica

**Un matamarcianos clásico escrito en C puro con [raylib](https://www.raylib.com/)**

![C](https://img.shields.io/badge/lenguaje-C-00599C?style=for-the-badge&logo=c&logoColor=white)
![raylib](https://img.shields.io/badge/raylib-5.x-black?style=for-the-badge)
![Windows](https://img.shields.io/badge/Windows-MSYS2-0078D6?style=for-the-badge&logo=windows&logoColor=white)
![Linux](https://img.shields.io/badge/Linux-GCC-FCC624?style=for-the-badge&logo=linux&logoColor=black)
![Licencia](https://img.shields.io/badge/licencia-GPLv3-green?style=for-the-badge)

<table>
  <tr>
    <td align="center"><img src="docs/captura.png" alt="Partida en curso en el nivel 3, con dos marcianos estallando" width="270"><br><sub>🎮 Partida en curso</sub></td>
    <td align="center"><img src="docs/nivel.png" alt="Pantalla de nivel superado" width="270"><br><sub>⭐ Nivel superado</sub></td>
    <td align="center"><img src="docs/gameover.png" alt="Pantalla de Game Over con la nave estallando" width="270"><br><sub>💀 Game Over</sub></td>
  </tr>
</table>

</div>

---

## 📖 Índice

- [Sobre el proyecto](#-sobre-el-proyecto)
- [Cómo se juega](#️-cómo-se-juega)
- [Instalación en Windows (MSYS2)](#️-instalación-en-windows-msys2)
- [Instalación en Linux](#-instalación-en-linux)
- [Compilar y ejecutar](#-compilar-y-ejecutar)
- [Cómo funciona el código](#-cómo-funciona-el-código)
- [Hoja de ruta](#️-hoja-de-ruta)
- [Licencia](#-licencia)

---

## 🎮 Sobre el proyecto

Proyecto de aprendizaje en el que se construye, paso a paso, un juego de naves de tipo *matamarcianos* con **C** y la biblioteca gráfica **raylib**: una nave en la parte de abajo de la pantalla dispara contra una plaga de invasores que llega desde arriba.

Es el siguiente paso después de [Arkanoid en C](https://github.com/ivanperezlopez1977/Arkanoid), y sigue la misma forma de trabajar: todo el estado del juego en un `struct Partida` y un bucle que separa la **lógica** del **dibujo**.

### ✨ Características

- 🚀 Nave controlada con el teclado y limitada a la pantalla
- 🔴 **Disparos** que suben desde el centro de la nave (hasta 10 a la vez)
- 👾 **Formación de marcianos** animados que se mueve de lado a lado y baja al tocar un borde
- ⚡ La formación **acelera** a medida que la diezmas, y cada nivel empieza más rápido
- 💣 Los marcianos **sueltan bombas**, y cada nivel con más frecuencia
- 🎨 **3 tipos de marciano**: verdes (10 puntos), dorados (20) y magentas (30)
- 🧱 **3 niveles** con distintas formaciones
- 💥 **Explosiones de partículas** al destruir un marciano o al recibir un impacto
- 🛡️ Tras un impacto, la nave **parpadea** y es invulnerable durante 2 segundos
- ❤️ **3 vidas**; si los marcianos llegan abajo, se acaba la partida
- 🔊 **Efectos de sonido** generados por código, sin archivos de audio
- 🌌 Fondo de **estrellas** en movimiento
- 🏆 Pantallas de **NIVEL SUPERADO**, **VICTORIA** y **GAME OVER**
- 🔁 **Volver a jugar** con <kbd>Enter</kbd> sin cerrar el juego
- ⏱️ 60 FPS en una ventana de 800 × 600

---

## 🕹️ Cómo se juega

| Tecla | Acción |
|:-----:|--------|
| <kbd>←</kbd> | Mover la nave a la izquierda |
| <kbd>→</kbd> | Mover la nave a la derecha |
| <kbd>Espacio</kbd> | Disparar |
| <kbd>Enter</kbd> | Pasar al siguiente nivel o volver a jugar |
| <kbd>Esc</kbd> | Salir del juego |

**Objetivo:** acaba con las 3 oleadas de marcianos antes de que te alcancen 3 bombas o de que la formación llegue hasta tu nave.

---

## 🛠️ Instalación en Windows (MSYS2)

En Windows usamos **[MSYS2](https://www.msys2.org/)**, que proporciona `gcc` y un gestor de paquetes (`pacman`) con el que se instala raylib en un solo comando.

### 1. Descargar e instalar MSYS2

1. Descarga el instalador desde **https://www.msys2.org/**.
2. Ejecútalo y acepta la ruta por defecto (`C:\msys64`) o elige otra (por ejemplo `D:\msys64`).
3. Al terminar, abre la terminal **MSYS2 UCRT64** desde el menú Inicio.

> [!IMPORTANT]
> Usa siempre la terminal **UCRT64** (icono dorado). Los paquetes de cada entorno (`ucrt64`, `mingw64`, `clang64`…) son independientes, y este proyecto está preparado para **UCRT64**.

### 2. Actualizar el sistema

```bash
pacman -Syu
```

Si la terminal se cierra sola durante la actualización, vuelve a abrirla y repite el comando hasta que diga que no hay nada que actualizar.

### 3. Instalar GCC, make y raylib

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-toolchain mingw-w64-ucrt-x86_64-raylib make
```

Pulsa <kbd>Enter</kbd> para aceptar todos los paquetes del grupo `toolchain`. El grupo ya incluye `mingw32-make`, para usar desde PowerShell o CMD; el paquete `make` añade la orden `make` para la terminal UCRT64.

### 4. Comprobar la instalación

```bash
gcc --version
```

Deberías ver algo como `gcc.exe (Rev…, Built by MSYS2 project) …`.

### 5. (Opcional) Añadir el compilador al PATH de Windows

Para usar `gcc` desde **PowerShell**, **CMD** o **VS Code**, añade esta carpeta a la variable de entorno `Path` de tu usuario:

```
C:\msys64\ucrt64\bin
```

*(Ajústala si instalaste MSYS2 en otra unidad, por ejemplo `D:\msys64\ucrt64\bin`).*

Ruta: **Inicio → «Editar las variables de entorno del sistema» → Variables de entorno → Path → Editar → Nuevo**.

---

## 🐧 Instalación en Linux

En Linux solo hacen falta **GCC**, **make** y **raylib** (versión 5 o posterior). Muchas distribuciones ya traen raylib en sus repositorios.

### Opción A: desde el gestor de paquetes

| Distribución | Comando |
|--------------|---------|
| Debian 14+ / Ubuntu recientes | `sudo apt install build-essential libraylib-dev` |
| Fedora | `sudo dnf install gcc make raylib-devel` |
| Arch Linux / Manjaro | `sudo pacman -S gcc make raylib` |

> [!NOTE]
> En versiones antiguas de Debian y Ubuntu el paquete `libraylib-dev` no existe o es demasiado viejo. En ese caso, usa la opción B.

### Opción B: compilar raylib desde el código fuente

Sirve en cualquier distribución. Ejemplo para Debian / Ubuntu:

1. Instala las herramientas y las bibliotecas de sistema que necesita raylib (gráficos, ventanas y sonido):

   ```bash
   sudo apt install build-essential git cmake \
       libasound2-dev libx11-dev libxrandr-dev libxi-dev libxcursor-dev \
       libxinerama-dev libgl1-mesa-dev libglu1-mesa-dev \
       libwayland-dev libxkbcommon-dev
   ```

2. Descarga raylib, compílalo como biblioteca compartida e instálalo:

   ```bash
   git clone --depth 1 https://github.com/raysan5/raylib.git
   cd raylib
   cmake -B build -DBUILD_SHARED_LIBS=ON
   cmake --build build
   sudo cmake --install build
   sudo ldconfig
   ```

   `ldconfig` actualiza la lista de bibliotecas del sistema para que el juego encuentre `libraylib.so` al arrancar.

### Comprobar la instalación

```bash
gcc --version
```

---

## 🚀 Compilar y ejecutar

Clona el repositorio:

```bash
git clone https://github.com/ivanperezlopez1977/PlagaGalactica.git
cd PlagaGalactica
```

### Con make (recomendado)

El `Makefile` detecta si estás en Windows o en Linux y usa las opciones adecuadas:

| Orden | Qué hace |
|-------|----------|
| `make` | Compila el juego (solo si `main.c` ha cambiado) |
| `make run` | Compila si hace falta y ejecuta el juego |
| `make clean` | Borra el ejecutable |

> [!TIP]
> **Windows:** en la terminal UCRT64 usa `make`. Desde **PowerShell** o **CMD** la orden se llama `mingw32-make` (por ejemplo, `mingw32-make run`).

### A mano, en Windows (terminal UCRT64, PowerShell o CMD)

```bash
gcc -Wall -Wextra main.c -o plaga.exe -lraylib -lopengl32 -lgdi32 -lwinmm
./plaga.exe
```

### A mano, en Linux

```bash
gcc -Wall -Wextra main.c -o plaga -lraylib -lm
./plaga
```

| Opción | Para qué sirve |
|--------|----------------|
| `-Wall -Wextra` | Activa los avisos del compilador (muy recomendable al aprender) |
| `-o plaga` | Nombre del ejecutable (en Linux no lleva `.exe`) |
| `-lraylib` | Enlaza la biblioteca raylib |
| `-lopengl32 -lgdi32 -lwinmm` | Solo Windows: bibliotecas del sistema que necesita raylib |
| `-lm` | Solo Linux: la biblioteca matemática, que raylib necesita. En Windows va incluida |

> [!NOTE]
> **Windows:** el ejecutable enlaza raylib de forma dinámica, así que necesita `libraylib.dll` y `glfw3.dll`. Si lo lanzas desde la terminal UCRT64 o tienes `ucrt64\bin` en el `Path`, funciona directamente. Para llevarlo a otro PC, copia esas DLL junto al `.exe`.

> [!TIP]
> **Windows:** añade `-mwindows` al comando de compilación si no quieres que se abra una ventana de consola junto al juego.

> [!TIP]
> **Linux:** si `gcc` no encuentra raylib, prueba a pedirle las opciones a `pkg-config`:
>
> ```bash
> gcc -Wall -Wextra main.c -o plaga $(pkg-config --cflags --libs raylib) -lm
> ```
>
> Y si al ejecutar aparece `error while loading shared libraries: libraylib.so`, ejecuta `sudo ldconfig`.

---

## 🧩 Cómo funciona el código

```
PlagaGalactica/
├── main.c           # Todo el juego
├── Makefile         # Compilar con make
├── docs/            # Capturas para este README
├── LICENSE
└── README.md
```

### Tipos de datos

| Tipo | Qué guarda |
|------|------------|
| `Estado` | `JUGANDO`, `NIVEL_SUPERADO`, `GAME_OVER` o `VICTORIA` |
| `Enemigo` | Posición, si está `activo` y su `tipo` (1, 2 o 3) |
| `Disparo` | Posición y si está `activo`. Sirve tanto para los disparos de la nave como para las bombas |
| `Particula` | Un trocito de explosión: posición, velocidad, color y los fotogramas de `vida` que le quedan |
| `Estrella` | Posición y velocidad de una estrella del fondo |
| `Partida` | Todo el estado de una partida: nave, disparos, enemigos, bombas, partículas, estrellas, nivel, vidas y puntos |
| `Sonidos` | Los efectos de sonido del juego |

### Funciones

| Función | Qué hace |
|---------|----------|
| `crearSonido(...)` | Genera un pitido de onda cuadrada cuyo tono sube o baja |
| `crearRuido(...)` | Genera el ruido de una explosión |
| `cargarSonidos()` / `descargarSonidos(...)` | Crean y liberan todos los efectos |
| `crearExplosion(...)` / `moverParticulas(...)` | Lanzan las partículas de una explosión y las mueven |
| `crearEstrellas(...)` / `moverEstrellas(...)` | Colocan y desplazan el fondo de estrellas |
| `moverNave(...)` / `disparar(...)` / `moverDisparos(...)` | Controlan la nave y sus disparos |
| `crearOleada(...)` | Coloca la formación según el dibujo del nivel |
| `moverEnemigos(...)` | Mueve la formación de lado a lado y la hace bajar en los bordes |
| `soltarBombas(...)` / `moverBombas(...)` | Hacen que los marcianos disparen y mueven sus bombas |
| `comprobarColisiones(...)` | Disparo contra marciano: lo destruye, suma puntos y lo hace explotar |
| `comprobarImpactos(...)` | Bomba contra nave: llama a `destruirNave` |
| `comprobarInvasion(...)` | Si un marciano llega a la altura de la nave, se acaba la partida |
| `destruirNave(...)` | Explosión de la nave, vida perdida e invulnerabilidad |
| `empezarNivel(...)` / `nuevaPartida(...)` | Preparan un nivel o una partida desde cero |
| `actualizarJuego(...)` | Toda la lógica de un fotograma mientras se juega |
| `dibujarJuego(...)` | Dibuja la pantalla completa |

### El bucle de juego

Cada vuelta del `while` es un fotograma:

```mermaid
flowchart LR
    A[Inicio] --> B{¿Cerrar ventana?}
    B -- No --> S[Estrellas y<br>partículas]
    S --> C{¿estado?}
    C -- JUGANDO --> D[Lógica<br>nave · disparos · bombas<br>enemigos · colisiones]
    C -- otro --> G[¿ENTER?<br>siguiente nivel<br>o nueva partida]
    D --> E[Dibujo<br>estrellas · nave · enemigos<br>partículas · marcador · mensaje]
    G --> E
    E --> B
    B -- Sí --> F[Fin]
```

Las estrellas y las partículas se mueven **siempre**, aunque el juego esté parado en un mensaje: así la explosión de la nave se ve completa en la pantalla de *game over*.

### Los *pools*: arrays de tamaño fijo

En vez de crear y destruir objetos con memoria dinámica (`malloc` / `free`), la partida tiene **arrays fijos** de disparos, bombas y partículas, y cada elemento sabe si está en uso (`activo`, o `vida > 0` en las partículas):

- Para crear uno se busca el **primer elemento libre** y se rellena. Si están todos ocupados, simplemente no se crea.
- Cuando sale de la pantalla (o se le acaba la vida) se marca como libre y queda listo para reutilizarse.

```c
for (int i = 0; i < MAX_DISPAROS; i++)
{
    if (!p->disparos[i].activo)
    {
        p->disparos[i].activo = true;
        p->disparos[i].x = p->naveX + NAVE_ANCHO / 2;
        p->disparos[i].y = p->naveY;
        PlaySound(s->disparo);
        break;   /* solo un disparo por pulsación */
    }
}
```

Es una técnica muy habitual en videojuegos: es sencilla, rápida y no hay riesgo de olvidarse de liberar memoria.

### La formación de marcianos

Todos los marcianos se mueven a la vez en la misma dirección (`direccion`: 1 a la derecha, -1 a la izquierda). Si **cualquiera** de ellos toca un borde, toda la formación cambia de sentido y baja `BAJADA` píxeles.

La velocidad crece con el nivel y con los marcianos que ya has destruido:

```c
float muertos = 1.0f - (float)vivos / p->totalEnemigos;   /* 0 al empezar, casi 1 al final */
float vel = ENEMIGO_VEL + p->nivel * VEL_POR_NIVEL + VEL_EXTRA * muertos;
```

Los marcianos alternan entre dos dibujos cada `CAMBIO_SPRITE` fotogramas, así que parece que mueven las patas.

### Explosiones

`crearExplosion` lanza un puñado de partículas desde el centro de lo que ha estallado, cada una en una **dirección al azar** y con una rapidez al azar. El ángulo se convierte en velocidad con trigonometría:

```c
float angulo  = GetRandomValue(0, 359) * DEG2RAD;
float rapidez = GetRandomValue(5, 40) / 10.0f;
pt->velX = cosf(angulo) * rapidez;
pt->velY = sinf(angulo) * rapidez;
```

En cada fotograma las partículas frenan un poco (se multiplica su velocidad por 0,96) y se vuelven más transparentes a medida que se les acaba la `vida`. Las de los marcianos son de su color, con algunas blancas; las de la nave mezclan azul, naranja y blanco.

### Niveles

Cada nivel es un «dibujo» de texto en el array `NIVELES`, así que añadir uno nuevo es tan fácil como escribir otras 4 líneas:

```c
{   /* Nivel 3: la nave nodriza */
    "3.3333.3",
    "33333333",
    "22322322",
    "22222222",
},
```

| Carácter | Significado |
|:--------:|-------------|
| `1` | Marciano verde (10 puntos) |
| `2` | Marciano dorado (20 puntos) |
| `3` | Marciano magenta (30 puntos) |
| `.` | Hueco |

### Sonidos

No hay archivos `.wav`: el juego rellena arrays con las **muestras** del sonido (44 100 por segundo) y se las pasa a raylib con `LoadSoundFromWave`.

- `crearSonido` genera una **onda cuadrada** cuyo tono cambia durante el sonido: el «piu» del disparo baja, y la fanfarria de nivel superado sube.
- `crearRuido` genera **ruido aleatorio** para las explosiones. Cada valor al azar se repite durante unas cuantas muestras, y cada vez durante más: el sonido empieza siseante y acaba en un retumbar grave.

### Parámetros ajustables

Las constantes al principio de `main.c` permiten cambiar el juego fácilmente:

| Constante | Valor | Descripción |
|-----------|:-----:|-------------|
| `ANCHO` × `ALTO` | 800 × 600 | Tamaño de la ventana |
| `NAVE_ANCHO` | 20 | Ancho de la nave (el alto se calcula para que sea un triángulo equilátero) |
| `NAVE_VEL` | 8 | Velocidad de la nave (píxeles por fotograma) |
| `INVULNERABLE` | 120 | Fotogramas de protección tras un impacto (2 s) |
| `MAX_DISPAROS` | 10 | Disparos que puede haber en pantalla a la vez |
| `DISPARO_VEL` | 8 | Velocidad de los disparos |
| `FILAS_ENEMIGOS` × `COLUMNAS_ENEMIGOS` | 4 × 8 | Tamaño máximo de la formación |
| `ENEMIGO_VEL` | 1 | Velocidad lateral de la formación en el primer nivel |
| `VEL_POR_NIVEL` | 0,4 | Velocidad extra con la que empieza cada nivel |
| `VEL_EXTRA` | 2,5 | Lo que acelera la formación cuando quedan pocos marcianos |
| `BAJADA` | 15 | Píxeles que baja la formación al tocar un borde |
| `MAX_BOMBAS` | 20 | Bombas que puede haber en pantalla a la vez |
| `BOMBA_VEL` | 4 | Velocidad de las bombas |
| `PROB_BOMBA` | 700 | Cada marciano suelta una bomba, de media, una vez cada 700 fotogramas |
| `PROB_POR_NIVEL` | 150 | Cuánto baja ese número en cada nivel (más bombas) |
| `MAX_PARTICULAS` | 500 | Partículas de explosión a la vez |
| `VIDAS_INICIALES` | 3 | Vidas al empezar la partida |

---

## 🗺️ Hoja de ruta

- [x] Ventana y bucle de juego
- [x] Nave con movimiento y límites
- [x] Disparos de la nave
- [x] Formación de enemigos que se mueve de lado a lado y va bajando
- [x] Destruir enemigos al alcanzarlos con un disparo
- [x] Disparos de los enemigos
- [x] Puntuación y vidas
- [x] Pantallas de victoria y *game over*
- [x] Volver a jugar sin cerrar el juego (con <kbd>Enter</kbd>)
- [x] Sonidos y varios niveles
- [x] Explosiones de partículas
- [x] Capturas para este README

---

## 📜 Licencia

Distribuido bajo la licencia **GNU GPL v3**. Consulta el archivo [LICENSE](LICENSE) para más detalles.

<div align="center">

Hecho con ❤️ y C por **[ivanperezlopez1977](https://github.com/ivanperezlopez1977)**

</div>
