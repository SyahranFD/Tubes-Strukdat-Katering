#ifndef TREE_H_INCLUDED
#define TREE_H_INCLUDED

#include <iostream>
#include "mll.h" //nanti ganti aja
using namespace std;

typedef struct ElmResep *adrResep; //ke mll

struct InfoBiayaResep {
    int estimasiBiaya;
    string idResep;
    string namaResep;
    adrResep pResep;     //ke mll
};

typedef struct NodeTree *adrNode;

struct NodeTree {
    InfoBiayaResep info;
    adrNode left;
    adrNode right;
};

struct BinTree {
    adrNode root;
};

// primitif
void createTree(BinTree &T);
adrNode alokasiNode(InfoBiayaResep x);
void insertNode(adrNode &root, adrNode p);
adrNode searchNode(adrNode root, int biaya, string idResep);
void deleteNode(adrNode &root, int biaya, string idResep);

// tranversal
void inOrder(adrNode root);
void preOrder(adrNode root);
void postOrder(adrNode root);

// properti
adrNode nilaiMin(adrNode root);
adrNode nilaiMax(adrNode root);
int tinggiTree(adrNode root);
int jumlahNode(adrNode root);
void cetakDuplikatHarga(adrNode root, adrNode targetNode, bool &adaDuplikat););
void tampilkanMinMax(adrNode root);
void tampilkanStatistikTree(adrNode root);

// bagian sinkron sama mll
void bangunPohonBiaya(ListResep L1, BinTree &T);
void perbaruiNodeResep(BinTree &T, int biayaLama, InfoBiayaResep dataBaru);
void cariRentangBiaya(adrNode root, int minBiaya, int maxBiaya);

//integrasi menu
void menuPohonBiaya(ListResep L1, BinTree &T);
void menuCariAnggaran(BinTree T);

#endif // TREE_H_INCLUDED
