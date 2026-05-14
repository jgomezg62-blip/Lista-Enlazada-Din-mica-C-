#include <iostream>
#include <limits> 

using namespace std;

// 1. Estructura del nodo
struct Nodo {
    int dato;
    Nodo* siguiente;
};

// Funciones prototipo
void insertarAlFinal(Nodo*& cabeza, int valor);
void mostrarLista(Nodo* cabeza);
void liberarMemoria(Nodo*& cabeza);
int leerEnteroValido(); // Nueva función de validación

int main() {
    Nodo* lista = nullptr; 
    char opcion;
    int valor;

    // 3. Menú interactivo
    do {
        cout << "¿Desea ingresar un nuevo valor? (S/N): ";
        cin >> opcion;
        opcion = toupper(opcion); // Convierte a mayúscula

        if (opcion == 'S') {
            valor = leerEnteroValido(); // Llama a la validación
            insertarAlFinal(lista, valor);
        } else if (opcion != 'N') {
            cout << "Opción no válida. Intente de nuevo.\n\n";
        }

    } while (opcion != 'N');

    // 4. Mostrar la lista completa
    mostrarLista(lista);

    // 5. Liberar memoria
    liberarMemoria(lista);

    return 0;
}

// Nueva Función: Valida que la entrada sea estrictamente un número
int leerEnteroValido() {
    int numero;
    while (true) {
        cout << "Ingrese el valor entero: ";
        cin >> numero;

        // Si la entrada no es un número o falló el flujo
        if (cin.fail()) {
            cin.clear(); // Limpia el estado de error de cin
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Descarta el texto incorrecto del buffer
            cout << "Error: Escribe un numero o un valor valido.\n\n";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Descarta caracteres extra sobrantes
            return numero; // Retorna el número válido y sale del bucle
        }
    }
}

// 2. Crear nodos dinámicamente y enlazarlos
void insertarAlFinal(Nodo*& cabeza, int valor) {
    Nodo* nuevoNodo = new Nodo(); 
    nuevoNodo->dato = valor;
    nuevoNodo->siguiente = nullptr;

    if (cabeza == nullptr) {
        cabeza = nuevoNodo; 
    } else {
        Nodo* temporal = cabeza;
        while (temporal->siguiente != nullptr) {
            temporal = temporal->siguiente; 
        }
        temporal->siguiente = nuevoNodo; 
    }
}

// Recorrido e impresión con el formato solicitado
void mostrarLista(Nodo* cabeza) {
    cout << "\nContenido de la lista:\n";
    if (cabeza == nullptr) {
        cout << "La lista está vacía." << endl;
        return;
    }

    Nodo* temporal = cabeza;
    while (temporal != nullptr) {
        if (temporal->siguiente != nullptr) {
            cout << "[" << temporal->dato << " | * ] -> ";
        } else {
            cout << "[" << temporal->dato << " | NULL]";
        }
        temporal = temporal->siguiente;
    }
    cout << "\n\n";
}

// Liberar memoria dinámicamente
void liberarMemoria(Nodo*& cabeza) {
    Nodo* temporal;
    while (cabeza != nullptr) {
        temporal = cabeza;
        cabeza = cabeza->siguiente;
        delete temporal; 
    }
    cout << "Memoria dinámica liberada correctamente." << endl;
}