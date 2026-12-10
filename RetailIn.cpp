// ============================================================================
// File: RetailIn.cpp
// Lokasi: C:/NewDaspro/RetailIn.cpp
// Deskripsi: Aplikasi kasir sederhana berbasis terminal (CLI) sesuai PRD RetailIn.
//            Dibangun untuk tugas mata kuliah Dasar Pemrograman.
//            Hanya menggunakan konsep yang diajarkan di materi:
//            - struct, vector
//            - perulangan (for/while/do-while)
//            - percabangan (if/else/switch)
//            - I/O standar (cin/cout)
//            - operator aritmatika (+, -, *, /)
//            - tipe data: int, double, string, bool, long long
//            - main() dengan tipe return int
//
// TIDAK digunakan: <ctime>, <sstream>, <iomanip>, <algorithm>, <cctype>, <cmath>
// Tanggal transaksi diinput manual oleh user.
// ============================================================================

#include <iostream>
#include <string>
#include <vector>

using namespace std;

// ================= KONSTANTA =================
const double PAJAK = 0.11;

// ================= STRUKTUR DATA =================
struct Barang {
    string kode;
    string nama;
    string kategori;
    double harga;
    int stok;
};

struct Member {
    string username;
    string nama;
    long long poin;
};

struct ItemKeranjang {
    string kode;
    string nama;
    int jumlah;
    double hargaSatuan;
    double subtotal;
};

struct Transaksi {
    string tanggal;
    string usernameMember;
    vector<ItemKeranjang> items;
    double subtotal;
    double pajak;
    double total;
    double uangBayar;
    double kembalian;
    long long poinDiperoleh;
    long long poinDigunakan;
};

// ================= STATE GLOBAL =================
vector<Barang> semuaBarang;
vector<Member> anggota;
vector<Transaksi> riwayatTransaksi;
vector<ItemKeranjang> keranjang;

// ================= HELPER =================
string formatRupiah(double nilai) {
    long long angka = (long long)nilai;
    string s = to_string(angka);
    string hasil;
    int count = 0;
    for (int i = (int)s.size() - 1; i >= 0; --i) {
        hasil.push_back(s[i]);
        count++;
        if (count == 3 && i > 0) {
            hasil.push_back('.');
            count = 0;
        }
    }
    string balik;
    for (int i = (int)hasil.size() - 1; i >= 0; --i) {
        balik.push_back(hasil[i]);
    }
    return "Rp " + balik;
}

int cariBarangIndex(string kode) {
    for (int i = 0; i < (int)semuaBarang.size(); i++) {
        if (semuaBarang[i].kode == kode) return i;
    }
    return -1;
}

int cariMemberIndex(string username) {
    for (int i = 0; i < (int)anggota.size(); i++) {
        if (anggota[i].username == username) return i;
    }
    return -1;
}

// ================= INISIALISASI DATA DEFAULT =================
void inisialisasiDataDefault() {
    if (!semuaBarang.empty()) return;

    struct DataBarang {
        string kode, nama, kategori;
        double harga;
        int stok;
    };
    DataBarang defaults[] = {
        {"SB001", "Beras", "Sembako & Kebutuhan Pokok", 15000, 100},
        {"SB002", "Minyak Goreng", "Sembako & Kebutuhan Pokok", 18000, 80},
        {"SB003", "Gula Pasir", "Sembako & Kebutuhan Pokok", 16000, 75},
        {"SB004", "Telur Ayam", "Sembako & Kebutuhan Pokok", 28000, 50},
        {"SB005", "Tepung Terigu", "Sembako & Kebutuhan Pokok", 12000, 60},
        {"PT001", "Pupuk Urea", "Sarana Produksi Pertanian", 12000, 50},
        {"PT002", "Pupuk NPK", "Sarana Produksi Pertanian", 15000, 40},
        {"PT003", "Bibit Padi", "Sarana Produksi Pertanian", 25000, 100},
        {"RT001", "Sapu", "Alat Kebutuhan Rumah Tangga", 15000, 30},
        {"RT002", "Ember", "Alat Kebutuhan Rumah Tangga", 12000, 25},
        {"UM001", "Keripik Singkong", "Produk Lokal & UMKM Desa", 10000, 40},
        {"UM002", "Keripik Pisang", "Produk Lokal & UMKM Desa", 12000, 35},
        {"KS001", "Paracetamol", "Obat-obatan & Kesehatan", 5000, 100},
        {"KS002", "Vitamin C", "Obat-obatan & Kesehatan", 10000, 75}
    };
    for (int i = 0; i < 14; i++) {
        semuaBarang.push_back({defaults[i].kode, defaults[i].nama, defaults[i].kategori, defaults[i].harga, defaults[i].stok});
    }
}

// ================= FITUR: INPUT BARANG (Transaksi Baru) =================
void inputBarangKeKeranjang() {
    while (true) {
        cout << "\n=== INPUT BARANG ===" << endl;
        cout << "Masukkan kode barang (atau 'selesai' untuk akhiri): ";
        string kode;
        cin >> kode;

        if (kode == "selesai") {
            cout << "Selesai input barang." << endl;
            break;
        }

        int idx = cariBarangIndex(kode);
        if (idx == -1) {
            cout << "Barang tidak ditemukan." << endl;
            continue;
        }

        cout << "Barang: " << semuaBarang[idx].nama << " (" << formatRupiah(semuaBarang[idx].harga) << ")" << endl;
        cout << "Stok tersedia: " << semuaBarang[idx].stok << endl;
        cout << "Masukkan jumlah: ";
        int jumlah;
        cin >> jumlah;

        if (jumlah <= 0) {
            cout << "Jumlah tidak valid." << endl;
            continue;
        }

        if (jumlah > semuaBarang[idx].stok) {
            cout << "Stok tidak mencukupi! Tersisa: " << semuaBarang[idx].stok << endl;
            continue;
        }

        bool found = false;
        for (int i = 0; i < (int)keranjang.size(); i++) {
            if (keranjang[i].kode == kode) {
                keranjang[i].jumlah += jumlah;
                keranjang[i].subtotal = keranjang[i].jumlah * keranjang[i].hargaSatuan;
                found = true;
                break;
            }
        }
        if (!found) {
            ItemKeranjang item;
            item.kode = kode;
            item.nama = semuaBarang[idx].nama;
            item.jumlah = jumlah;
            item.hargaSatuan = semuaBarang[idx].harga;
            item.subtotal = jumlah * semuaBarang[idx].harga;
            keranjang.push_back(item);
        }
        semuaBarang[idx].stok -= jumlah;
        cout << jumlah << " x " << semuaBarang[idx].nama << " ditambahkan ke keranjang." << endl;
    }
}

// ================= FITUR: KONFIRMASI DAN PEMBAYARAN =================
void konfirmasiDanBayar() {
    if (keranjang.empty()) {
        cout << "Keranjang kosong." << endl;
        return;
    }

    double subtotal = 0;
    cout << "\n=== ISI KERANJANG ===" << endl;
    for (int i = 0; i < (int)keranjang.size(); i++) {
        cout << keranjang[i].nama << " x" << keranjang[i].jumlah
             << " = " << formatRupiah(keranjang[i].subtotal) << endl;
        subtotal += keranjang[i].subtotal;
    }
    cout << "Subtotal: " << formatRupiah(subtotal) << endl;

    double pajak = subtotal * PAJAK;
    double total = subtotal + pajak;
    cout << "Pajak (11%): " << formatRupiah(pajak) << endl;
    cout << "TOTAL BAYAR: " << formatRupiah(total) << endl;

    cout << "Konfirmasi transaksi? (y/n): ";
    char konfirm;
    cin >> konfirm;

    if (konfirm != 'y' && konfirm != 'Y') {
        for (int i = 0; i < (int)keranjang.size(); i++) {
            int idx = cariBarangIndex(keranjang[i].kode);
            if (idx != -1) semuaBarang[idx].stok += keranjang[i].jumlah;
        }
        keranjang.clear();
        cout << "Transaksi dibatalkan." << endl;
        return;
    }

    string tanggal;
    cout << "Masukkan tanggal transaksi (DD/MM/YYYY): ";
    cin >> tanggal;

    string usernameMember = "-";
    bool isMember = false;
    long long poinDigunakan = 0;
    double poinKeRupiah = 0;

    cout << "Apakah customer adalah member? (y/n): ";
    char isMem;
    cin >> isMem;

    if (isMem == 'y' || isMem == 'Y') {
        cout << "Masukkan username member: ";
        cin >> usernameMember;
        int mIdx = cariMemberIndex(usernameMember);
        if (mIdx != -1) {
            isMember = true;
            cout << "Poin tersedia: " << anggota[mIdx].poin << endl;
            cout << "Gunakan poin untuk pembayaran? (y/n): ";
            char usePoin;
            cin >> usePoin;
            if (usePoin == 'y' || usePoin == 'Y') {
                cout << "Masukkan jumlah poin: ";
                cin >> poinDigunakan;
                if (poinDigunakan < 0) poinDigunakan = 0;
                if (poinDigunakan > anggota[mIdx].poin) poinDigunakan = anggota[mIdx].poin;
                long long maxPoin = (long long)total;
                if (poinDigunakan > maxPoin) poinDigunakan = maxPoin;
                poinKeRupiah = (double)poinDigunakan;
                total -= poinKeRupiah;
                if (total < 0) total = 0;
                cout << "Poin digunakan: " << poinDigunakan << " (-" << formatRupiah(poinKeRupiah) << ")" << endl;
                cout << "Total setelah poin: " << formatRupiah(total) << endl;
            }
        } else {
            cout << "Member tidak ditemukan. Transaksi dianggap non-member." << endl;
            usernameMember = "-";
        }
    }

    cout << "Masukkan uang yang dibayarkan: Rp ";
    double uangBayar;
    cin >> uangBayar;

    if (uangBayar < total) {
        cout << "Uang kurang! Total: " << formatRupiah(total) << endl;
        for (int i = 0; i < (int)keranjang.size(); i++) {
            int idx = cariBarangIndex(keranjang[i].kode);
            if (idx != -1) semuaBarang[idx].stok += keranjang[i].jumlah;
        }
        keranjang.clear();
        return;
    }

    double kembalian = uangBayar - total;
    long long poinDiperoleh = (long long)(subtotal * 0.08);

    cout << "\n=== TRANSAKSI BERHASIL ===" << endl;
    cout << "Tanggal: " << tanggal << endl;
    cout << "Member: " << usernameMember << endl;
    cout << "Subtotal: " << formatRupiah(subtotal) << endl;
    cout << "Pajak (11%): " << formatRupiah(pajak) << endl;
    cout << "Poin digunakan: " << poinDigunakan << " (-" << formatRupiah(poinKeRupiah) << ")" << endl;
    cout << "Total Bayar: " << formatRupiah(total) << endl;
    cout << "Uang Dibayar: " << formatRupiah(uangBayar) << endl;
    cout << "Kembalian: " << formatRupiah(kembalian) << endl;
    if (poinDiperoleh > 0) cout << "Poin diperoleh: " << poinDiperoleh << endl;

    Transaksi trx;
    trx.tanggal = tanggal;
    trx.usernameMember = usernameMember;
    trx.items = keranjang;
    trx.subtotal = subtotal;
    trx.pajak = pajak;
    trx.total = total;
    trx.uangBayar = uangBayar;
    trx.kembalian = kembalian;
    trx.poinDiperoleh = poinDiperoleh;
    trx.poinDigunakan = poinDigunakan;
    riwayatTransaksi.push_back(trx);

    if (isMember) {
        int mIdx = cariMemberIndex(usernameMember);
        if (mIdx != -1) {
            anggota[mIdx].poin -= poinDigunakan;
            anggota[mIdx].poin += poinDiperoleh;
        }
    }

    keranjang.clear();
}

void fiturTransaksi() {
    int pil;
    do {
        cout << "\n=== TRANSAKSI BARU ===" << endl;
        cout << "1. Input Barang ke Keranjang" << endl;
        cout << "2. Konfirmasi & Bayar" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilih: ";
        cin >> pil;
        if (pil == 1) inputBarangKeKeranjang();
        else if (pil == 2) konfirmasiDanBayar();
    } while (pil != 0);
}

// ================= FITUR: LIHAT STOK =================
void fiturLihatStok() {
    cout << "\n=== DAFTAR STOK BARANG ===" << endl;
    for (int i = 0; i < (int)semuaBarang.size(); i++) {
        cout << semuaBarang[i].kode << " | " << semuaBarang[i].nama
             << " | " << formatRupiah(semuaBarang[i].harga)
             << " | Stok: " << semuaBarang[i].stok << endl;
    }
}

// ================= FITUR: MEMBERSHIP =================
void tambahAnggota() {
    Member m;
    cout << "\nUsername: ";
    cin >> m.username;
    if (cariMemberIndex(m.username) != -1) {
        cout << "Username sudah terdaftar!" << endl;
        return;
    }
    cout << "Nama: ";
    cin >> m.nama;
    m.poin = 0;
    anggota.push_back(m);
    cout << "Anggota berhasil ditambahkan!" << endl;
}

void cekPoin() {
    string username;
    cout << "\nUsername: ";
    cin >> username;
    int idx = cariMemberIndex(username);
    if (idx == -1) {
        cout << "Member tidak ditemukan!" << endl;
        return;
    }
    cout << "Nama: " << anggota[idx].nama << endl;
    cout << "Poin: " << anggota[idx].poin << endl;
}

void tukarVoucher() {
    string username;
    cout << "\nUsername: ";
    cin >> username;
    int idx = cariMemberIndex(username);
    if (idx == -1) {
        cout << "Member tidak ditemukan!" << endl;
        return;
    }
    cout << "Nama: " << anggota[idx].nama << endl;
    cout << "Poin: " << anggota[idx].poin << endl;
    cout << "Voucher:" << endl;
    cout << "1. Makanan Rp10.000 (10.000 poin)" << endl;
    cout << "2. Pulsa/Paket Rp20.000 (20.000 poin)" << endl;
    cout << "3. Makanan Rp25.000 (25.000 poin)" << endl;
    cout << "4. Pulsa/Paket Rp50.000 (50.000 poin)" << endl;
    cout << "Pilih: ";
    int pilih;
    cin >> pilih;
    long long biaya = 0;
    switch (pilih) {
        case 1: biaya = 10000; break;
        case 2: biaya = 20000; break;
        case 3: biaya = 25000; break;
        case 4: biaya = 50000; break;
        default: cout << "Pilihan tidak valid!" << endl; return;
    }
    if (anggota[idx].poin < biaya) {
        cout << "Poin tidak mencukupi!" << endl;
        return;
    }
    anggota[idx].poin -= biaya;
    cout << "Voucher berhasil ditukar!" << endl;
    cout << "Poin terpakai: " << biaya << endl;
    cout << "Sisa poin: " << anggota[idx].poin << endl;
}

void lihatSemuaAnggota() {
    cout << "\n=== DAFTAR ANGGOTA ===" << endl;
    for (int i = 0; i < (int)anggota.size(); i++) {
        cout << anggota[i].username << " | " << anggota[i].nama << " | Poin: " << anggota[i].poin << endl;
    }
}

void fiturMembership() {
    int pil;
    do {
        cout << "\n=== MEMBERSHIP ===" << endl;
        cout << "1. Tambah Anggota" << endl;
        cout << "2. Lihat Semua Anggota" << endl;
        cout << "3. Cek Poin Member" << endl;
        cout << "4. Tukar Poin Menjadi Voucher" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilih: ";
        cin >> pil;
        switch (pil) {
            case 1: tambahAnggota(); break;
            case 2: lihatSemuaAnggota(); break;
            case 3: cekPoin(); break;
            case 4: tukarVoucher(); break;
        }
    } while (pil != 0);
}

// ================= FITUR: RIWAYAT TRANSAKSI =================
void fiturRiwayat() {
    cout << "\n=== RIWAYAT TRANSAKSI ===" << endl;
    if (riwayatTransaksi.empty()) {
        cout << "Belum ada data riwayat transaksi." << endl;
        return;
    }
    for (int i = 0; i < (int)riwayatTransaksi.size(); i++) {
        Transaksi &trx = riwayatTransaksi[i];
        cout << "No: " << (i + 1) << " | Tanggal: " << trx.tanggal
             << " | Member: " << trx.usernameMember
             << " | Total: " << formatRupiah(trx.total) << endl;
        for (int j = 0; j < (int)trx.items.size(); j++) {
            cout << "    - " << trx.items[j].nama << " x" << trx.items[j].jumlah
                 << " = " << formatRupiah(trx.items[j].subtotal) << endl;
        }
        cout << "    Bayar: " << formatRupiah(trx.uangBayar)
             << " | Kembali: " << formatRupiah(trx.kembalian) << endl;
        cout << "---------------------------" << endl;
    }
}

// ================= MENU UTAMA (Home) =================
void menuUtama() {
    while (true) {
        cout << "\n=== MENU KASIR RETAILIN ===" << endl;
        cout << "1. Transaksi Baru" << endl;
        cout << "2. Lihat Stok Barang" << endl;
        cout << "3. Membership" << endl;
        cout << "4. Riwayat Transaksi" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilih menu: ";
        int pilihan;
        cin >> pilihan;
        switch (pilihan) {
            case 1: fiturTransaksi(); break;
            case 2: fiturLihatStok(); break;
            case 3: fiturMembership(); break;
            case 4: fiturRiwayat(); break;
            case 0:
                cout << "Terima kasih. Program selesai." << endl;
                return;
            default:
                cout << "Pilihan tidak valid." << endl;
        }
    }
}

// ================= MAIN =================
int main() {
    inisialisasiDataDefault();
    menuUtama();
    return 0;
}