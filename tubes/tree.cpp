#include "tree.h"

using namespace std;

// --- PRIMITIF ---

void createTree(BinTree &T) {
    T.root = nullptr;
}

adrNode alokasiNode(InfoBiayaResep x) {
    adrNode p = new NodeTree;
    p->info = x;
    p->left = nullptr;
    p->right = nullptr;
    return p;
}

void insertNode(adrNode &root, adrNode p) {
    if (p == nullptr) {
        return;
    }

    if (root == nullptr) {
        root = p;
    } else if (p->info.estimasiBiaya < root->info.estimasiBiaya) {
        insertNode(root->left, p);
    } else {
        insertNode(root->right, p);
    }
}

adrNode searchNode(adrNode root, int biaya, string idResep) {
    if (root == nullptr) {
        return nullptr;
    }

    if (root->info.estimasiBiaya == biaya && root->info.idResep == idResep) {
        return root;
    } else if (biaya < root->info.estimasiBiaya) {
        return searchNode(root->left, biaya, idResep);
    } else {
        return searchNode(root->right, biaya, idResep);
    }
}

void deleteNode(adrNode &root, int biaya, string idResep) {
    if (root == nullptr) {
        return;
    }

    if (biaya < root->info.estimasiBiaya) {
        deleteNode(root->left, biaya, idResep);
    } else if (biaya > root->info.estimasiBiaya) {
        deleteNode(root->right, biaya, idResep);
    } else {
        // key nya kan harga, terus id nya sama atau ngga
        if (root->info.idResep != idResep) {
            deleteNode(root->right, biaya, idResep);
        } else {
            // leaf
            if (root->left == nullptr && root->right == nullptr) {
                adrNode temp = root;
                root = nullptr;
                delete temp;
            }
            // child kanan
            else if (root->left == nullptr) {
                adrNode temp = root;
                root = root->right;
                delete temp;
            }
            // child kiri
            else if (root->right == nullptr) {
                adrNode temp = root;
                root = root->left;
                delete temp;
            }
            // child kanan kiri
            else {
                adrNode succ = nilaiMin(root->right);
                root->info = succ->info;
                deleteNode(root->right, succ->info.estimasiBiaya, succ->info.idResep);
            }
        }
    }
}

// --- TRANVERSAL ---

void inOrder(adrNode root) {
    if (root != nullptr) {
        inOrder(root->left);
        cout << "[" << root->info.idResep << "] "
             << root->info.namaResep << " - Rp"
             << root->info.estimasiBiaya << "\n";
        inOrder(root->right);
    }
}

void preOrder(adrNode root) {
    if (root != nullptr) {
        cout << "[" << root->info.idResep << "] "
             << root->info.namaResep << " - Rp"
             << root->info.estimasiBiaya << "\n";
        preOrder(root->left);
        preOrder(root->right);
    }
}

void postOrder(adrNode root) {
    if (root != nullptr) {
        postOrder(root->left);
        postOrder(root->right);
        cout << "[" << root->info.idResep << "] "
             << root->info.namaResep << " - Rp"
             << root->info.estimasiBiaya << "\n";
    }
}

// --- PROPERTI ---

adrNode nilaiMin(adrNode root) {
    if (root == nullptr) {
        return nullptr;
    }
    while (root->left != nullptr) {
        root = root->left;
    }
    return root;
}

adrNode nilaiMax(adrNode root) {
    if (root == nullptr) {
        return nullptr;
    }
    while (root->right != nullptr) {
        root = root->right;
    }
    return root;
}

int tinggiTree(adrNode root) {
    if (root == nullptr) {
        return 0; // Pohon kosong = 0 (ubah ke -1 jika memakai aturan tinggi edge)
    }
    int kiri = tinggiTree(root->left);
    int kanan = tinggiTree(root->right);
    return 1 + max(kiri, kanan);
}

int jumlahNode(adrNode root) {
    if (root == nullptr) {
        return 0;
    }
    return 1 + jumlahNode(root->left) + jumlahNode(root->right);
}

void cetakDuplikatHarga(adrNode root, adrNode targetNode, bool &adaDuplikat) {
    if (root == nullptr || targetNode == nullptr) {
        return;
    }

    if (root->info.estimasiBiaya > targetNode->info.estimasiBiaya) {
        cetakDuplikatHarga(root->left, targetNode, adaDuplikat);
    } else if (root->info.estimasiBiaya < targetNode->info.estimasiBiaya) {
        cetakDuplikatHarga(root->right, targetNode, adaDuplikat);
    } else {
        // harga sama
        if (root != targetNode) {
            cout << "  - [" << root->info.idResep << "] "
                 << root->info.namaResep << " - Rp"
                 << root->info.estimasiBiaya << "\n";
            adaDuplikat = true;
        }
        cetakDuplikatHarga(root->left, targetNode, adaDuplikat);
        cetakDuplikatHarga(root->right, targetNode, adaDuplikat);
    }
}

void tampilkanMinMax(adrNode root) {
    adrNode minN = nilaiMin(root);
    adrNode maxN = nilaiMax(root);

    if (minN != nullptr && maxN != nullptr) {
        // min asli (secara pohon)
        cout << "Termurah (Node Min Tree) : [" << minN->info.idResep << "] "
             << minN->info.namaResep << " - Rp"
             << minN->info.estimasiBiaya << "\n\n";
        // cek duplikat min by harga sama (secara harga bukan pohon)
        cout << "Duplikat Harga Termurah  :\n";
        bool adaDuplikatMin = false;
        cetakDuplikatHarga(root, minN, adaDuplikatMin);
        if (!adaDuplikatMin) {
            cout << "  (Tidak ada duplikat harga)\n";
        }

        cout << "\n---------------------------------------------\n";

        // max asli (secara pohon)
        cout << "Termahal (Node Max Tree) : [" << maxN->info.idResep << "] "
             << maxN->info.namaResep << " - Rp"
             << maxN->info.estimasiBiaya << "\n\n";
        // cek duplikat max by harga sama (secara harga bukan pohon)
        cout << "Duplikat Harga Termahal  :\n";
        bool adaDuplikatMax = false;
        cetakDuplikatHarga(root, maxN, adaDuplikatMax);
        if (!adaDuplikatMax) {
            cout << "  (Tidak ada duplikat harga)\n";
        }
    } else {
        cout << "Pohon biaya masih kosong.\n";
    }
}

void tampilkanStatistikTree(adrNode root) {
    cout << "Tinggi Pohon : " << tinggiTree(root) << "\n";
    cout << "Jumlah Node  : " << jumlahNode(root) << "\n";
}

// --- SINKRONISASI MLL ---

void hapusSemuaNode(adrNode &root) {
    if (root != nullptr) {
        hapusSemuaNode(root->left);
        hapusSemuaNode(root->right);
        delete root;
        root = nullptr;
    }
}

void bangunPohonBiaya(ListResep L1, BinTree &T) {
    hapusSemuaNode(T.root);

    /* Nanti setelah merge dengan mll.h milik Anggota 1, uncomment blok ini:
    adrResep P = L1.first;
    while (P != nullptr) {
        InfoBiayaResep data;
        data.estimasiBiaya = hitungBiaya(P);
        data.idResep = P->info.kodeResep;
        data.namaResep = P->info.namaMasakan;
        data.pResep = P;

        adrNode nodeBaru = alokasiNode(data);
        insertNode(T.root, nodeBaru);
        P = P->next;
    }
    */
    cout << "Pohon biaya berhasil disinkronkan.\n";
}

void perbaruiNodeResep(BinTree &T, int biayaLama, InfoBiayaResep dataBaru) {
    deleteNode(T.root, biayaLama, dataBaru.idResep);
    adrNode p = alokasiNode(dataBaru);
    insertNode(T.root, p);
}

void cariRentangBiaya(adrNode root, int minBiaya, int maxBiaya) {
    if (root == nullptr) {
        return;
    }

    // cari memenuhi min
    if (root->info.estimasiBiaya > minBiaya) {
        cariRentangBiaya(root->left, minBiaya, maxBiaya);
    }

    // return yang memenuhi range
    if (root->info.estimasiBiaya >= minBiaya && root->info.estimasiBiaya <= maxBiaya) {
        cout << "[" << root->info.idResep << "] "
             << root->info.namaResep << " - Rp"
             << root->info.estimasiBiaya << "\n";
    }

    // Telusuri child kanan misal parent udah ngga memenuhi soalnya kan siapa tau child kanan lbih besarnya dari parent itu memenuhi range
    if (root->info.estimasiBiaya <= maxBiaya) {
        cariRentangBiaya(root->right, minBiaya, maxBiaya);
    }
}
