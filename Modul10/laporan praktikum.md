# <h1 align="center">Laporan Praktikum Modul 10 - TREE </h1>

<p align="center">Nafisah Salsabila - 109082500063</p>

## Dasar Teori

### 10.1. Pengertian Rekursif<br/>
Rekursif adalah suatu proses pengulangan dengan cara memanggil dirinya sendiri. Sub program rekursif memanggil dirinya sendiri selama kondisi pemanggilan dipenuhi, dan prinsipnya berkaitan erat dengan induksi matematika. Penggunaan sub program meningkatkan readability (program lebih mudah dibaca), modularity (program dipecah menjadi bagian-bagian kecil sehingga lebih mudah dicek dan diuji), dan reusability (sub program dapat dipakai berulang kali). Contoh fungsi rekursif adalah perhitungan pangkat dan faktorial.

### 10.2. Kriteria dan Kekurangan Rekursif<br/>
Sub program rekursif harus memiliki dua hal, yaitu kondisi khusus yang menyebabkan pemanggilan diri berhenti (base case), dan pemanggilan diri sendiri ketika kondisi khusus tidak terpenuhi. Rekursif umumnya membuat program lebih singkat dan mudah dipahami, tetapi memerlukan memori dan waktu lebih banyak untuk menyimpan dan menangani activation record. Karena itu rekursif sebaiknya dipakai jika penyelesaian secara iteratif sulit, efisiensinya sudah memadai, atau kejelasan logika lebih penting daripada efisiensi.

### 10.3. Pengertian Tree<br/>
Tree adalah struktur data non-linear (berbeda dengan list, stack, dan queue yang linear). Tree digambarkan sebagai graph tak berarah yang terhubung dan tidak mengandung sirkuit. Karakteristik tree T adalah T kosong disebut empty tree, hanya ada satu node tanpa pendahulu yang disebut akar (root), dan semua node lainnya hanya memiliki satu node pendahulu.
Terminologi pada tree:
Anak (child) dan orangtua (parent): node yang berada tepat di bawah suatu node adalah anaknya, dan node tersebut adalah orangtuanya. Lintasan (path): urutan node dari satu node ke node lain, panjang lintasan adalah jumlah sisi yang dilalui. Saudara kandung (sibling): node-node yang memiliki orangtua yang sama. Derajat (degree): jumlah anak pada suatu node, dan derajat maksimum dari semua node adalah derajat pohon. Daun (leaf): node yang berderajat nol atau tidak memiliki anak. Simpul dalam (internal node): node yang memiliki anak. Tinggi (height) atau kedalaman (depth): jumlah maksimum node yang terdapat pada satu cabang tree.

### 10.4. Jenis-Jenis Tree<br/>
Ordered tree adalah pohon yang urutan anak-anaknya penting.
Binary tree adalah tree yang setiap node-nya memiliki maksimum 2 anak tanpa pengecualian. Jenis-jenisnya antara lain:
Complete binary tree: setiap level memiliki jumlah node maksimum, kecuali mungkin level terakhir. Untuk node ke-K, left child berada di 2K, right child di 2(K+1), dan parent di K/2. Extended binary tree (2-tree): setiap node memiliki tepat 0 atau 2 anak. Binary search tree (BST): binary tree terurut, semua left child lebih kecil dari parent-nya, dan semua right child lebih besar dari parent-nya. AVL tree: BST dengan selisih tinggi maksimum antara subtree kiri dan kanan adalah 1. Heap tree: complete binary tree yang dibedakan menjadi minimum heap (parent lebih kecil dari kedua anaknya) dan maximum heap (parent lebih besar dari kedua anaknya).

### 10.5. Operasi pada Binary Search Tree<br/>
Insert: jika nilai yang dimasukkan lebih kecil dari node yang ditunjuk maka dimasukkan ke subtree kiri, jika lebih besar maka dimasukkan ke subtree kanan. Update: jika setelah diubah posisi node tidak sesuai ketentuan BST, maka dilakukan regenerasi agar tree tetap memenuhi kriteria BST. Search: pencarian dimulai dari root, lalu pointer pindah ke anak kiri jika nilai yang dicari lebih kecil, atau ke anak kanan jika lebih besar. Pencarian berhenti ketika nilai ditemukan atau pointer menunjuk NULL. Delete: jika node adalah leaf maka tidak perlu modifikasi, jika memiliki 1 anak maka anak menggantikan posisi parent, dan jika memiliki 2 anak maka diganti dengan node terbesar di subtree kiri atau node terkecil di subtree kanan. Most-left: node paling kiri, yaitu node dengan nilai terkecil pada BST. Most-right: node paling kanan, yaitu node dengan nilai terbesar pada BST.

### 10.6. Traversal pada Binary Tree<br/>
Traversal adalah proses mengunjungi seluruh node pada tree. Untuk tree dengan root R, subtree kiri T1, dan subtree kanan T2, ada tiga jenis traversal:
Pre-order: kunjungi R, lalu T1, lalu T2. In-order: kunjungi T1, lalu R, lalu T2. Post-order: kunjungi T1, lalu T2, lalu R.

## Unguided

### 1. Buatlah ADT Binary Search Tree menggunakan linked list di dalam file “bstree.h”, lalu implementasikan pada “bstree.cpp” dan coba pada “main.cpp”.

### bstree.h
```cpp
source code unguided 1
#ifndef BSTREE_H_INCLUDED
#define BSTREE_H_INCLUDED

#include <iostream>
using namespace std;

#define Nil NULL

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);

#endif
```

### bstree.cpp
```cpp
source code unguided 1
#include "bstree.h"

address alokasi(infotype x) {
    address P = new Node;
    P->info = x;
    P->left = Nil;
    P->right = Nil;
    return P;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    }
    if (x < root->info) {
        return findNode(x, root->left);
    }
    return findNode(x, root->right);
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}
```

### main.cpp
```cpp
source code unguided 1
#include <iostream>
#include "bstree.h"
using namespace std;

int main() {
    cout << "Hello World" << endl;
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);
    printInorder(root);
    return 0;
}
```

### Output Unguided 1 :

![Screenshot Output Unguided 1](output/unguided1.png)

penjelasan unguided 1 :
ADT Binary Search Tree dibuat dalam tiga file. "bstree.h" berisi deklarasi tipe infotype, struct Node (info, left, right), address sebagai pointer ke Node, serta prototype fungsi. "bstree.cpp" berisi implementasi alokasi, insertNode, findNode, dan printInorder. Fungsi alokasi membuat node baru dengan left dan right bernilai Nil. Fungsi insertNode bersifat rekursif: jika root masih Nil maka node baru dibuat di posisi tersebut, jika x lebih kecil dari info root maka dimasukkan ke subtree kiri, dan jika lebih besar dimasukkan ke subtree kanan.

### 2. Buatlah fungsi untuk menghitung jumlah node, total info, dan kedalaman tree.

### bstree.h (tambahan)
```cpp
source code unguided 2
int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start);
int hitungKedalaman(address root, int start);
```

### bstree.cpp (tambahan)
```cpp
source code unguided 2
int hitungJumlahNode(address root) {
    if (root == Nil) {
        return 0;
    }
    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungTotalInfo(address root, int start) {
    if (root == Nil) {
        return start;
    }
    start = start + root->info;
    start = hitungTotalInfo(root->left, start);
    start = hitungTotalInfo(root->right, start);
    return start;
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    }
    int kiri = hitungKedalaman(root->left, start + 1);
    int kanan = hitungKedalaman(root->right, start + 1);
    return (kiri > kanan) ? kiri : kanan;
}
```

### main.cpp
```cpp
source code unguided 2
#include <iostream>
#include "bstree.h"
using namespace std;

int main() {
    cout << "Hello World" << endl;
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);
    printInorder(root);
    cout << "\n";
    cout << "kedalaman : " << hitungKedalaman(root, 0) << endl;
    cout << "jumlah Node : " << hitungJumlahNode(root) << endl;
    cout << "total : " << hitungTotalInfo(root, 0) << endl;
    return 0;
}
```

### Output Unguided 2 :

![Screenshot Output Unguided 2](output/Unguided2.png)

penjelasan unguided 2 :
Tiga fungsi rekursif ditambahkan untuk menghitung properti tree. hitungJumlahNode menghitung banyak node, dengan basis jika root Nil mengembalikan 0, jika tidak maka hasilnya 1 (node saat ini) ditambah jumlah node subtree kiri dan kanan.

### 3.Print tree secara pre-order dan post-order.

### bstree.h (tambahan)
```cpp
source code unguided 3
void printPreorder(address root);
void printPostorder(address root);
```

### bstree.cpp (tambahan)
```cpp
source code unguided 3
void printPreorder(address root) {
    if (root != Nil) {
        cout << root->info << " - ";
        printPreorder(root->left);
        printPreorder(root->right);
    }
}

void printPostorder(address root) {
    if (root != Nil) {
        printPostorder(root->left);
        printPostorder(root->right);
        cout << root->info << " - ";
    }
}
```

### main.cpp
```cpp
source code unguided 3
#include <iostream>
#include "bstree.h"
using namespace std;

int main() {
    cout << "Hello World" << endl;
    address root = Nil;
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 7);
    insertNode(root, 2);
    insertNode(root, 5);
    insertNode(root, 1);
    insertNode(root, 3);

    cout << "Pre-order  : ";
    printPreorder(root);
    cout << endl;
    cout << "In-order   : ";
    printInorder(root);
    cout << endl;
    cout << "Post-order : ";
    printPostorder(root);
    cout << endl;
    return 0;
}
```

### Output Unguided 3 :

![Screenshot Output Unguided 3](output/Unguided3.png)

penjelasan unguided 3 :
Tree dibuat sesuai ilustrasi pada soal, yaitu 6 sebagai root, 4 dan 7 sebagai anaknya, 2 dan 5 sebagai anak dari 4, serta 1 dan 3 sebagai anak dari 2. Tree ini terbentuk dengan memasukkan nilai 6, 4, 7, 2, 5, 1, 3 secara berurutan.

## Kesimpulan
Tree adalah struktur data non-linear yang terdiri dari node dengan satu root, dan Binary Search Tree adalah binary tree terurut di mana anak kiri lebih kecil dan anak kanan lebih besar dari parent-nya. Operasi insertNode, findNode, hitungJumlahNode, hitungTotalInfo, hitungKedalaman, serta traversal in-order, pre-order, dan post-order berhasil diimplementasikan menggunakan fungsi rekursif pada ADT yang dibagi menjadi bstree.h, bstree.cpp, dan main.cpp.

## Referensi

[1] Modul pembelajaran