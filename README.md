<div align="center">

# 👾 Plaga Galáctica

**Un matamarcianos clásico escrito en C puro con [raylib](https://www.raylib.com/)**

![C](https://img.shields.io/badge/lenguaje-C-00599C?style=for-the-badge&logo=c&logoColor=white)
![raylib](https://img.shields.io/badge/raylib-5.x-black?style=for-the-badge)
![Windows](https://img.shields.io/badge/Windows-MSYS2-0078D6?style=for-the-badge&logo=windows&logoColor=white)
![Linux](https://img.shields.io/badge/Linux-GCC-FCC624?style=for-the-badge&logo=linux&logoColor=black)
![Licencia](https://img.shields.io/badge/licencia-GPLv3-green?style=for-the-badge)
![Estado](https://img.shields.io/badge/estado-en%20desarrollo-orange?style=for-the-badge)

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

> [!NOTE]
> El juego está **en desarrollo**. De momento se puede mover la nave y disparar; los enemigos, la puntuación y las vidas llegarán en los próximos pasos (consulta la [hoja de ruta](#️-hoja-de-ruta)).

### ✨ Características

- 🚀 Nave controlada con el teclado y limitada a la pantalla
- 🔴 **Disparos** que suben desde el centro de la nave
- 🔁 Hasta **10 disparos** en pantalla a la vez, que se reutilizan al salir por arriba
- ⏱️ 60 FPS en una ventana de 800 × 600

---

## 🕹️ Cómo se juega

| Tecla | Acción |
|:-----:|--------|
| <kbd>←</kbd> | Mover la nave a la izquierda |
| <kbd>→</kbd> | Mover la nave a la derecha |
| <kbd>Espacio</kbd> | Disparar |
| <kbd>Esc</kbd> | Salir del juego |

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
├── LICENSE
└── README.md
```

### Tipos de datos

| Tipo | Qué guarda |
|------|------------|
| `Disparo` | Posición del disparo y si está `activo` (en pantalla) o libre |
| `Partida` | Todo el estado de una partida: posición de la nave y sus disparos |

### Funciones

| Función | Qué hace |
|---------|----------|
| `nuevaPartida(...)` | Prepara una partida desde cero: nave centrada y ningún disparo activo |
| `actualizarJuego(...)` | Toda la lógica de un fotograma: mover la nave, disparar y mover los disparos |
| `dibujarJuego(...)` | Dibuja la pantalla completa |

### El bucle de juego

Cada vuelta del `while` es un fotograma y tiene dos fases:

```mermaid
flowchart LR
    A[Inicio] --> B{¿Cerrar ventana?}
    B -- No --> C[1. Lógica<br>nave · disparos]
    C --> D[2. Dibujo<br>nave · disparos]
    D --> B
    B -- Sí --> F[Fin]
```

1. **Lógica** (`actualizarJuego`): lee el teclado, mueve la nave sin dejar que se salga de la ventana, crea un disparo nuevo si se pulsa <kbd>Espacio</kbd> y hace subir los que ya están en pantalla.
2. **Dibujo** (`dibujarJuego`): borra la pantalla y dibuja la nave y los disparos activos.

### Los disparos: un *pool* de tamaño fijo

En vez de crear y destruir disparos con memoria dinámica (`malloc` / `free`), la partida tiene un **array fijo** de `MAX_DISPAROS` y cada uno lleva una marca `activo`:

- Al pulsar <kbd>Espacio</kbd> se busca el **primer disparo libre**, se activa y se coloca en el centro de la nave. Si están todos ocupados, no se dispara.
- En cada fotograma, los disparos activos suben `DISPARO_VEL` píxeles. Cuando salen por arriba se marcan como libres y quedan listos para reutilizarse.

```c
for (int i = 0; i < MAX_DISPAROS; i++)
{
    if (!p->disparos[i].activo)
    {
        p->disparos[i].activo = true;
        p->disparos[i].x = p->naveX + NAVE_ANCHO / 2;
        p->disparos[i].y = NAVE_Y;
        break;   /* solo un disparo por pulsación */
    }
}
```

Es una técnica muy habitual en videojuegos: es sencilla, rápida y no hay riesgo de olvidarse de liberar memoria.

### Parámetros ajustables

Las constantes al principio de `main.c` permiten cambiar el juego fácilmente:

| Constante | Valor | Descripción |
|-----------|:-----:|-------------|
| `ANCHO` × `ALTO` | 800 × 600 | Tamaño de la ventana |
| `NAVE_ANCHO` × `NAVE_ALTO` | 20 × 20 | Tamaño de la nave |
| `NAVE_Y` | `ALTO - 40` | Altura a la que está la nave |
| `NAVE_VEL` | 8 | Velocidad de la nave (píxeles por fotograma) |
| `MAX_DISPAROS` | 10 | Disparos que puede haber en pantalla a la vez |
| `DISPARO_VEL` | 8 | Velocidad de los disparos (píxeles por fotograma) |

---

## 🗺️ Hoja de ruta

- [x] Ventana y bucle de juego
- [x] Nave con movimiento y límites
- [x] Disparos de la nave
- [ ] Formación de enemigos que se mueve de lado a lado y va bajando
- [ ] Destruir enemigos al alcanzarlos con un disparo
- [ ] Disparos de los enemigos
- [ ] Puntuación y vidas
- [ ] Pantallas de victoria y *game over*
- [ ] Volver a jugar sin cerrar el juego (con <kbd>Enter</kbd>)
- [ ] Sonidos y varios niveles
- [ ] Capturas para este README

---

## 📜 Licencia

Distribuido bajo la licencia **GNU GPL v3**. Consulta el archivo [LICENSE](LICENSE) para más detalles.

<div align="center">

Hecho con ❤️ y C por **[ivanperezlopez1977](https://github.com/ivanperezlopez1977)**

</div>
