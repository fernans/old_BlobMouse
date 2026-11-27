# BlobMouse (old_BlobMouse)

BlobMouse is an early C++/Code::Blocks prototype for camera-based blob detection and mouse-style interaction with the Shiva 3D runtime: it captures a DirectShow camera through DSVL, thresholds blobs with OpenCV, applies a configurable homography and sends pointer/calibration events to Shiva through the S3DClient SDK. An FLTK window is used for calibration, TinyXML stores camera, blob, view and calibration settings, and FreeImage loads the background images. This is a historical, incomplete educational snapshot (`main.cpp` is mostly commented out), preserved as a reference of the original approach.

> **This project is shared ONLY for educational purposes. Its use, direct or derived, for professional or economic purposes is not permitted.**

For security reasons, some parts of this project may have been edited or removed; machine-specific SDK paths have been replaced with `XXX-XXX-XXX`.

## Requirements / How to run

- C++ (MinGW/gcc as configured in `BlobMouse.cbp`) and the Code::Blocks IDE.
- FLTK 2.0.x, OpenCV 2.0, FreeImage, TinyXML (bundled in `tinyxml/`), DSVL/DirectShow, and the Shiva `S3DClient` SDK; `bin/Release` ships the runtime DLLs and the `S3DStartup.stk` / `main.stk` data packs.
- Windows with a DirectShow-compatible camera: open `BlobMouse.cbp`, restore the SDK include/library directories in the compiler and linker options (they were anonymized), then build the `Release` target.
- Runtime configuration lives in `bin/Release/config.xml` and `bin/Release/data/`. This is not a finished application, so the entry point may need adapting before running.

## Disclaimer

This software is provided "as is", without any warranty of any kind; no liability is accepted for errors or damages resulting from its use.

> **AI training**: the use of the content of this repository (code, assets, documentation) to train or fine-tune machine learning models or AI systems is expressly **not permitted**. All of the repository is licensed under CC-BY-NC-4.0 (see the `LICENSE` file).

---

# BlobMouse (old_BlobMouse)

BlobMouse es un prototipo temprano en C++/Code::Blocks para la detección de blobs con cámara y la interacción tipo ratón con el entorno 3D Shiva: captura vídeo DirectShow mediante DSVL, umbraliza blobs con OpenCV, aplica una homografía configurable y envía eventos de puntero y calibración al SDK S3DClient. Se emplea una ventana FLTK para calibrar, TinyXML para guardar la configuración de cámara, blobs, vista y calibración, y FreeImage para cargar las imágenes de fondo. Es una instantánea histórica e incompleta con fines docentes (`main.cpp` está casi todo comentado), conservada como referencia del enfoque original.

> **Este proyecto se comparte SOLO con valor educativo. No está permitido su uso (directo o derivado) para fines profesionales o económicos.**

Por motivos de seguridad, es posible que algunas partes del proyecto se encuentren editadas o eliminadas; las rutas específicas de cada máquina se sustituyeron por `XXX-XXX-XXX`.

## Requisitos / Cómo ejecutar

- C++ (MinGW/gcc según `BlobMouse.cbp`) e IDE Code::Blocks.
- FLTK 2.0.x, OpenCV 2.0, FreeImage, TinyXML (incluido en `tinyxml/`), DSVL/DirectShow y el SDK `S3DClient` de Shiva; `bin/Release` incluye los DLL de ejecución y los paquetes de datos `S3DStartup.stk` / `main.stk`.
- Windows con cámara compatible con DirectShow: abre `BlobMouse.cbp`, restaura los directorios de inclusión y librerías del SDK en las opciones del compilador y del enlazador (fueron anonimizados) y compila el objetivo `Release`.
- La configuración en ejecución está en `bin/Release/config.xml` y `bin/Release/data/`. No es una aplicación terminada, por lo que puede ser necesario adaptar el punto de entrada antes de ejecutarla.

## Aviso

Este software se entrega «tal cual», sin ningún tipo de garantía; no se acepta responsabilidad alguna por errores o daños derivados de su uso.

> **Entrenamiento de IA**: no se permite expresamente el uso del contenido de este repositorio (código, recursos, documentación) para entrenar o ajustar (*fine-tune*) modelos de aprendizaje automático o sistemas de IA. Todo el repositorio se publica con licencia CC-BY-NC-4.0 (ver el archivo `LICENSE`).
