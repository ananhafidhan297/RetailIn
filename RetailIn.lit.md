---
title: "RetailIn — Dokumentasi Program dan Penjelasan Syntax"
author: "Mahasiswa TI.3 Kelompok 11"
date: "10 Desember 2026"
documentclass: article
geometry:
  - margin=1.5cm
fontsize: 11pt
mainfont: "Arial"
monofont: "Courier New"
toc: true
toc-depth: 3
numbersections: true
colorlinks: true
linkcolor: blue
urlcolor: blue
---

# RetailIn — Dokumentasi Program dan Penjelasan Syntax

Penjelasan tiap baris, bagian, dan cross-referensi antar program.

Mata Kuliah: Dasar Pemrograman

Kelas: TI.3 – Kelompok 11

File Utama: RetailIn.cpp

Versi: 0.2

Tanggal: 10 Desember 2026

Dibangun sesuai batasan materi yang diajarkan dosen: Hanya menggunakan `<iostream>`, `<string>`, `<vector>` Tanpa library dilarang (`<ctime>`, `<iomanip>`, `<algorithm>`, dll.) Tanggal transaksi diinput manual oleh user

<u>RetailIn – Dokumentasi Program Halaman 1 of N</u>

## Daftar Isi

**1 Ringkasan Project**

**2 Arsitektur dan Alur Program**

2.1 Diagram Alur Program

2.2 Peta Fungsi dan Lokasi Baris

**3 Struktur Data (Struct)**

3.1 struct Barang

3.2 struct Member

3.3 struct ItemKeranjang

3.4 struct Transaksi

**4 State Global (Data Shared)**

**5 Fungsi Helper**

5.1 formatRupiah

5.2 bacaAngkaInt, bacaAngkaDouble, bacaLongLong

5.3 validasiTanggal

5.4 ambilVektorKategori

5.5 cariBarang, cariBarangByNama, cariMemberIndex

**6 Inisialisasi Data Default**

**7 Fitur Input Barang (Transaksi Baru)**

**8 Konfirmasi dan Pembayaran**

**9 Fitur Transaksi**

**10 Fitur Lihat Stok Barang**

**11 Fitur Membership**

**12 Fitur Riwayat Transaksi**

**13 Menu Utama**

**14 Fungsi main**

**15 Cara Kompilasi dan Menjalankan**

**16 Perbandingan dengan ProdukLama (Acuan Kegagalan)**

**17 Kesimpulan**

TI.3 Kelompok 11 – Tugas Dasar Pemrograman

<u>RetailIn – Dokumentasi Program Halaman 2 of N</u>

# 1 Ringkasan Project

## Informasi Proyek

- **Nama Aplikasi:** RetailIn
- **Tipe:** Desktop aplikasi berbasis terminal (CLI)
- **Bahasa:** C++
- **Compiler:** g++ (MinGW-w64 / MSYS2)
- **Platform:** Windows terminal (Git Bash / cmd)
- **Fungsi Utama:** Pencatatan transaksi retail, manajemen stok, sistem membership dengan poin, riwayat transaksi
- **Jumlah Baris Kode:** 671 baris (satu file tunggal)

RetailIn adalah aplikasi kasir sederhana yang dijalankan lewat komputer terminal, dibuat untuk membantu pemilik toko kecil mencatat penjualan, mengelola stok barang, dan mencatat riwayat transaksi tanpa perlu aplikasi rumit. Pembeli yang menjadi member dapat kumpulkan poin setiap belanja dan tukarkan poin itu dengan voucher.

## Perbedaan dengan ProdukLama

File di folder ProdukLama dijadikan **acuan kegagalan** karena:

- Terdiri dari banyak file terpisah + header yang sulit dijelaskan
- Menggunakan library dilarang: `<ctime>`, `<iomanip>`, `<algorithm>`, `<cctype>`, `<cmath>`, `<sstream>`
- Menggunakan fungsi belum diajarkan: `tolower`, `round`, `stoi`, `setw`, `setprecision`, range-based for loop
- Terdapat bug kompilasi (pemanggilan `.str()` pada variabel string)

RetailIn dibangun ulang dari nol dengan satu file tunggal, hanya menggunakan konsep yang telah diajarkan, dan berhasil dikompilasi tanpa error.

<u>RetailIn – Dokumentasi Program Halaman 3 of N</u>

# 2 Arsitektur dan Alur Program

## Alur Eksekusi

1. `main()` memanggil `inisialisasiDataDefault()` lalu `menuUtama()`
2. `menuUtama()` menampilkan menu utama dan menangani navigasi antar fitur
3. Setiap fitur memiliki fungsi sendiri yang dipanggil dari menu utama
4. Data disimpan dalam **state global** (vektor) yang diakses oleh semua fungsi

## 2.1 Diagram Alur Program

Berikut adalah alur logis program dari mulai dijalankan hingga selesai:

**Mulai** → `inisialisasiDataDefault()` → `menuUtama()` ↓ Menu Utama: Pilih Transaksi Baru / Lihat Stok / Membership / Riwayat / Keluar

**Jika Transaksi Baru:** → `fiturTransaksi()` ↓ Input Barang → `inputBarangKeKeranjang()` ↓ Konfirmasi & Bayar → `konfirmasiDanBayar()` ↓ Simpan ke `riwayatTransaksi`, perbarui poin anggota

**Jika Lihat Stok:** → `fiturLihatStok()`

**Jika Membership:** → `fiturMembership()`

**Jika Riwayat:** → `fiturRiwayat()`

**Jika Keluar:** Program selesai, kembali ke sistem ↑ Kembali ke Menu Utama setelah setiap fitur selesai ↓ **Selesai**

## 2.2 Peta Fungsi dan Lokasi Baris

Tabel berikut membantu menemukan setiap fungsi dalam file `RetailIn.cpp`:

| Fungsi | Baris | Tipe | Deskripsi Singkat |
|--------|-------|------|-------------------|
| `main()` | 667–671 | `int` | Titik masuk program, memanggil inisialisasi dan menu utama |
| `menuUtama()` | 639–665 | `void` | Menu utama, navigasi antar fitur |
| `fiturTransaksi()` | 463–490 | `void` | Menu transaksi baru (input barang / konfirmasi bayar) |
| `inputBarangKeKeranjang()` | 214–306 | `void` | Input barang ke keranjang dengan validasi stok |
| `konfirmasiDanBayar()` | 308–461 | `void` | Konfirmasi transaksi, pembayaran, kembalian, poin |
| `fiturLihatStok()` | 492–518 | `void` | Menampilkan daftar stok barang |
| `tambahAnggota()` | 520–533 | `void` | Pendaftaran anggota member baru |
| `cekPoin()` | 535–546 | `void` | Cek poin member berdasarkan username |
| `tukarVoucher()` | 548–586 | `void` | Tukar poin dengan voucher |
| `lihatSemuaAnggota()` | 588–593 | `void` | Tampilkan daftar semua anggota |
| `fiturMembership()` | 595–616 | `void` | Menu membership |
| `fiturRiwayat()` | 618–637 | `void` | Tampilkan riwayat transaksi |
| `formatRupiah()` | 54–73 | `string` | Format angka menjadi teks rupiah dengan titik ribuan |
| `bacaAngkaInt()` | 75–82 | `bool` | Baca input integer dengan validasi |
| `bacaAngkaDouble()` | 84–91 | `bool` | Baca input double dengan validasi |
| `bacaLongLong()` | 93–100 | `bool` | Baca input long long dengan validasi |
| `validasiTanggal()` | 102–117 | `bool` | Validasi format tanggal DD/MM/YYYY |
| `ambilVektorKategori()` | 119–128 | `vector<Barang>*` | Ambil pointer ke vektor berdasarkan indeks kategori |
| `cariBarang()` | 136–150 | `HasilCariBarang` | Cari barang di semua 5 vektor kategori berdasarkan kode |
| `cariBarangByNama()` | 152–167 | `vector<HasilCariBarang>` | Cari barang berdasarkan nama secara parsial |
| `cariMemberIndex()` | 169–174 | `int` | Cari indeks member dalam anggota berdasarkan username |
| `inisialisasiDataDefault()` | 176–212 | `void` | Isi data barang default (14 item, 5 kategori) |

Fungsi tambahan: `inisialisasiDataDefault()` (baris 176–212), `formatRupiah()` (baris 54–73), `cariBarang()` (baris 136–150), `cariMemberIndex()` (baris 169–174).

<u>RetailIn – Dokumentasi Program Halaman 4 of N</u>

# 3 Struktur Data (Struct)

Program menggunakan 4 struct untuk menyimpan data. Setiap struct dijelaskan beserta baris tempat didefinisikan.

## 3.1 struct Barang (baris 9–15)

```cpp {chunk="struct-barang" file="RetailIn.cpp"}
struct Barang {
    string kode;
    string nama;
    string kategori;
    double harga;
    int stok;
};
```

| Field | Tipe | Baris | Keterangan |
|-------|------|-------|------------|
| `kode` | `string` | 10 | Kode unik barang (contoh: SB001) |
| `nama` | `string` | 11 | Nama barang (contoh: Beras) |
| `kategori` | `string` | 12 | Kategori barang (5 kategori tersedia) |
| `harga` | `double` | 13 | Harga satuan per pcs/pack |
| `stok` | `int` | 14 | Jumlah stok yang tersedia |

Relasi: Digunakan oleh `inputBarangKeKeranjang()` (baris 214), `konfirmasiDanBayar()` (baris 308), `fiturLihatStok()` (baris 492), dan `inisialisasiDataDefault()` (baris 176).

<u>RetailIn – Dokumentasi Program Halaman 5 of N</u>

## 3.2 struct Member (baris 17–21)

```cpp {chunk="struct-member" file="RetailIn.cpp"}
struct Member {
    string username;
    string nama;
    long long poin;
};
```

| Field | Tipe | Baris | Keterangan |
|-------|------|-------|------------|
| `username` | `string` | 18 | Username unik untuk login member |
| `nama` | `string` | 19 | Nama lengkap anggota |
| `poin` | `long long` | 20 | Poin terkumpul (1 poin = 1 rupiah) |

Relasi: Digunakan oleh `tambahAnggota()` (baris 520), `cekPoin()` (baris 535), `tukarVoucher()` (baris 548), dan `konfirmasiDanBayar()` (baris 308).

## 3.3 struct ItemKeranjang (baris 23–29)

```cpp {chunk="struct-itemkeranjang" file="RetailIn.cpp"}
struct ItemKeranjang {
    string kode;
    string nama;
    int jumlah;
    double hargaSatuan;
    double subtotal;
};
```

| Field | Tipe | Baris | Keterangan |
|-------|------|-------|------------|
| `kode` | `string` | 24 | Kode barang yang dibeli |
| `nama` | `string` | 25 | Nama barang |
| `jumlah` | `int` | 26 | Banyaknya beli |
| `hargaSatuan` | `double` | 27 | Harga satu barang |
| `subtotal` | `double` | 28 | `jumlah × hargaSatuan` |

Relasi: Digunakan oleh `inputBarangKeKeranjang()` (baris 214), `konfirmasiDanBayar()` (baris 308), dan `fiturRiwayat()` (baris 618).

## 3.4 struct Transaksi (baris 31–42)

```cpp {chunk="struct-transaksi" file="RetailIn.cpp"}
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
```

| Field | Tipe | Baris | Keterangan |
|-------|------|-------|------------|
| `tanggal` | `string` | 32 | Tanggal transaksi (format DD/MM/YYYY, input manual) |
| `usernameMember` | `string` | 33 | Username member atau "-" |
| `items` | `vector<ItemKeranjang>` | 34 | Daftar barang dalam transaksi |
| `subtotal` | `double` | 35 | Jumlah sebelum pajak |
| `pajak` | `double` | 36 | Pajak 11% dari subtotal |
| `total` | `double` | 37 | Subtotal + pajak (dikurangi poin jika ada) |
| `uangBayar` | `double` | 38 | Uang yang dibayarkan customer |
| `kembalian` | `double` | 39 | `uangBayar − total` |
| `poinDiperoleh` | `long long` | 40 | Poin baru (8% dari subtotal) |
| `poinDigunakan` | `long long` | 41 | Poin yang digunakan untuk bayar |

Relasi: Digunakan oleh `konfirmasiDanBayar()` (baris 308) dan `fiturRiwayat()` (baris 618).

<u>RetailIn – Dokumentasi Program Halaman 6 of N</u>

# 4 State Global (Data Shared)

Empat vektor global menyimpan semua data selama program berjalan (baris 44–52):

```cpp {chunk="state-global" file="RetailIn.cpp"}
vector<Barang> vegSembako;
vector<Barang> vegPertanian;
vector<Barang> vegRumahTangga;
vector<Barang> vegUMKM;
vector<Barang> vegKesehatan;

vector<Member> anggota;
vector<Transaksi> riwayatTransaksi;
vector<ItemKeranjang> keranjang;
```

| Vektor | Tipe | Keterangan |
|--------|------|------------|
| `vegSembako` | `vector<Barang>` | Simpan semua stok barang kategori Sembako & Kebutuhan Pokok |
| `vegPertanian` | `vector<Barang>` | Simpan semua stok barang kategori Sarana Produksi Pertanian |
| `vegRumahTangga` | `vector<Barang>` | Simpan semua stok barang kategori Alat Kebutuhan Rumah Tangga |
| `vegUMKM` | `vector<Barang>` | Simpan semua stok barang kategori Produk Lokal & UMKM Desa |
| `vegKesehatan` | `vector<Barang>` | Simpan semua stok barang kategori Obat-obatan & Kesehatan |
| `anggota` | `vector<Member>` | Simpan semua data member (ditambah oleh `tambahAnggota()` baris 520) |
| `riwayatTransaksi` | `vector<Transaksi>` | Simpan semua transaksi selesai (ditambah oleh `konfirmasiDanBayar()` baris 308) |
| `keranjang` | `vector<ItemKeranjang>` | Simpan item sementara dalam satu transaksi aktif |

Relasi: Digunakan oleh `konfirmasiDanBayar()` (baris 308) dan `fiturRiwayat()` (baris 618).

# 5 Fungsi Helper

## 5.1 formatRupiah (baris 54–73)

```cpp {chunk="format-rupiah" file="RetailIn.cpp"}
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
```

| Baris | Bagian | Fungsi | Merujuk Ke |
|-------|--------|--------|------------|
| 55 | Konversi | Ubah double menjadi long long (hilangkan desimal) | – |
| 56 | Validasi | Pastikan tidak negatif | – |
| 57 | Konversi | Ubah long long menjadi string | – |
| 58–67 | Loop | Memisahkan digit dari belakang, tambahkan titik setiap 3 digit | – |
| 68–73 | Balikkan | Membalikkan string agar urutan digit benar, tambahkan "Rp " | – |

Digunakan oleh: `inputBarangKeKeranjang()` (baris 247), `konfirmasiDanBayar()` (baris 325–437), `fiturLihatStok()` (baris 514), `fiturRiwayat()` (baris 631–634).

<u>RetailIn – Dokumentasi Program Halaman 7 of N</u>

## 5.2 bacaAngkaInt, bacaAngkaDouble, bacaLongLong

```cpp {chunk="baca-angka" file="RetailIn.cpp"}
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
```

Fungsi-fungsi ini mencegah program crash atau loop tak terbatas jika user memasukkan huruf di kolom yang diharapkan angka. Saat `cin` gagal, `cin.clear()` mengembalikan status stream dan `cin.ignore()` membuang buffer input yang salah.

## 5.3 validasiTanggal (baris 102–117)

```cpp {chunk="validasi-tanggal" file="RetailIn.cpp"}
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
```

Memvalidasi format tanggal `DD/MM/YYYY` secara manual tanpa library waktu. Memeriksa panjang 10 karakter, pemisah `/`, dan rentang hari/bulan/tahun yang wajar.

## 5.4 ambilVektorKategori (baris 119–128)

```cpp {chunk="ambil-vektor-kategori" file="RetailIn.cpp"}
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
```

Mengembalikan pointer ke vektor kategori berdasarkan indeks (0=Sembako, 1=Pertanian, 2=RumahTangga, 3=UMKM, 4=Kesehatan).

## 5.5 cariBarang, cariBarangByNama, cariMemberIndex

```cpp {chunk="cari-fungsi" file="RetailIn.cpp"}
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
```

- `cariBarang()`: Mencari barang di semua 5 vektor kategori berdasarkan kode. Digunakan oleh `inputBarangKeKeranjang()` (baris 226), `konfirmasiDanBayar()` (baris 334), `fiturTransaksi()` (baris 481).
- `cariBarangByNama()`: Mencari barang berdasarkan nama secara parsial. Mengembalikan semua kandidat. Digunakan oleh `inputBarangKeKeranjang()` (baris 233).
- `cariMemberIndex()`: Mencari indeks member dalam anggota berdasarkan username. Mengembalikan -1 jika tidak ditemukan. Digunakan oleh `tambahAnggota()` (baris 524), `cekPoin()` (baris 539), `tukarVoucher()` (baris 552), dan `konfirmasiDanBayar()` (baris 365).

<u>RetailIn – Dokumentasi Program Halaman 8 of N</u>

# 6 Inisialisasi Data Default (baris 176–212)

```cpp {chunk="inisialisasi-data" file="RetailIn.cpp"}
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
```

| Baris | Bagian | Fungsi | Merujuk Ke |
|-------|--------|--------|------------|
| 177 | Cegah duplikasi | `if (!vegSembako.empty()) return;` mencegah data diisi lebih dari sekali | – |
| 179–184 | Struct lokal | `DataBarang` untuk menyimpan data sementara | – |
| 185–200 | Array data | 14 item barang dengan kode, nama, kategori, harga, stok, kategoriIdx | – |
| 201 | Hitung jumlah | `sizeof(defaults) / sizeof(defaults[0])` (tidak hardcoded) | – |
| 202–211 | Loop | Masukkan setiap item ke vektor kategori via `push_back()` | `ambilVektorKategori()` (baris 119) |

5 Kategori: Sembako & Kebutuhan Pokok, Sarana Produksi Pertanian, Alat Kebutuhan Rumah Tangga, Produk Lokal & UMKM Desa, Obat-obatan & Kesehatan.

# 7 Fitur Input Barang (Transaksi Baru)

```cpp {chunk="input-barang" file="RetailIn.cpp"}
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
```

User memasukkan kode barang atau nama. Program mencari barang, menampilkan nama dan harga, lalu meminta jumlah. Jika jumlah melebihi stok, ditolak. Barang dimasukkan ke keranjang dan stok dikurangi. Jika banyak nama cocok, ditampilkan daftar pilihan nomor. Ketik `selesai` untuk keluar. Input jumlah divalidasi agar bukan huruf.

<u>RetailIn – Dokumentasi Program Halaman 9 of N</u>

# 8 Konfirmasi dan Pembayaran

```cpp {chunk="konfirmasi-bayar" file="RetailIn.cpp"}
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
```

| Baris | Bagian | Fungsi | Merujuk Ke |
|-------|--------|--------|------------|
| 309–312 | Cek keranjang | Tolak jika kosong | – |
| 314–321 | Hitung subtotal | Jumlahkan subtotal item | struct `ItemKeranjang` (baris 23) |
| 323–326 | Hitung pajak & total | Pajak 11%, subtotal + pajak | Konstanta `PAJAK` (baris 7) |
| 328–332 | Konfirmasi | Tanya y/n proses sebelum pembayaran | – |
| 333–342 | Batal transaksi | Kembalikan stok, kosongkan keranjang | `cariBarang()` (baris 136), struct `Barang` (baris 9) |
| 346–351 | Input tanggal | Input DD/MM/YYYY dengan validasi | `validasiTanggal()` (baris 102) |
| 358–391 | Proses member | Cek member, pakai poin | `cariMemberIndex()` (baris 169), struct `Member` (baris 17) |
| 394–421 | Input uang bayar | `cin >> uangBayar`, validasi kurang/cukup | `bacaAngkaDouble()` (baris 84) |
| 423 | Hitung kembalian | `kembalian = uangBayar − total` | – |
| 424 | Hitung poin | `poinDiperoleh = 8% dari subtotal` | – |
| 426–437 | Output transaksi | Tampilkan rincian pembayaran | `formatRupiah()` (baris 54) |
| 439–450 | Simpan riwayat | Buat `Transaksi`, push ke vektor | struct `Transaksi` (baris 31) |
| 452–458 | Perbarui poin anggota | Kurangi poin pakai, tambah poin baru | struct `Member` (baris 17) |
| 460 | Kosongkan keranjang | Siapkan transaksi baru | – |

<u>RetailIn – Dokumentasi Program Halaman 10 of N</u>

# 9 Fitur Transaksi

```cpp {chunk="fitur-transaksi" file="RetailIn.cpp"}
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
```

Menu kecil di dalam Transaksi Baru. Memanggil `inputBarangKeKeranjang()` (baris 214) atau `konfirmasiDanBayar()` (baris 308). Saat kembali (pilih 0) dengan keranjang masih berisi item, stok dikembalikan dan keranjang dikosongkan agar transaksi baru mulai dari nol.

# 10 Fitur Lihat Stok Barang

```cpp {chunk="lihat-stok" file="RetailIn.cpp"}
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
```

Menampilkan semua barang dikelompokkan per 5 kategori dengan header masing-masing. Setiap kategori menampilkan kode, nama, harga, dan stok tersedia.

# 11 Fitur Membership

```cpp {chunk="fitur-membership" file="RetailIn.cpp"}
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
```

Empat sub-fitur:

- `tambahAnggota()` (baris 520–533): Daftar member baru, username duplikat ditolak
- `cekPoin()` (baris 535–546): Lihat poin member
- `tukarVoucher()` (baris 548–586): Tukar poin dengan voucher (Rp10.000 / Rp20.000 / Rp25.000 / Rp50.000)
- `lihatSemuaAnggota()` (baris 588–593): Daftar semua anggota

Semua menggunakan `cariMemberIndex()` (baris 169) untuk mencari member.

<u>RetailIn – Dokumentasi Program Halaman 11 of N</u>

# 12 Fitur Riwayat Transaksi

```cpp {chunk="fitur-riwayat" file="RetailIn.cpp"}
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
```

Menampilkan semua transaksi yang telah disimpan dalam `riwayatTransaksi` (baris 51). Digunakan oleh: `menuUtama()` (baris 639).

# 13 Menu Utama

```cpp {chunk="menu-utama" file="RetailIn.cpp"}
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
```

Menu utama program dengan 5 opsi:

| Pilihan | Fungsi Dipanggil | Deskripsi |
|---------|------------------|-----------|
| 1 | `fiturTransaksi()` | Transaksi baru (input barang & bayar) |
| 2 | `fiturLihatStok()` | Lihat stok barang |
| 3 | `fiturMembership()` | Kelola membership |
| 4 | `fiturRiwayat()` | Lihat riwayat transaksi |
| 0 | `return` | Keluar program |

# 14 Fungsi main (baris 667–671)

```cpp {chunk="main-fungsi" file="RetailIn.cpp"}
int main() {
    inisialisasiDataDefault();
    menuUtama();
    return 0;
}
```

| Baris | Penjelasan |
|-------|------------|
| 668 | `inisialisasiDataDefault()` – isi data barang awal (baris 176–212) |
| 669 | `menuUtama()` – jalankan menu utama (baris 639–665) |
| 670 | `return 0` – program selesai tanpa error |

<u>RetailIn – Dokumentasi Program Halaman 12 of N</u>

# 15 Cara Kompilasi dan Menjalankan

## Persyaratan

Compiler `g++` (MinGW-w64 / MSYS2) terinstall di Windows.

## Kompilasi

```bash
g++ RetailIn.cpp -o RetailIn.exe
```

## Menjalankan

```bash
./RetailIn.exe
```

# 16 Perbandingan dengan ProdukLama (Acuan Kegagalan)

| Aspek | ProdukLama | RetailIn |
|-------|------------|----------|
| Jumlah file | Banyak file + header | Satu file (`RetailIn.cpp`) |
| Library | `<ctime>`, `<iomanip>`, `<algorithm>`, `<cctype>`, `<cmath>`, `<sstream>` | Hanya `<iostream>`, `<string>`, `<vector>` |
| Fungsi belum diajarkan | `tolower`, `round`, `stoi`, `setw`, `setprecision`, range-based for loop | Tidak ada |
| Tanggal | Otomatis dari `<ctime>` | Input manual (DD/MM/YYYY) |
| Kompilasi | Gagal (bug pada string `.str()`) | Berhasil |
| Struktur | Sulit dijelaskan di presentasi | Sederhana, mudah dipahami |

## Keuntungan RetailIn

- Semua konsep sesuai materi yang diajarkan dosen
- Satu file, mudah dibawa dan dipresentasikan
- Tidak ada library dilarang
- Tidak ada fungsi kompleks yang belum diajarkan
- Berhasil dikompilasi dan dijalankan

# 17 Kesimpulan

RetailIn adalah aplikasi kasir sederhana yang dibangun dengan C++ sesuai batasan materi Dasar Pemrograman. Semua fitur utama (transaksi baru, lihat stok, membership, riwayat transaksi, dan menu utama) tersedia dalam satu file tunggal yang mudah dipahami dan dipersentasikan di kelas. Program berhasil dikompilasi dan dijalankan tanpa error.

TI.3 Kelompok 11 – Tugas Dasar Pemrograman

<u>RetailIn – Dokumentasi Program Halaman 13 of N</u>