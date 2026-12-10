#include <iostream>
#include <string>
#include <vector>

using namespace std;

const double PAJAK = 0.11;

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

vector<Barang> vegSembako;
vector<Barang> vegPertanian;
vector<Barang> vegRumahTangga;
vector<Barang> vegUMKM;
vector<Barang> vegKesehatan;

vector<Member> anggota;
vector<Transaksi> riwayatTransaksi;
vector<ItemKeranjang> keranjang;

string formatRupiah(double nilai) {
    long long angka = (long long)(nilai + 0.5);
    if (angka < 0) angka = 0;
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

bool bacaAngkaInt(int &outNilai) {
    if (!(cin >> outNilai)) {
        cin.clear();
        cin.ignore(10000, '\n');
        return false;
    }
    return true;
}

bool bacaAngkaDouble(double &outNilai) {
    if (!(cin >> outNilai)) {
        cin.clear();
        cin.ignore(10000, '\n');
        return false;
    }
    return true;
}

bool bacaLongLong(long long &outNilai) {
    if (!(cin >> outNilai)) {
        cin.clear();
        cin.ignore(10000, '\n');
        return false;
    }
    return true;
}

bool validasiTanggal(const string &tgl) {
    if (tgl.size() != 10) return false;
    if (tgl[2] != '/' || tgl[5] != '/') return false;
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (tgl[i] < '0' || tgl[i] > '9') return false;
    }
    int dd = (tgl[0] - '0') * 10 + (tgl[1] - '0');
    int mm = (tgl[3] - '0') * 10 + (tgl[4] - '0');
    int yyyy = (tgl[6] - '0') * 1000 + (tgl[7] - '0') * 100
             + (tgl[8] - '0') * 10 + (tgl[9] - '0');
    if (dd < 1 || dd > 31) return false;
    if (mm < 1 || mm > 12) return false;
    if (yyyy < 1900 || yyyy > 2100) return false;
    return true;
}

vector<Barang> *ambilVektorKategori(int kategoriIdx) {
    switch (kategoriIdx) {
        case 0: return &vegSembako;
        case 1: return &vegPertanian;
        case 2: return &vegRumahTangga;
        case 3: return &vegUMKM;
        case 4: return &vegKesehatan;
        default: return nullptr;
    }
}

struct HasilCariBarang {
    int vektorIdx;
    int barangIdx;
    bool ditemukan;
};

HasilCariBarang cariBarang(string kode) {
    HasilCariBarang hasil = {-1, -1, false};
    vector<Barang> *vektor[5] = {&vegSembako, &vegPertanian, &vegRumahTangga, &vegUMKM, &vegKesehatan};
    for (int v = 0; v < 5; v++) {
        for (int i = 0; i < (int)vektor[v]->size(); i++) {
            if ((*vektor[v])[i].kode == kode) {
                hasil.vektorIdx = v;
                hasil.barangIdx = i;
                hasil.ditemukan = true;
                return hasil;
            }
        }
    }
    return hasil;
}

vector<HasilCariBarang> cariBarangByNama(string nama) {
    vector<HasilCariBarang> hasil;
    vector<Barang> *vektor[5] = {&vegSembako, &vegPertanian, &vegRumahTangga, &vegUMKM, &vegKesehatan};
    for (int v = 0; v < 5; v++) {
        for (int i = 0; i < (int)vektor[v]->size(); i++) {
            string barangNama = (*vektor[v])[i].nama;
            size_t pos = 0;
            while ((pos = barangNama.find(nama, pos)) != string::npos) {
                HasilCariBarang h = {v, i, true};
                hasil.push_back(h);
                break;
            }
        }
    }
    return hasil;
}

int cariMemberIndex(string username) {
    for (int i = 0; i < (int)anggota.size(); i++) {
        if (anggota[i].username == username) return i;
    }
    return -1;
}

void inisialisasiDataDefault() {
    if (!vegSembako.empty()) return;

    struct DataBarang {
        string kode, nama, kategori;
        double harga;
        int stok;
        int kategoriIdx;
    };
    DataBarang defaults[] = {
        {"SB001", "Beras", "Sembako & Kebutuhan Pokok", 15000, 100, 0},
        {"SB002", "Minyak Goreng", "Sembako & Kebutuhan Pokok", 18000, 80, 0},
        {"SB003", "Gula Pasir", "Sembako & Kebutuhan Pokok", 16000, 75, 0},
        {"SB004", "Telur Ayam", "Sembako & Kebutuhan Pokok", 28000, 50, 0},
        {"SB005", "Tepung Terigu", "Sembako & Kebutuhan Pokok", 12000, 60, 0},
        {"PT001", "Pupuk Urea", "Sarana Produksi Pertanian", 12000, 50, 1},
        {"PT002", "Pupuk NPK", "Sarana Produksi Pertanian", 15000, 40, 1},
        {"PT003", "Bibit Padi", "Sarana Produksi Pertanian", 25000, 100, 1},
        {"RT001", "Sapu", "Alat Kebutuhan Rumah Tangga", 15000, 30, 2},
        {"RT002", "Ember", "Alat Kebutuhan Rumah Tangga", 12000, 25, 2},
        {"UM001", "Keripik Singkong", "Produk Lokal & UMKM Desa", 10000, 40, 3},
        {"UM002", "Keripik Pisang", "Produk Lokal & UMKM Desa", 12000, 35, 3},
        {"KS001", "Paracetamol", "Obat-obatan & Kesehatan", 5000, 100, 4},
        {"KS002", "Vitamin C", "Obat-obatan & Kesehatan", 10000, 75, 4}
    };
    int jumlahData = sizeof(defaults) / sizeof(defaults[0]);
    for (int i = 0; i < jumlahData; i++) {
        Barang b;
        b.kode = defaults[i].kode;
        b.nama = defaults[i].nama;
        b.kategori = defaults[i].kategori;
        b.harga = defaults[i].harga;
        b.stok = defaults[i].stok;
        vector<Barang> *v = ambilVektorKategori(defaults[i].kategoriIdx);
        if (v) v->push_back(b);
    }
}

void inputBarangKeKeranjang() {
    while (true) {
        cout << "\n=== INPUT BARANG ===" << endl;
        cout << "Masukkan kode barang atau nama (atau 'selesai' untuk akhiri): ";
        string input;
        cin >> input;

        if (input == "selesai") {
            cout << "Selesai input barang." << endl;
            break;
        }

        HasilCariBarang h = cariBarang(input);
        Barang *brg = nullptr;

        if (h.ditemukan) {
            vector<Barang> *vektor[5] = {&vegSembako, &vegPertanian, &vegRumahTangga, &vegUMKM, &vegKesehatan};
            brg = &(*vektor[h.vektorIdx])[h.barangIdx];
        } else {
            vector<HasilCariBarang> hasilNama = cariBarangByNama(input);
            if (hasilNama.empty()) {
                cout << "Barang tidak ditemukan." << endl;
                continue;
            } else if (hasilNama.size() == 1) {
                h = hasilNama[0];
                vector<Barang> *vektor[5] = {&vegSembako, &vegPertanian, &vegRumahTangga, &vegUMKM, &vegKesehatan};
                brg = &(*vektor[h.vektorIdx])[h.barangIdx];
            } else {
                cout << "Ditemukan beberapa barang:" << endl;
                for (size_t i = 0; i < hasilNama.size(); i++) {
                    vector<Barang> *vektor[5] = {&vegSembako, &vegPertanian, &vegRumahTangga, &vegUMKM, &vegKesehatan};
                    Barang &b = (*vektor[hasilNama[i].vektorIdx])[hasilNama[i].barangIdx];
                    cout << (i + 1) << ". " << b.kode << " - " << b.nama
                         << " (" << formatRupiah(b.harga) << ") Stok: " << b.stok << endl;
                }
                cout << "Pilih nomor (atau 0 untuk batal): ";
                int pilih;
                if (!bacaAngkaInt(pilih)) {
                    cout << "Input tidak valid." << endl;
                    continue;
                }
                if (pilih == 0) continue;
                if (pilih < 1 || pilih > (int)hasilNama.size()) {
                    cout << "Pilihan tidak valid." << endl;
                    continue;
                }
                h = hasilNama[pilih - 1];
                vector<Barang> *vektor[5] = {&vegSembako, &vegPertanian, &vegRumahTangga, &vegUMKM, &vegKesehatan};
                brg = &(*vektor[h.vektorIdx])[h.barangIdx];
            }
        }

        cout << "Barang: " << brg->nama << " (" << formatRupiah(brg->harga) << ")" << endl;
        cout << "Stok tersedia: " << brg->stok << endl;
        cout << "Masukkan jumlah: ";
        int jumlah;
        if (!bacaAngkaInt(jumlah)) {
            cout << "Jumlah tidak valid." << endl;
            continue;
        }

        if (jumlah <= 0) {
            cout << "Jumlah tidak valid." << endl;
            continue;
        }

        if (jumlah > brg->stok) {
            cout << "Stok tidak mencukupi! Tersisa: " << brg->stok << endl;
            continue;
        }

        bool found = false;
        for (int i = 0; i < (int)keranjang.size(); i++) {
            if (keranjang[i].kode == brg->kode) {
                keranjang[i].jumlah += jumlah;
                keranjang[i].subtotal = keranjang[i].jumlah * keranjang[i].hargaSatuan;
                found = true;
                break;
            }
        }
        if (!found) {
            ItemKeranjang item;
            item.kode = brg->kode;
            item.nama = brg->nama;
            item.jumlah = jumlah;
            item.hargaSatuan = brg->harga;
            item.subtotal = jumlah * brg->harga;
            keranjang.push_back(item);
        }
        brg->stok -= jumlah;
        cout << jumlah << " x " << brg->nama << " ditambahkan ke keranjang." << endl;
    }
}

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
            HasilCariBarang h = cariBarang(keranjang[i].kode);
            if (h.ditemukan) {
                vector<Barang> *vektor[5] = {&vegSembako, &vegPertanian, &vegRumahTangga, &vegUMKM, &vegKesehatan};
                (*vektor[h.vektorIdx])[h.barangIdx].stok += keranjang[i].jumlah;
            }
        }
        keranjang.clear();
        cout << "Transaksi dibatalkan." << endl;
        return;
    }

    string tanggal;
    while (true) {
        cout << "Masukkan tanggal transaksi (DD/MM/YYYY): ";
        cin >> tanggal;
        if (validasiTanggal(tanggal)) break;
        cout << "Format tanggal tidak valid! Gunakan DD/MM/YYYY." << endl;
    }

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
                if (!bacaLongLong(poinDigunakan)) {
                    cout << "Input poin tidak valid. Digunakan 0." << endl;
                    poinDigunakan = 0;
                }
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

    double uangBayar;
    while (true) {
        cout << "Masukkan uang yang dibayarkan: Rp ";
        if (!bacaAngkaDouble(uangBayar)) {
            cout << "Input tidak valid. Masukkan angka." << endl;
            continue;
        }
        if (uangBayar < total) {
            cout << "Uang kurang! Total: " << formatRupiah(total) << endl;
            cout << "Masukkan ulang uang bayar? (y/n): ";
            char ulang;
            cin >> ulang;
            if (ulang != 'y' && ulang != 'Y') {
                for (int i = 0; i < (int)keranjang.size(); i++) {
                    HasilCariBarang h = cariBarang(keranjang[i].kode);
                    if (h.ditemukan) {
                        vector<Barang> *vektor[5] = {&vegSembako, &vegPertanian, &vegRumahTangga, &vegUMKM, &vegKesehatan};
                        (*vektor[h.vektorIdx])[h.barangIdx].stok += keranjang[i].jumlah;
                    }
                }
                keranjang.clear();
                cout << "Transaksi dibatalkan." << endl;
                return;
            }
            continue;
        }
        break;
    }

    double kembalian = uangBayar - total;
    long long poinDiperoleh = (long long)(subtotal * 0.08 + 0.5);

    cout << "\n=== TRANSAKSI BERHASIL ===" << endl;
    cout << "Tanggal: " << tanggal << endl;
    cout << "Member: " << usernameMember << endl;
    cout << "Subtotal: " << formatRupiah(subtotal) << endl;
    cout << "Pajak (11%): " << formatRupiah(pajak) << endl;
    if (isMember && poinDigunakan > 0) {
        cout << "Poin digunakan: " << poinDigunakan << " (-" << formatRupiah(poinKeRupiah) << ")" << endl;
    }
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
        if (!bacaAngkaInt(pil)) {
            cout << "Pilihan tidak valid." << endl;
            continue;
        }
        if (pil == 1) inputBarangKeKeranjang();
        else if (pil == 2) konfirmasiDanBayar();
    } while (pil != 0);

    if (!keranjang.empty()) {
        for (int i = 0; i < (int)keranjang.size(); i++) {
            HasilCariBarang h = cariBarang(keranjang[i].kode);
            if (h.ditemukan) {
                vector<Barang> *vektor[5] = {&vegSembako, &vegPertanian, &vegRumahTangga, &vegUMKM, &vegKesehatan};
                (*vektor[h.vektorIdx])[h.barangIdx].stok += keranjang[i].jumlah;
            }
        }
        keranjang.clear();
        cout << "Keranjang dikosongkan dan stok dikembalikan." << endl;
    }
}

void fiturLihatStok() {
    struct Kategori {
        string nama;
        vector<Barang> *vektor;
    };
    Kategori kat[5] = {
        {"Sembako & Kebutuhan Pokok", &vegSembako},
        {"Sarana Produksi Pertanian", &vegPertanian},
        {"Alat Kebutuhan Rumah Tangga", &vegRumahTangga},
        {"Produk Lokal & UMKM Desa", &vegUMKM},
        {"Obat-obatan & Kesehatan", &vegKesehatan}
    };

    cout << "\n=== DAFTAR STOK BARANG ===" << endl;
    for (int k = 0; k < 5; k++) {
        cout << "\n--- " << kat[k].nama << " ---" << endl;
        if (kat[k].vektor->empty()) {
            cout << "(kosong)" << endl;
            continue;
        }
        for (int i = 0; i < (int)kat[k].vektor->size(); i++) {
            cout << (*kat[k].vektor)[i].kode << " | " << (*kat[k].vektor)[i].nama
                 << " | " << formatRupiah((*kat[k].vektor)[i].harga)
                 << " | Stok: " << (*kat[k].vektor)[i].stok << endl;
        }
    }
}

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
    if (!bacaAngkaInt(pilih)) {
        cout << "Pilihan tidak valid!" << endl;
        return;
    }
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
        if (!bacaAngkaInt(pil)) {
            cout << "Pilihan tidak valid." << endl;
            continue;
        }
        switch (pil) {
            case 1: tambahAnggota(); break;
            case 2: lihatSemuaAnggota(); break;
            case 3: cekPoin(); break;
            case 4: tukarVoucher(); break;
        }
    } while (pil != 0);
}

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
        if (!bacaAngkaInt(pilihan)) {
            cout << "Pilihan tidak valid." << endl;
            continue;
        }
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

int main() {
    inisialisasiDataDefault();
    menuUtama();
    return 0;
}