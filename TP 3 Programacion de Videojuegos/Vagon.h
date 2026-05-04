#ifndef VAGON_H
#define VAGON_H

#include "raylib.h"
#include <list>

// Estructura que define cada parte del tren
struct Vagon {
    int numero;        // Cambiado 'valor' por 'numero' para ser consistente con el main
    bool esLocomotora;
};

// Declaraciones de funciones para la gestión del tren
void AgregarVagonOrdenado(std::list<Vagon>& tren, int nuevoValor);

// Elimina el último vagon si hay un error
void DestruirVagon(std::list<Vagon>& tren);

// Versión antigua (por si la sigues usando para debug)
void DibujarTren(const std::list<Vagon>& tren, Vector2 posCabeza);

// NUEVA FUNCIÓN: Soporta texturas (.png) y dibujo avanzado
// Es fundamental que esta declaración coincida con el main.cpp
void DibujarTrenPro(std::list<Vagon>& tren, Vector2 pos, Texture2D texL, Texture2D texV);

#endif