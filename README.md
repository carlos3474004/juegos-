# Estrella del Abecedario: Aventura Musical

Proyecto educativo y musical en C++ para niñas de 5 a 10 años, inspirado en el concepto de un juego 2D con letras, baile, canto y viajes.

## Descripción

Este prototipo utiliza Raylib para crear una experiencia colorida, accesible y dinámica con:

- Módulo educativo del abecedario
- Minijuegos de baile y canto
- Exploración por ciudades y escenarios
- Sistema de puntuación, avatares y desbloqueo de canciones
- Audio generado en tiempo real para reforzar la respuesta visual y sonora

## Tecnología

- Lenguaje: C++17
- Librería gráfica y de audio: Raylib
- Compilación: CMake

## Estructura del proyecto

```text
.
├── CMakeLists.txt
├── README.md
├── .gitignore
├── src/
│   ├── main.cpp
│   ├── Game.h
│   └── Game.cpp
└── assets/   (opcional para sonidos o imágenes futuras)
```

## Requisitos

- CMake >= 3.16
- Un compilador C++ moderno (GCC, Clang o MSVC)
- Conexión a Internet para descargar Raylib automáticamente con FetchContent

## Compilación

```bash
cmake -S . -B build
cmake --build build
```

Ejecuta el juego:

```bash
./build/estrella_abecedario
```

En Windows podrías usar el ejecutable generado en `build/Debug/estrella_abecedario.exe` o equivalente.

## Controles

- 1 a 6: cambiar de escena
- Teclado: entrada de letras para el módulo del abecedario
- Flechas: ritmo del minijuego de baile
- Espacio: cantar o activar la pista en el modo canto
- Enter: seleccionar destino o confirmar acciones

## Módulos incluidos

- Menú principal
- Colegio: letras
- Competencia de baile
- Competencia de canto
- Mapa de viajes
- Gran concierto final

## Nota

Este es un prototipo jugable con enfoque educativo y artístico. El proyecto está preparado para ampliarse con art assets, canciones reales, efectos de sonido y captura de micrófono.
