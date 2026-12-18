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
#include "persistencia.h"
#include "gestion.h"
#include "erroresMios.h"
#include <vector>

using namespace std;

jugador jug1, jug2;
vector<jugador> tops(100);
carta mazo[117];
carta manos[20][2];
int topemazo = 116;
bool finjuego = false;

int establecervidas()
{
	return 3;
}

void mostrarmano(jugador& p, carta manos[20][2])
{
	p.total = calcularpuntaje(p,manos);

	cout << "--- Mano de " << p.nom << " ---" << endl << endl;

	for (int i = 0; i < p.cantcartas; i++) //recorre las cartas del jugador y escribe una por una
	{
		this_thread::sleep_for(chrono::milliseconds(200));

		carta c = manos[i][p.id];
		cout << "Carta " << (i + 1) << ": " << manos[i][p.id].nom << " (" << manos[i][p.id].valor << ")" << endl;

	}
	this_thread::sleep_for(chrono::milliseconds(200));
	cout << endl << "--- Total actual: " << p.total << " ---" << endl;
	cout << "-----------------------" << endl;

}

void enter()
{
	cout <<endl<< "Presiona";
	this_thread::sleep_for(chrono::milliseconds(200));
	cout << " E";
	this_thread::sleep_for(chrono::milliseconds(200));
	cout << "N";
	this_thread::sleep_for(chrono::milliseconds(200));
	cout << "T";
	this_thread::sleep_for(chrono::milliseconds(200));
	cout << "E";
	this_thread::sleep_for(chrono::milliseconds(200));
	cout << "R ";
	this_thread::sleep_for(chrono::milliseconds(200));
	cout<<"para volver al menu" << endl;

	cin.ignore(numeric_limits<streamsize>::max(), '\n');//limpio buffer
	cin.get(); //pido enter
}

void repartir(jugador &p)
{
	manos[p.cantcartas][p.id] = mazo[topemazo];//se suma la carta

	if (mazo[topemazo].nom == "As") //si hay un As lo cuento
	{
		p.ases++;
	}

	p.cantcartas++;
	topemazo--;
}

void hit(jugador &p)
{
	repartir(p);

	cout << endl << endl << endl;

	p.total = calcularpuntaje(p,manos);

	mostrarmano(p, manos);

	cout << endl;
	this_thread::sleep_for(chrono::seconds(2));
}

void turno(jugador &p)
{
	int accion;

	do
	{
	
		cout << endl;
		cout << "=========================" << endl;
		this_thread::sleep_for(chrono::milliseconds(100));
		cout << "Turno de " << p.nom << endl;
		this_thread::sleep_for(chrono::milliseconds(500));

		mostrarmano(p, manos);
		p.total = calcularpuntaje(p,manos);

		this_thread::sleep_for(chrono::milliseconds(500));
		cout << "1 - ";
		this_thread::sleep_for(chrono::milliseconds(200));
		cout << "H";
		this_thread::sleep_for(chrono::milliseconds(200));
		cout << "I";
		this_thread::sleep_for(chrono::milliseconds(200));
		cout << "T"<< endl;
		this_thread::sleep_for(chrono::milliseconds(200));
	
		cout << "2 - ";
		this_thread::sleep_for(chrono::milliseconds(200));
		cout << "S";
		this_thread::sleep_for(chrono::milliseconds(200));
		cout << "T";
		this_thread::sleep_for(chrono::milliseconds(200));
		cout << "A";
		this_thread::sleep_for(chrono::milliseconds(200));
		cout << "N";
		this_thread::sleep_for(chrono::milliseconds(200));
		cout << "D"<<endl;
		cout << "=========================" << endl;

		cin >> accion;

		if (cin.fail())
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			accion = -1;
		}

	} while (accion !=1 && accion != 2); //se repite hasta que se elija

	if (accion == 1) //HIT
	{
		hit(p);
		
		if (p.total == 21)
		{
			p.termino = true;
		}
		this_thread::sleep_for(chrono::seconds(1));

	}
	else //STAND
	{
		p.termino = true;
	}
}

void resultado()
{
	cout << endl;
	cout << "===== FIN DE LA RONDA =====" << endl<<endl;
	this_thread::sleep_for(chrono::milliseconds(200));
	cout << jug1.nom << " : " << jug1.total;
	this_thread::sleep_for(chrono::milliseconds(200));
	cout << " V";
	this_thread::sleep_for(chrono::milliseconds(200));
	cout << "S ";
	this_thread::sleep_for(chrono::milliseconds(200));
	cout << jug2.nom << " : " << jug2.total << endl;
	this_thread::sleep_for(chrono::milliseconds(200));

	if (jug1.total > 21 && jug2.total > 21)
	{
		//los dos mayores
		jug1.vidas--;
		jug2.vidas--;
		cout << jug1.nom<<" y "<<jug2.nom<<" Se pasaron de 21, ambos pierden vidas" << endl;	
	}
	else if (jug1.total > 21 && jug2.total < 22)
	{
		//j1 mayor
		jug1.vidas--;
		cout << jug1.nom<<" Se paso de 21. El ganador es "<<jug2.nom << endl;
	}
	else if (jug1.total < 22 && jug2.total > 21)
	{
		//j2 mayor
		jug2.vidas--;
		cout << jug2.nom << " Se paso de 21. El ganador es " << jug1.nom << endl;
	}
	else
	{
		//los dos menores
		if (jug1.total > jug2.total)
		{
			//j1 mayor que j2
			jug2.vidas--;
			cout << jug1.nom<<" Fue el numero mas cercano a 21" << endl;
		}
		else if (jug1.total == jug2.total)
		{
			//empate
			cout << jug1.nom << " y " << jug2.nom << " empataron" << endl;
		}
		else 
		{
			//j1  menor que j2
			jug1.vidas--;
			cout << jug2.nom << " Fue el numero mas cercano a 21" << endl;
		}
	}
	cout <<endl<< "Vidas de " << jug1.nom << " : " << jug1.vidas << endl << "Vidas de " << jug2.nom << " : " << jug2.vidas << endl;
	
	if (jug1.vidas ==0)
	{
		finjuego = true;
		jug2.ganadas++;
		crearranking(jug2.nom, tops);
	}
	else if (jug2.vidas == 0)
	{
		finjuego = true;
		jug1.ganadas++;
		crearranking(jug1.nom, tops);
	}

	
}

void mostrarrankings()
{
	cargarranking(tops);

	bool hayDatos = false;

	for (int i = 0; i < 100; i++)// se recorre la matriz para determinar si no esta vacia
	{
		if (tops[i].nom != "")
		{
			hayDatos = true;
		}
	}

	if (hayDatos) //si no lo esta se ordena
	{
		mergeSort(tops,0, 99);
	}
	else
	{
		cout <<endl<< "No hay ningun ranking" << endl;
	}

	cout <<endl<< "=== TOP 5 RANKING ===" << endl;
	this_thread::sleep_for(chrono::milliseconds(200));

	for (int i = 0; i < 5; i++) //mostrar los tops 5
	{
		if (tops[i].nom != "")
		{
			cout << i + 1 << ". " << tops[i].nom<< " - " << tops[i].ganadas << endl;
			this_thread::sleep_for(chrono::milliseconds(200));
		}
	}

	enter();
}

void jugar()
{
	//nuevo juego
	jug1.vidas = establecervidas();
	jug2.vidas = establecervidas();
	finjuego = false;

	for (int i = 0; i < 3; i++)
	{
		cout << "Comenzando juego en " << i + 1 << endl;
		this_thread::sleep_for(chrono::seconds(1));
	}
	for (int i = 0; i < 30; i++)
	{
		cout << endl;
	}

	while (finjuego == false)
	{
		//nueva ronda
		mezclarmazo(mazo);
		bool avisostand1 = false;
		bool avisostand2 = false;
		bool finronda = false;
		jug1.cantcartas = 0;
		jug2.cantcartas = 0;
		jug1.ases = 0;
		jug2.ases = 0;
		jug1.termino = false;
		jug2.termino = false;
		repartir(jug1);
		repartir(jug2);

		while (finronda == false)
		{
			// turnos
			this_thread::sleep_for(chrono::seconds(1));
			if (jug1.termino == false)
			{
				turno(jug1);
				if (jug1.total > 21)

				{
					jug1.termino = true;

				}
				for (int i = 0; i < 3; i++)
				{
					cout << "Cargando turno de " << jug2.nom << ", en " << i + 1 << endl;
					this_thread::sleep_for(chrono::seconds(1));
				}

				for (int i = 0; i < 30; i++)
				{
					cout << endl;
				}
			}
			if (jug2.termino == false)
			{
				turno(jug2);
				if (jug2.total > 21)

				{
					jug2.termino = true;

				}

				for (int i = 0; i < 3; i++)
				{
					cout << "Cargando turno de " << jug1.nom << ", en " << i + 1 << endl;
					this_thread::sleep_for(chrono::seconds(1));
				}

				for (int i = 0; i < 30; i++)
				{
					cout << endl;
				}
			}
			//STANDS
			if (jug1.termino == true && avisostand1 == false)
			{
				cout << jug1.nom << " Esta en STAND" << endl;
				avisostand1 = true;
			}
			if (jug2.termino == true && avisostand2 == false)
			{
				cout << jug2.nom << " Esta en STAND" << endl;
				avisostand2 = true;
			}
			//terminar ronda
			if (jug1.termino == true && jug2.termino == true)
			{
				finronda = true;
				resultado();
				this_thread::sleep_for(chrono::seconds(3));
				cout << endl;
				for (int i = 0; i < 3; i++)
				{
					cout << "Cargando nueva ronda de " << jug1.nom << ", en " << i + 1 << endl;
					this_thread::sleep_for(chrono::seconds(1));
				}
				for (int i = 0; i < 30; i++)
				{
					cout << endl;
				}
			}
		}


	}
	mostrarrankings();
}

void ayuda()
{
	cout << endl << " ========================= " << endl;
	this_thread::sleep_for(chrono::milliseconds(100));
	cout << " ========= AYUDA ========= " << endl;
	this_thread::sleep_for(chrono::milliseconds(100));
	cout << " ========================= " << endl;
	this_thread::sleep_for(chrono::milliseconds(100));
	cout << "El objetivo del juego es" << endl;
	cout << "llegar lo mas cerca posible de 21 sin pasarse." << endl << endl;

	this_thread::sleep_for(chrono::seconds(3));

	cout << "Cada jugador comienza con una carta aleatoria." << endl << endl;

	this_thread::sleep_for(chrono::seconds(2));

	cout << "En tu turno podes:" << endl;
	cout << "1 = HIT  -> pedir otra carta" << endl;
	cout << "2 = STAND -> terminar turno" << endl << endl;

	this_thread::sleep_for(chrono::seconds(4));

	cout << "Si tu total supera 21, pierdes una vida." << endl << endl;

	this_thread::sleep_for(chrono::seconds(3));

	cout << "Cada jugador tiene 3 vidas." << endl;
	cout << "Gana el ultimo jugador que conserve vidas." << endl << endl;

	cout << " ========================= " << endl << endl;

	enter();
}

int pedirnuevos(vector<jugador>& nuevostops)
{
	int cantnuevos;
	cout << endl << "=== Cargar nuevos tops ===" << endl;
	cout << "Cuantos jugadores desea ingresar? "<<endl;
	cin >> cantnuevos;

	if (cin.fail() || cantnuevos <= 0 || cantnuevos >100) //si se ingresa un valor no permitido devolvermos al menu
	{
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "Cantidad invalida." << endl;
		return 0;
	}

	for (int i = 0; i < cantnuevos; i++) //bucle de agregar
	{
		cout << endl << "Jugador #" << i + 1 << endl;
		cout << "Nombre: ";
		cin >> nuevostops[i].nom;
		errorPedirVictorias(nuevostops[i].ganadas);
	}

	return cantnuevos;
}

void apareo(vector<jugador> nuevostops, int cantnuevos, int canthistoricos)
{
	vector<jugador> rankingfusionado(100);

	int i = 0; // indice para el ranking historico
	int j = 0; // indice para los nuevos jugadores
	int k = 0; // posicion en el nuevo vector

	//si son el mismo los fusiona
	while (i < canthistoricos && j < cantnuevos && k < 100)
	{
		if (tops[i].nom == nuevostops[j].nom)
		{
			rankingfusionado[k] = tops[i];
			i++;
			j++;
		}

		//si el antiguo tiene mas victorias o igual que el nuevo guarda el viejo primero
		else if (tops[i].ganadas >= nuevostops[j].ganadas)
		{
			rankingfusionado[k] = tops[i];
			i++;
		}

		//si el nuevo tiene mas victorias o igual lo guarda primero
		else
		{
			rankingfusionado[k] = nuevostops[j];
			j++;
		}
		k++;
	}

	//busca si sobro algun jugador en la lista de historicos
	while (i < canthistoricos && k < 100)
	{
		rankingfusionado[k] = tops[i];
		i++;
		k++;
	}

	//busca si sobro algun jugador en la lista de los nuevos
	while (j < cantnuevos && k < 100)
	{
		rankingfusionado[k] = nuevostops[j];
		j++;
		k++;
	}

	int totalelementos = k;
	//empieza desde la ultima posicion de donde se guardo a un jugador y limpia hasta el final
	for (int m = totalelementos; m < 100; m++)
	{
		rankingfusionado[m].nom = "";
		rankingfusionado[m].ganadas = 0;
	}

	// borra la copia
	for (int x = 0; x < 100; x++)
	{
		if (rankingfusionado[x].nom == "") continue;

		for (int y = x + 1; y < 100; y++)
		{
			if (rankingfusionado[x].nom == rankingfusionado[y].nom)
			{
				rankingfusionado[x].ganadas = rankingfusionado[y].ganadas;
				rankingfusionado[y].nom = "";
				rankingfusionado[y].ganadas = 0;
			}
		}
	}

	mergeSort(rankingfusionado, 0, 99);

	// guardado
	guardarranking(rankingfusionado);
	
}

void unirtops()
{
	cargarranking(tops);

	//calcula los historicos
	int canthistoricos = 0;
	while (canthistoricos < 100 && tops[canthistoricos].nom != "")
	{
		canthistoricos++;
	}


	vector<jugador> nuevostops(100);
	int cantnuevos = pedirnuevos(nuevostops);

	if (cantnuevos == 0) // Si se ingreso un valor incorrecto volvemos al menu
	{
		return;
	}
		

	bool historialmodificado = false;
	//limpiamos la antigua lista
	for (int i = 0; i < cantnuevos; i++)
	{
		for (int j = 0; j < canthistoricos; j++)
		{
			if (tops[j].nom == nuevostops[i].nom)
			{
				tops[j].nom = "";
				tops[j].ganadas = 0;
				historialmodificado = true;
			}
		}
	}


	if (historialmodificado)// si hubo cambios, reordena el ranking y actualiza el contador de jugadores
	{
		mergeSort(tops,0, 99);
		canthistoricos = 0;
		while (canthistoricos < 100 && tops[canthistoricos].nom != "")
		{
			canthistoricos++;
		}
	}

	// prepara los datos finales para la fusión
	mergeSort(nuevostops,0, cantnuevos);
	apareo(nuevostops, cantnuevos, canthistoricos);

	enter();
}

void mostrarmenu()
{
	int opmenu = -1;
	while (opmenu != 0)
	{
		do
		{
			cout << endl;
			
			cout << "MENU" <<endl;
			this_thread::sleep_for(chrono::milliseconds(100));
			cout << "=========================" << endl;
			this_thread::sleep_for(chrono::milliseconds(100));
			cout << "Ingrese 1 para jugar" << endl;
			this_thread::sleep_for(chrono::milliseconds(100));
			cout << "Ingrese 2 para ver los rankings" << endl;
			this_thread::sleep_for(chrono::milliseconds(100));
			cout << "Ingrese 3 para ayuda" << endl;
			this_thread::sleep_for(chrono::milliseconds(100));
			cout << "Ingrese 4 para cargar tops" << endl;
			this_thread::sleep_for(chrono::milliseconds(100));
			cout << "Ingrese 5 para buscar un jugador con una determinada cantidad de victorias" << endl;
			this_thread::sleep_for(chrono::milliseconds(100));
			cout << "Ingrese 0 para salir" << endl;
			cout << "=========================" << endl;

			cin >> opmenu;

			if (cin.fail())
			{
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				opmenu = -1;
			}

		} while (opmenu < 0 || opmenu > 5); //pedir hasta que se ingrese un valor permitido

		switch (opmenu)
		{
		case 1:
		{
			do
			{
				cout << "ingresar nombre del jugador 1" << endl;
				cin >> jug1.nom;
				jug1.id = 0;
				jug1.cantcartas = 0;

				cout << "ingresar nombre del jugador 2" << endl;
				cin >> jug2.nom;

				if (jug1.nom == jug2.nom)
				{
					
					cout << endl<< "Jugador 1 y Jugador 2 tienen el mismo nombre" << endl<<endl;
				}
			} while (jug1.nom == jug2.nom);
			jug2.id = 1;
			jug2.cantcartas = 0;

			armarmazo(mazo);
			jugar();

			break;
		}

		case 2:
			mostrarrankings();
			break;
		case 3:
			ayuda();
			break;
		case 4:
			unirtops();
			break;
		case 5: {
			int numero;
			std::cout << "Ingrese la cantidad de victorias que desea buscar \n";
			std::cin >> numero;
			int inicio = 0;
			int fin = 99;
			int buscado;
			buscado = busquedaBinaria(tops, numero, inicio, fin);
			if (buscado != -1)
			{
				cout << "El jugador " << tops[buscado].nom << " tiene " << tops[buscado].ganadas << " victorias" << endl;
			}
			else
			{
				cout << "No se encontro un jugador con esa cantidad de victorias." << endl;
			}

			break;
		}
			
		default:
			break;

		}
	}
}

void titulo()
{
	this_thread::sleep_for(chrono::milliseconds(200));
	cout << " ========================= " << endl;
	this_thread::sleep_for(chrono::milliseconds(50));
	cout << " ======= ";
	this_thread::sleep_for(chrono::milliseconds(100));
	cout << "W";
	this_thread::sleep_for(chrono::milliseconds(200));
	cout << "h";
	this_thread::sleep_for(chrono::milliseconds(150));
	cout << "i";
	this_thread::sleep_for(chrono::milliseconds(100));
	cout << "t";
	this_thread::sleep_for(chrono::milliseconds(70));
	cout << "e";
	this_thread::sleep_for(chrono::milliseconds(50));
	cout << "j";
	this_thread::sleep_for(chrono::milliseconds(40));
	cout << "a";
	this_thread::sleep_for(chrono::milliseconds(40));
	cout << "c";
	this_thread::sleep_for(chrono::milliseconds(30));
	cout << "k";
	this_thread::sleep_for(chrono::milliseconds(30));
	cout << " ======= " << endl;
	this_thread::sleep_for(chrono::milliseconds(100));
	cout << " ========================= " << endl << endl << endl;
	this_thread::sleep_for(chrono::seconds(1));

	mostrarmenu();
}

int main()
{
	titulo();
	
}