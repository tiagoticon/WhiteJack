#pragma once

#include "whitejack.h"

void merge(std::vector<jugador>& arreglo, int izquierda, int medio, int derecha);

void mergeSort(std::vector<jugador>& arr, int izquierda, int derecha);

int busquedaBinaria(std::vector<jugador> tops,int numero, int inicio, int fin);

//busqueda binaria y ordenamientos