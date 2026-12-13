#include <iostream>
#include "party.h"
#include "pc_storage.h"
#include "mekanik.h"

using namespace std;

void initDataAwal(ListParty &LP, ListBox &LB) {
    // Inisialisasi 3 Box (kapasitas 5 per Box sesuai Bab II)
    insertBox(LB, alokasiBox(1, "Box 1", 5));
    insertBox(LB, alokasiBox(2, "Box 2", 5));
    insertBox(LB, alokasiBox(3, "Box 3", 5));

    // Data awal Party (sesuai Bab III)
    insertLastParty(LP, alokasiParty({1, "Charmander", "Fire", 8, 30, 30, false}));
    insertLastParty(LP, alokasiParty({2, "Pidgey", "Flying", 5, 22, 22, false}));
    insertLastParty(LP, alokasiParty({3, "Rattata", "Normal", 3, 18, 18, false}));

    // Data awal PC Storage
    insertPokemonToBox(findBox(LB, 1), {4, "Zubat", "Poison", 6, 20, 20, false});
    insertPokemonToBox(findBox(LB, 1), {5, "Caterpie", "Bug", 4, 16, 16, false});
    insertPokemonToBox(findBox(LB, 3), {6, "Geodude", "Rock", 7, 25, 25, false});
}

void menuParty(ListParty &LP, ListBox &LB) {
    int pil;
    do {
        cout << "\n=== Party ===" << endl;
        cout << "1. Lihat Party (depan -> belakang)" << endl;
        cout << "2. Lihat Party (belakang -> depan)" << endl;
        cout << "3. Tukar Posisi Pokemon" << endl;
        cout << "4. Simpan Pokemon ke Box (Deposit)" << endl;
        cout << "5. Lepas Pokemon (Release)" << endl;
        cout << "6. Naikkan Level Pokemon" << endl;
        cout << "7. Heal Semua Pokemon" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilih: ";
        cin >> pil;

        if (pil == 1) {
            printPartyForward(LP);
        } else if (pil == 2) {
            printPartyBackward(LP);
        } else if (pil == 3) {
            printPartyForward(LP);
            int s1, s2;
            cout << "Masukkan slot pertama: "; cin >> s1;
            cout << "Masukkan slot kedua: "; cin >> s2;
            tukarPosisiParty(LP, s1, s2);
        } else if (pil == 4) {
            printPartyForward(LP);
            printAllBox(LB);
            int slot, idBox;
            cout << "Pilih slot party yang akan disimpan: "; cin >> slot;
            cout << "Pilih ID Box tujuan: "; cin >> idBox;
            depositPokemon(LP, LB, slot, idBox);
        } else if (pil == 5) {
            printPartyForward(LP);
            int slot;
            char konfirm;
            cout << "Pilih slot party yang akan dilepas: "; cin >> slot;
            cout << "Yakin ingin melepaskan secara permanen? (y/n): "; cin >> konfirm;
            if (konfirm == 'y' || konfirm == 'Y') {
                lepasPokemonParty(LP, slot);
            }
        } else if (pil == 6) {
            printPartyForward(LP);
            int slot;
            cout << "Pilih slot party untuk naik level: "; cin >> slot;
            naikkanLevelParty(LP, slot);
        } else if (pil == 7) {
            healParty(LP);
        }
    } while (pil != 0);
}

void menuPCStorage(ListParty &LP, ListBox &LB) {
    int pil;
    do {
        cout << "\n=== PC Storage ===" << endl;
        cout << "1. Lihat Semua Box" << endl;
        cout << "2. Lihat Isi Box" << endl;
        cout << "3. Ambil Pokemon ke Party (Withdraw)" << endl;
        cout << "4. Tambah Box" << endl;
        cout << "5. Hapus Box Kosong" << endl;
        cout << "6. Lepas Pokemon dari Box" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilih: ";
        cin >> pil;

        if (pil == 1) {
            printAllBox(LB);
        } else if (pil == 2) {
            int idBox;
            cout << "Masukkan ID Box: "; cin >> idBox;
            adrBox B = findBox(LB, idBox);
            if (B != nullptr) printBox(B);
            else cout << "Box tidak ditemukan." << endl;
        } else if (pil == 3) {
            printAllBox(LB);
            int idBox, idPoke;
            cout << "Pilih ID Box asal: "; cin >> idBox;
            cout << "Pilih ID Pokemon yang diambil: "; cin >> idPoke;
            withdrawPokemon(LP, LB, idBox, idPoke);
        } else if (pil == 4) {
            int idBox, kap;
            string nama;
            cout << "ID Box baru: "; cin >> idBox;
            if (findBox(LB, idBox) != nullptr) {
                cout << "ID Box sudah dipakai!" << endl;
            } else {
                cout << "Nama Box (tanpa spasi, misal Box4): "; cin >> nama;
                cout << "Kapasitas Box: "; cin >> kap;
                insertBox(LB, alokasiBox(idBox, nama, kap));
                cout << "Box baru berhasil ditambahkan." << endl;
            }
        } else if (pil == 5) {
            int idBox;
            cout << "ID Box kosong yang akan dihapus: "; cin >> idBox;
            if (deleteBox(LB, idBox)) {
                cout << "Box berhasil dihapus." << endl;
            }
        } else if (pil == 6) {
            printAllBox(LB);
            int idBox, idPoke;
            char konfirm;
            cout << "Pilih ID Box: "; cin >> idBox;
            cout << "Pilih ID Pokemon: "; cin >> idPoke;
            cout << "Yakin ingin melepaskan secara permanen? (y/n): "; cin >> konfirm;
            if (konfirm == 'y' || konfirm == 'Y') {
                lepasPokemonBox(LB, idBox, idPoke);
            }
        }
    } while (pil != 0);
}

int main() {
    ListParty LP;
    ListBox LB;
    createListParty(LP);
    createListBox(LB);
    initDataAwal(LP, LB);

    int pilihan;
    do {
        cout << "\n=== Pokemon Party & PC Storage ===" << endl;
        cout << "1. Kelola Party" << endl;
        cout << "2. Kelola PC Storage" << endl;
        cout << "3. Tangkap Pokemon" << endl;
        cout << "4. Cari Pokemon" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilih menu: ";
        cin >> pilihan;

        if (pilihan == 1) {
            menuParty(LP, LB);
        } else if (pilihan == 2) {
            menuPCStorage(LP, LB);
        } else if (pilihan == 3) {
            Pokemon P;
            cout << "\n--- Tangkap Pokemon Baru ---" << endl;
            cout << "ID Pokemon (unik): "; cin >> P.idPokemon;
            if (isIdExistGlobal(LP, LB, P.idPokemon)) {
                cout << "Gagal: ID Pokemon sudah ada di Party atau PC Storage!" << endl;
            } else {
                cout << "Nama spesies: "; cin >> P.namaPokemon;
                cout << "Tipe: "; cin >> P.tipe;
                cout << "Level: "; cin >> P.level;
                cout << "HP Max: "; cin >> P.hpMax;
                P.hpSekarang = P.hpMax;
                P.pingsan = false;
                tangkapPokemon(LP, LB, P);
            }
        } else if (pilihan == 4) {
            string cariNama;
            cout << "Masukkan nama Pokemon yang dicari: ";
            cin >> cariNama;
            cout << "Hasil pencarian untuk '" << cariNama << "':" << endl;
            findPartyByNama(LP, cariNama);
            findPokemonAllBox(LB, cariNama);
        }
    } while (pilihan != 0);

    cout << "Program selesai." << endl;
    return 0;
}
