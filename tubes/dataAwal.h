#ifndef DATAAWAL_H_INCLUDED
#define DATAAWAL_H_INCLUDED

#include <iostream>
#include <string>
#include "katering.h"

using namespace std;

void tambahDataBahan(ListBahan &LB, string kode, string nama, string kategori, string satuan, int harga, float stok);
/* I.S. kode belum dipakai
   F.S. bahan baru berada di awal list bahan */

adrResep tambahDataResep(ListResep &LR, string kode, string nama, string kategori);
/* I.S. kode belum dipakai
   F.S. resep baru berada di akhir list resep dan alamatnya dikembalikan */

void dataAwal(ListBahan &LB, ListResep &LR);
/* I.S. list bahan dan list resep kosong
   F.S. list berisi data awal beserta relasinya */

#endif
