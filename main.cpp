#include "minimaphelper.h"

void clearScreen() {
#ifdef _WIN32
  system("cls");
#else
  system("clear");
#endif
}

void pause() {
  cout << "\nTekan Enter untuk melanjutkan...";
  cin.ignore();
  cin.get();
}

void adminMode(Graph &G, adrBST &root) {
  string pass;
  cout << "Password Admin: ";
  cin >> pass;
  if (pass != "admin123") {
    cout << "Akses Ditolak!\n";
    pause();
    return;
  }
  int pil;
  do {
    clearScreen();
    printLogo();
    cout << "========================================\n";
    cout << "           PANEL KONTROL ADMIN          \n";
    cout << "========================================\n";
    cout << " 1. Tambah Gedung Baru\n";
    cout << " 2. Hapus Gedung & Koneksi\n";
    cout << " 3. Tambah Jalur Antar Gedung\n";
    cout << " 4. Tambah Fasilitas Gedung\n";
    cout << " 0. Log Out\n";
    cout << "----------------------------------------\n";
    cout << " Pilih Menu: ";
    cin >> pil;
    string n1, n2, f;
    double lt, ln;
    if (pil == 1) {
      cout << "Nama: ";
      cin.ignore();
      cin >> n1;
      cout << "Latitude: ";
      cin >> lt;
      cout << "Longitude: ";
      cin >> ln;
      adrVertex newV = insertVertex(G, n1, lt, ln);
      insertBST(root, n1, newV);
      cout << "Berhasil!\n";
      pause();
    } else if (pil == 2) {
      cout << "Nama Gedung: ";
      cin >> n1;
      deleteVertex(G, root, n1);
      cout << "Terhapus.\n";
      pause();
    } else if (pil == 3) {
      cout << "Asal: ";
      cin >> n1;
      cout << "Tujuan: ";
      cin >> n2;
      addEdge(getVertexAt(G, getIndex(G, n1)), getVertexAt(G, getIndex(G, n2)));
      cout << "Jalur dibuat.\n";
      pause();
    } else if (pil == 4) {
      cout << "Gedung: ";
      cin >> n1;
      cout << "Fasilitas: ";
      cin >> f;
      adrVertex v = getVertexAt(G, getIndex(G, n1));
      if (v)
        insertFasilitas(v, f);
      cout << "Ditambahkan.\n";
      pause();
    }
  } while (pil != 0);
}

int main() {
  Graph univMap;
  adrBST searchIndex = nullptr;
  initGraph(univMap);
  int pilihan;
  string s1, s2;

  do {
    clearScreen();
    printLogo();
    cout << "\n" << string(50, '=') << endl;
    cout << " 1. [SYSTEM] Load Data Universitas\n";
    cout << " 2. [VIEW]   Daftar Gedung (Alphabetical)\n";
    cout << " 3. [VIEW]   Detail & Fasilitas Gedung\n";
    cout << " 4. [SEARCH] Cari Lokasi Fasilitas\n"; //bst search O(log(n))
    cout << " 5. [VIEW]   Struktur Koneksi Map\n";
    cout << " 6. [NAV]    Navigasi Rute Terpendek\n";
    cout << " 7. [AUTH]   Login Admin Mode\n";
    cout << " 0. [EXIT]   Keluar\n";
    cout << string(50, '=') << endl;
    cout << " Pilih Menu: ";
    cin >> pilihan;
    switch (pilihan) {
    case 1:
      loadData(univMap, searchIndex, "bin/Debug/data_universitas.txt");
      pause();
      break;
    case 2:
      if (!searchIndex) {
        cout << "Kosong.\n";
      } else {
        printInOrder(searchIndex);
      }
      pause();
      break;
    case 3:
      cout << "Nama Gedung: ";
      cin >> s1;
      if (searchBST(searchIndex, s1) != nullptr) {
        tampilkanDetailGedung(searchBST(searchIndex, s1)->vAddress);
      } else {
        cout << "Tidak ada.\n";
      }
      pause();
      break;
    case 4:
      cout << "Nama Fasilitas: ";
      cin >> s1;
      cariFasilitasGlobal(univMap, s1);
      pause();
      break;
    case 5:
      tampilkanSemuaKoneksi(univMap);
      pause();
      break;
    case 6:
      cout << "Asal: ";
      cin >> s1;
      cout << "Tujuan: ";
      cin >> s2;
      cariRuteTerpendek(univMap, searchIndex, s1, s2);
      pause();
      break;
    case 7:
      adminMode(univMap, searchIndex);
      break;
    }
  } while (pilihan != 0);

  return 0;
}
