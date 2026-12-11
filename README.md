<div align="center">

# 🎛️ Macro Pad 12 teclas + control de volumen

**Un teclado de atajos hecho con una Raspberry Pi Pico, pensado para controlar OBS (y lo que quieras) con un solo toque.**

![Raspberry Pi Pico](https://img.shields.io/badge/Raspberry%20Pi-Pico-C51A4A?style=for-the-badge&logo=raspberrypi&logoColor=white)
![Arduino](https://img.shields.io/badge/Arduino-IDE-00979D?style=for-the-badge&logo=arduino&logoColor=white)
![OBS Studio](https://img.shields.io/badge/OBS-Studio-302E31?style=for-the-badge&logo=obsstudio&logoColor=white)
![Impreso en 3D](https://img.shields.io/badge/Impreso%20en-3D-F28C28?style=for-the-badge)
![Linux](https://img.shields.io/badge/Linux-listo-FCC624?style=for-the-badge&logo=linux&logoColor=black)

</div>

---

## ✨ ¿Qué hace?

Es un mini teclado con **12 teclas** y una **perilla** que se conecta por USB-C y funciona sin instalar nada:

- 🔘 **12 teclas** que ejecutan atajos que vos configurás (cambiar de escena, grabar, silenciar el micro, etc.).
- 🔊 **Perilla giratoria** para subir y bajar el volumen.
- 🔇 **Apretar la perilla** silencia o activa el sonido (mute).
- 🔌 Se detecta solo como un teclado USB, no necesita drivers.

---

## ⌨️ Atajos de las teclas

Todas las teclas envían la combinación **`Ctrl + Alt + Shift`** + una letra de la **A a la L**. Es una combinación muy rara de usar a mano, así que casi nunca choca con otros programas.

| | Columna 1 | Columna 2 | Columna 3 | Columna 4 |
|:---:|:---:|:---:|:---:|:---:|
| **Fila 1** | Tecla 1 → `A` | Tecla 2 → `B` | Tecla 3 → `C` | Tecla 4 → `D` |
| **Fila 2** | Tecla 5 → `E` | Tecla 6 → `F` | Tecla 7 → `G` | Tecla 8 → `H` |
| **Fila 3** | Tecla 9 → `I` | Tecla 10 → `J` | Tecla 11 → `K` | Tecla 12 → `L` |

> 💡 Ejemplo: la tecla 1 manda **Ctrl + Alt + Shift + A**. Después, en OBS, le asignás la acción que quieras.

---

## 🧰 Materiales

| Cantidad | Pieza |
|:---:|---|
| 1 | Raspberry Pi Pico (con USB-C) |
| 12 | Pulsadores / switches para las teclas |
| 1 | Encoder rotativo con pulsador |
| — | Cables |
| — | Piezas impresas en 3D (ver más abajo) |

---

## 🔌 Esquema de conexión

<div align="center">
  <img src="images/esquematico.png" alt="Esquema de conexión del macro pad" width="650">
</div>

Es muy simple:

- 🔘 **Cada tecla** va entre un pin de la Pico (de **GP0 a GP11**) y **GND**. Todos los GND de las teclas se unen en una misma línea.
- 🎚️ **El encoder** se conecta así:

| Encoder | Pico |
|---|---|
| A | GP12 |
| B | GP13 |
| C (común) | GND |
| Botón (mute) | GP15 y GND |

---

## 🖨️ Impresión 3D

El macro pad tiene su propia carcasa, para imprimir en casa.

> 📂 **Los archivos para imprimir están en la carpeta [`3mf`](3mf/).** Descargalos desde ahí y abrilos directamente en tu laminador (Bambu Studio, Orca Slicer, PrusaSlicer, etc.).

<div align="center">
  <img src="images/impresion-3d-piezas.png" alt="Piezas para imprimir: caja, teclas y tapa inferior" width="750">
</div>

**Piezas a imprimir:**

- 📦 **La caja** principal con los huecos para las teclas.
- 🔩 **La tapa inferior**, que cierra todo con 4 tornillos.
- 🔲 **12 tapas de tecla**.
- 🎚️ **La perilla** del encoder.

Las tapas de las teclas llevan iconos para identificar cada función de un vistazo (grabar, escenas, micrófono, mute y más):

<div align="center">
  <img src="images/impresion-3d-teclas.png" alt="Teclas con iconos y perilla con símbolo de mute" width="750">
</div>

---

## 🚀 Cómo cargarlo en la Pico

1. Instalá el **Arduino IDE 2**.
2. Agregá el soporte para la Pico: en *Archivo → Preferencias*, pegá esta URL en "Gestor de URLs adicionales":
   `https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.json`
3. En *Gestor de tarjetas*, instalá **Raspberry Pi Pico/RP2040**.
4. En *Gestionar bibliotecas*, instalá **Adafruit TinyUSB Library**.
5. Abrí `macropad/macropad.ino` y configurá en *Herramientas*:
   - Placa: **Raspberry Pi Pico**
   - USB Stack: **Adafruit TinyUSB** ⚠️ (importante)
6. Mantené apretado el botón **BOOTSEL** de la Pico, conectala por USB y apretá **Subir**.

> ✅ Si ya tenés el archivo `.uf2`, es todavía más fácil: con la Pico en modo **BOOTSEL** aparece una unidad llamada `RPI-RP2`. Copiá el `.uf2` ahí adentro y listo.

---

## 🎥 Usarlo con OBS

1. Abrí OBS y andá a **Ajustes → Atajos**.
2. Buscá la acción que querés (por ejemplo *Iniciar grabación*).
3. Hacé clic en el campo de la derecha y **apretá la tecla del macro pad**. OBS guarda el atajo solo.
4. Repetí con cada tecla. 🎉

> 🐧 **En Linux con Wayland**, los atajos globales de OBS pueden no funcionar. Si te pasa, iniciá sesión en X11 o abrí OBS con `QT_QPA_PLATFORM=xcb obs`.

---

## 📁 Contenido del repositorio

```
📦 macro-pad
 ┣ 📂 macropad
 ┃ ┗ 📜 macropad.ino      ← el código para la Pico
 ┣ 📂 3mf                  ← archivos para imprimir en 3D
 ┣ 📂 images
 ┃ ┣ 🖼️ esquematico.png
 ┃ ┣ 🖼️ impresion-3d-piezas.png
 ┃ ┗ 🖼️ impresion-3d-teclas.png
 ┗ 📜 README.md
```

---

<div align="center">

Hecho con ❤️ y filamento 🧵

⭐ Si te sirvió, dejá una estrella en el repo.

</div>
