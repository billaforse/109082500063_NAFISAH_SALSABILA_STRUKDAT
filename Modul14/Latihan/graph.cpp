#include <queue>
#include "graph.h"

void CreateGraph(Graph &G) {
    G.first = NULL;
}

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

void PrintDFS(Graph G, adrNode N) {
    if (N == NULL || N->visited == 1) return;
    N->visited = 1;
    cout << N->info << " ";
    for (adrEdge E = N->firstEdge; E != NULL; E = E->Next) {
        PrintDFS(G, E->Node);
    }
}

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