#include "pc_storage.h"
#include <iostream>

void createListBox(ListBox &LB) {
    LB.first = nullptr;
}

adrBox alokasiBox(int id, string nama, int kapasitas) {
    adrBox B = new elmBox;
    B->idBox = id;
    B->namaBox = nama;
    B->kapasitas = kapasitas;
    B->jumlahIsi = 0;
    B->firstPokemon = nullptr;
    B->next = nullptr;
    return B;
}

adrPokemon alokasiPokemonBox(Pokemon P) {
    adrPokemon node = new elmPokemon;
    node->info = P;
    node->next = nullptr;
    return node;
}

void insertBox(ListBox &LB, adrBox B) {
    if (LB.first == nullptr) {
        LB.first = B;
    } else {
        adrBox curr = LB.first;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = B;
    }
}

bool deleteBox(ListBox &LB, int idBox) {
    adrBox curr = LB.first;
    adrBox prev = nullptr;
    while (curr != nullptr && curr->idBox != idBox) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == nullptr) {
        cout << "Box tidak ditemukan." << endl;
        return false;
    }
    if (curr->jumlahIsi > 0) {
        cout << "Gagal: Box masih berisi Pokemon, tidak dapat dihapus." << endl;
        return false;
    }
    if (prev == nullptr) {
        LB.first = curr->next;
    } else {
        prev->next = curr->next;
    }
    delete curr;
    return true;
}

adrBox findBox(ListBox LB, int idBox) {
    adrBox curr = LB.first;
    while (curr != nullptr) {
        if (curr->idBox == idBox) return curr;
        curr = curr->next;
    }
    return nullptr;
}

bool insertPokemonToBox(adrBox B, Pokemon P) {
    if (B == nullptr || B->jumlahIsi >= B->kapasitas) return false;
    adrPokemon node = alokasiPokemonBox(P);
    if (B->firstPokemon == nullptr) {
        B->firstPokemon = node;
    } else {
        adrPokemon curr = B->firstPokemon;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = node;
    }
    B->jumlahIsi++;
    return true;
}

bool deletePokemonFromBox(adrBox B, int idPokemon, Pokemon &outPoke) {
    if (B == nullptr || B->firstPokemon == nullptr) return false;
    adrPokemon curr = B->firstPokemon;
    adrPokemon prev = nullptr;
    while (curr != nullptr && curr->info.idPokemon != idPokemon) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == nullptr) return false;

    outPoke = curr->info;
    if (prev == nullptr) {
        B->firstPokemon = curr->next;
    } else {
        prev->next = curr->next;
    }
    delete curr;
    B->jumlahIsi--;
    return true;
}

adrPokemon findPokemonInBox(adrBox B, int idPokemon) {
    if (B == nullptr) return nullptr;
    adrPokemon curr = B->firstPokemon;
    while (curr != nullptr) {
        if (curr->info.idPokemon == idPokemon) return curr;
        curr = curr->next;
    }
    return nullptr;
}

void findPokemonAllBox(ListBox LB, string nama) {
    adrBox currBox = LB.first;
    bool found = false;
    while (currBox != nullptr) {
        adrPokemon currPoke = currBox->firstPokemon;
        while (currPoke != nullptr) {
            if (currPoke->info.namaPokemon == nama) {
                cout << "  [" << currBox->namaBox << " (ID:" << currBox->idBox << ")] ID: "
                     << currPoke->info.idPokemon << " | " << currPoke->info.namaPokemon
                     << " (" << currPoke->info.tipe << ") Lv." << currPoke->info.level << endl;
                found = true;
            }
            currPoke = currPoke->next;
        }
        currBox = currBox->next;
    }
    if (!found) {
        cout << "  Tidak ditemukan di PC Storage." << endl;
    }
}

void printBox(adrBox B) {
    if (B == nullptr) return;
    cout << B->namaBox << " (ID:" << B->idBox << ") [" << B->jumlahIsi << "/" << B->kapasitas << "]";
    if (B->jumlahIsi == 0) {
        cout << " (kosong)" << endl;
        return;
    }
    cout << endl;
    adrPokemon curr = B->firstPokemon;
    while (curr != nullptr) {
        cout << "  |-- [" << curr->info.idPokemon << "] " << curr->info.namaPokemon
             << " (" << curr->info.tipe << ") Lv " << curr->info.level
             << " | HP " << curr->info.hpSekarang << "/" << curr->info.hpMax << endl;
        curr = curr->next;
    }
}

void printAllBox(ListBox LB) {
    cout << "\n=== PC STORAGE ===" << endl;
    adrBox curr = LB.first;
    if (curr == nullptr) {
        cout << "(Tidak ada Box)" << endl;
        return;
    }
    while (curr != nullptr) {
        printBox(curr);
        curr = curr->next;
    }
}

bool isIdExistGlobal(ListParty LP, ListBox LB, int id) {
    if (findPartyByID(LP, id) != nullptr) return true;
    adrBox curr = LB.first;
    while (curr != nullptr) {
        if (findPokemonInBox(curr, id) != nullptr) return true;
        curr = curr->next;
    }
    return false;
}
