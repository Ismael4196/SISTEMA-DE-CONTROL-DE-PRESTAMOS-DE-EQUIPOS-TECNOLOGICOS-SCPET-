# SCPET - Sistema de Control de Préstamos de Equipos Tecnológicos

Aplicación de escritorio desarrollada con C++ y Qt para administrar el inventario y los préstamos de equipos tecnológicos.

## Funcionalidades

- Registro de tablets, laptops y accesorios.
- Registro de préstamos con validación de los datos del estudiante y disponibilidad.
- Registro de devoluciones en buen estado, dañadas o perdidas.
- Consulta del inventario y de los préstamos activos.
- Registro del mantenimiento de equipos dañados.
- Límite de cinco préstamos activos a la vez.

> Los datos se mantienen en memoria mientras la aplicación está abierta. Al cerrarla, el inventario y los registros vuelven a sus valores iniciales.

## Requisitos

- C++17 o superior.
- CMake 3.21 o superior.
- Qt 6.2 o superior, con el componente **Widgets**.
- Un compilador de C++ compatible con Qt y CMake.

## Compilar

Desde la carpeta del proyecto, configura y compila con CMake:

```powershell
cmake -S . -B build
cmake --build build
```

Si CMake no encuentra Qt automáticamente, indica la ruta de instalación de Qt mediante `CMAKE_PREFIX_PATH`. Por ejemplo:

```powershell
cmake -S . -B build -DCMAKE_PREFIX_PATH="C:\Qt\6.12.0\mingw_64"
cmake --build build
```

La ubicación del ejecutable depende del generador y la configuración de compilación utilizados.

## Ejecutar

Abre el ejecutable `Ejercicio1Qt` generado en la carpeta de compilación. En Windows, puede ser necesario que las bibliotecas de Qt estén disponibles en `PATH`.

## Tecnologías

- C++17
- Qt 6 Widgets
- CMake
