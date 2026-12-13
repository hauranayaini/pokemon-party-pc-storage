#include "party.h"
#include <iostream>
#include <iomanip>

void createListParty(ListParty &L) {
    L.first = nullptr;
    L.last = nullptr;
    L.jumlahParty = 0;
}

adrParty alokasiParty(Pokemon P) {
    adrParty node = new elmParty;
    node->info = P;
    node->next = nullptr;
    node->prev = nullptr;
    return node;
}

void dealokasiParty(adrParty &P) {
    delete P;
    P = nullptr;
}

void insertLastParty(ListParty &L, adrParty P) {
    if (L.jumlahParty >= 6) return;
    P->next = nullptr;
    P->prev = nullptr;
    if (L.first == nullptr) {
        L.first = P;
        L.last = P;
    } else {
        L.last->next = P;
        P->prev = L.last;
        L.last = P;
    }
    L.jumlahParty++;
}

void deleteFirstParty(ListParty &L, adrParty &P) {
    if (L.first == nullptr) {
        P = nullptr;
    } else if (L.first == L.last) {
        P = L.first;
        L.first = nullptr;
        L.last = nullptr;
        L.jumlahParty--;
    } else {
        P = L.first;
        L.first = L.first->next;
        L.first->prev = nullptr;
        P->next = nullptr;
        L.jumlahParty--;
    }
}

void deleteLastParty(ListParty &L, adrParty &P) {
    if (L.first == nullptr) {
        P = nullptr;
    } else if (L.first == L.last) {
        deleteFirstParty(L, P);
    } else {
        P = L.last;
        L.last = L.last->prev;
        L.last->next = nullptr;
        P->prev = nullptr;
        L.jumlahParty--;
    }
}

void deleteParty(ListParty &L, adrParty P) {
    if (P == nullptr || L.first == nullptr) return;
    if (P == L.first) {
        adrParty temp;
        deleteFirstParty(L, temp);
    } else if (P == L.last) {
        adrParty temp;
        deleteLastParty(L, temp);
    } else {
        P->prev->next = P->next;
        P->next->prev = P->prev;
        P->next = nullptr;
        P->prev = nullptr;
        L.jumlahParty--;
    }
}

adrParty findPartyByID(ListParty L, int id) {
    adrParty curr = L.first;
    while (curr != nullptr) {
        if (curr->info.idPokemon == id) return curr;
        curr = curr->next;
    }
    return nullptr;
}

adrParty findPartyBySlot(ListParty L, int slot) {
    if (slot < 1 || slot > L.jumlahParty) return nullptr;
    adrParty curr = L.first;
    int idx = 1;
    while (curr != nullptr && idx < slot) {
        curr = curr->next;
        idx++;
    }
    return curr;
}

void findPartyByNama(ListParty L, string nama) {
    adrParty curr = L.first;
    int slot = 1;
    bool found = false;
    while (curr != nullptr) {
        if (curr->info.namaPokemon == nama) {
            cout << "  [Party Slot " << slot << "] ID: " << curr->info.idPokemon
                 << " | " << curr->info.namaPokemon << " (" << curr->info.tipe
                 << ") Lv." << curr->info.level << " HP: "
                 << curr->info.hpSekarang << "/" << curr->info.hpMax << endl;
            found = true;
        }
        curr = curr->next;
        slot++;
    }
    if (!found) {
        cout << "  Tidak ditemukan di Party." << endl;
    }
}

void printChainParty(ListParty L) {
    cout << "NIL <- ";
    adrParty curr = L.first;
    while (curr != nullptr) {
        cout << "[" << curr->info.namaPokemon << "]";
        if (curr->next != nullptr) cout << " <-> ";
        curr = curr->next;
    }
    cout << " -> NIL" << endl;
}

void printPartyForward(ListParty L) {
    cout << "\n=== PARTY (" << L.jumlahParty << "/6) ===" << endl;
    cout << left << setw(6) << "Slot" << setw(6) << "ID" << setw(15) << "Nama"
         << setw(12) << "Tipe" << setw(6) << "Lv" << "HP" << endl;
    adrParty curr = L.first;
    int slot = 1;
    while (curr != nullptr) {
        string slotStr = to_string(slot) + (slot == 1 ? "*" : "");
        cout << left << setw(6) << slotStr
             << setw(6) << curr->info.idPokemon
             << setw(15) << curr->info.namaPokemon
             << setw(12) << curr->info.tipe
             << setw(6) << curr->info.level
             << curr->info.hpSekarang << "/" << curr->info.hpMax
             << (slot == 1 ? "  <- lead" : "") << endl;
        curr = curr->next;
        slot++;
    }
    cout << endl;
    printChainParty(L);
}

void printPartyBackward(ListParty L) {
    cout << "\n=== PARTY BELAKANG -> DEPAN (" << L.jumlahParty << "/6) ===" << endl;
    adrParty curr = L.last;
    int slot = L.jumlahParty;
    while (curr != nullptr) {
        cout << "Slot " << slot << ": [" << curr->info.idPokemon << "] "
             << curr->info.namaPokemon << " (" << curr->info.tipe << ") Lv."
             << curr->info.level << " HP " << curr->info.hpSekarang << "/" << curr->info.hpMax << endl;
        curr = curr->prev;
        slot--;
    }
}
