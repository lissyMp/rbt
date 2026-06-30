#include "redblack.hpp"

int main() {

    RedBlack<int> arbol;

    arbol.insertar(10);
    arbol.insertar(20);
    arbol.insertar(30);
    arbol.insertar(15);
    arbol.insertar(5);
    arbol.insertar(1);

    arbol.mostrar();

    arbol.eliminar(20);

    arbol.mostrar();

    if (arbol.buscar(15))
        std::cout << "Existe\n";
    else
        std::cout << "No existe\n";
}