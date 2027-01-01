# Sistem Manajemen Resep dan Bahan Dapur Katering

Repositori ini berisi tugas besar Struktur Data Topik 6 dari kelas IF-49-REG11 Telkom University. Program console C++ ini digunakan dapur katering untuk mencatat resep, bahan, dan takaran setiap menu. Takaran ditulis untuk satu porsi, lalu dikalikan dengan jumlah porsi saat resep dimasak atau dipesan. Estimasi biaya setiap resep dihitung dari harga bahan dan ikut berubah ketika harga atau takaran diubah.

## Fitur

| Menu | Fungsi |
|---|---|
| 1. Kelola resep | Menambah, menghapus, mencari, menampilkan, dan menghitung jumlah bahan resep |
| 2. Kelola bahan | Menambah, menghapus, mencari, dan menampilkan bahan, mengubah harga, menghitung resep pemakai, serta menyarankan pengganti |
| 3. Kelola takaran | Menambah, menghapus, dan mengecek bahan pada resep |
| 4. Pohon biaya resep | Mencari node, menelusuri pohon secara in-order, pre-order, dan post-order, serta menampilkan biaya minimum, biaya maksimum, tinggi, dan jumlah node |
| 5. Masak resep | Mengurangi stok sesuai jumlah porsi dan menolak bila stok kurang |
| 6. Cari resep sesuai anggaran | Menampilkan resep dalam rentang biaya per porsi |
| 7. Laporan stok dan pemakaian | Menampilkan bahan terbanyak dipakai dan resep yang tidak dapat dimasak |
| 8. Daftar belanja | Mencatat pesanan dan menghitung bahan yang harus dibeli |

## Struktur data

| Struktur | Kegunaan |
|---|---|
| Multi Linked List model MLL-01 | Resep menjadi parent, bahan menjadi child, dan takaran disimpan pada list relasi milik resep |
| Binary Search Tree | Mengurutkan resep berdasarkan estimasi biaya, dengan key kembar di subtree kanan |
| Singly linked list pesanan | Menyimpan resep dan jumlah porsi untuk daftar belanja |

Resep dan relasi ditambahkan dengan insert last, sedangkan bahan ditambahkan dengan insert first. Daftar bahan di layar tetap diurutkan berdasarkan kode.

## Berkas

| Berkas | Isi |
|---|---|
| `tubes/katering.h`, `tubes/katering.cpp` | ADT resep, bahan, relasi, dan pesanan |
| `tubes/tree.h`, `tubes/tree.cpp` | ADT Binary Search Tree |
| `tubes/menu.h`, `tubes/menu.cpp` | Menu dan pembacaan input |
| `tubes/dataAwal.h`, `tubes/dataAwal.cpp` | Data awal berupa bahan dan lima menu paket |
| `tubes/main.cpp` | Program utama |

## Cara menjalankan

Pada Code::Blocks, buka `tubes/tubes.cbp` lalu tekan F9. Pada terminal dengan g++, jalankan perintah berikut.

```
cd tubes
g++ -std=c++11 -static *.cpp -o katering
./katering
```

## Cara memakai

- Kode bahan berupa huruf B dan dua angka, sedangkan kode resep berupa huruf R dan dua angka.
- Angka diketik tanpa titik ribuan, misalnya `15000`.
- Ketik `0` untuk membatalkan pengisian.
- Setiap penghapusan meminta jawaban `y` sebelum data dihapus.
- Seluruh data hanya tersimpan selama program berjalan.

## Anggota

| Nama | NIM |
|---|---|
| Syahran Fadhil Dafanindra | 103012500120 |
| Alfandi Hassan | 103012530053 |
| Reza Fahri Afidan | 103012500365 |
