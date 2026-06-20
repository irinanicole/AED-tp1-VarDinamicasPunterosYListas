#include <stdio.h>
#include <stdbool.h>

/* TIPIFICACIÓN */
typedef char item;
const item indefinido = '@';

struct Nodo
{
    item dato;
    Nodo* siguiente;
};

typedef struct
{
    struct Nodo* L;
    int cantidad; 
} Lista;


/* ---- SECCIÓN: FUNCIONES BÁSICAS DE LISTA ---- */

/*a*/Lista crearLista();
/*b*/bool esListaVacia(Lista H);
/*c*/void mostrar(Lista H);
/*d*/item primerElemnto(Lista H);
/*e*/Lista insertar(Lista H, item x);
/*f*/Lista borrar(Lista H);
/*g*/int longitud(Lista H);
/*h*/bool pertenece(Lista H, item x);
/*i*/Lista insertarFinal(Lista H, item x);

/* a- crearLista() ---> crea una lista vacía */
Lista crearLista()
{
    Lista nuevaL;
    nuevaL.L = NULL;
    nuevaL.cantidad = 0;
    
    return nuevaL;
}

/* b- esListaVacia() --->  (booleana) determina si la lista está vacía */
bool esListaVacia(Lista H)
{
    if (H.L == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

// moví de lugar la funcion mostrar para el final

/* d- primerElemento() ---> retorna el valor del nodo del comienzo de la lista */
item primerElemento(Lista H)
{
    if (H.L == NULL)
    {
        return indefinido;
    }
    else
    {
        item x = H.L -> dato;
        return x;
    }
}

/* e- insertar: inserta un valor dado al comienzo de la lista */
Lista insertar(Lista H, item x)
{
    Nodo *nuevoNodo;
    nuevoNodo = new Nodo;
    nuevoNodo -> dato = x;
    nuevoNodo -> siguiente = H.L; // como la cabecera de la lista apunta al primer elemento, ahora el nuevoNodo (puntero de tipo Nodo) apunta a ese primer elemento para ser el 'siguiente' de este nuevo PRIMER NODO
    // Ahora la cabecera de la lista apunturá a nuevoNodo, es decir:
    H.L = nuevoNodo;
    H.cantidad++; // incremento la cantidad de los nodos de la lista

    return H;
}

/* f- borrar: borra el nodo del comienzo de la lista */
Lista borrar(Lista H)
{
    if (H.L != NULL)
    {
        Nodo *aux; // declaro un puntero 'aux' a nodo
        aux = H.L; // apunto el puntero 'aux' al 1er nodo de la Lista
        H.L = H.L -> siguiente; // modifico la cabecera para que apunte al siguiente nodo de la Lista
        delete (aux); // elimino el nodo
        H.cantidad--; // Decremento la cantidad de nodos
    }
    return H; // retorno la cabecera de la Lista
}
// ????????????? CONSULTAR ?????????????
// ¿para usar el delete(aux), solo basta como inicializarlo en la línea 71
// o además debo definirlo dinámicamente con el 'new Nodo'?
// RESPUESTA: NO ES NECESARIO USAR EL NEW, éste solo sirve cuando quiero reservar memoria de forma dinámica

/* g- longitud: retorna la cantidad de nodos que tiene una lista */
int longitud(Lista H)
{
    return H.cantidad;
}

/* h- pertenece: booleana, determina si un valor dado pertenece a la lista */
bool pertenece(Lista H, item x)
{
    if (esListaVacia(H))
    {
        return false;
    }
    else
    {
        bool band = false;
        while (H.L != NULL && band == false)
        {
            if (H.L -> dato == x)
            {
                band = true;
            }
            else
            {
                H.L = H.L -> siguiente;
            }
        }
        return band;
    }
}

/* i- insertarFinal: inserta un valor dado al final de la lista.  */
Lista insertarFinal(Lista H, item x)
{
    if (esListaVacia(H))
    {
        H = insertar(H, x);
    }
    else
    {
        //printf("\n\nMuestro cada valor mientras recorro la lista:\n");
        Nodo *nuevoNodo, *aux;
        nuevoNodo = new Nodo;
        nuevoNodo -> dato = x;
        nuevoNodo -> siguiente = NULL;
        aux = H.L;
        while (H.L -> siguiente != NULL)
        {
            //printf("%c \n", primerElemento(H));
            H.L = H.L -> siguiente;
        }
        //printf("%c \n", primerElemento(H));
        H.L -> siguiente = nuevoNodo;
        H.cantidad++;
        //printf("\nAqui inserto el caracter '%c' \n", x);
        H.L = aux;
    }

    return H;
}

/* c- mostrar() --->  muestra por pantalla el contenido de los nodos de la lista */
void mostrar(Lista H) // se pasa una lista por valor
{
    while (!esListaVacia(H))
    {
        printf("%c ", primerElemento(H));
        H.L = H.L -> siguiente; // esto no modifica la lista (pasada por valor)
    }
}