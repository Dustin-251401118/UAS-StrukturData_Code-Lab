#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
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

string formatRupiah(long angka) {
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

int main() {
    int pilih;
    do {
        cout << "\n=== NUSANTARA TOUR & TRAVEL ===\n";
        cout << "1. Tampilkan Semua Paket\n";
        cout << "2. Urutkan Paket Wisata (Sorting)\n";
        cout << "3. Cari Paket Wisata (Searching)\n";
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
            case 0: cout << "Terima kasih!\n"; break;
            default: cout << "Pilihan tidak valid!\n";
        }
    } while (pilih != 0);
    return 0;
}