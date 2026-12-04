/**
 * Test les fonctionnalitées de la classe Vecteur2D
 */
#include <iostream>
#include <outils/vecteur_2d.h>
#include <string>

int main() {
	Vecteur2D v(5, 8);
	// printf("%s)\n", (string)v);
	std::cout << (std::string)v << std::endl;
	return 0;
}
