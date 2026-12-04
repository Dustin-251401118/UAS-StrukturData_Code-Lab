#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
#include <vector>
#include <queue>
#include <cmath>
#include <functional>
using namespace std;

//data
struct PaketWisata {
    int id;
    string nama;
    string kategori;
    long harga;
};
const int JUMLAH = 20;

PaketWisata dataAsli[JUMLAH] = {
    {201, "Trekking Air Terjun Sipiso-piso",   "Alam",    150000},
    {202, "Camping Bukit Holbung",             "Alam",    200000},
    {203, "Snorkeling Pulau Weh",              "Alam",    350000},
    {204, "Sunrise Gunung Sibayak",            "Alam",    175000},
    {205, "Wisata Danau Toba & Samosir",       "Alam",    250000},
    {206, "Tur Kuliner Malam Merdeka Walk",    "Kuliner", 120000},
    {207, "Wisata Kopi Tradisional Sidikalang","Kuliner",  95000},
    {208, "Food Tour Durian & Seafood",        "Kuliner", 180000},
    {209, "Kelas Masak Masakan Tradisional",   "Kuliner", 220000},
    {210, "Jajanan Pasar Lama Heritage",       "Kuliner",  85000},
    {211, "Tur Istana Maimun & Masjid Raya",   "Sejarah",  75000},
    {212, "Kunjungan Museum Negeri",           "Sejarah",  50000},
    {213, "Wisata Rumah Tjong A Fie",          "Sejarah",  65000},
    {214, "Napak Tilas Desa Adat Huta Siallagan","Sejarah",110000},
    {215, "Eksplorasi Benteng & Gedung Tua",   "Sejarah",  90000},
    {216, "Tiket Terusan Mikie Funland",       "Hiburan", 135000},
    {217, "Wahana Air Waterpark",              "Hiburan", 100000},
    {218, "Konser Musik & Festival Budaya",    "Hiburan", 275000},
    {219, "Taman Hiburan Malam & Bianglala",   "Hiburan",  80000},
    {220, "Wahana Outbound & Flying Fox",      "Hiburan", 160000}
};

string formatRupiah(long long angka) {
    string s = to_string(angka);
    string hasil = "";
    int hitung = 0;
    for (int i = (int)s.length() - 1; i >= 0; i--) {
        hasil = s[i] + hasil;
        hitung++;
        if (hitung % 3 == 0 && i != 0) hasil = "." + hasil;
    }
    return "Rp " + hasil;
}

string keHurufKecil(string s) {
    for (size_t i = 0; i < s.length(); i++)
        if (s[i] >= 'A' && s[i] <= 'Z') s[i] = s[i] - 'A' + 'a';
    return s;
}

void salinData(PaketWisata tujuan[], PaketWisata sumber[]) {
    for (int i = 0; i < JUMLAH; i++) tujuan[i] = sumber[i];
}

void tampilHeader() {
    cout << left << setw(6) << "ID" << setw(38) << "Nama Paket Wisata"
         << setw(10) << "Kategori" << "Harga Tiket" << endl;
    cout << string(70, '-') << endl;
}

void tampilBaris(const PaketWisata &p) {
    cout << left << setw(6) << p.id << setw(38) << p.nama
         << setw(10) << p.kategori << formatRupiah(p.harga) << endl;
}

void tampilSemua(PaketWisata arr[], int n) {
    tampilHeader();
    for (int i = 0; i < n; i++) tampilBaris(arr[i]);
}

//fitur 1:sorting
void bubbleSortHarga(PaketWisata arr[], int n, bool ascending) {
    for (int i = 0; i < n - 1; i++) {
        bool tukar = false;
        for (int j = 0; j < n - i - 1; j++) {
            bool harusTukar = ascending ? (arr[j].harga > arr[j + 1].harga)
                                        : (arr[j].harga < arr[j + 1].harga);
            if (harusTukar) {
                PaketWisata temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                tukar = true;
            }
        }
        if (!tukar) break; 
    }
}

void insertionSortKategori(PaketWisata arr[], int n, bool hargaAscending) {
    for (int i = 1; i < n; i++) {
        PaketWisata kunci = arr[i];
        int j = i - 1;
        while (j >= 0) {
            bool geser;
            if (arr[j].kategori != kunci.kategori)
                geser = arr[j].kategori > kunci.kategori;
            else
                geser = hargaAscending ? (arr[j].harga > kunci.harga)
                                       : (arr[j].harga < kunci.harga);
            if (!geser) break;
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = kunci;
    }
}

void menuSorting() {
    int pilih;
    cout << "\n===== URUTKAN PAKET WISATA =====\n";
    cout << "1. Berdasarkan Harga (Termurah -> Termahal)\n";
    cout << "2. Berdasarkan Harga (Termahal -> Termurah)\n";
    cout << "3. Berdasarkan Kategori (A-Z), harga termurah -> termahal\n";
    cout << "4. Berdasarkan Kategori (A-Z), harga termahal -> termurah\n";
    cout << "Pilih: ";
    cin >> pilih;

    PaketWisata salinan[JUMLAH];
    salinData(salinan, dataAsli); 

    switch (pilih) {
        case 1: bubbleSortHarga(salinan, JUMLAH, true);
                cout << "\nHasil: Harga Termurah -> Termahal\n"; break;
        case 2: bubbleSortHarga(salinan, JUMLAH, false);
                cout << "\nHasil: Harga Termahal -> Termurah\n"; break;
        case 3: insertionSortKategori(salinan, JUMLAH, true);
                cout << "\nHasil: Kategori A-Z, harga termurah -> termahal\n"; break;
        case 4: insertionSortKategori(salinan, JUMLAH, false);
                cout << "\nHasil: Kategori A-Z, harga termahal -> termurah\n"; break;
        default: cout << "Pilihan tidak valid!\n"; return;
    }
    tampilSemua(salinan, JUMLAH);
}

//fitur 3:searching
int linearSearchNama(PaketWisata arr[], int n, const string &kataKunci) {
    string kunci = keHurufKecil(kataKunci);
    int ditemukan = 0;
    for (int i = 0; i < n; i++) {
        string nama = keHurufKecil(arr[i].nama);
        if (nama.find(kunci) != string::npos) {
            if (ditemukan == 0) tampilHeader();
            tampilBaris(arr[i]);
            ditemukan++;
        }
    }
    return ditemukan;
}

int batasBawah(PaketWisata arr[], int n, long target) {
    int kiri = 0, kanan = n; 
    while (kiri < kanan) {
        int tengah = kiri + (kanan - kiri) / 2;
        if (arr[tengah].harga < target) kiri = tengah + 1;
        else kanan = tengah;
    }
    return kiri;
}

int batasAtas(PaketWisata arr[], int n, long target) {
    int kiri = 0, kanan = n;
    while (kiri < kanan) {
        int tengah = kiri + (kanan - kiri) / 2;
        if (arr[tengah].harga <= target) kiri = tengah + 1;
        else kanan = tengah;
    }
    return kiri;
}

int binarySearchRentang(PaketWisata arr[], int n, long minHarga, long maxHarga) {
    int awal = batasBawah(arr, n, minHarga);
    int akhir = batasAtas(arr, n, maxHarga); 
    if (awal >= akhir) return 0;
    tampilHeader();
    for (int i = awal; i < akhir; i++) tampilBaris(arr[i]);
    return akhir - awal;
}

void menuSearching() {
    int pilih;
    cout << "\n===== CARI PAKET WISATA =====\n";
    cout << "1. Berdasarkan Nama Destinasi (Linear Search)\n";
    cout << "2. Berdasarkan Rentang Harga (Binary Search)\n";
    cout << "Pilih: ";
    cin >> pilih;

    if (pilih == 1) {
        string kataKunci;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Masukkan nama destinasi / kata kunci: ";
        getline(cin, kataKunci);
        if (kataKunci.empty()) { cout << "Kata kunci tidak boleh kosong!\n"; return; }
        cout << endl;
        int hasil = linearSearchNama(dataAsli, JUMLAH, kataKunci);
        if (hasil == 0) cout << "Paket dengan kata kunci \"" << kataKunci << "\" tidak ditemukan.\n";
        else cout << "\nDitemukan " << hasil << " paket.\n";
    }
    else if (pilih == 2) {
        long minH, maxH;
        cout << "Harga minimum (Rp): ";
        cin >> minH;
        cout << "Harga maksimum (Rp): ";
        cin >> maxH;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Input harus berupa angka!\n"; return;
        }
        if (minH > maxH) { cout << "Harga minimum tidak boleh lebih besar dari maksimum!\n"; return; }

        PaketWisata terurut[JUMLAH];
        salinData(terurut, dataAsli);
        bubbleSortHarga(terurut, JUMLAH, true);

        cout << "\nPaket dengan harga " << formatRupiah(minH) << " - " << formatRupiah(maxH) << ":\n";
        int hasil = binarySearchRentang(terurut, JUMLAH, minH, maxH);
        if (hasil == 0) cout << "Tidak ada paket pada rentang harga tersebut.\n";
        else cout << "\nDitemukan " << hasil << " paket.\n";
    }
    else cout << "Pilihan tidak valid!\n";
}

//fitur 2:pencarian paket berdasarkan id (hash table, separate chaining)
const int UKURAN_HASH = 10;

struct NodeHash {
    PaketWisata data;
    NodeHash *next;
};

NodeHash *tabelHash[UKURAN_HASH];
bool tabelHashSiap = false;

int fungsiHash(int id) {
    return id % UKURAN_HASH;
}

void bangunTabelHash(PaketWisata arr[], int n) {
    for (int i = 0; i < UKURAN_HASH; i++) tabelHash[i] = NULL;
    for (int i = 0; i < n; i++) {
        int indeks = fungsiHash(arr[i].id);
        NodeHash *baru = new NodeHash;
        baru->data = arr[i];
        baru->next = NULL;
        if (tabelHash[indeks] == NULL) tabelHash[indeks] = baru;
        else {
            NodeHash *bantu = tabelHash[indeks];
            while (bantu->next != NULL) bantu = bantu->next;
            bantu->next = baru; 
        }
    }
    tabelHashSiap = true;
}

void pastikanTabelHash() {
    if (!tabelHashSiap) bangunTabelHash(dataAsli, JUMLAH);
}

NodeHash *cariHash(int id, int &langkah) {
    pastikanTabelHash();
    langkah = 0;
    if (id < 0) return NULL;
    NodeHash *bantu = tabelHash[fungsiHash(id)];
    while (bantu != NULL) {
        langkah++;
        if (bantu->data.id == id) return bantu;
        bantu = bantu->next;
    }
    return NULL;
}

void tampilTabelHash() {
    pastikanTabelHash();
    cout << "\nIsi tabel hash (indeks = ID mod " << UKURAN_HASH << "):\n";
    for (int i = 0; i < UKURAN_HASH; i++) {
        cout << "[" << i << "] ";
        NodeHash *bantu = tabelHash[i];
        if (bantu == NULL) cout << "(kosong)";
        while (bantu != NULL) {
            cout << bantu->data.id;
            if (bantu->next != NULL) cout << " -> ";
            bantu = bantu->next;
        }
        cout << endl;
    }
}

void menuHash() {
    int pilih;
    cout << "\n===== CARI PAKET BERDASARKAN ID (HASH) =====\n";
    cout << "1. Cari berdasarkan ID paket\n";
    cout << "2. Tampilkan isi tabel hash\n";
    cout << "Pilih: ";
    cin >> pilih;

    if (pilih == 1) {
        int id;
        cout << "Masukkan ID paket (201-220): ";
        cin >> id;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Input harus berupa angka!\n"; return;
        }
        if (id < 0) { cout << "ID tidak boleh negatif!\n"; return; }
        int langkah;
        NodeHash *hasil = cariHash(id, langkah);
        cout << "\nID " << id << " masuk ke indeks [" << fungsiHash(id) << "], "
             << langkah << " node diperiksa.\n";
        if (hasil == NULL) cout << "Paket dengan ID " << id << " tidak ditemukan.\n";
        else {
            cout << endl;
            tampilHeader();
            tampilBaris(hasil->data);
        }
    }
    else if (pilih == 2) tampilTabelHash();
    else cout << "Pilihan tidak valid!\n";
}

//fitur 5:simulasi rekomendasi urutan kunjungan (BFS & DFS)
const int JUMLAH_TITIK = 10;

const string namaTitik[JUMLAH_TITIK] = {
    "Bandara / Terminal Pusat", "Istana Maimun & Masjid Raya", "Museum Negeri",
    "Merdeka Walk", "Rumah Tjong A Fie", "Mikie Funland", "Bukit Holbung",
    "Danau Toba & Samosir", "Air Terjun Sipiso-piso", "Desa Adat Huta Siallagan"
};

const int idPaketTitik[JUMLAH_TITIK] = {0, 211, 212, 206, 213, 216, 202, 205, 201, 214};

const int JUMLAH_SISI = 16;
const int daftarSisi[JUMLAH_SISI][3] = {
    {0, 1, 5},  {0, 2, 3},  {0, 4, 7},  {1, 3, 4},  {1, 5, 6},
    {2, 4, 2},  {2, 6, 9},  {3, 5, 3},  {3, 7, 8},  {4, 6, 5},
    {4, 8, 6},  {5, 7, 4},  {5, 9, 7},  {6, 8, 3},  {7, 9, 2},
    {8, 9, 5}
};

int jarak[JUMLAH_TITIK][JUMLAH_TITIK]; 
bool grafSiap = false;

void bangunGraf() {
    for (int i = 0; i < JUMLAH_TITIK; i++)
        for (int j = 0; j < JUMLAH_TITIK; j++) jarak[i][j] = 0;
    for (int k = 0; k < JUMLAH_SISI; k++) {
        int a = daftarSisi[k][0], b = daftarSisi[k][1], w = daftarSisi[k][2];
        jarak[a][b] = w;
        jarak[b][a] = w;
    }
    grafSiap = true;
}

//BFS
void bfs(int awal, int urutan[], int lompatan[], int &jumlah) {
    bool dikunjungi[JUMLAH_TITIK];
    int antrian[JUMLAH_TITIK];
    for (int i = 0; i < JUMLAH_TITIK; i++) dikunjungi[i] = false;
    int depan = 0, belakang = 0;
    jumlah = 0;

    antrian[belakang++] = awal;
    dikunjungi[awal] = true;
    lompatan[awal] = 0;
    while (depan < belakang) {
        int u = antrian[depan++];
        urutan[jumlah++] = u;
        for (int v = 0; v < JUMLAH_TITIK; v++) {
            if (jarak[u][v] > 0 && !dikunjungi[v]) {
                dikunjungi[v] = true;
                lompatan[v] = lompatan[u] + 1;
                antrian[belakang++] = v;
            }
        }
    }
}

//DFS
void dfsRekursif(int u, bool dikunjungi[], int urutan[], int &jumlah) {
    dikunjungi[u] = true;
    urutan[jumlah++] = u;
    for (int v = 0; v < JUMLAH_TITIK; v++)
        if (jarak[u][v] > 0 && !dikunjungi[v]) dfsRekursif(v, dikunjungi, urutan, jumlah);
}

void dfs(int awal, int urutan[], int &jumlah) {
    bool dikunjungi[JUMLAH_TITIK];
    for (int i = 0; i < JUMLAH_TITIK; i++) dikunjungi[i] = false;
    jumlah = 0;
    dfsRekursif(awal, dikunjungi, urutan, jumlah);
}

void tampilUrutanKunjungan(int urutan[], int jumlah) {
    for (int i = 0; i < jumlah; i++) {
        int t = urutan[i];
        cout << i + 1 << ". Titik " << t << " - " << namaTitik[t];
        if (idPaketTitik[t] != 0) {
            int langkah;
            NodeHash *p = cariHash(idPaketTitik[t], langkah); 
            if (p != NULL) cout << "  [" << p->data.nama << ", " << formatRupiah(p->data.harga) << "]";
        }
        cout << endl;
    }
}

void menuRekomendasi() {
    if (!grafSiap) bangunGraf();
    int awal, pilih;
    cout << "\n===== SIMULASI REKOMENDASI URUTAN KUNJUNGAN =====\n";
    for (int i = 0; i < JUMLAH_TITIK; i++)
        cout << "Titik " << i << " : " << namaTitik[i] << endl;
    cout << "\nTitik awal (0-" << JUMLAH_TITIK - 1 << "): ";
    cin >> awal;
    if (cin.fail() || awal < 0 || awal >= JUMLAH_TITIK) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Titik awal tidak valid!\n"; return;
    }
    cout << "1. BFS (dari yang terdekat)\n";
    cout << "2. DFS (telusuri sedalam mungkin)\n";
    cout << "3. Bandingkan BFS dan DFS\n";
    cout << "Pilih: ";
    cin >> pilih;

    int urutan[JUMLAH_TITIK], lompatan[JUMLAH_TITIK], jumlah;
    if (pilih == 1 || pilih == 3) {
        bfs(awal, urutan, lompatan, jumlah);
        cout << "\nUrutan kunjungan (BFS) dari Titik " << awal << ":\n";
        tampilUrutanKunjungan(urutan, jumlah);
        cout << "Lompatan terjauh dari titik awal: " << lompatan[urutan[jumlah - 1]] << endl;
    }
    if (pilih == 2 || pilih == 3) {
        dfs(awal, urutan, jumlah);
        cout << "\nUrutan kunjungan (DFS) dari Titik " << awal << ":\n";
        tampilUrutanKunjungan(urutan, jumlah);
    }
    if (pilih < 1 || pilih > 3) cout << "Pilihan tidak valid!\n";
}

//fitur 6:rute terpendek (Dijkstra)
const int TARIF_PER_KM = 3500;

struct Edge {
    int tujuan;
    double jarak;
};

vector<Edge> grafDijkstra[JUMLAH_TITIK];
bool grafDijkstraSiap = false;

void bangunGrafDijkstra() {
    if (!grafSiap) bangunGraf();
    for (int i = 0; i < JUMLAH_TITIK; i++) grafDijkstra[i].clear();
    for (int u = 0; u < JUMLAH_TITIK; u++) {
        for (int v = u + 1; v < JUMLAH_TITIK; v++) {
            if (jarak[u][v] > 0) {
                grafDijkstra[u].push_back({v, (double)jarak[u][v]});
                grafDijkstra[v].push_back({u, (double)jarak[u][v]});
            }
        }
    }
    grafDijkstraSiap = true;
}

// priority_queue dipakai agar simpul terdekat diproses terlebih dahulu.
void dijkstra(int source, vector<double>& dist, vector<int>& parent) {
    if (!grafDijkstraSiap) bangunGrafDijkstra();

    const double TAK_TERHINGGA = numeric_limits<double>::infinity();
    dist.assign(JUMLAH_TITIK, TAK_TERHINGGA);
    parent.assign(JUMLAH_TITIK, -1);
    dist[source] = 0;

    priority_queue<pair<double, int>,
                   vector<pair<double, int>>,
                   greater<pair<double, int>>> antrian;
    antrian.push({0.0, source});

    while (!antrian.empty()) {
        double jarakSekarang = antrian.top().first;
        int u = antrian.top().second;
        antrian.pop();

        if (jarakSekarang > dist[u]) continue;

        for (size_t i = 0; i < grafDijkstra[u].size(); i++) {
            Edge sisi = grafDijkstra[u][i];
            int v = sisi.tujuan;
            double jarakBaru = dist[u] + sisi.jarak;
            if (jarakBaru < dist[v]) {
                dist[v] = jarakBaru;
                parent[v] = u;
                antrian.push({jarakBaru, v});
            }
        }
    }
}

vector<int> buildPath(int target, const vector<int>& parent) {
    vector<int> jalur;
    if (target < 0 || target >= JUMLAH_TITIK || parent[target] == -1) {
        if (target == 0) jalur.push_back(0);
        return jalur;
    }

    for (int v = target; v != -1; v = parent[v]) jalur.push_back(v);
    for (int i = 0, j = (int)jalur.size() - 1; i < j; i++, j--) {
        int temp = jalur[i];
        jalur[i] = jalur[j];
        jalur[j] = temp;
    }
    return jalur;
}

long long hitungBiaya(double jarakKm) {
    return (long long)llround(jarakKm * TARIF_PER_KM);
}

void tampilJalur(const vector<int>& jalur) {
    for (size_t i = 0; i < jalur.size(); i++) {
        cout << jalur[i];
        if (i + 1 < jalur.size()) cout << " -> ";
    }
}

void tampilRingkasanRute(const vector<double>& dist) {
    cout << "\nRingkasan jarak terpendek dari Titik 0:\n";
    cout << left << setw(8) << "Titik" << setw(16) << "Jarak (km)" << "Biaya" << endl;
    cout << "--------+----------------+-----------" << endl;
    for (int i = 1; i < JUMLAH_TITIK; i++) {
        if (dist[i] == numeric_limits<double>::infinity()) {
            cout << left << setw(8) << i << setw(16) << "Tidak terjangkau" << "-" << endl;
        } else {
            cout << left << setw(8) << i << setw(16)
                 << fixed << setprecision(1) << dist[i]
                 << formatRupiah(hitungBiaya(dist[i])) << endl;
        }
    }
    cout << defaultfloat;
}

void tampilTabelGraf() {
    cout << "\nData graf yang digunakan (graf soal UAS Versi B):\n";
    for (int k = 0; k < JUMLAH_SISI; k++) {
        cout << daftarSisi[k][0] << " - " << daftarSisi[k][1]
             << " : " << daftarSisi[k][2] << " km" << endl;
    }
}

void menuFitur6() {
    vector<double> dist;
    vector<int> parent;
    dijkstra(0, dist, parent);

    int pilihan;
    do {
        cout << "\n=== FITUR 6: RUTE TERPENDEK & BIAYA TRANSPORTASI ===\n";
        cout << "Titik awal : 0 (" << namaTitik[0] << ")\n";
        cout << "1. Hitung rute ke satu titik tujuan\n";
        cout << "2. Tampilkan ringkasan ke semua titik\n";
        cout << "3. Kembali ke menu utama\n";
        cout << "Pilih: ";

        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Pilihan harus berupa angka!\n";
            continue;
        }

        if (pilihan == 1) {
            int tujuan;
            while (true) {
                cout << "\nPilih titik tujuan (0-" << JUMLAH_TITIK - 1 << "): ";
                if (!(cin >> tujuan)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Input harus berupa angka!\n";
                    continue;
                }
                if (tujuan < 0 || tujuan >= JUMLAH_TITIK) {
                    cout << "Titik tujuan harus berada di antara 0 sampai "
                         << JUMLAH_TITIK - 1 << "!\n";
                    continue;
                }
                break;
            }

            cout << "\n";
            if (tujuan == 0) {
                cout << "Anda sudah berada di titik awal.\n";
                cout << "Rute terpendek : 0\n";
                cout << "Total jarak    : 0 km\n";
                cout << "Tarif          : " << formatRupiah(TARIF_PER_KM) << " / km\n";
                cout << "Estimasi biaya : " << formatRupiah(0) << endl;
            } else if (dist[tujuan] == numeric_limits<double>::infinity()) {
                cout << "Rute tidak ditemukan: titik " << tujuan
                     << " tidak terjangkau dari Titik 0.\n";
            } else {
                vector<int> jalur = buildPath(tujuan, parent);
                cout << "Rute terpendek : ";
                tampilJalur(jalur);
                cout << endl;
                cout << "Total jarak    : " << fixed << setprecision(1)
                     << dist[tujuan] << " km" << endl;
                cout << "Tarif          : " << formatRupiah(TARIF_PER_KM) << " / km\n";
                cout << "Estimasi biaya : " << formatRupiah(hitungBiaya(dist[tujuan])) << endl;
                cout << defaultfloat;
            }
        } else if (pilihan == 2) {
            tampilRingkasanRute(dist);
            tampilTabelGraf();
        } else if (pilihan != 3) {
            cout << "Pilihan tidak valid!\n";
        }
    } while (pilihan != 3);
}

int main() {
    int pilih;
    do {
        cout << "\n=== NUSANTARA TOUR & TRAVEL ===\n";
        cout << "1. Tampilkan Semua Paket\n";
        cout << "2. Urutkan Paket Wisata (Sorting)\n";
        cout << "3. Cari Paket Wisata (Searching)\n";
        cout << "4. Cari Paket Berdasarkan ID (Hash)\n";
        cout << "5. Simulasi Rekomendasi Urutan Kunjungan (BFS & DFS)\n";
        cout << "6. Rute Terpendek & Biaya Transportasi\n";
        cout << "0. Keluar\n";
        cout << "Pilih: ";
        if (!(cin >> pilih)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            pilih = -1;
        }
        switch (pilih) {
            case 1: cout << endl; tampilSemua(dataAsli, JUMLAH); break;
            case 2: menuSorting(); break;
            case 3: menuSearching(); break;
            case 4: menuHash(); break;
            case 5: menuRekomendasi(); break;
            case 6: menuFitur6(); break;
            case 0: cout << "Terima kasih!\n"; break;
            default: cout << "Pilihan tidak valid!\n";
        }
    } while (pilih != 0);
    return 0;
}