#include <algorithm>
#include <cstdio>
#include <ctime>
#include <functional>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

struct Paket {
    int id;
    string nama;
    string kategori;
    long long harga;
    int durasi;
};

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
    const Paket* paket;
    long long subtotal;
    long long diskon;
    long long total;
};

// KONSTANTA & DATA
const int MAKS_PESERTA = 20;
const int MAKS_ITEM_CART = 10;
const vector<string> KATEGORI = {"Alam", "Kuliner", "Sejarah", "Hiburan"};

// 20 paket wisata (Array), 4 kategori x 5 paket
const vector<Paket> PAKET = {
    // Alam
    {1, "Danau Toba 3 Hari", "Alam", 1850000, 3},
    {2, "Bromo Sunrise Tour", "Alam", 1200000, 2},
    {3, "Raja Ampat Explorer", "Alam", 6500000, 4},
    {4, "Pulau Komodo Trip", "Alam", 4200000, 3},
    {5, "Bukit Lawang Orangutan", "Alam", 1450000, 2},
    // Kuliner
    {6, "Kuliner Medan Legendaris", "Kuliner", 650000, 1},
    {7, "Wisata Kuliner Yogyakarta", "Kuliner", 750000, 2},
    {8, "Jelajah Rasa Bandung", "Kuliner", 700000, 2},
    {9, "Kuliner Pecinan Semarang", "Kuliner", 600000, 1},
    {10, "Street Food Surabaya", "Kuliner", 550000, 1},
    // Sejarah
    {11, "Borobudur & Prambanan", "Sejarah", 1350000, 2},
    {12, "Kota Tua Jakarta", "Sejarah", 500000, 1},
    {13, "Istana Maimun & Tjong A Fie", "Sejarah", 450000, 1},
    {14, "Benteng Fort Rotterdam", "Sejarah", 1600000, 2},
    {15, "Trowulan Majapahit", "Sejarah", 900000, 1},
    // Hiburan
    {16, "Dufan & Ancol Fun Day", "Hiburan", 800000, 1},
    {17, "Bali Night Entertainment", "Hiburan", 2300000, 3},
    {18, "Jatim Park Batu", "Hiburan", 950000, 2},
    {19, "Trans Studio Bandung", "Hiburan", 850000, 1},
    {20, "Waterbom & Beach Club Bali", "Hiburan", 1750000, 2}};

// Hash: id => paket (pencarian O(1))
unordered_map<int, Paket> INDEKS_PAKET;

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
string rupiah(long long angka) {
    string s = to_string(angka);
    string hasil;
    int cnt = 0;
    for (int i = (int)s.size() - 1; i >= 0; --i) {
        hasil.insert(hasil.begin(), s[i]);
        if (++cnt % 3 == 0 && i > 0) hasil.insert(hasil.begin(), '.');
    }
    return "Rp " + hasil;
}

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

// PERHITUNGAN
double diskonPersen(int peserta) {
    for (const auto& r : DISKON_RULES)
        if (peserta >= r.first) return r.second;
    return 0.0;
}

HitungItem hitungItem(const ItemCart& it) {
    const Paket& p = INDEKS_PAKET.at(it.paketId);
    long long subtotal = p.harga * it.peserta;
    long long diskon = (long long)(subtotal * diskonPersen(it.peserta) + 0.5);
    return {&p, subtotal, diskon, subtotal - diskon};
}

long long totalKeranjang() {
    long long t = 0;
    for (const auto& it : keranjang) t += hitungItem(it).total;
    return t;
}

// KATALOG
void tampilkanKatalog(const vector<Paket>& daftar) {
    cout << left << setw(4) << "ID" << setw(30) << "Nama Paket" << setw(10) << "Kategori"
         << setw(8) << "Durasi" << "Harga/Orang\n";
    garis('-');
    for (const auto& p : daftar) {
        cout << left << setw(4) << p.id << setw(30) << potong(p.nama, 29) << setw(10) << p.kategori
             << setw(8) << (to_string(p.durasi) + " hr") << rupiah(p.harga) << "\n";
    }
}

void menuKatalog() {
    judul("KATALOG PAKET WISATA");
    cout << "Filter kategori: 0=Semua, 1=Alam, 2=Kuliner, 3=Sejarah, 4=Hiburan\n";
    int pilih = tanyaAngka("Pilih", 0, 4);
    vector<Paket> daftar;
    for (const auto& p : PAKET)
        if (pilih == 0 || p.kategori == KATEGORI[pilih - 1]) daftar.push_back(p);
    cout << "\n";
    tampilkanKatalog(daftar);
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
             << rupiah(h.subtotal) << setw(13) << rupiah(h.diskon) << rupiah(h.total) << "\n";
    }
    garis('-');
    cout << left << setw(62) << "TOTAL KERANJANG" << rupiah(totalKeranjang()) << "\n";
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
    tampilkanKatalog(PAKET);
    cout << "\n";
    int id = tanyaAngka("ID paket", 1, (int)PAKET.size());
    const Paket& p = INDEKS_PAKET.at(id);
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
    string nama = INDEKS_PAKET.at(keranjang[idx].paketId).nama;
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

    string konf = tanya("\nKonfirmasi checkout " + rupiah(totalKeranjang()) + "? (y/n)");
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
    cout << "  Total dibayar: " << rupiah(b.total) << " (" << metode << ")\n";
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
             << rupiah(it.total) << "\n";
    }
    cout << "Total    : " << rupiah(b.total) << "\n";
    garis('-');
}

string upper(string s) {
    transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return toupper(c); });
    return s;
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
             << b.status << setw(6) << b.items.size() << rupiah(b.total) << "\n";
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
            cout << "  " << b.kode << "  " << b.pemesan << "  " << rupiah(b.total) << "\n";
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
        cout << left << setw(11) << k << setw(11) << f->second.first << rupiah(f->second.second) << "\n";
        totalSemua += f->second.second;
    }
    garis('-');
    cout << left << setw(22) << "TOTAL" << rupiah(totalSemua) << "\n";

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

int main() {
    for (const auto& p : PAKET) INDEKS_PAKET[p.id] = p;  // bangun indeks hash
    menuUtama();
    return 0;
}