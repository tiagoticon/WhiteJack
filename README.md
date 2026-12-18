# Whitejack

Juego de Blackjack en consola para dos jugadores en C++, con sistema de vidas, ranking persistente en archivo binario, ordenamiento por *Merge sort*, *apareo* y búsqueda binaria.

## Sobre el proyecto
Desarrollado como práctica y actividad de modularización en C++ (primer año de Ingeniería Informática). El objetivo fue separar responsabilidades en módulos/archivos en vez de dejar toda la lógica en un solo `.cpp`, y practicar manejo de archivos binarios y algoritmos clásicos.

## Características
- **Modo de juego:** Partidas de a 2 jugadores con 3 vidas cada uno; quedarse sin vidas define al ganador.
- **Turnos y reglas básicas:** Pedir carta (*Hit*) o plantarse (*Stand*), cálculo de puntaje y resolución de rondas.
- **Ranking persistente:** Lectura y escritura binaria (`ranking.dat`) con longitud explícita para nombres y validación básica de lectura.
- **Algoritmos y gestión:** Ordenamiento con *Merge sort*, fusión/actualización mediante *apareo* y búsqueda por victorias con búsqueda binaria.

## Estructura del proyecto
- `whitejack.cpp` / `whitejack.h`: Bucle principal, turnos, reglas de ronda y menú.
- `persistencia.cpp` / `persistencia.h`: Carga y guardado binario del ranking.
- `gestion.cpp` / `gestion.h`: Carga de nuevos tops, *apareo*, ordenamiento y búsquedas.
- `erroresMios.h`: Validaciones/manejo de entradas.

## Cómo compilar y ejecutar
1. Abrí la solución/proyecto en **Visual Studio** (Windows) o compilá los `.cpp` correspondientes con tu compilador de C++.
2. Ejecutá el programa desde la consola.

## Posibles mejoras a futuro
- Cargar/asegurar que el ranking esté actualizado antes de buscar y validar mejor las entradas numéricas en todos los menús.
- Evitar duplicar código de escritura binaria y limpiar elementos vacíos antes de ordenar/buscar.
- Expandir el ranking con más métricas o un score compuesto.
- Modularizar completamente todas las funciones.
