#include <iostream>
#include <thread>
#include <chrono>
#include <fstream>
#include <string>
#include <sstream>
#include <limits>
#include <algorithm>
#include <random>
#include "whitejack.h"


void mezclarmazo(carta mazo[])
{
	std::random_device rd;
	std::mt19937 g(rd());
	std::shuffle(mazo, mazo + 117, g); //desordena el mazo

}
int ases(jugador& p,int suma) {
	int asestemporales = p.ases;
	while (suma > 21 && asestemporales > 0)//si hay ases y se pasa de 21 se cambia de valor
	{
		suma -= 10;
		asestemporales--;
	}
	return suma;
}
int calcularpuntaje(jugador& p,carta manos[][2])
{
	int suma = 0;

	for (int i = 0; i < p.cantcartas; i++)
	{
		suma += manos[i][p.id].valor;
	}
	return suma = ases(p,suma);
}
void nombrarCartas(int calculo,carta& c) {
	switch (calculo)// segun su valor clasifica que carta es
	{
	case 1:
		c.nom = "As";
		break;
	case 2:
		c.nom = "2";
		break;
	case 3:
		c.nom = "3";
		break;
	case 4:
		c.nom = "4";
		break;
	case 5:
		c.nom = "5";
		break;
	case 6:
		c.nom = "6";
		break;
	case 7:
		c.nom = "7";
		break;
	case 8:
		c.nom = "8";
		break;
	case 9:
		c.nom = "9";
		break;
	case 10:
		c.nom = "10";
		break;
	case 11:
		c.nom = "J";
		break;
	case 12:
		c.nom = "Q";
		break;
	case 13:
		c.nom = "K";
		break;
	}
}
void armarmazo(carta mazo[]) // armar mazo y asignar nombre
{
	for (int i = 0; i < 117; i++)
	{
		mazo[i].pos = i; //asigna la posicion a cada carta
		int calculo = (i / 9) + 1; //asigna el valor a cada carta

		if (calculo > 10) //establece el valor a 10 a J,Q y K
		{
			mazo[i].valor = 10;
		}
		else
		{
			mazo[i].valor = calculo;
		}
		if (mazo[i].valor == 1) //asigna por defecto al As a su valor mas alto
		{
			mazo[i].valor = 11;
		}
		nombrarCartas(calculo, mazo[i]);
	}

	mezclarmazo(mazo);
}