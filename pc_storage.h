#ifndef PC_STORAGE_H
#define PC_STORAGE_H

#include "party.h"

struct elmPokemon;
typedef elmPokemon* adrPokemon;

struct elmPokemon {
    Pokemon info;
    adrPokemon next;
};

struct elmBox;
typedef elmBox* adrBox;

struct elmBox {
    int idBox;
    string namaBox;
    int kapasitas;
    int jumlahIsi;
    adrPokemon firstPokemon;
    adrBox next;
};

struct ListBox {
    adrBox first;
};

// Operasi Primitif PC Storage
void createListBox(ListBox &LB);
adrBox alokasiBox(int id, string nama, int kapasitas);
adrPokemon alokasiPokemonBox(Pokemon P);
void insertBox(ListBox &LB, adrBox B);
bool deleteBox(ListBox &LB, int idBox);
adrBox findBox(ListBox LB, int idBox);
bool insertPokemonToBox(adrBox B, Pokemon P);
bool deletePokemonFromBox(adrBox B, int idPokemon, Pokemon &outPoke);
adrPokemon findPokemonInBox(adrBox B, int idPokemon);
void findPokemonAllBox(ListBox LB, string nama);
void printBox(adrBox B);
void printAllBox(ListBox LB);
bool isIdExistGlobal(ListParty LP, ListBox LB, int id);

#endif
