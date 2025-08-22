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

void mostrarParqueo(Carro** parqueo, int n) {
    cout << "\n----Estacionamiento----\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            Carro* c = parqueo[i * n + j];
            if (c == nullptr) cout << "_ ";
            else cout << c->representacion() << " ";
        }
        cout << endl;
    }
}

void ejercicio_2() {
    srand(time(0)); // inicializamos la semilla para aleatorios
    int n;
    do{
        cout << "Ingrese el tamanio del estacionamiento (Mayor a 3): ";
        cin >> n;
        if (n <= 3) {
            cout << "Tamanio invalido." << endl;
        }
    } while (n <= 3);
    

    vector<Carro*> creados;

    Carro** parqueo = new Carro * [n * n];
    for (int i = 0; i < n * n; i++) {
        parqueo[i] = nullptr;
    }

    int inicial = 5 + rand() % 11;
    string tipos[3] = { "Sedan", "SUV", "Toyota" };
    string colores[3] = { "Rojo", "Azul", "Negro" };

    // Insertar carros aleatorios al inicio
    for (int k = 0; k < inicial; k++) {
        string t = tipos[rand() % 3];
        string c = colores[rand() % 3];
        float s = 20 + rand() % 50;
        Carro* nuevo = new Carro(t, c, s);

        int pos;
        do {
            pos = rand() % (n * n);
        } while (parqueo[pos] != nullptr);

        parqueo[pos] = nuevo;
        nuevo->ingresarCarro(pos / n, pos % n);
    }

    int opcion;
    do {
        mostrarParqueo(parqueo, n); // ? Mostrar el estacionamiento SIEMPRE

        cout << "--- MENU ESTACIONAMIENTO ---" << endl;
        cout << "1. Crear carro" << endl;
        cout << "2. Ingresar carro al estacionamiento" << endl;
        cout << "3. Retirar carro" << endl;
        cout << "4. Ver carros creados sin ingresar" << endl;
        cout << "5. Salir" << endl;
        cout << "Opcion: ";
        cin >> opcion;

        if (opcion == 1) {
            string t, c;
            float s;
            cout << "Tipo: "; 
            cin >> t;
            cout << "Color: "; 
            cin >> c;
            cout << "Saldo: "; 
            cin >> s;
            creados.push_back(new Carro(t, c, s));
            cout << "Carro creado y listo para ingresar." << endl;
        }
        else if (opcion == 2) {
            if (creados.empty()) {
                cout << "No hay carros creados." << endl;;
            }
            else {
                cout << "Carros disponibles:" << endl;;
                for (int i = 0; i < creados.size(); i++) {
                    cout << i + 1 << ". " << creados[i]->getTipo() << " - Color: " << creados[i]->getColor() << " - Saldo: " << creados[i]->getSaldo();
                    if (!creados[i]->getPagado()) {
                        cout << " - Pago: " << "No" << endl;
                    }
                }
                int idx;
                cout << "Seleccione el numero del carro para ingresar: ";
                cin >> idx;
                idx = idx - 1;
                if (idx >= 0 && idx < creados.size()) {
                    int pos;
                    do {
                        pos = rand() % (n * n);
                    } while (parqueo[pos] != nullptr);
                    parqueo[pos] = creados[idx];
                    creados[idx]->ingresarCarro(pos / n, pos % n);
                    creados.erase(creados.begin() + idx);
                    cout << "Carro ingresado en la posicion (" << pos / n << " , " << pos % n << ")" << endl;
                }
            }
        }
        else if (opcion == 3) {
            int x, y;
            cout << "Ingrese la fila del carro a sacar: "; 
            cin >> x;
            cout << "Ingrese la columna del carro a sacar: "; 
            cin >> y;
            if (x < 0 || x >= n || y < 0 || y >= n) {
                cout << "Posicion invalida.\n";
            }
            else {
                int pos = x * n + y;
                if (parqueo[pos] == nullptr) {
                    cout << "No hay carro en esa posicion.\n";
                }
                else {
                    Carro* c = parqueo[pos];
                    char decidir;
                    cout << "Carro encontrado: Tipo: " << c->getTipo() << ", Color: " << c->getColor() << ", Saldo: " << c->getSaldo() << ", Pago: ";
                    if (!c->getPagado()) {
                        cout << "No" << endl;
                    }
                    if (!c->getPagado()) {
                        cout << "El carro debe pagar antes de salir.\n";
                        cout << "Desea pagar ahora? (s/n)";
                        cin >> decidir;
                        if (decidir == 's') {
                            c->pagar();
                        }
                        else{
                            cout << "El auto no sera retirado!" << endl;
                        }             
                    }
                    if (c->getPagado()) {
                        c->retirarCarro();
                        delete parqueo[pos];
                        parqueo[pos] = nullptr;
                        cout << "Carro retirado con exito.\n";
                    }
                }
            }
        }
        else if (opcion == 4) {
            if (creados.empty()) cout << "No hay carros creados.\n";
           for (int i = 0; i < creados.size(); i++) {
                    cout << i + 1 << ". " << creados[i]->getTipo() << " - Color: " << creados[i]->getColor() << " - Saldo: " << creados[i]->getSaldo();
                    if (!creados[i]->getPagado()) {
                        cout << " - Pago: " << "No" << endl;
                    }
                }
        }

    } while (opcion != 5);

    for (int i = 0; i < n * n; i++) {
        if (parqueo[i] != nullptr) delete parqueo[i];
    }
    delete[] parqueo;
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
			ejercicio_2();
			break;
		default:
			cout << "Opcion Invalida" << endl;
			break;
		}
	} while (opcion != 0);
}