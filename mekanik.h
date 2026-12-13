#ifndef MEKANIK_H
#define MEKANIK_H

#include "party.h"
#include "pc_storage.h"

bool bolehDeposit(ListParty LP);
adrBox cariBoxKosong(ListBox LB);
void tangkapPokemon(ListParty &LP, ListBox &LB, Pokemon P);
void depositPokemon(ListParty &LP, ListBox &LB, int slotParty, int idBox);
void withdrawPokemon(ListParty &LP, ListBox &LB, int idBox, int idPokemon);
void tukarPosisiParty(ListParty &LP, int slot1, int slot2);
void lepasPokemonParty(ListParty &LP, int slotParty);
void lepasPokemonBox(ListBox &LB, int idBox, int idPokemon);
void healParty(ListParty &LP);
void naikkanLevelParty(ListParty &LP, int slotParty);

#endif
