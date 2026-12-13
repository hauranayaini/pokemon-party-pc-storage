#ifndef PARTY_H
#define PARTY_H

#include <string>
using namespace std;

struct Pokemon {
    int idPokemon;
    string namaPokemon;
    string tipe;
    int level;
    int hpMax;
    int hpSekarang;
    bool pingsan;
};

struct elmParty;
typedef elmParty* adrParty;

struct elmParty {
    Pokemon info;
    adrParty next;
    adrParty prev;
};

struct ListParty {
    adrParty first;
    adrParty last;
    int jumlahParty; // maksimal 6
};

// Operasi Primitif Party
void createListParty(ListParty &L);
adrParty alokasiParty(Pokemon P);
void dealokasiParty(adrParty &P);
void insertLastParty(ListParty &L, adrParty P);
void deleteFirstParty(ListParty &L, adrParty &P);
void deleteLastParty(ListParty &L, adrParty &P);
void deleteParty(ListParty &L, adrParty P);
adrParty findPartyByID(ListParty L, int id);
adrParty findPartyBySlot(ListParty L, int slot);
void findPartyByNama(ListParty L, string nama);
void printPartyForward(ListParty L);
void printPartyBackward(ListParty L);
void printChainParty(ListParty L);

#endif
