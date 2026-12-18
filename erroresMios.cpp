#include <iostream>
#include "erroresMios.h"

void errorPedirVictorias(int& victorias) {
	bool valido;
	do{
		valido = true;
		try {
			std::cout << "Victorias: ";
			std::cin >> victorias;

			if (victorias <= 0 || std::cin.fail()){ //validamos  la entrada

				std::cin.clear();
				std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
				throw "\nError: Cantidad de victorias invalidas \n"; //tiramos exepcion al catch
			}
		}
		catch (const char* mensaje){ //capturamos la exepcion
			std::cout << mensaje << std::endl; //imprimimos el mensaje
			valido = false;
		}
	} while (!valido); //repite hasta que sea valida
}
	
