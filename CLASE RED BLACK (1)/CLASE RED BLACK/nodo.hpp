#pragma once

enum Color {
    ROJO,
    NEGRO
};

template <class T>
class Nodo {
public:
    T dato;

    Color color;

    Nodo<T>* izquierda;
    Nodo<T>* derecha;
    Nodo<T>* padre;

    Nodo(T valor);
    ~Nodo();
};

#include "nodo.cpp"