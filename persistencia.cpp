#include <fstream>
#include <string>
#include <vector>
#include <cstdio>

#include "whitejack.h"
#include "persistencia.h"
#include "gestion.h"

void cargarranking(std::vector<jugador>& tops){
    // Crear exactamente 100 posiciones vacías.
    tops.resize(100);

    std::ifstream archivo("ranking.dat", std::ios::binary);

    if (!archivo)
        return;

    int i = 0;
    while (i < tops.size()) // empieza a leer las 100 posiciones y va comprabando si ya termino el archivo
    {
        size_t longitud = 0;

        if (!archivo.read(reinterpret_cast<char*>(&longitud),sizeof(longitud)))  // si ya leyo todos los bytes sale
            break;

        if (longitud == 0 || longitud > 1024) // si es vacio o se esta mezclando con otro sale
            break;

        std::string nombre(longitud, '\0');

        if (!archivo.read(&nombre[0],static_cast<std::streamsize>(longitud))) // si el archivo se corto a mitad de un nombre sale
            break;

        int ganadas = 0;

        if (!archivo.read(reinterpret_cast<char*>(&ganadas),sizeof(ganadas))) // si el archivo no tiene la cantidad de victorias sale
            break;

        if (ganadas < 0) // si las victorias son negativas sale
            break;

        tops[i].nom = nombre;
        tops[i].ganadas = ganadas;
        i++;
    }

    archivo.close();

    mergeSort(tops, 0, tops.size()-1);
}
void crearranking(std::string nombreganador,std::vector<jugador>& tops){
    if (nombreganador.empty()) //si esta vacio
        return;

    cargarranking(tops);

    bool encontrado = false;

    for (size_t i = 0; i < tops.size(); i++) //busca al ganador en el arreglo y le suma la victoria
    {
        if (tops[i].nom == nombreganador)
        {
            tops[i].ganadas++;
            encontrado = true;
            break;
        }
    }

    if (!encontrado) // si no existia antes lo agrega al arreglo
    {
        jugador nuevo{};
        nuevo.nom = nombreganador;
        nuevo.ganadas = 1;
        tops.push_back(nuevo);
    }

    mergeSort(tops, 0, static_cast<int>(tops.size()) - 1); // ordena el arreglo

    if (tops.size() > 100) //si tiene mas de 100 lo limita a 100
        tops.resize(100);

    std::ofstream archivo("ranking.dat",std::ios::binary | std::ios::trunc);

    if (!archivo) //si no existe el archivo
    {
        std::cout << "Error al abrir ranking.dat para guardar.\n";
        return;
    }

    for (const jugador& j : tops)
    {
        size_t longitud = j.nom.size();

        archivo.write(reinterpret_cast<const char*>(&longitud),sizeof(longitud)); //escribe el tamaño del nombre del jugador

        archivo.write(j.nom.data(),static_cast<std::streamsize>(longitud)); //escribe las letras del nombre

        archivo.write(reinterpret_cast<const char*>(&j.ganadas),sizeof(j.ganadas)); //escribe la cantidad de victorias

        if (!archivo) //si no existe el archivo
        {
            std::cout << "Error al escribir el ranking.\n";
            return;
        }
    }

    archivo.close();

    if (!archivo)
        std::cout << "Error al cerrar el archivo del ranking.\n";
    else
        std::cout << "Ganador guardado: " << nombreganador << '\n';
}
void guardarranking(const std::vector<jugador>& rankingfusionado){
    std::ofstream archivo("ranking.dat",std::ios::out | std::ios::binary | std::ios::trunc); //abre y vacia el archivo para escribir de cero
    if (!archivo) //si no existe
        return;

    for (size_t m = 0; m < rankingfusionado.size() && m < 100; m++){ // recorre la lsta de los 100 jugadores
        if (rankingfusionado[m].nom.empty()) //si esta vacio lo saltea
            continue;

        size_t longitud = rankingfusionado[m].nom.size();

        archivo.write(reinterpret_cast<const char*>(&longitud),sizeof(longitud)); //escribe el tamaño del nombre del jugador

        archivo.write(rankingfusionado[m].nom.data(),static_cast<std::streamsize>(longitud)); //escribe las letras del nombre

        archivo.write(reinterpret_cast<const char*>(&rankingfusionado[m].ganadas),sizeof(rankingfusionado[m].ganadas)); //escribe la cantidad de victorias
    }
}