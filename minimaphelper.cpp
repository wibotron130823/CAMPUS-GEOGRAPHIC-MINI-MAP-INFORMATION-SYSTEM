#include "minimaphelper.h"

void initGraph(Graph &G) {
    G.firstVertex = nullptr;
    G.n = 0;
}

adrVertex createVertex(string nama, double lat, double lon) {
    adrVertex v = new elmVertex;
    v->namaGedung = nama;
    v->latitude = lat;
    v->longitude = lon;
    v->firstFasilitas = nullptr;
    v->firstEdge = nullptr;
    v->nextVertex = nullptr;
    return v;
}

adrEdge createEdge(adrVertex tujuan, double jarak) {
    adrEdge e = new elmEdge;
    e->tujuan = tujuan;
    e->jarak = jarak;
    e->nextEdge = nullptr;
    return e;
}

adrFas createFasilitas(string nama) {
    adrFas f = new elmFasilitas;
    f->namaFasilitas = nama;
    f->nextFasilitas = nullptr;
    return f;
}

adrBST createNodeBST(string nama, adrVertex vAddress) {
    adrBST n = new nodeBST;
    n->keyNama = nama;
    n->vAddress = vAddress;
    n->left = nullptr;
    n->right = nullptr;
    return n;
}

adrVertex insertVertex(Graph &G, string nama, double lat, double lon) {
    adrVertex v = createVertex(nama, lat, lon);
    if (G.firstVertex == nullptr) {
        G.firstVertex = v;
    } else {
        adrVertex temp = G.firstVertex;
        while (temp->nextVertex != nullptr) {
            temp = temp->nextVertex;
        }
        temp->nextVertex = v;
    }
    G.n++;

    return v;
}

void insertFasilitas(adrVertex &V, string namaFas) {
    adrFas newF = createFasilitas(namaFas);
    if (V->firstFasilitas == nullptr) {
        V->firstFasilitas = newF;
    } else {
        newF->nextFasilitas = V->firstFasilitas;
        V->firstFasilitas = newF;
    }
}

void addEdge(adrVertex vAsal, adrVertex vTujuan) {
    if (vAsal != nullptr && vTujuan != nullptr) {
        double d = hitungJarak(vAsal->latitude, vAsal->longitude, vTujuan->latitude, vTujuan->longitude);
        adrEdge e = createEdge(vTujuan, d);
        e->nextEdge = vAsal->firstEdge;
        vAsal->firstEdge = e;
    }
}

void deleteEdge(adrVertex vAsal, string namaTujuan) {
    if (!vAsal || !vAsal->firstEdge) {
        return;
    }
    adrEdge curr = vAsal->firstEdge;
    adrEdge prev = nullptr;
    while (curr && curr->tujuan->namaGedung != namaTujuan) {
        prev = curr;
        curr = curr->nextEdge;
    }
    if (curr) {
        if (!prev) {
            vAsal->firstEdge = curr->nextEdge;
        } else {
            prev->nextEdge = curr->nextEdge;
        }
        delete curr;
    }
}

void deleteVertex(Graph &G, adrBST &root, string nama) {
    int idx = getIndex(G, nama);
    if (idx == -1) {
        return;
    }
    adrVertex target = getVertexAt(G, idx);
    // Hapus semua edge dari gedung lain yang menuju ke gedung ini
    adrVertex v = G.firstVertex;
    while (v) {
        deleteEdge(v, nama);
        v = v->nextVertex;
    }
    // Clear internal Memory (Fasilitas & Edges dari target)
    adrFas f = target->firstFasilitas;
    while(f) {
        adrFas nextF = f->nextFasilitas;
        delete f;
        f = nextF;
    }
    adrEdge e = target->firstEdge;
    while(e) {
        adrEdge nextE = e->nextEdge;
        delete e;
        e = nextE;
    }
    // Hapus simpul dari Graph
    if (G.firstVertex == target) {
        G.firstVertex = target->nextVertex;
    } else {
        adrVertex prev = G.firstVertex;
        while (prev->nextVertex != target) prev = prev->nextVertex;
        prev->nextVertex = target->nextVertex;
    }
    // Hapus dari BST
    root = deleteBST(root, nama);
    delete target;
    G.n--;
}

adrBST deleteBST(adrBST root, string nama) {
    if (!root) {
        return nullptr;
    }
    if (nama < root->keyNama) {
        root->left = deleteBST(root->left, nama);
    } else if (nama > root->keyNama) {
        root->right = deleteBST(root->right, nama);
    } else {
        if (!root->left) {
            adrBST temp = root->right;
            delete root;
            return temp;
        } else if (!root->right) {
            adrBST temp = root->left;
            delete root;
            return temp;
        }
        adrBST temp = findMin(root->right);
        root->keyNama = temp->keyNama;
        root->vAddress = temp->vAddress;
        root->right = deleteBST(root->right, temp->keyNama);
    }
    return root;
}

adrBST findMin(adrBST root) {
    while (root && root->left) {
        root = root->left;
    }
    return root;
}

void insertBST(adrBST &root, string nama, adrVertex vAddress) {
    if (root == nullptr) {
        root = createNodeBST(nama, vAddress);
    } else if (nama < root->keyNama) {
        insertBST(root->left, nama, vAddress);
    } else {
        insertBST(root->right, nama, vAddress);
    }
}

adrBST searchBST(adrBST root, string nama) {
    if (root == nullptr || root->keyNama == nama) {
        return root;
    }
    if (nama < root->keyNama) {
        return searchBST(root->left, nama);
    }
    return searchBST(root->right, nama);
}

void printInOrder(adrBST root) {
    if (root != nullptr) {
        printInOrder(root->left);
        cout << " | " << left << setw(20) << root->keyNama
             << " | Lat: " << setw(10) << root->vAddress->latitude
             << " | Lon: " << setw(10) << root->vAddress->longitude << " |" << endl;
        printInOrder(root->right);
    }
}

double toRad(double degree) {
    return degree * (PI / 180.0);
}

double hitungJarak(double lat1, double lon1, double lat2, double lon2) {
    double r = 6371000;
    double dLat = toRad(lat2 - lat1);
    double dLon = toRad(lon2 - lon1);
    double a = sin(dLat / 2) * sin(dLat / 2) + cos(toRad(lat1)) * cos(toRad(lat2)) * sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return r * c;
}

adrVertex getVertexAt(Graph G, int idx) {
    adrVertex temp = G.firstVertex;
    for(int i = 0; i < idx && temp != nullptr; i++) {
        temp = temp->nextVertex;
    }
    return temp;
}

int getIndex(Graph G, string nama) {
    adrVertex v = G.firstVertex;
    int i = 0;
    while (v) {
        if (v->namaGedung == nama) return i;
        v = v->nextVertex;
        i++;
    }
    return -1;
}

//mencari fasilitas tertentu ada di gedung mana aja sih?
void cariFasilitasGlobal(Graph G, string target) {
    adrVertex v = G.firstVertex;
    bool ketemu = false;
    cout << "\n[ SEARCHING FOR: " << target << " ]\n" << string(40, '-') << endl;
    while (v != nullptr) {
        adrFas f = v->firstFasilitas;
        while (f != nullptr) {
            if (f->namaFasilitas == target) {
                cout << "  [V] Ditemukan di: " << v->namaGedung << endl;
                ketemu = true;
                break;
            }
            f = f->nextFasilitas;
        }
        v = v->nextVertex;
    }
    if (!ketemu) cout << "  [X] Fasilitas tidak ditemukan.\n";
    cout << string(40, '-') << endl;
}

//display isi detail vertex!
void tampilkanDetailGedung(adrVertex v) {
    if (v == nullptr) return;
    cout << "\n========================================" << endl;
    cout << "   DETAIL GEDUNG: " << v->namaGedung << endl;
    cout << "========================================" << endl;
    cout << " Koordinat : " << v->latitude << ", " << v->longitude << endl;
    cout << " Fasilitas : ";
    adrFas f = v->firstFasilitas;
    if (f == nullptr) cout << "-";
    while (f != nullptr) {
        cout << "[" << f->namaFasilitas << "] ";
        f = f->nextFasilitas;
    }
    cout << "\n Terhubung ke: ";
    adrEdge e = v->firstEdge;
    if (e == nullptr) cout << "(Tidak ada koneksi jalan)";
    while (e != nullptr) {
        cout << "\n   -> " << e->tujuan->namaGedung << " (" << fixed << setprecision(2) << e->jarak << " m)";
        e = e->nextEdge;
    }
    cout << "\n========================================" << endl;
}

void tampilkanSemuaKoneksi(Graph G) {
    adrVertex v = G.firstVertex;
    cout << "\n" << string(50, '-') << "\n";
    cout << left << setw(15) << "GEDUNG ASAL" << " | " << "TERHUBUNG KE (JARAK)" << endl;
    cout << string(50, '-') << "\n";
    while (v != nullptr) {
        cout << left << setw(15) << v->namaGedung << " | ";
        adrEdge e = v->firstEdge;
        if (!e) cout << "-";
        while (e) {
            cout << e->tujuan->namaGedung << " (" << (int)e->jarak << "m) ";
            e = e->nextEdge;
        }
        cout << endl;
        v = v->nextVertex;
    }
    cout << string(50, '-') << "\n";
}

void loadData(Graph &G, adrBST &root, string fileName) {
    ifstream file(fileName);
    if (!file) {
        cout << "\n[!] Error: File tidak ditemukan!" << endl;
        return;
    }
    int total;
    file >> total;
    // Reset graph jika load ulang
    initGraph(G);
    root = nullptr;

    string nama, namaFas;
    double lt, ln;
    int jmlFas;
    for (int i = 0; i < total; i++) {
        file >> nama >> lt >> ln >> jmlFas;
        insertVertex(G, nama, lt, ln);
        adrVertex vCurr = getVertexAt(G, i);
        insertBST(root, nama, vCurr);
        for (int j = 0; j < jmlFas; j++) {
            file >> namaFas;
            insertFasilitas(vCurr, namaFas);
        }
    }
    int connect;
    for (int i = 0; i < total; i++) {
        adrVertex vAsal = getVertexAt(G, i);
        for (int j = 0; j < total; j++) {
            file >> connect;
            if (connect != 0) {
                adrVertex vTujuan = getVertexAt(G, j);
                addEdge(vAsal, vTujuan);
            }
        }
    }
    file.close();
    cout << "\n[OK] Data berhasil dimuat. Total: " << G.n << " gedung." << endl;
}

void cariRuteTerpendek(Graph G, adrBST root, string asal, string tujuan) {
    int startIdx = getIndex(G, asal);
    int targetIdx = getIndex(G, tujuan);
    if (startIdx == -1 || targetIdx == -1) {
        cout << "\n[!] Gedung tidak terdaftar.\n";
        return;
    }

    int n = G.n;
    vector<double> dist(n, INF);
    vector<int> parent(n, -1);
    vector<bool> visited(n, false);

    dist[startIdx] = 0;
    for (int i = 0; i < n; i++) {
        int u = -1;
        double minVal = INF;
        for (int v = 0; v < n; v++) {
            if (!visited[v] && dist[v] < minVal) {
                minVal = dist[v];
                u = v;
            }
        }

        if (u == -1) break;
        visited[u] = true;

        adrVertex vCurr = getVertexAt(G, u);
        adrEdge e = vCurr->firstEdge;
        while (e) {
            int vIdx = getIndex(G, e->tujuan->namaGedung);
            if (!visited[vIdx] && dist[u] + e->jarak < dist[vIdx]) {
                dist[vIdx] = dist[u] + e->jarak;
                parent[vIdx] = u;
            }
            e = e->nextEdge;
        }
    }

    if (dist[targetIdx] == INF) {
        cout << "\n[!] Tidak ada rute jalan.\n";
    } else {
        cout << "\n>>> RUTE TERPENDEK: " << fixed << setprecision(1) << dist[targetIdx] << " meter <<<\n";
        vector<int> path;
        for (int v = targetIdx; v != -1; v = parent[v]) path.push_back(v);
        for (int i = path.size() - 1; i >= 0; i--) {
            cout << getVertexAt(G, path[i])->namaGedung;
            if (i > 0) cout << " -> ";
        }
        cout << "\n================================\n";
    }
}

void printLogo() {
    cout << "  _    _ _   _ _______     __  _____ _____  _____\n";
    cout << " | |  | | \\ | |_   _\\ \\   / / / ____|_   _|/ ____|\n";
    cout << " | |  | |  \\| | | |  \\ \\_/ / | |  __  | | | (__  \n";
    cout << " | |  | | . ` | | |   \\   /  | | |_ | | |  \\___ \\ \n";
    cout << " | |__| | |\\  |_| |_   | |   | |__| |_| |_ ____) |\n";
    cout << "  \\____/|_| \\_|_____|  |_|    \\_____|_____|_____/ \n";
    cout << "     CAMPUS GEOGRAPHIC INFORMATION SYSTEM v1.0\n";
}
