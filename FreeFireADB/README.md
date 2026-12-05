# FreeFireADB + OverlayDemo

Proyecto C++20 para Windows. FreeFireADB administra la detección ADB y el inicio de Free Fire. OverlayDemo es una ventana transparente independiente para probar el dibujo de líneas y cajas con entidades completamente ficticias.

## Compilar

Requisitos: CMake 3.20+, Visual Studio Build Tools (MSVC) y Ninja (si se usa el build.bat existente).

Ejecuta `build.bat`. Los ejecutables quedan en `build/`:
- `FreeFireADB.exe`: administrador ADB.
- `OverlayDemo.exe`: overlay de demostración.

## OverlayDemo

- F1: mostrar/ocultar las líneas y cajas.
- F2: mostrar/ocultar etiquetas.
- ESC: cerrar.

El overlay usa datos simulados; no lee memoria, no inspecciona procesos ni obtiene posiciones de jugadores del juego. Para cerrarlo, enfoca la ventana del overlay si es necesario y pulsa ESC.

## ADB

La lista ADB puede mostrar más de un serial que represente el mismo emulador (por ejemplo, una conexión TCP y un alias `emulator-*`). El administrador actual todavía muestra los seriales devueltos por ADB; selecciona el que esté en estado `device`.
