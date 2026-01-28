#include <iostream>
#include "filtro_suavidad.h"
#include <cstring>

void aplicar_filtro_suavidad(unsigned char* imagen, int ancho, int alto, int canales) {
    unsigned char* copia_imagen = new unsigned char[ancho * alto * canales];
    std::memcpy(copia_imagen, imagen, ancho * alto * canales);

    // Aplicar un filtro de suavidad simple (promedio de vecinos)
    for (int y = 1; y < alto - 1; ++y)
    {
        for (int x = 1; x < ancho - 1; ++x)
        {
            for (int c = 0; c < canales; ++c)
            {
                int suma = 0;
                // Sumar los valores de los píxeles vecinos
                for (int dy = -1; dy <= 1; ++dy)
                {
                    for (int dx = -1; dx <= 1; ++dx)
                    {
                        int indice = ((y + dy) * ancho + (x + dx)) * canales + c;
                        suma += copia_imagen[indice];
                    }
                }
                // Calcular el promedio y asignarlo al píxel actual
                int indice_actual = (y * ancho + x) * canales + c;
                imagen[indice_actual] = static_cast<unsigned char>(suma / 9);
            }
        }
    }
    delete[] copia_imagen;
}