#pragma once
#include <iostream>
#include <string>
using namespace std;

class Carro {
private:
    string tipo;
    string color;
    float saldo;
    bool pagado;
    int x, y;

public:
    Carro(string tipo = "", string color = "", float saldo = 0.0);

    void pagar();
    char representacion() const;
    void ingresarCarro(int posX, int posY);
    void retirarCarro();

    // Getters
    string getTipo() const;
    string getColor() const;
    float getSaldo() const;
    bool getPagado() const;
    int getX() const;
    int getY() const;

    // Setters
    void setSaldo(float nuevoSaldo);
    void setPagado(bool p);
};
