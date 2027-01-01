#ifndef TREE_H_INCLUDED
#define TREE_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

typedef struct elmResep *adrResep;
typedef struct nodeBST *adrNode;

struct nodeBST {
    float key;
    adrResep resep;
    adrNode left;
    adrNode right;
};

void createTree(adrNode &root);
/* I.S. sembarang
   F.S. terbentuk tree kosong */

adrNode alokasiNode(adrResep R);
/* I.S. R terdefinisi
   F.S. mengembalikan node baru dengan key estimasi biaya R, left dan right bernilai nullptr */

void insertNode(adrNode &root, adrNode P);
/* I.S. tree mungkin kosong, P terdefinisi
   F.S. P masuk ke tree, key yang lebih kecil di kiri, key sama atau lebih besar di kanan */

adrNode searchNode(adrNode root, float key, string kodeResep);
/* I.S. tree mungkin kosong
   F.S. mengembalikan node dengan key dan kode resep yang dicari, atau nullptr jika tidak ada */

void deleteNode(adrNode &root, float key, string kodeResep);
/* I.S. tree mungkin kosong
   F.S. node dengan key dan kode resep tersebut dihapus, data resep tetap ada */

void tampilNode(adrNode P);
/* I.S. P terdefinisi
   F.S. menampilkan kode, nama, dan biaya resep pada node P */

void inOrder(adrNode root);
/* I.S. tree mungkin kosong
   F.S. menampilkan semua node dengan urutan kiri, root, kanan */

void preOrder(adrNode root);
/* I.S. tree mungkin kosong
   F.S. menampilkan semua node dengan urutan root, kiri, kanan */

void postOrder(adrNode root);
/* I.S. tree mungkin kosong
   F.S. menampilkan semua node dengan urutan kiri, kanan, root */

adrNode nilaiMin(adrNode root);
/* I.S. tree mungkin kosong
   F.S. mengembalikan node dengan key terkecil, atau nullptr jika tree kosong */

adrNode nilaiMax(adrNode root);
/* I.S. tree mungkin kosong
   F.S. mengembalikan node dengan key terbesar, atau nullptr jika tree kosong */

int tinggiTree(adrNode root);
/* I.S. tree mungkin kosong
   F.S. mengembalikan tinggi tree dalam jumlah tingkat, tree kosong bernilai 0 */

int jumlahNode(adrNode root);
/* I.S. tree mungkin kosong
   F.S. mengembalikan jumlah node pada tree */

void cariRentangBiaya(adrNode root, float bawah, float atas);
/* I.S. tree mungkin kosong, bawah tidak lebih besar dari atas
   F.S. menampilkan resep berbiaya bawah sampai atas, terurut dari yang termurah */

#endif
