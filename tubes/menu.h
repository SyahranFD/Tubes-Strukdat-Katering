#ifndef MENU_H_INCLUDED
#define MENU_H_INCLUDED

#include <iostream>
#include <string>
#include "katering.h"

using namespace std;

string rapikan(string s);
/* I.S. s sembarang
   F.S. mengembalikan s tanpa spasi di awal dan di akhir */

string hurufBesar(string s);
/* I.S. s sembarang
   F.S. mengembalikan s dalam huruf besar */

string hurufAwalBesar(string s);
/* I.S. s sembarang
   F.S. mengembalikan s dengan huruf besar di awal setiap kata */

string bacaTeks(string label);
/* I.S. sembarang
   F.S. mengembalikan teks tidak kosong yang diketik pengguna */

bool ubahAngka(string s, bool bulat, double &nilai);
/* I.S. s sembarang
   F.S. mengembalikan true dan mengisi nilai jika s berupa angka yang sah */

double bacaAngka(string label, double minimum, double maksimum, bool bulat);
/* I.S. sembarang
   F.S. mengembalikan angka dari pengguna dalam batas minimum sampai maksimum */

int bacaPilihan(int maksimum);
/* I.S. menu sudah ditampilkan
   F.S. mengembalikan pilihan 0 sampai maksimum, atau -1 jika tidak valid */

void tungguEnter();
/* I.S. hasil sudah ditampilkan
   F.S. program menunggu pengguna menekan Enter */

bool yakin(string tanya);
/* I.S. sembarang
   F.S. mengembalikan true jika pengguna menjawab y */

bool kodeSah(string kode, char awalan);
/* I.S. sembarang
   F.S. mengembalikan true jika kode berupa awalan diikuti 2 angka */

string susunKode(char awalan, int nomor);
/* I.S. nomor dari 1 sampai 99
   F.S. mengembalikan kode berupa awalan dan nomor 2 angka */

string bacaKodeResep(ListResep LR);
/* I.S. list resep mungkin kosong
   F.S. mengembalikan kode resep yang belum dipakai, atau 0 jika dibatalkan */

string bacaKodeBahan(ListBahan LB);
/* I.S. list bahan mungkin kosong
   F.S. mengembalikan kode bahan yang belum dipakai, atau 0 jika dibatalkan */

adrResep pilihResep(ListResep LR);
/* I.S. list resep mungkin kosong
   F.S. mengembalikan alamat resep yang dipilih, atau nullptr jika dibatalkan */

adrBahan pilihBahan(ListBahan LB);
/* I.S. list bahan mungkin kosong
   F.S. mengembalikan alamat bahan yang dipilih, atau nullptr jika dibatalkan */

bool adaPesananResep(ListPesanan LP, adrResep R);
/* I.S. list pesanan mungkin kosong, R terdefinisi
   F.S. mengembalikan true jika R ada di list pesanan */

void tambahResep(ListResep &LR, adrNode &root);
/* I.S. list resep mungkin kosong
   F.S. resep baru masuk ke list resep dan tree jika kodenya belum dipakai */

void kelolaResep(ListResep &LR, ListPesanan LP, adrNode &root);
/* I.S. sembarang
   F.S. menjalankan menu kelola resep sampai pengguna memilih kembali */

void tambahBahan(ListBahan &LB, ListResep LR);
/* I.S. list bahan mungkin kosong
   F.S. bahan baru masuk ke list bahan jika kodenya belum dipakai */

void kelolaBahan(ListBahan &LB, ListResep LR, adrNode &root);
/* I.S. sembarang
   F.S. menjalankan menu kelola bahan sampai pengguna memilih kembali */

void isiBahanResep(ListBahan LB, adrResep R, adrNode &root);
/* I.S. R terdefinisi, list bahan mungkin kosong
   F.S. bahan yang dipilih masuk ke resep R sampai pengguna mengetik 0 */

void kelolaTakaran(ListBahan LB, ListResep LR, adrNode &root);
/* I.S. sembarang
   F.S. menjalankan menu kelola takaran sampai pengguna memilih kembali */

void cariNodeBiaya(ListResep LR, adrNode root);
/* I.S. tree tidak kosong
   F.S. menampilkan node resep yang dipilih beserta anak kiri dan kanannya */

void menuPohonBiaya(ListResep LR, adrNode root);
/* I.S. tree mungkin kosong
   F.S. menjalankan menu pohon biaya sampai pengguna memilih kembali */

void menuMasak(ListResep LR);
/* I.S. list resep mungkin kosong
   F.S. resep yang dipilih dimasak jika stoknya cukup */

void menuCariAnggaran(ListResep LR, adrNode root);
/* I.S. tree mungkin kosong
   F.S. menampilkan resep dalam rentang anggaran yang dimasukkan */

void menuLaporan(ListBahan LB, ListResep LR);
/* I.S. sembarang
   F.S. menampilkan bahan terbanyak dan resep yang tidak dapat dimasak */

void menuBelanja(ListBahan LB, ListResep LR, ListPesanan &LP);
/* I.S. sembarang
   F.S. menjalankan menu daftar belanja sampai pengguna memilih kembali */

#endif
