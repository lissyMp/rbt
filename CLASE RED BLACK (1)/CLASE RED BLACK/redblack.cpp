#pragma once
#include "redblack.hpp"

/////////////////////////////////////////////////////
// CONSTRUCTOR
/////////////////////////////////////////////////////

template<class T>
RedBlack<T>::RedBlack() {

    NIL = new Nodo<T>(T());

    NIL->color = NEGRO;
    NIL->izquierda = NIL;
    NIL->derecha = NIL;
    NIL->padre = NIL;

    raiz = NIL;
}

/////////////////////////////////////////////////////
// DESTRUCTOR
/////////////////////////////////////////////////////

template<class T>
RedBlack<T>::~RedBlack() {
    destruir(raiz);
    delete NIL;
}

template<class T>
void RedBlack<T>::destruir(Nodo<T>* nodo) {

    if (nodo == NIL)
        return;

    destruir(nodo->izquierda);
    destruir(nodo->derecha);

    delete nodo;
}

/////////////////////////////////////////////////////
// BUSCAR
/////////////////////////////////////////////////////

template<class T>
Nodo<T>* RedBlack<T>::buscar(T valor) {

    Nodo<T>* actual = raiz;

    while (actual != NIL) {

        if (valor == actual->dato)
            return actual;

        if (valor < actual->dato)
            actual = actual->izquierda;
        else
            actual = actual->derecha;
    }

    return nullptr;
}

/////////////////////////////////////////////////////
// ROTACION IZQUIERDA
/////////////////////////////////////////////////////

template<class T>
void RedBlack<T>::rotarIzquierda(Nodo<T>* x) {

    Nodo<T>* y = x->derecha;

    x->derecha = y->izquierda;

    if (y->izquierda != NIL)
        y->izquierda->padre = x;

    y->padre = x->padre;

    if (x->padre == NIL)
        raiz = y;

    else if (x == x->padre->izquierda)
        x->padre->izquierda = y;

    else
        x->padre->derecha = y;

    y->izquierda = x;
    x->padre = y;
}

/////////////////////////////////////////////////////
// ROTACION DERECHA
/////////////////////////////////////////////////////

template<class T>
void RedBlack<T>::rotarDerecha(Nodo<T>* x) {

    Nodo<T>* y = x->izquierda;

    x->izquierda = y->derecha;

    if (y->derecha != NIL)
        y->derecha->padre = x;

    y->padre = x->padre;

    if (x->padre == NIL)
        raiz = y;

    else if (x == x->padre->derecha)
        x->padre->derecha = y;

    else
        x->padre->izquierda = y;

    y->derecha = x;
    x->padre = y;
}

/////////////////////////////////////////////////////
// INSERTAR
/////////////////////////////////////////////////////

template<class T>
void RedBlack<T>::insertar(T valor) {

    Nodo<T>* z = new Nodo<T>(valor);

    Nodo<T>* y = NIL;
    Nodo<T>* x = raiz;

    while (x != NIL) {

        y = x;

        if (z->dato < x->dato)
            x = x->izquierda;
        else
            x = x->derecha;
    }

    z->padre = y;

    if (y == NIL)
        raiz = z;

    else if (z->dato < y->dato)
        y->izquierda = z;

    else
        y->derecha = z;

    z->izquierda = NIL;
    z->derecha = NIL;
    z->color = ROJO;

    arreglarInsercion(z);
}

/////////////////////////////////////////////////////
// ARREGLAR INSERCION
/////////////////////////////////////////////////////

template<class T>
void RedBlack<T>::arreglarInsercion(Nodo<T>* z) {

    while (z->padre->color == ROJO) {

        if (z->padre == z->padre->padre->izquierda) {

            Nodo<T>* y =
                z->padre->padre->derecha;

            if (y->color == ROJO) {

                z->padre->color = NEGRO;
                y->color = NEGRO;
                z->padre->padre->color = ROJO;

                z = z->padre->padre;
            }
            else {

                if (z == z->padre->derecha) {
                    z = z->padre;
                    rotarIzquierda(z);
                }

                z->padre->color = NEGRO;
                z->padre->padre->color = ROJO;

                rotarDerecha(
                    z->padre->padre
                );
            }
        }
        else {

            Nodo<T>* y =
                z->padre->padre->izquierda;

            if (y->color == ROJO) {

                z->padre->color = NEGRO;
                y->color = NEGRO;
                z->padre->padre->color = ROJO;

                z = z->padre->padre;
            }
            else {

                if (z == z->padre->izquierda) {
                    z = z->padre;
                    rotarDerecha(z);
                }

                z->padre->color = NEGRO;
                z->padre->padre->color = ROJO;

                rotarIzquierda(
                    z->padre->padre
                );
            }
        }
    }

    raiz->color = NEGRO;
}

/////////////////////////////////////////////////////
// MINIMO
/////////////////////////////////////////////////////

template<class T>
Nodo<T>* RedBlack<T>::minimo(
    Nodo<T>* nodo
) {

    while (nodo->izquierda != NIL)
        nodo = nodo->izquierda;

    return nodo;
}

/////////////////////////////////////////////////////
// TRANSPLANTAR
/////////////////////////////////////////////////////

template<class T>
void RedBlack<T>::transplantar(
    Nodo<T>* u,
    Nodo<T>* v
) {

    if (u->padre == NIL)
        raiz = v;

    else if (u == u->padre->izquierda)
        u->padre->izquierda = v;

    else
        u->padre->derecha = v;

    v->padre = u->padre;
}

/////////////////////////////////////////////////////
// ELIMINAR
/////////////////////////////////////////////////////

template<class T>
void RedBlack<T>::eliminar(T valor) {

    Nodo<T>* z = buscar(valor);

    if (z == nullptr)
        return;

    Nodo<T>* y = z;
    Nodo<T>* x;

    Color colorOriginal = y->color;

    if (z->izquierda == NIL) {

        x = z->derecha;
        transplantar(z, z->derecha);
    }
    else if (z->derecha == NIL) {

        x = z->izquierda;
        transplantar(z, z->izquierda);
    }
    else {

        y = minimo(z->derecha);

        colorOriginal = y->color;

        x = y->derecha;

        if (y->padre == z) {
            x->padre = y;
        }
        else {

            transplantar(y, y->derecha);

            y->derecha = z->derecha;
            y->derecha->padre = y;
        }

        transplantar(z, y);

        y->izquierda = z->izquierda;
        y->izquierda->padre = y;

        y->color = z->color;
    }

    delete z;

    if (colorOriginal == NEGRO)
        arreglarEliminacion(x);
}

/////////////////////////////////////////////////////
// ARREGLAR ELIMINAR
/////////////////////////////////////////////////////

template<class T>
void RedBlack<T>::arreglarEliminacion(
    Nodo<T>* x
) {

    while (
        x != raiz &&
        x->color == NEGRO
    ) {

        if (x == x->padre->izquierda) {

            Nodo<T>* w =
                x->padre->derecha;

            if (w->color == ROJO) {

                w->color = NEGRO;
                x->padre->color = ROJO;

                rotarIzquierda(
                    x->padre
                );

                w = x->padre->derecha;
            }

            if (
                w->izquierda->color == NEGRO &&
                w->derecha->color == NEGRO
            ) {

                w->color = ROJO;
                x = x->padre;
            }
            else {

                if (
                    w->derecha->color ==
                    NEGRO
                ) {

                    w->izquierda->color =
                        NEGRO;

                    w->color = ROJO;

                    rotarDerecha(w);

                    w = x->padre->derecha;
                }

                w->color =
                    x->padre->color;

                x->padre->color =
                    NEGRO;

                w->derecha->color =
                    NEGRO;

                rotarIzquierda(
                    x->padre
                );

                x = raiz;
            }
        }
        else {

            Nodo<T>* w =
                x->padre->izquierda;

            if (w->color == ROJO) {

                w->color = NEGRO;
                x->padre->color = ROJO;

                rotarDerecha(
                    x->padre
                );

                w = x->padre->izquierda;
            }

            if (
                w->derecha->color == NEGRO &&
                w->izquierda->color == NEGRO
            ) {

                w->color = ROJO;
                x = x->padre;
            }
            else {

                if (
                    w->izquierda->color ==
                    NEGRO
                ) {

                    w->derecha->color =
                        NEGRO;

                    w->color = ROJO;

                    rotarIzquierda(w);

                    w = x->padre->izquierda;
                }

                w->color =
                    x->padre->color;

                x->padre->color =
                    NEGRO;

                w->izquierda->color =
                    NEGRO;

                rotarDerecha(
                    x->padre
                );

                x = raiz;
            }
        }
    }

    x->color = NEGRO;
}

/////////////////////////////////////////////////////
// RECORRIDO INORDEN
/////////////////////////////////////////////////////

template<class T>
void RedBlack<T>::inorden(
    Nodo<T>* nodo
) {

    if (nodo == NIL)
        return;

    inorden(nodo->izquierda);

    std::cout
        << nodo->dato
        << "("
        << (nodo->color == ROJO ?
            "R" : "N")
        << ") ";

    inorden(nodo->derecha);
}

template<class T>
void RedBlack<T>::mostrar() {
    inorden(raiz);
    std::cout << "\n";
}