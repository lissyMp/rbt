#pragma once
#include "nodo.hpp"
#include <iostream>

template <class T>
class RedBlack {
private:

    Nodo<T>* raiz;
    Nodo<T>* NIL;

    void rotarIzquierda(Nodo<T>* x);
    void rotarDerecha(Nodo<T>* x);

    void arreglarInsercion(Nodo<T>* z);

    void transplantar(
        Nodo<T>* u,
        Nodo<T>* v
    );

    void arreglarEliminacion(Nodo<T>* x);

    Nodo<T>* minimo(
        Nodo<T>* nodo
    );

    void destruir(
        Nodo<T>* nodo
    );

    void inorden(
        Nodo<T>* nodo
    );

public:

    RedBlack();
    ~RedBlack();

    void insertar(T valor);

    void eliminar(T valor);

    Nodo<T>* buscar(T valor);

    void mostrar();
};

#include "redblack.cpp"