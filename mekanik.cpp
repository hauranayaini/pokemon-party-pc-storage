#include "mekanik.h"
#include <iostream>
#include <utility>

bool bolehDeposit(ListParty LP) {
    return LP.jumlahParty > 1;
}

adrBox cariBoxKosong(ListBox LB) {
    adrBox curr = LB.first;
    while (curr != nullptr) {
        if (curr->jumlahIsi < curr->kapasitas) return curr;
        curr = curr->next;
    }
    return nullptr;
}

void tangkapPokemon(ListParty &LP, ListBox &LB, Pokemon P) {
    if (LP.jumlahParty < 6) {
        adrParty node = alokasiParty(P);
        insertLastParty(LP, node);
        cout << "Berhasil! " << P.namaPokemon << " masuk ke Party (Slot " << LP.jumlahParty << ")." << endl;
    } else {
        adrBox targetBox = cariBoxKosong(LB);
        if (targetBox != nullptr) {
            insertPokemonToBox(targetBox, P);
            cout << "Party penuh (6/6)! " << P.namaPokemon << " otomatis dikirim ke "
                 << targetBox->namaBox << "." << endl;
        } else {
            cout << "Penangkapan gagal: Party penuh dan semua Box di PC Storage penuh!" << endl;
        }
    }
}

void depositPokemon(ListParty &LP, ListBox &LB, int slotParty, int idBox) {
    adrParty targetPoke = findPartyBySlot(LP, slotParty);
    if (targetPoke == nullptr) {
        cout << "Deposit gagal: Slot party tidak valid." << endl;
        return;
    }
    if (!bolehDeposit(LP)) {
        cout << "Deposit gagal: " << targetPoke->info.namaPokemon
             << " adalah satu-satunya Pokemon di party." << endl;
        return;
    }
    adrBox targetBox = findBox(LB, idBox);
    if (targetBox == nullptr) {
        cout << "Deposit gagal: Box tidak ditemukan." << endl;
        return;
    }
    if (targetBox->jumlahIsi >= targetBox->kapasitas) {
        cout << "Deposit gagal: " << targetBox->namaBox << " sudah penuh." << endl;
        return;
    }

    Pokemon data = targetPoke->info;
    deleteParty(LP, targetPoke);
    dealokasiParty(targetPoke);
    insertPokemonToBox(targetBox, data);
    cout << "Deposit berhasil: " << data.namaPokemon << " dipindahkan ke " << targetBox->namaBox << "." << endl;
}

void withdrawPokemon(ListParty &LP, ListBox &LB, int idBox, int idPokemon) {
    if (LP.jumlahParty >= 6) {
        cout << "Withdraw gagal: party sudah penuh (6/6)." << endl;
        return;
    }
    adrBox targetBox = findBox(LB, idBox);
    if (targetBox == nullptr) {
        cout << "Withdraw gagal: Box tidak ditemukan." << endl;
        return;
    }
    Pokemon data;
    if (!deletePokemonFromBox(targetBox, idPokemon, data)) {
        cout << "Withdraw gagal: Pokemon dengan ID tersebut tidak ada di " << targetBox->namaBox << "." << endl;
        return;
    }
    adrParty node = alokasiParty(data);
    insertLastParty(LP, node);
    cout << "Withdraw berhasil: " << data.namaPokemon << " masuk ke Party." << endl;
}

void tukarPosisiParty(ListParty &LP, int slot1, int slot2) {
    if (slot1 == slot2) {
        cout << "Slot sama, tidak ada perubahan." << endl;
        return;
    }
    if (slot1 > slot2) swap(slot1, slot2);

    adrParty A = findPartyBySlot(LP, slot1);
    adrParty B = findPartyBySlot(LP, slot2);
    if (A == nullptr || B == nullptr) {
        cout << "Tukar posisi gagal: Nomor slot tidak valid." << endl;
        return;
    }

    cout << "Sebelum: ";
    printChainParty(LP);

    // Manipulasi pointer Doubly Linked List (termasuk penanganan kasus bersebelahan)
    if (A->next == B) {
        adrParty prevA = A->prev;
        adrParty nextB = B->next;

        if (prevA != nullptr) prevA->next = B; else LP.first = B;
        if (nextB != nullptr) nextB->prev = A; else LP.last = A;

        B->prev = prevA;
        B->next = A;
        A->prev = B;
        A->next = nextB;
    } else {
        adrParty prevA = A->prev;
        adrParty nextA = A->next;
        adrParty prevB = B->prev;
        adrParty nextB = B->next;

        if (prevA != nullptr) prevA->next = B; else LP.first = B;
        if (nextA != nullptr) nextA->prev = B;
        if (prevB != nullptr) prevB->next = A;
        if (nextB != nullptr) nextB->prev = A; else LP.last = A;

        A->prev = prevB;
        A->next = nextB;
        B->prev = prevA;
        B->next = nextA;
    }

    cout << "Tukar posisi slot " << slot1 << " dan slot " << slot2 << " berhasil." << endl;
    cout << "Sesudah: ";
    printChainParty(LP);
    cout << "Lead sekarang: " << LP.first->info.namaPokemon << endl;
}

void lepasPokemonParty(ListParty &LP, int slotParty) {
    adrParty target = findPartyBySlot(LP, slotParty);
    if (target == nullptr) {
        cout << "Gagal: Slot tidak valid." << endl;
        return;
    }
    if (!bolehDeposit(LP)) {
        cout << "Gagal: " << target->info.namaPokemon << " adalah satu-satunya Pokemon di party." << endl;
        return;
    }
    string nama = target->info.namaPokemon;
    deleteParty(LP, target);
    dealokasiParty(target);
    cout << nama << " telah dilepaskan ke alam liar." << endl;
}

void lepasPokemonBox(ListBox &LB, int idBox, int idPokemon) {
    adrBox targetBox = findBox(LB, idBox);
    if (targetBox == nullptr) {
        cout << "Gagal: Box tidak ditemukan." << endl;
        return;
    }
    Pokemon data;
    if (deletePokemonFromBox(targetBox, idPokemon, data)) {
        cout << data.namaPokemon << " dilepaskan dari " << targetBox->namaBox << "." << endl;
    } else {
        cout << "Gagal: Pokemon tidak ditemukan di Box tersebut." << endl;
    }
}

void healParty(ListParty &LP) {
    adrParty curr = LP.first;
    while (curr != nullptr) {
        curr->info.hpSekarang = curr->info.hpMax;
        curr->info.pingsan = false;
        curr = curr->next;
    }
    cout << "Seluruh Pokemon di Party telah dipulihkan HP-nya!" << endl;
}

void naikkanLevelParty(ListParty &LP, int slotParty) {
    adrParty target = findPartyBySlot(LP, slotParty);
    if (target == nullptr) {
        cout << "Gagal: Slot tidak valid." << endl;
        return;
    }
    target->info.level++;
    target->info.hpMax += 4;
    target->info.hpSekarang = target->info.hpMax;
    cout << target->info.namaPokemon << " naik ke Level " << target->info.level
         << " (HP Max: " << target->info.hpMax << ")!" << endl;
}
