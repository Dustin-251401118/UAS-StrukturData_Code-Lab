#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
#include <vector>
#include <queue>
#include <cmath>
#include <functional>
#include <algorithm>
#include <cstdio>
#include <ctime>
#include <map>
#include <unordered_map>
#include <cctype>
#include <cstdlib>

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

template <typename T>
bool bacaAngka(T &x) {
    if (cin >> x) return true;
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return false;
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
                swap(arr[j], arr[j + 1]);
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
    int pilih = 0;
    cout << "\n===== URUTKAN PAKET WISATA =====\n";
    cout << "1. Berdasarkan Harga (Termurah -> Termahal)\n";
    cout << "2. Berdasarkan Harga (Termahal -> Termurah)\n";
    cout << "3. Berdasarkan Kategori (A-Z), harga termurah -> termahal\n";
    cout << "4. Berdasarkan Kategori (A-Z), harga termahal -> termurah\n";
    cout << "Pilih: ";
    bacaAngka(pilih);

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

int binarySearchRentang(PaketWisata arr[], int n, long minHarga, long maxHarga) {
    int awal = batasBawah(arr, n, minHarga);
    int akhir = (maxHarga == numeric_limits<long>::max()) ? n
                                                          : batasBawah(arr, n, maxHarga + 1);
    if (awal >= akhir) return 0;
    tampilHeader();
    for (int i = awal; i < akhir; i++) tampilBaris(arr[i]);
    return akhir - awal;
}

void menuSearching() {
    int pilih = 0;
    cout << "\n===== CARI PAKET WISATA =====\n";
    cout << "1. Berdasarkan Nama Destinasi (Linear Search)\n";
    cout << "2. Berdasarkan Rentang Harga (Binary Search)\n";
    cout << "Pilih: ";
    bacaAngka(pilih);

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
        if (!bacaAngka(minH)) { cout << "Input harus berupa angka!\n"; return; }
        cout << "Harga maksimum (Rp): ";
        if (!bacaAngka(maxH)) { cout << "Input harus berupa angka!\n"; return; }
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
}

NodeHash *cariHash(int id, int &langkah) {
    langkah = 0;
    NodeHash *bantu = tabelHash[fungsiHash(id)];
    while (bantu != NULL) {
        langkah++;
        if (bantu->data.id == id) return bantu;
        bantu = bantu->next;
    }
    return NULL;
}

void tampilTabelHash() {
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
    int pilih = 0;
    cout << "\n===== CARI PAKET BERDASARKAN ID (HASH) =====\n";
    cout << "1. Cari berdasarkan ID paket\n";
    cout << "2. Tampilkan isi tabel hash\n";
    cout << "Pilih: ";
    bacaAngka(pilih);

    if (pilih == 1) {
        int id;
        cout << "Masukkan ID paket (201-220): ";
        if (!bacaAngka(id)) { cout << "Input harus berupa angka!\n"; return; }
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

void bangunGraf() {
    for (int i = 0; i < JUMLAH_TITIK; i++)
        for (int j = 0; j < JUMLAH_TITIK; j++) jarak[i][j] = 0;
    for (int k = 0; k < JUMLAH_SISI; k++) {
        int a = daftarSisi[k][0], b = daftarSisi[k][1], w = daftarSisi[k][2];
        jarak[a][b] = w;
        jarak[b][a] = w;
    }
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
        int tetangga[JUMLAH_TITIK], n = 0;
        for (int v = 0; v < JUMLAH_TITIK; v++)
            if (jarak[u][v] > 0 && !dikunjungi[v]) tetangga[n++] = v;
        for (int i = 1; i < n; i++) {
            int kunci = tetangga[i];
            int j = i - 1;
            while (j >= 0 && jarak[u][tetangga[j]] > jarak[u][kunci]) {
                tetangga[j + 1] = tetangga[j];
                j--;
            }
            tetangga[j + 1] = kunci;
        }
        for (int i = 0; i < n; i++) {
            int v = tetangga[i];
            dikunjungi[v] = true;
            lompatan[v] = lompatan[u] + 1;
            antrian[belakang++] = v;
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
    const int awal = 0;
    int pilih = 0;
    cout << "\n===== SIMULASI REKOMENDASI URUTAN KUNJUNGAN =====\n";
    for (int i = 0; i < JUMLAH_TITIK; i++)
        cout << "Titik " << i << " : " << namaTitik[i] << endl;
    cout << "\nTitik awal : 0 (" << namaTitik[awal] << ")\n";
    cout << "1. BFS (dari yang terdekat)\n";
    cout << "2. DFS (telusuri sedalam mungkin)\n";
    cout << "3. Bandingkan BFS dan DFS\n";
    cout << "Pilih: ";
    bacaAngka(pilih);
    if (pilih < 1 || pilih > 3) { cout << "Pilihan tidak valid!\n"; return; }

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
}

//fitur 6:rute terpendek (Dijkstra)

const int TARIF_PER_KM = 3500;

// priority_queue dipakai agar simpul terdekat diproses terlebih dahulu.
void dijkstra(int source, vector<double>& dist, vector<int>& parent) {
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

        for (int v = 0; v < JUMLAH_TITIK; v++) {
            if (jarak[u][v] == 0) continue;
            double jarakBaru = dist[u] + jarak[u][v];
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
    reverse(jalur.begin(), jalur.end());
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

    int pilihan = 0;
    do {
        cout << "\n=== FITUR 6: RUTE TERPENDEK & BIAYA TRANSPORTASI ===\n";
        cout << "Titik awal : 0 (" << namaTitik[0] << ")\n";
        cout << "1. Hitung rute ke satu titik tujuan\n";
        cout << "2. Tampilkan ringkasan ke semua titik\n";
        cout << "3. Kembali ke menu utama\n";
        cout << "Pilih: ";

        if (!bacaAngka(pilihan)) {
            pilihan = 0;
            cout << "Pilihan harus berupa angka!\n";
            continue;
        }

        if (pilihan == 1) {
            int tujuan;
            while (true) {
                cout << "\nPilih titik tujuan (0-" << JUMLAH_TITIK - 1 << "): ";
                if (!bacaAngka(tujuan)) {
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

struct Tanggal {
    int d = 0, m = 0, y = 0;
    int key() const { return y * 10000 + m * 100 + d; }
    string str() const {
        char buf[64];
        snprintf(buf, sizeof(buf), "%02d-%02d-%04d", d, m, y);
        return buf;
    }
    bool operator==(const Tanggal& o) const { return key() == o.key(); }
};

struct ItemCart {
    int paketId;
    int peserta;
    Tanggal tanggal;
};

struct ItemBooking {
    int paketId;
    string nama;
    string kategori;
    int peserta;
    Tanggal tanggal;
    long long total;
};

struct Booking {
    string kode;
    string pemesan;
    string metode;
    string waktu;
    string status;
    vector<ItemBooking> items;
    long long total;
};

struct HitungItem {
    const PaketWisata* paket;
    long long subtotal;
    long long diskon;
    long long total;
};

// KONSTANTA & DATA
const int MAKS_PESERTA = 20;
const int MAKS_ITEM_CART = 10;
const vector<string> KATEGORI = {"Alam", "Kuliner", "Sejarah", "Hiburan"};

// Hash aturan diskon: minimal peserta => persen (urut dari terbesar)
const map<int, double, greater<int>> DISKON_RULES = {{10, 0.10}, {5, 0.05}};

// Hash metode pembayaran
const map<int, string> METODE_BAYAR = {
    {1, "Transfer Bank"}, {2, "E-Wallet"}, {3, "Kartu Kredit"}, {4, "Tunai di Kantor"}};

// STATE APLIKASI
vector<ItemCart> keranjang;  // Array keranjang
vector<Booking> riwayat;     // Array riwayat
int counterBooking = 0;

// HELPER UMUM
string potong(const string& s, size_t n) { return s.size() > n ? s.substr(0, n) : s; }

void garis(char c = '=', int n = 78) { cout << string(n, c) << "\n"; }

void judul(const string& teks) {
    cout << "\n";
    garis();
    cout << "  " << teks << "\n";
    garis();
}

string trim(const string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

string tanya(const string& prompt) {
    cout << prompt << ": ";
    string line;
    if (!getline(cin, line)) {  // EOF
        cout << "\n";
        exit(0);
    }
    return trim(line);
}

bool semuaDigit(const string& s) {
    return !s.empty() && s.size() <= 9 &&
           all_of(s.begin(), s.end(), [](unsigned char c) { return isdigit(c); });
}

int tanyaAngka(const string& prompt, int mn, int mx) {
    while (true) {
        string in = tanya(prompt + " (" + to_string(mn) + "-" + to_string(mx) + ")");
        if (semuaDigit(in)) {
            int v = stoi(in);
            if (v >= mn && v <= mx) return v;
        }
        cout << "  [!] Input tidak valid. Masukkan angka " << mn << " sampai " << mx << ".\n";
    }
}

bool kabisat(int y) { return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0; }

int hariDalamBulan(int m, int y) {
    static const int h[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return (m == 2 && kabisat(y)) ? 29 : h[m - 1];
}

Tanggal hariIni() {
    time_t t = time(nullptr);
    tm* lt = localtime(&t);
    return {lt->tm_mday, lt->tm_mon + 1, lt->tm_year + 1900};
}

string tanggalHariIniCompact() {
    char buf[64];
    Tanggal t = hariIni();
    snprintf(buf, sizeof(buf), "%04d%02d%02d", t.y, t.m, t.d);
    return buf;
}

string waktuSekarang() {
    time_t t = time(nullptr);
    char buf[32];
    strftime(buf, sizeof(buf), "%d-%m-%Y %H:%M", localtime(&t));
    return buf;
}

bool parseTanggal(const string& s, Tanggal& out) {
    if (s.size() != 10 || s[2] != '-' || s[5] != '-') return false;
    string sd = s.substr(0, 2), sm = s.substr(3, 2), sy = s.substr(6, 4);
    for (const string* p : {&sd, &sm, &sy})
        if (!all_of(p->begin(), p->end(), [](unsigned char c) { return isdigit(c); })) return false;
    int d = stoi(sd), m = stoi(sm), y = stoi(sy);
    if (y < 1900 || m < 1 || m > 12 || d < 1 || d > hariDalamBulan(m, y)) return false;
    out = {d, m, y};
    return true;
}

Tanggal tanyaTanggal() {
    while (true) {
        string in = tanya("Tanggal keberangkatan (DD-MM-YYYY)");
        Tanggal t;
        if (!parseTanggal(in, t)) {
            cout << "  [!] Format tanggal salah. Contoh: 25-12-2026\n";
        } else if (t.key() < hariIni().key()) {
            cout << "  [!] Tanggal tidak boleh di masa lalu.\n";
        } else {
            return t;
        }
    }
}

void tekanEnter() { tanya("\nTekan ENTER untuk kembali"); }

string upper(string s) {
    transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return toupper(c); });
    return s;
}

// PERHITUNGAN
double diskonPersen(int peserta) {
    for (const auto& r : DISKON_RULES)
        if (peserta >= r.first) return r.second;
    return 0.0;
}

const PaketWisata& ambilPaket(int id) {
    int langkah;
    return cariHash(id, langkah)->data;
}

HitungItem hitungItem(const ItemCart& it) {
    const PaketWisata& p = ambilPaket(it.paketId);
    long long subtotal = (long long)p.harga * it.peserta;
    long long diskon = (long long)(subtotal * diskonPersen(it.peserta) + 0.5);
    return {&p, subtotal, diskon, subtotal - diskon};
}

long long totalKeranjang() {
    long long t = 0;
    for (const auto& it : keranjang) t += hitungItem(it).total;
    return t;
}

// KATALOG
void menuKatalog() {
    judul("KATALOG PAKET WISATA");
    cout << "Filter kategori: 0=Semua, 1=Alam, 2=Kuliner, 3=Sejarah, 4=Hiburan\n";
    int pilih = tanyaAngka("Pilih", 0, 4);

    cout << "\n";
    tampilHeader();
    for (int i = 0; i < JUMLAH; i++)
        if (pilih == 0 || dataAsli[i].kategori == KATEGORI[pilih - 1]) tampilBaris(dataAsli[i]);
    tekanEnter();
}

// KERANJANG
void tampilkanKeranjang() {
    if (keranjang.empty()) {
        cout << "  Keranjang masih kosong.\n";
        return;
    }
    cout << left << setw(4) << "No" << setw(28) << "Paket" << setw(12) << "Tanggal" << setw(5)
         << "Org" << setw(14) << "Subtotal" << setw(13) << "Diskon" << "Total\n";
    garis('-');
    for (size_t i = 0; i < keranjang.size(); ++i) {
        HitungItem h = hitungItem(keranjang[i]);
        cout << left << setw(4) << i + 1 << setw(28) << potong(h.paket->nama, 27) << setw(12)
             << keranjang[i].tanggal.str() << setw(5) << keranjang[i].peserta << setw(14)
             << formatRupiah(h.subtotal) << setw(13) << formatRupiah(h.diskon)
             << formatRupiah(h.total) << "\n";
    }
    garis('-');
    cout << left << setw(62) << "TOTAL KERANJANG" << formatRupiah(totalKeranjang()) << "\n";
    cout << "  (Diskon: >=5 orang 5%, >=10 orang 10%)\n";
}

void menuLihatKeranjang() {
    judul("ISI KERANJANG BOOKING");
    tampilkanKeranjang();
    tekanEnter();
}

void tambahKeKeranjang() {
    judul("TAMBAH PAKET KE KERANJANG");
    if ((int)keranjang.size() >= MAKS_ITEM_CART) {
        cout << "  [!] Keranjang penuh (maksimal " << MAKS_ITEM_CART << " item).\n";
        return tekanEnter();
    }
    tampilSemua(dataAsli, JUMLAH);
    cout << "\n";

    int id = tanyaAngka("ID paket", dataAsli[0].id, dataAsli[JUMLAH - 1].id);
    const PaketWisata& p = ambilPaket(id);
    int peserta = tanyaAngka("Jumlah peserta", 1, MAKS_PESERTA);
    Tanggal tgl = tanyaTanggal();

    // Paket & tanggal sama -> gabungkan peserta
    auto it = find_if(keranjang.begin(), keranjang.end(),
                      [&](const ItemCart& c) { return c.paketId == id && c.tanggal == tgl; });
    if (it != keranjang.end()) {
        int gabung = it->peserta + peserta;
        if (gabung > MAKS_PESERTA) {
            cout << "  [!] Total peserta untuk paket & tanggal ini melebihi " << MAKS_PESERTA << ".\n";
            return tekanEnter();
        }
        it->peserta = gabung;
        cout << "  [OK] Peserta '" << p.nama << "' ditambah menjadi " << gabung << " orang.\n";
    } else {
        keranjang.push_back({id, peserta, tgl});
        cout << "  [OK] '" << p.nama << "' (" << peserta << " orang) ditambahkan ke keranjang.\n";
    }
    tekanEnter();
}

void ubahItem() {
    judul("UBAH JUMLAH PESERTA");
    if (keranjang.empty()) {
        cout << "  Keranjang kosong.\n";
        return tekanEnter();
    }
    tampilkanKeranjang();
    int idx = tanyaAngka("\nNomor item yang diubah", 1, (int)keranjang.size()) - 1;
    keranjang[idx].peserta = tanyaAngka("Jumlah peserta baru", 1, MAKS_PESERTA);
    cout << "  [OK] Jumlah peserta diperbarui.\n";
    tekanEnter();
}

void hapusItem() {
    judul("HAPUS ITEM KERANJANG");
    if (keranjang.empty()) {
        cout << "  Keranjang kosong.\n";
        return tekanEnter();
    }
    tampilkanKeranjang();
    int idx = tanyaAngka("\nNomor item yang dihapus", 1, (int)keranjang.size()) - 1;
    string nama = ambilPaket(keranjang[idx].paketId).nama;
    keranjang.erase(keranjang.begin() + idx);
    cout << "  [OK] '" << nama << "' dihapus dari keranjang.\n";
    tekanEnter();
}

void kosongkanKeranjang() {
    judul("KOSONGKAN KERANJANG");
    if (keranjang.empty()) {
        cout << "  Keranjang sudah kosong.\n";
        return tekanEnter();
    }
    string j = tanya("Yakin kosongkan semua item? (y/n)");
    if (j == "y" || j == "Y") {
        keranjang.clear();
        cout << "  [OK] Keranjang dikosongkan.\n";
    } else {
        cout << "  Dibatalkan.\n";
    }
    tekanEnter();
}

// CHECKOUT
void checkout() {
    judul("CHECKOUT");
    if (keranjang.empty()) {
        cout << "  Keranjang kosong, tidak ada yang di-checkout.\n";
        return tekanEnter();
    }
    tampilkanKeranjang();
    cout << "\n";

    string nama;
    while (true) {
        nama = tanya("Nama pemesan");
        if (!nama.empty()) break;
        cout << "  [!] Nama tidak boleh kosong.\n";
    }

    cout << "\nMetode pembayaran:\n";
    for (const auto& kv : METODE_BAYAR) cout << "  " << kv.first << ". " << kv.second << "\n";
    string metode = METODE_BAYAR.at(tanyaAngka("Pilih metode", 1, (int)METODE_BAYAR.size()));

    string konf = tanya("\nKonfirmasi checkout " + formatRupiah(totalKeranjang()) + "? (y/n)");
    if (konf != "y" && konf != "Y") {
        cout << "  Checkout dibatalkan.\n";
        return tekanEnter();
    }

    ++counterBooking;
    char nomor[32];
    snprintf(nomor, sizeof(nomor), "%03d", counterBooking);

    Booking b;
    b.kode = "NTT-" + tanggalHariIniCompact() + "-" + nomor;
    b.pemesan = nama;
    b.metode = metode;
    b.waktu = waktuSekarang();
    b.status = "Dikonfirmasi";
    b.total = totalKeranjang();
    for (const auto& it : keranjang) {
        HitungItem h = hitungItem(it);
        b.items.push_back({it.paketId, h.paket->nama, h.paket->kategori, it.peserta, it.tanggal, h.total});
    }
    riwayat.push_back(b);
    keranjang.clear();

    cout << "\n  [OK] Booking berhasil! Kode: " << b.kode << "\n";
    cout << "  Total dibayar: " << formatRupiah(b.total) << " (" << metode << ")\n";
    tekanEnter();
}

// RIWAYAT
void cetakDetailBooking(const Booking& b) {
    garis('-');
    cout << "Kode     : " << b.kode << "\n";
    cout << "Pemesan  : " << b.pemesan << "\n";
    cout << "Waktu    : " << b.waktu << "\n";
    cout << "Metode   : " << b.metode << "\n";
    cout << "Status   : " << b.status << "\n";
    cout << "Item     :\n";
    for (size_t i = 0; i < b.items.size(); ++i) {
        const auto& it = b.items[i];
        cout << "  " << i + 1 << ". " << left << setw(28) << potong(it.nama, 27) << setw(10)
             << it.kategori << setw(12) << it.tanggal.str() << setw(3) << it.peserta << "org  "
             << formatRupiah(it.total) << "\n";
    }
    cout << "Total    : " << formatRupiah(b.total) << "\n";
    garis('-');
}

void menuRiwayat() {
    judul("RIWAYAT PEMESANAN");
    if (riwayat.empty()) {
        cout << "  Belum ada riwayat pemesanan.\n";
        return tekanEnter();
    }
    cout << left << setw(19) << "Kode" << setw(17) << "Pemesan" << setw(13) << "Status" << setw(6)
         << "Item" << "Total\n";
    garis('-');
    for (const auto& b : riwayat) {
        cout << left << setw(19) << b.kode << setw(17) << potong(b.pemesan, 16) << setw(13)
             << b.status << setw(6) << b.items.size() << formatRupiah(b.total) << "\n";
    }

    cout << "\nKetik kode booking untuk melihat detail (kosongkan untuk kembali)\n";
    string kode = upper(tanya("Kode"));
    if (kode.empty()) return;

    auto it = find_if(riwayat.begin(), riwayat.end(), [&](const Booking& b) { return b.kode == kode; });
    if (it != riwayat.end())
        cetakDetailBooking(*it);
    else
        cout << "  [!] Kode booking tidak ditemukan.\n";
    tekanEnter();
}

void batalkanBooking() {
    judul("BATALKAN BOOKING");
    bool adaAktif = false;
    for (const auto& b : riwayat) {
        if (b.status == "Dikonfirmasi") {
            adaAktif = true;
            cout << "  " << b.kode << "  " << b.pemesan << "  " << formatRupiah(b.total) << "\n";
        }
    }
    if (!adaAktif) {
        cout << "  Tidak ada booking aktif.\n";
        return tekanEnter();
    }

    string kode = upper(tanya("\nKode booking yang dibatalkan"));
    auto it = find_if(riwayat.begin(), riwayat.end(),
                      [&](const Booking& b) { return b.kode == kode && b.status == "Dikonfirmasi"; });
    if (it == riwayat.end()) {
        cout << "  [!] Kode tidak ditemukan / sudah dibatalkan.\n";
    } else {
        string j = tanya("Yakin batalkan " + it->kode + "? (y/n)");
        if (j == "y" || j == "Y") {
            it->status = "Dibatalkan";
            cout << "  [OK] Booking dibatalkan.\n";
        } else {
            cout << "  Dibatalkan.\n";
        }
    }
    tekanEnter();
}

void laporanRingkasan() {
    judul("RINGKASAN PEMESANAN PER KATEGORI");

    // Hash agregasi: kategori => peserta, pendapatan; nama paket => peserta
    unordered_map<string, pair<int, long long>> agregat;
    unordered_map<string, int> populer;
    for (const auto& b : riwayat) {
        if (b.status == "Dibatalkan") continue;
        for (const auto& it : b.items) {
            agregat[it.kategori].first += it.peserta;
            agregat[it.kategori].second += it.total;
            populer[it.nama] += it.peserta;
        }
    }
    if (agregat.empty()) {
        cout << "  Belum ada data booking aktif.\n";
        return tekanEnter();
    }

    cout << left << setw(11) << "Kategori" << setw(11) << "Peserta" << "Pendapatan\n";
    garis('-');
    long long totalSemua = 0;
    for (const auto& k : KATEGORI) {
        auto f = agregat.find(k);
        if (f == agregat.end()) continue;
        cout << left << setw(11) << k << setw(11) << f->second.first
             << formatRupiah(f->second.second) << "\n";
        totalSemua += f->second.second;
    }
    garis('-');
    cout << left << setw(22) << "TOTAL" << formatRupiah(totalSemua) << "\n";

    auto top = max_element(populer.begin(), populer.end(), [](const auto& a, const auto& b) {
        return a.second < b.second || (a.second == b.second && a.first > b.first);
    });
    cout << "\nPaket terpopuler: " << top->first << " (" << top->second << " peserta)\n";
    tekanEnter();
}

// MENU UTAMA
void menuUtama() {
    while (true) {
        judul("NUSANTARA TOUR & TRAVEL - KERANJANG & RIWAYAT");
        cout << "  Keranjang: " << keranjang.size() << " item | Riwayat: " << riwayat.size()
             << " booking\n\n";
        cout << "  1. Lihat Katalog Paket\n"
                "  2. Tambah Paket ke Keranjang\n"
                "  3. Lihat Keranjang\n"
                "  4. Ubah Jumlah Peserta\n"
                "  5. Hapus Item Keranjang\n"
                "  6. Kosongkan Keranjang\n"
                "  7. Checkout\n"
                "  8. Riwayat Pemesanan\n"
                "  9. Batalkan Booking\n"
                "  10. Ringkasan per Kategori\n"
                "  0. Keluar\n";

        switch (tanyaAngka("Pilih menu", 0, 10)) {
            case 1: menuKatalog(); break;
            case 2: tambahKeKeranjang(); break;
            case 3: menuLihatKeranjang(); break;
            case 4: ubahItem(); break;
            case 5: hapusItem(); break;
            case 6: kosongkanKeranjang(); break;
            case 7: checkout(); break;
            case 8: menuRiwayat(); break;
            case 9: batalkanBooking(); break;
            case 10: laporanRingkasan(); break;
            case 0:
                cout << "\nTerima kasih telah menggunakan Nusantara Tour & Travel!\n";
                return;
        }
    }
}

void jalankanFitur4() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    menuUtama();
}

// Fitur 7: Perencanaan Jalur Shuttle Bus Wisata (Minimum Spanning Tree)

struct Edge {
    int asal, tujuan, bobot;
};

int induk[JUMLAH_TITIK];

int findParent(int x) {
    if (induk[x] == x)
        return x;
    return induk[x] = findParent(induk[x]);
}

void unionSet(int a, int b) {
    induk[findParent(a)] = findParent(b);
}

void minimumSpanningTree() {
    vector<Edge> edges;
    for (int k = 0; k < JUMLAH_SISI; k++)
        edges.push_back({daftarSisi[k][0], daftarSisi[k][1], daftarSisi[k][2]});

    stable_sort(edges.begin(), edges.end(),
        [](const Edge& a, const Edge& b) { return a.bobot < b.bobot; });

    for (int i = 0; i < JUMLAH_TITIK; i++) induk[i] = i;

    int totalJarak = 0;
    int jumlahJalur = 0;

    cout << "\n=== JALUR SHUTTLE BUS MINIMUM ===\n";
    for (const Edge& e : edges) {
        int u = findParent(e.asal);
        int v = findParent(e.tujuan);
        if (u != v) {
            cout << "Titik " << e.asal
                 << " - Titik " << e.tujuan
                 << " : " << e.bobot << " km\n";
            unionSet(u, v);
            totalJarak += e.bobot;
            jumlahJalur++;
            if (jumlahJalur == JUMLAH_TITIK - 1) break;
        }
    }
    cout << "--------------------------------\n";
    cout << "Total Jarak Minimum: " << totalJarak << " km\n";
}

int main() {
    bangunTabelHash(dataAsli, JUMLAH);
    bangunGraf();

    int pilih = -1;
    do {
        cout << "\n=== NUSANTARA TOUR & TRAVEL ===\n";
        cout << "1. Tampilkan Semua Paket\n";
        cout << "2. Urutkan Paket Wisata (Sorting)\n";
        cout << "3. Cari Paket Wisata (Searching)\n";
        cout << "4. Cari Paket Berdasarkan ID (Hash)\n";
        cout << "5. Simulasi Rekomendasi Urutan Kunjungan (BFS & DFS)\n";
        cout << "6. Rute Terpendek & Biaya Transportasi\n";
        cout << "7. Perencanaan Jalur Shuttle Bus Wisata (MST)\n";
        cout << "8. Booking Paket Wisata\n";
        cout << "0. Keluar\n";
        cout << "Pilih: ";

        if (!bacaAngka(pilih)) pilih = -1;

        switch (pilih) {
            case 1: cout << endl; tampilSemua(dataAsli, JUMLAH); break;
            case 2: menuSorting(); break;
            case 3: menuSearching(); break;
            case 4: menuHash(); break;
            case 5: menuRekomendasi(); break;
            case 6: menuFitur6(); break;
            case 7: minimumSpanningTree(); break;
            case 8: jalankanFitur4(); break;
            case 0: cout << "Terima kasih!\n"; break;
            default: cout << "Pilihan tidak valid!\n";
        }
    } while (pilih != 0);

    return 0;
}
