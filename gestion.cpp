#include "gestion.h"
#include <vector>

bool estavacio(std::vector<jugador>& arreglo) { //conpruba si el arreglo esta vacio
    if (arreglo.empty()) {
        return true;
    }
    return false;

}
void merge(std::vector<jugador>& arreglo, int izquierda, int medio, int derecha) {
    //tamaño de los subarreglos temporales
    int n1 = medio - izquierda + 1;
    int n2 = derecha - medio;
    //vectores temporales
    std::vector<jugador> izq(n1), der(n2);

    //copiamos el lado izquierdo en izq
    for (int i = 0; i < n1; i++)
        izq[i] = arreglo[izquierda + i];
    //copiamos el lado derecho en der
    for (int j = 0; j < n2; j++)
        der[j] = arreglo[medio + 1 + j];

    //i  recorre el vector izq
    //j recorre el vector der
    int i = 0, j = 0;
    int k = izquierda; //donde empezaremos a fusionar


    while (i < n1 && j < n2) { // Compara las dos mitades y las ordena de mayor a menor
        if (izq[i].ganadas >= der[j].ganadas) {
            arreglo[k] = izq[i];
            i++;
        }
        else {
            arreglo[k] = der[j];
            j++;
        }
        k++;
    }

   
    while (i < n1) { // Si sobraron elementos en la izquierda, se agregan al arreglo
        arreglo[k] = izq[i];
        i++;
        k++;
    }

    while (j < n2) { // Si sobraron elementos en la derecha, se agregan al arreglo
        arreglo[k] = der[j];
        j++;
        k++;
    }
}

void mergeSort(std::vector<jugador>& arreglo, int izquierda, int derecha) {// calcula el medio y corta
    if (estavacio(arreglo)) {
        return;
    }
    if (izquierda >= derecha) {//si el subarreglo tiene 1 o 0 elementos ya termino
        return;
    }

    int medio = izquierda + (derecha - izquierda) / 2;
    mergeSort(arreglo, izquierda, medio); //se llama a asi misma para la mitad izq
    mergeSort(arreglo, medio + 1, derecha); //se llama a asi misma para la mitad der
    merge(arreglo, izquierda, medio, derecha); //junta las mitades
}

int busquedaBinaria(std::vector<jugador> tops,int numero,int inicio,int fin) {
    while (inicio <= fin) {
        int medio = inicio + (fin - inicio) / 2;

        if (tops[medio].ganadas == numero) //se fija si el medio es el numero que busca
            return medio;

        if (tops[medio].ganadas > numero) //si el numero es mas grande se mueve a la derecha
            inicio = medio + 1;
        else
            fin = medio - 1; //si es mas chico se mueve a la izquierda
    }
    return -1; // si no lo encontro
}
