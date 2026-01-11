#ifndef MINIMAPHELPER_H_INCLUDED
#define MINIMAPHELPER_H_INCLUDED

#include <iostream>
#include <string>
#include <fstream>
#include <cmath>
#include <iomanip>
#include <vector>

#define PI 3.14159265358979323846
#define INF 1e9

using namespace std;

// MLL 1 to N (Child Fasilitas)
typedef struct elmFasilitas *adrFas;
struct elmFasilitas {
    string namaFasilitas;
    adrFas nextFasilitas;
};

// Graph (Map Structure)
typedef struct elmVertex *adrVertex;
typedef struct elmEdge *adrEdge;

struct elmVertex {
    string namaGedung;
    double latitude;
    double longitude;
    adrFas firstFasilitas; // Head MLL Child
    adrEdge firstEdge;     // Head Edge List
    adrVertex nextVertex;
};

struct elmEdge {
    adrVertex tujuan;
    double jarak;
    adrEdge nextEdge;
};

struct Graph {
    adrVertex firstVertex;
    int n;
};

// BST (Search Index)
typedef struct nodeBST *adrBST;
struct nodeBST {
    string keyNama;
    adrVertex vAddress; // bridge to graph
    adrBST left;
    adrBST right;
};

// ===============
//   SUBPROGRAMS
// ===============
void initGraph(Graph &G);
adrVertex createVertex(string nama, double lat, double lon);
adrEdge createEdge(adrVertex tujuan, double jarak);
adrFas createFasilitas(string nama);
adrVertex insertVertex(Graph &G, string nama, double lat, double lon);
void addEdge(adrVertex vAsal, adrVertex vTujuan);
void insertFasilitas(adrVertex &V, string namaFas);
adrVertex getVertexAt(Graph G, int idx);

// ADMIN: DELETE LOGIC
void deleteEdge(adrVertex vAsal, string namaTujuan);
void deleteVertex(Graph &G, adrBST &root, string nama);
adrBST deleteBST(adrBST root, string nama);
adrBST findMin(adrBST root);

// BST
adrBST createNodeBST(string nama, adrVertex vAddress);
void insertBST(adrBST &root, string nama, adrVertex vAddress);
adrBST searchBST(adrBST root, string nama);
void printInOrder(adrBST root);

// Utility & Logic
void printLogo();
double toRad(double degree);
double hitungJarak(double lat1, double lon1, double lat2, double lon2);
void loadData(Graph &G, adrBST &root, string fileName);
void cariFasilitasGlobal(Graph G, string target);
void tampilkanDetailGedung(adrVertex v);
void tampilkanSemuaKoneksi(Graph G);
void cariRuteTerpendek(Graph G, adrBST root, string asal, string tujuan);
int getIndex(Graph G, string nama);

#endif
