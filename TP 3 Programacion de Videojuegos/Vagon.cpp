#include "Vagon.h"
#include <string>

// Inserta un nuevo vagon manteniendo la lista ordenada por su valor numérico
void AgregarVagonOrdenado(std::list<Vagon>& tren, int nuevoValor) {
    Vagon nuevo = { nuevoValor, false };

    // Si solo está la locomotora o está vacío, se añade al final
    if (tren.size() <= 1) {
        tren.push_back(nuevo);
        return;
    }

    // Buscamos la posición correcta (saltando la locomotora que es el primer elemento)
    auto it = tren.begin();
    it++;

    while (it != tren.end() && it->numero < nuevoValor) {
        it++;
    }

    tren.insert(it, nuevo);
}

// Elimina el último vagon de la fila (siempre que no sea la locomotora)
void DestruirVagon(std::list<Vagon>& tren) {
    if (tren.size() > 1) {
        tren.pop_back();
    }
}

// Dibuja la formación completa del tren alineada con las vías y estaciones
void DibujarTrenPro(std::list<Vagon>& tren, Vector2 pos, Texture2D texL, Texture2D texV) {
    int i = 0;
    float escala = 0.5f;
    float anchoVagon = 65.0f; // Espaciado para evitar huecos entre texturas
    float offsetY = 105.0f;    // Alineación vertical con los rieles y vagones fijos

    for (auto it = tren.begin(); it != tren.end(); ++it) {
        // Calculamos la posición de cada pieza (la locomotora lidera, los vagones siguen atrás)
        Vector2 posActual = { pos.x - ((float)i * anchoVagon), pos.y + 105.0f };

        if (it->esLocomotora) {
            DrawTextureEx(texL, posActual, 0.0f, escala, WHITE);
        }
        else {
            DrawTextureEx(texV, posActual, 0.0f, escala, WHITE);

            // Dibujamos el valor radiactivo centrado en el vagon
            std::string numStr = std::to_string(it->numero);
            int fontSize = 35;
            int txtWidth = MeasureText(numStr.c_str(), fontSize);

            // Ajuste fino de centrado del texto
            int posX = (int)(posActual.x + (55 - (float)txtWidth / 2.0f));
            int posY = (int)posActual.y + 35;

            DrawText(numStr.c_str(), posX, posY, fontSize, RAYWHITE);
        }
        i++;
    }
}