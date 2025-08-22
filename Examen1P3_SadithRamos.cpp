#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>
#include "Carro.h"
using namespace std;
int** reservarEspacio(int filas) {
	int** triangulo = nullptr;
	for (int i = 0; i < filas; i++){
		triangulo = new int* [filas];
	}
	return triangulo;
}
int** generarTrianguloPascal(int filas) {
	int** triangulo = new int* [filas];
	for (int i = 0; i < filas; i++) {
		triangulo[i] = new int[i + 1];
		triangulo[i][0] = triangulo[i][i] = 1; // extremos
		for (int j = 1; j < i; j++) {
			triangulo[i][j] = triangulo[i - 1][j - 1] + triangulo[i - 1][j];
		}
	}
	return triangulo;
}
void imprimirTrianguloPascal(int** triangulo, int tamanio) {
	for (int i = 0; i < tamanio; i++) {
		for (int k = 0; k < tamanio - i - 1; k++) cout << " ";
		for (int j = 0; j <= i; j++) {
			cout << triangulo[i][j] << " ";
		}
		cout << endl;
	}
}
void liberarMemoria(int** triangulo, int tamanio) {
	for (int i = 0; i < tamanio; i++) {
		delete[] triangulo[i];
	}
	delete[] triangulo;
}
void ejercicio_1() {
	int filas;
	do {
		cout << "Ingrese numero de filas (3-5): ";
		cin >> filas;
	} while (filas < 3 || filas > 5);
	cout << endl;
	int** triangulo = reservarEspacio(filas);
	triangulo = generarTrianguloPascal(filas);
	imprimirTrianguloPascal(triangulo, filas);
	liberarMemoria(triangulo, filas);
}

int main()
{
	int opcion;
	do
	{	
		cout << "-----MENU------" << endl;
		cout << "1. Triangulo Pascal" << endl;
		cout << "2. Estacionamiento" << endl;
		cout << "0. Salir" << endl;
		cout << "Elija una opcion: " << endl;
		cin >> opcion;
		cout << endl;
		switch (opcion){
		case 1:
			ejercicio_1();
			break;
		case 2:
			//ejercicio_2();
			break;
		default:
			cout << "Opcion Invalida" << endl;
			break;
		}
	} while (opcion != 0);
}