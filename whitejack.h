#pragma once
#include <iostream>
#include <thread>
#include <chrono>
#include <fstream>
#include <string>
#include <sstream>
#include <limits>
#include <algorithm>
#include <random>

struct carta
{
	int pos = 0;
	int valor = 0;
	std::string nom = "";
};

struct jugador
{
	int vidas = 3;
	std::string nom;
	int ganadas = 0;
	int cantcartas = 0;
	int id = 0;
	int total = 0;
	int ases = 0;
	bool termino = false;
};

void mezclarmazo(carta mazo[]);
int ases(jugador& p, int suma);
int calcularpuntaje(jugador& p, carta manos[][2]);
void nombrarCartas(int calculo, carta& c);
void armarmazo(carta mazo[]);