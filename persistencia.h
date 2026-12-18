#pragma once
#include <fstream>
#include <string>
#include <sstream>
#include "whitejack.h"

void cargarranking(std::vector<jugador>& tops);

void crearranking(std::string nombreganador, std::vector<jugador>& tops);

void guardarranking(const std::vector<jugador>& rankingfusionado);