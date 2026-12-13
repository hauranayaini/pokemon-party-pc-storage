# Replikasi Mekanik Game: Pokémon FireRed/LeafGreen (Party Management & PC Storage)

Implementasi Tugas Besar Struktur Data - Kelompok 10 (S1 Sains Data, Telkom University Purwokerto).

## Struktur Data
1. **Party**: Doubly Linked List (`party.h`, `party.cpp`) dengan kapasitas maksimal 6 Pokémon.
2. **PC Storage**: Multi Linked List (`pc_storage.h`, `pc_storage.cpp`) dengan parent berupa Box dan child berupa daftar Pokémon.
3. **Subprogram Mekanik**: Logika penangkapan, deposit, withdraw, penukaran posisi party, release, heal, dan naik level (`mekanik.h`, `mekanik.cpp`).

## Cara Compile dan Menjalankan di Terminal
Buka terminal di dalam folder `PokemonStorage`, lalu jalankan:

```bash
g++ main.cpp party.cpp pc_storage.cpp mekanik.cpp -o pokemon_app
./pokemon_app
```

*(Untuk PowerShell/CMD di Windows, jalankan `pokemon_app.exe` setelah proses compile selesai.)*
