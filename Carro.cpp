#include "Carro.h"
Carro::Carro(string tipo, string color, float saldo) {
    this->tipo = tipo;
    this->color = color;
    this->saldo = saldo;
    this->pagado = false;
    this->x = -1;
    this->y = -1;
}

void Carro::pagar() {
    if (!pagado && saldo > 0) {
        pagado = true;
        saldo -= 10; // costo fijo de parqueo para que pierdan saldo y 10 por eleccion personal :) 
        if (saldo < 0)
            saldo = 0;
        cout << "Pago realizado. Saldo restante: " << saldo << endl;
        
    }
    else {
        cout << "No se pudo realizar el pago." << endl;
    }
}

char Carro::representacion() const {
    if (tipo.empty()) {
        return '_';
    }
    else
    {
        return  tipo[0];
    }
}

void Carro::ingresarCarro(int posX, int posY) {
    this->x = posX;
    this->y = posY;
}

void Carro::retirarCarro() {
    this->x = -1;
    this->y = -1;
}

string Carro::getTipo() const { return tipo; }
string Carro::getColor() const { return color; }
float Carro::getSaldo() const { return saldo; }
bool Carro::getPagado() const { return pagado; }
int Carro::getX() const { return x; }
int Carro::getY() const { return y; }

void Carro::setSaldo(float nuevoSaldo) { saldo = nuevoSaldo; }
void Carro::setPagado(bool p) { pagado = p; }
