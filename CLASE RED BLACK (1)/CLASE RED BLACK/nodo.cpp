#pragma once
#include "nodo.hpp"

template <class T>
Nodo<T>::Nodo(T valor) {
    dato = valor;

    color = ROJO;

    izquierda = nullptr;
    derecha = nullptr;
    padre = nullptr;
}

template <class T>
Nodo<T>::~Nodo() {

}