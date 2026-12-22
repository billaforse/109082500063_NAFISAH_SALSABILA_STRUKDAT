# <h1 align="center">Laporan Praktikum Modul 14 - GRAPH </h1>

<p align="center">Nafisah Salsabila - 109082500063</p>

## Dasar Teori

### 14.1. Pengertian Graph<br/>
Graph adalah himpunan tidak kosong yang terdiri dari node (vertex) dan garis penghubung (edge). Contoh di modul: tempat kost dan Common Lab sebagai node, jalan yang menghubungkannya sebagai edge.

### 14.2. Jenis-Jenis Graph<br/>
Graph berarah memiliki edge dengan arah, sehingga A yang terhubung ke B belum tentu berlaku sebaliknya. Graph tidak berarah memiliki edge tanpa arah, sehingga hubungannya berlaku dua arah. Dua node disebut bertetangga jika dihubungkan langsung oleh sebuah edge.

### 14.3. Representasi Graph<br/>
Graph dapat direpresentasikan dengan matriks ketetanggaan (array 2 dimensi) atau multilist. Praktikum ini memakai multilist karena sifatnya dinamis. List induk menyimpan node, dan setiap node memiliki list edge yang menunjuk ke tetangganya.

### 14.4. Penelusuran Graph<br/>
Depth First Search (DFS) menelusuri satu jalur sedalam mungkin sebelum pindah ke cabang lain, dengan stack atau rekursi. Breadth First Search (BFS) mengunjungi node tingkat demi tingkat dengan bantuan queue.

## Unguided

### 1. Buatlah ADT Graph tidak berarah di dalam file “graph.h”, lalu implementasikan pada “graph.cpp” dan coba pada “main.cpp”.

### graph.h
```cpp
// source code unguided 1
#ifndef GRAPH_H_INCLUDED
#define GRAPH_H_INCLUDED
#include <iostream>
using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};

void CreateGraph(Graph &G);
void InsertNode(Graph &G, infoGraph X);
adrNode FindNode(Graph G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph G);
void PrintDFS(Graph G, adrNode N);
void PrintBFS(Graph G, adrNode N);

#endif
```

### graph.cpp
```cpp
// source code unguided 1
#include <queue>
#include "graph.h"

void CreateGraph(Graph &G) {
    G.first = NULL;
}

// node baru ditambahkan di akhir list
void InsertNode(Graph &G, infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = NULL;
    P->Next = NULL;

    if (G.first == NULL) {
        G.first = P;
    } else {
        adrNode Q = G.first;
        while (Q->Next != NULL) {
            Q = Q->Next;
        }
        Q->Next = P;
    }
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != NULL && P->info != X) {
        P = P->Next;
    }
    return P;
}

// menambah edge dari asal ke tujuan (insert last)
static void addEdge(adrNode asal, adrNode tujuan) {
    adrEdge E = new ElmEdge;
    E->Node = tujuan;
    E->Next = NULL;

    if (asal->firstEdge == NULL) {
        asal->firstEdge = E;
    } else {
        adrEdge Q = asal->firstEdge;
        while (Q->Next != NULL) {
            Q = Q->Next;
        }
        Q->Next = E;
    }
}

// graph tidak berarah: edge dibuat dua arah
void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 != NULL && N2 != NULL) {
        addEdge(N1, N2);
        addEdge(N2, N1);
    }
}

void PrintInfoGraph(Graph G) {
    for (adrNode P = G.first; P != NULL; P = P->Next) {
        cout << P->info << " :";
        for (adrEdge E = P->firstEdge; E != NULL; E = E->Next) {
            cout << " " << E->Node->info;
        }
        cout << endl;
    }
}

void ResetVisited(Graph G) {
    for (adrNode P = G.first; P != NULL; P = P->Next) {
        P->visited = 0;
    }
}

// DFS rekursif; panggil ResetVisited sebelum memulai
void PrintDFS(Graph G, adrNode N) {
    if (N == NULL || N->visited == 1) return;
    N->visited = 1;
    cout << N->info << " ";
    for (adrEdge E = N->firstEdge; E != NULL; E = E->Next) {
        PrintDFS(G, E->Node);
    }
}

// BFS memakai queue
void PrintBFS(Graph G, adrNode N) {
    if (N == NULL) return;
    ResetVisited(G);
    queue<adrNode> Q;
    N->visited = 1;
    Q.push(N);

    while (!Q.empty()) {
        adrNode P = Q.front();
        Q.pop();
        cout << P->info << " ";
        for (adrEdge E = P->firstEdge; E != NULL; E = E->Next) {
            if (E->Node->visited == 0) {
                E->Node->visited = 1;
                Q.push(E->Node);
            }
        }
    }
}
```

### main.cpp
```cpp
// source code unguided 1
#include "graph.h"

int main() {
    Graph G;
    CreateGraph(G);

    for (char c = 'A'; c <= 'H'; c++) {
        InsertNode(G, c);
    }

    const char *edge[] = {"AB", "AC", "BD", "BE", "CF",
                          "CG", "DH", "EH", "FH", "GH"};
    for (int i = 0; i < 10; i++) {
        ConnectNode(FindNode(G, edge[i][0]), FindNode(G, edge[i][1]));
    }

    cout << "Adjacency List:" << endl;
    PrintInfoGraph(G);

    cout << "\nDFS : ";
    ResetVisited(G);
    PrintDFS(G, FindNode(G, 'A'));

    cout << "\nBFS : ";
    PrintBFS(G, FindNode(G, 'A'));
    cout << endl;
    return 0;
}
```

### Output Unguided 1 :
![Screenshot Output Unguided 1](output/unguided1.png)

Penjelasan Unguided 1:
CreateGraph mengosongkan graph, InsertNode menambah node di akhir list, dan FindNode mencari node berdasarkan info. ConnectNode membuat dua edge (N1 ke N2 dan N2 ke N1) karena graph tidak berarah. PrintInfoGraph menampilkan setiap node beserta tetangganya.

### 2. Buatlah prosedur untuk menampilkan hasil penelusuran DFS.

### graph.cpp (PrintDFS)
```cpp
// source code unguided 2
// DFS rekursif; panggil ResetVisited sebelum memulai
void PrintDFS(Graph G, adrNode N) {
    if (N == NULL || N->visited == 1) return;
    N->visited = 1;
    cout << N->info << " ";
    for (adrEdge E = N->firstEdge; E != NULL; E = E->Next) {
        PrintDFS(G, E->Node);
    }
}
```

### Output Unguided 2 :
![Screenshot Output Unguided 2](output/unguided2.png)

Penjelasan Unguided 2:
Node yang dikunjungi ditandai visited = 1 lalu dicetak, kemudian prosedur dipanggil secara rekursif untuk setiap tetangganya yang belum dikunjungi. Hasil dari node A: A B D H E F C G.

### 3. Buatlah prosedur untuk menampilkan hasil penelusuran BFS.

### graph.cpp (PrintBFS)
```cpp
// source code unguided 3
// BFS memakai queue
void PrintBFS(Graph G, adrNode N) {
    if (N == NULL) return;
    ResetVisited(G);
    queue<adrNode> Q;
    N->visited = 1;
    Q.push(N);

    while (!Q.empty()) {
        adrNode P = Q.front();
        Q.pop();
        cout << P->info << " ";
        for (adrEdge E = P->firstEdge; E != NULL; E = E->Next) {
            if (E->Node->visited == 0) {
                E->Node->visited = 1;
                Q.push(E->Node);
            }
        }
    }
}
```

### Output Unguided 3 :
![Screenshot Output Unguided 3](output/unguided3.png)

Penjelasan Unguided 3:
Node awal dimasukkan ke queue. Selama queue belum kosong, node terdepan dikeluarkan dan dicetak, lalu tetangga yang belum dikunjungi dimasukkan ke queue. Hasil dari node A: A B C D E F G H.

## Kesimpulan
Graph tidak berarah dapat diimplementasikan dengan multilist, di mana setiap edge dicatat dua arah. DFS menelusuri graph secara mendalam, sedangkan BFS menelusuri per tingkat. Penanda visited diperlukan agar node tidak dikunjungi berulang.

## Referensi
Modul pembelajaran