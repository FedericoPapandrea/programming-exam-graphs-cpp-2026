/**
 * @file compito.cc
 * @brief Implementazione finale con tutti i punti richiesti.
 */

#include <iostream>
#include <cstdio>
#include <cstring>
#include "tipo.h"
#include "grafo.h"

using namespace std;

//** Nota: non ho inserito le descrizioni brevi(@brief) delle funzioni perché già presenti nella traccia*/

/** funzioni punto 1*/

/**
 * @param n Riferimento a un intero contenente il numero totale di nodi letti dal file
 * @return tipo* Puntatore al vettore dinamico allocato
*/
tipo* creaNodi(int& n) {
    FILE* file = fopen("luoghi.txt", "r");
    if (file == NULL) return NULL;
    fscanf(file, "%d", &n);
    tipo* nodi = new tipo[n];
    for (int i = 0; i < n; i++) {
        fscanf(file, "%20s", nodi[i].descrizione);
    }
    fclose(file);
    return nodi;
}

/**
 * @param g Il grafo 
 * @param nodi Vettore contenente le descrizioni 
 * @param dim Numero nodi del grafo
 * @return void-E' solo una funzione di stampa
 */
void stampa(graph g, tipo* nodi, int dim) {
    for (int i = 0; i < dim; i++) {
        adj_node* curr = g.nodes[i];
        while (curr != NULL) {
            cout << nodi[i].descrizione << " collegato " 
                 << curr->weight << " " 
                 << nodi[curr->node].descrizione << endl;
            curr = curr->next;
        }
    }
}

/** funzioni di appoggio*/

/**
 * Va inserita qui perchè è utilizzata dalle funzioni del punto 2
 * @param nome Nome del luogo da cercare
 * @param nodi Vettore contenente i nodi (luoghi) della rete
 * @param dim Dimensione totale del vettore dei nodi
 * @return int L'indice del luogo(0-dim-1) se trovato,-1 altrimenti
 */
int trovaID(char* nome, tipo* nodi, int dim) {
    for (int i = 0; i < dim; i++) {
        if (strcmp(nodi[i].descrizione, nome) == 0) return i;
    }
    return -1;
}

/** funzioni punto 2
 * Tutte le seguenti funzioni si basano su trovaID
*/

//** Punto 2.a*/
/**
 * @param nome Nome del luogo di cui calcolare il grado
 * @param g Il grafo 
 * @param nodi Vettore dei luoghi
 * @param dim Dimensione del grafo/vettore
 * @return int Il numero di collegamenti diretti se il luogo è trovato, -1 altrimeti
 */
int grado_luogo(char* nome, graph g, tipo* nodi, int dim) {
    int id = trovaID(nome, nodi, dim);
    if (id == -1) return -1;
    int count = 0;
    adj_node* curr = g.nodes[id];
    while (curr != NULL) {
        count++;
        curr = curr->next;
    }
    return count;
}

//** Punto 2.b*/
/**
 * @brief Calcola la media dei tempi di percorrenza dei collegamenti diretti di un luogo.
 * @param nome Nome del luogo
 * @param g Il grafo della rete stradale
 * @param nodi Vettore dei luoghi
 * @param dim Dimensione del grafo/vettore
 * @return float La media aritmetica dei pesi degli archi adiacenti, oppure 0.0 se il luogo non viene trovato o non ha collegamenti[cite: 12].
 */
float media_collegamenti(char* nome, graph g, tipo* nodi, int dim) {
    int id = trovaID(nome, nodi, dim);
    if (id == -1) return 0.0;
    float somma = 0;
    int count = 0;
    adj_node* curr = g.nodes[id];
    while (curr != NULL) {
        somma += curr->weight;
        count++;
        curr = curr->next;
    }
    if (count == 0) return 0.0;
    else return somma/count;
}

/**
 * @param p_nome Luogo di partenza
 * @param a_nome Luogo di arrivo
 * @param g Il grafo della rete stradale
 * @param nodi Vettore dei luoghi
 * @param dim Dimensione del grafo/vettore
 */
void percorsi_due_archi(char* p_nome, char* a_nome, graph g, tipo* nodi, int dim) {
    // Ricaviamo gli indici numerici corrispondenti ai nomi di partenza e arrivo
    int start = trovaID(p_nome, nodi, dim);
    int end = trovaID(a_nome, nodi, dim);

    // Controllo di validità: interrompiamo se almeno uno dei luoghi non esiste
    if (start == -1 || end == -1) {
        cout << "Luogo non trovato." << endl;
        return;
    }

    // All'esterno scorriamo i collegamenti diretti del nodo di partenza (nodo intermedio C)
    adj_node* c = g.nodes[start];
    while (c != NULL) {
        int id_c = c->node;
        float w1 = c->weight; // Memorizziamo il tempo del primo arco
        
        // All'interno scorriamo i collegamenti del nodo intermedio C
        adj_node* b = g.nodes[id_c];
        while (b != NULL) {
            // Se il vicino del nodo intermedio corrisponde alla destinazione finale
            if (b->node == end) {
                //Stampiamo il percorso completo formato da due archi e somma i pesi (tempi)
                cout << "Percorso: " << nodi[start].descrizione << " - "
                     << nodi[id_c].descrizione << " - "
                     << nodi[end].descrizione << ", tempo "
                     << (w1 + b->weight) << endl;
            }
            b = b->next;
        }
        c = c->next;
    }
}
/** funzione main
 * Crea le strutture dati leggendo i file
 * Chiama le funzioni appena viste
 * CLI non richiesta
*/
int main() {
    int n = 0;
    tipo* nodi = creaNodi(n);
    if (nodi == NULL) return 1;

    graph g = new_graph(n);
    FILE* fc = fopen("collegamenti.txt", "r");
    if (fc != NULL) {
        int id1, id2;
        float tempo;
        while (fscanf(fc, "%d %d %f", &id1, &id2, &tempo) == 3) {
            if (id1 > 0 && id1 <= n && id2 > 0 && id2 <= n && id1 != id2)
                add_edge(g, id1, id2, tempo);
            else 
                cout << "Riga ignorata" << endl;
        }
        fclose(fc);
    }

    //** chiamata di stampa(punto 1)*/
    stampa(g, nodi, n);

    /** Per i punti 2.a e 2.b ho preferito far inserire il luogo da terminale*/
    char nome_luogo[21];
    cout << "\nInserisci un luogo per l'analisi (Grado e Media): ";
    scanf("%20s", nome_luogo);

    /** chiamata punto 2.a*/
    int grado = grado_luogo(nome_luogo, g, nodi, n);
    if (grado != -1) {
        cout << "Grado del luogo: " << grado << endl;
    } else {
        cout << "Luogo non trovato." << endl;
    }

    /** chiamata punto 2.b*/
    float media = media_collegamenti(nome_luogo, g, nodi, n);
    if (grado != -1) {
        cout << "Media tempi di percorrenza: " << media << endl;
    }

    /** inserimento dei luoghi di partenza e arrivo per punto 2.c*/
    char n1[21], n2[21];
    cout << "\nInserisci luogo di partenza: ";
    scanf("%20s", n1);
    cout << "Inserisci luogo di arrivo: ";
    scanf("%20s", n2);

    /** chiamata punto 2.c*/
    cout << "\n--- Percorsi a due archi ---" << endl;
    percorsi_due_archi(n1, n2, g, nodi, n);

    /** puliamo infine la memoria dinamica allocata*/
    delete[] nodi;
    return 0;
}