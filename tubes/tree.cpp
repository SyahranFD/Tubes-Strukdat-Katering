#include "katering.h"

using namespace std;

/* REZA FAHRI AFIDAN */
void createTree(adrNode &root) {
    root = nullptr;
}

/* REZA FAHRI AFIDAN */
adrNode alokasiNode(adrResep R) {
    adrNode P = new nodeBST;
    P->key = R->info.estimasiBiaya;
    P->resep = R;
    P->left = nullptr;
    P->right = nullptr;
    return P;
}

/* REZA FAHRI AFIDAN */
void insertNode(adrNode &root, adrNode P) {
    if (root == nullptr) {
        root = P;
    } else if (P->key < root->key) {
        insertNode(root->left, P);
    } else {
        insertNode(root->right, P);
    }
}

/* REZA FAHRI AFIDAN */
adrNode searchNode(adrNode root, float key, string kodeResep) {
    if (root == nullptr) {
        return nullptr;
    } else if (key < root->key) {
        return searchNode(root->left, key, kodeResep);
    } else if (key == root->key && root->resep->info.kodeResep == kodeResep) {
        return root;
    } else {
        return searchNode(root->right, key, kodeResep);
    }
}

/* REZA FAHRI AFIDAN */
void deleteNode(adrNode &root, float key, string kodeResep) {
    if (root != nullptr) {
        if (key < root->key) {
            deleteNode(root->left, key, kodeResep);
        } else if (key > root->key || root->resep->info.kodeResep != kodeResep) {
            deleteNode(root->right, key, kodeResep);
        } else if (root->left != nullptr && root->right != nullptr) {
            // dua anak: diganti successor agar key kembar tetap di kanan
            adrNode S = nilaiMin(root->right);
            root->key = S->key;
            root->resep = S->resep;
            deleteNode(root->right, S->key, S->resep->info.kodeResep);
        } else {
            adrNode P = root;
            if (root->left != nullptr) {
                root = root->left;
            } else {
                root = root->right;
            }
            delete P;
        }
    }
}

/* REZA FAHRI AFIDAN */
void tampilNode(adrNode P) {
    tampilBarisResep(P->resep);
}

/* REZA FAHRI AFIDAN */
void inOrder(adrNode root) {
    if (root != nullptr) {
        inOrder(root->left);
        tampilNode(root);
        inOrder(root->right);
    }
}

/* REZA FAHRI AFIDAN */
void preOrder(adrNode root) {
    if (root != nullptr) {
        tampilNode(root);
        preOrder(root->left);
        preOrder(root->right);
    }
}

/* REZA FAHRI AFIDAN */
void postOrder(adrNode root) {
    if (root != nullptr) {
        postOrder(root->left);
        postOrder(root->right);
        tampilNode(root);
    }
}

/* REZA FAHRI AFIDAN */
adrNode nilaiMin(adrNode root) {
    if (root != nullptr) {
        while (root->left != nullptr) {
            root = root->left;
        }
    }
    return root;
}

/* REZA FAHRI AFIDAN */
adrNode nilaiMax(adrNode root) {
    if (root != nullptr) {
        while (root->right != nullptr) {
            root = root->right;
        }
    }
    return root;
}

/* REZA FAHRI AFIDAN */
int tinggiTree(adrNode root) {
    if (root == nullptr) {
        return 0;
    }
    int kiri = tinggiTree(root->left);
    int kanan = tinggiTree(root->right);
    if (kiri > kanan) {
        return 1 + kiri;
    }
    return 1 + kanan;
}

/* REZA FAHRI AFIDAN */
int jumlahNode(adrNode root) {
    if (root == nullptr) {
        return 0;
    }
    return 1 + jumlahNode(root->left) + jumlahNode(root->right);
}

/* REZA FAHRI AFIDAN */
void cariRentangBiaya(adrNode root, float bawah, float atas) {
    if (root != nullptr) {
        if (root->key > bawah) {
            cariRentangBiaya(root->left, bawah, atas);
        }
        if (root->key >= bawah && root->key <= atas) {
            tampilNode(root);
        }
        if (root->key <= atas) {
            cariRentangBiaya(root->right, bawah, atas);
        }
    }
}
