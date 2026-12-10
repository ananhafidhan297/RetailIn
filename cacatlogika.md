# Daftar Cacat Logika — RetailIn.cpp

File ini mencakup semua cacat logika yang ditemukan dalam `C:\NewDaspro\RetailIn.cpp`
dibandingkan dengan aturan PRD (`C:\NewDaspro\PRD-RetailIn.md`). Setiap cacat
tercantum dengan lokasi, deskripsi, aturan PRD yang dilanggar, dampak, dan
perbaikan yang diperlukan.

---

## 1. Stok dikurangi saat barang ditambahkan ke keranjang, bukan saat transaksi dikonfirmasi

- **Lokasi**: `inputBarangKeKeranjang()` baris 170 — `semuaBarang[idx].stok -= jumlah;`
- **Deskripsi**: Stok barang dikurangi segera saat user memasukkan jumlah dan menambahkannya ke keranjang. Jika user kemudian membatalkan transaksi (pilih 0 di `fiturTransaksi` tanpa konfirmasi, atau uang kurang saat bayar), stok dikembalikan hanya di dua jalur pembatalan (baris 201-204 dan 258-263). Namun jika user keluar dari `fiturTransaksi` ke menu utama (pilihan 0) setelah menambahkan barang ke keranjang tapi belum konfirmasi, stok **tidak dikembalikan** dan keranjang **tidak dikosongkan**.
- **Aturan PRD yang dilanggar**: "Stok berkurang otomatis saat barang dibeli; tolak transaksi jika melebihi stok" (P0). Stok harus dikurangi saat transaksi **berhasil** (commit), bukan saat masih dalam keranjang.
- **Dampak**: Stok bisa hilang permanen dari sistem jika user batal di pertengahan.
- **Perbaikan**: Pindahkan pengurangan stok ke dalam `konfirmasiDanBayar()` hanya setelah transaksi berhasil (uang cukup dan konfirmasi 'y'). Tambahkan mekanisme rollback stok jika transaksi dibatalkan pada setiap titik keluar.

---

## 2. Keranjang persis dan tidak dikosongkan saat kembali ke menu utama

- **Lokasi**: `fiturTransaksi()` baris 304-316 — loop `do-while` hanya keluar saat `pil == 0`, tapi `keranjang.clear()` tidak dipanggil saat keluar.
- **Deskripsi**: Jika user menambahkan barang ke keranjang lalu memilih 0 (Kembali) tanpa konfirmasi, isi keranjang tetap ada. Transaksi berikutnya akan mencampur item lama dengan item baru.
- **Aturan PRD yang dilanggar**: Konsep transaksi baru harus bersih (kosong) setiap kali dimulai.
- **Dampak**: Data transaksi tercampur, subtotal salah, item ganda.
- **Perbaikan**: Panggil `keranjang.clear()` dan kembalikan stok (jika sudah dikurangi) saat `pil == 0` di `fiturTransaksi()`, atau lebih baik: pindahkan pengurangan stok ke saat konfirmasi agar tidak ada rollback yang diperlukan.

---

## 3. Pencarian barang hanya berdasarkan kode, tidak ada pencarian berdasarkan nama

- **Lokasi**: `inputBarangKeKeranjang()` baris 130 — `int idx = cariBarangIndex(kode);`
- **Deskripsi**: Fungsi `cariBarangIndex` hanya mencocokkan `kode`. Tidak ada opsi mencari berdasarkan `nama`.
- **Aturan PRD yang dilanggar**: "Input barang ke keranjang dengan pencarian suggestion (nama atau kode barang)" (P0) dan user story "mencari dan menambahkan barang ke keranjang dengan suggestion nama/kode".
- **Dampak**: User tidak bisa mencari barang jika hanya ingat nama, harus mengetik kode secara tepat.
- **Perbaikan**: Tambahkan fungsi pencarian yang mencocokkan kode atau nama (parsial), daftar kandidat, dan biarkan user pilih.

---

## 4. Semua barang disimpan dalam satu vektor, bukan 5 vektor per kategori

- **Lokasi**: `vector<Barang> semuaBarang;` baris 47, dan `inisialisasiDataDefault()` baris 88-115.
- **Deskripsi**: PRD secara eksplatif mewajibkan "Data barang dipisah per vektor kategori (5 kategori: Sembako, Pertanian, Rumah Tangga, UMKM, Kesehatan)" (P0). Kode saat ini menggunakan satu vektor tunggal dengan field `kategori` di dalam struct.
- **Aturan PRD yang dilanggar**: P0 requirement "Data barang dipisah per vektor kategori (5 kategori)".
- **Dampak**: Tidak memenuhi spesifikasi PRD, dan `fiturLihatStok` tidak dapat menampilkan grouped by kategori secara alami.
- **Perbaikan**: Ganti satu vektor dengan 5 vektor terpisah (`vegSembako`, `vegPertanian`, `vegRumahTangga`, `vegUMKM`, `vegKesehatan`). Sesuaikan semua fungsi yang mengakses barang.

---

## 5. `fiturLihatStok` tidak kelompokkan tampilan per kategori

- **Lokasi**: `fiturLihatStok()` baris 319-326.
- **Deskripsi**: Fungsi hanya iterasi linier `semuaBarang` tanpa pengelompokan berdasarkan `kategori`.
- **Aturan PRD yang dilanggar**: "Lihat daftar stok barang dikelompokkan per kategori" (P0) dan acceptance criteria "setiap kategori ditampilkan secara terpisah (Sembako, Pertanian, Rumah Tangga, UMKM, Kesehatan)".
- **Dampak**: Daftar stok tampak acak, sulit dibaca per kategori.
- **Perbaikan**: Tampilkan barang dikelompokkan per 5 kategori dengan header kategori.

---

## 6. Tidak ada validasi format tanggal transaksi (DD/MM/YYYY)

- **Lokasi**: `konfirmasiDanBayar()` baris 210-212 — `cin >> tanggal;` tanpa validasi.
- **Deskripsi**: User bisa memasukkan sembarang teks sebagai tanggal. PRD mewajibkan format DD/MM/YYYY.
- **Aturan PRD yang dilanggar**: "Tanggal transaksi diinput manual (format DD/MM/YYYY)" (P0).
- **Dampak**: Data tanggal tidak konsisten, riwayat transaksi tidak terstruktur.
- **Perbaikan**: Tambahkan validasi format DD/MM/YYYY (2 digit hari, pemisah '/', 2 digit bulan, '/', 4 digit tahun) dengan loop hingga input valid.

---

## 7. Tidak ada validasi input numerik — `cin` bisa gagal jika user memasukkan huruf

- **Lokasi**: Banyak tempat: `jumlah` (baris 139-140), `uangBayar` (baris 253-254), `poinDigunakan` (baris 234-235), `pilih` voucher (baris 374-375), `pilihan` menu (baris 453-454), dll.
- **Deskripsi**: Jika user memasukkan karakter non-angka ke kolom yang diharapkan angka, `cin` masuk ke error state dan program akan loop tak terbatas atau melewati input.
- **Aturan PRD yang dilanggar**: "Program berjalan tanpa error" (Success Metrics, P0).
- **Dampak**: Program crash atau perilaku tidak terduga saat input salah.
- **Perbaikan**: Tambahkan pengecekan `cin.fail()`, `cin.clear()`, dan buang buffer input dengan `cin.ignore()` sebelum meminta input ulang.

---

## 8. Loop inisialisasi default menggunakan konstanta hardcoded 14

- **Lokasi**: `inisialisasiDataDefault()` baris 112 — `for (int i = 0; i < 14; i++)`.
- **Deskripsi**: Jumlah item default dicetak secara manual. Jika daftar `defaults[]` ditambah atau dikurangi, loop akan melebihi batas array atau melewatkan item.
- **Aturan PRD yang dilanggar**: "Syntax sederhana" dan kemudahan pemeliharaan (non-fungsional, tapi merupakan cacat pemrograman).
- **Dampak**: Rentan error saat data default dimodifikasi.
- **Perbaikan**: Hitung ukuran array secara otomatis (mis. `sizeof(defaults) / sizeof(defaults[0])`).

---

## 9. `formatRupiah` truncasi desimal — presisi uang tidak akurat

- **Lokasi**: `formatRupiah()` baris 53-71 — `long long angka = (long long)nilai;`
- **Deskripsi**: Fungsi memaksa konversi ke `long long`, membuang semua desimal. Untuk uang tunai ini biasanya tidak masalah, tapi untuk perhitungan pajak (11%) yang menghasilkan desimal, pembulatan bisa menyebabkan selisih 1 rupiah.
- **Dampak**: Total dan kembalian bisa sedikit tidak akurat jika nilai desimal terlibat.
- **Perbaikan**: Gunakan pembulatan (round) sebelum format, atau pertahankan 2 desimal untuk perhitungan interna dan tampilkan sebagai integer rupiah setelah pembulatan.

---

## 10. Poin digunakan ditampilkan meski customer non-member

- **Lokasi**: `konfirmasiDanBayar()` baris 274 — `cout << "Poin digunakan: " << poinDigunakan ...`
- **Deskripsi**: Untuk non-member, `poinDigunakan` dan `poinKeRupiah` adalah 0, tapi tetap ditampilkan di ringkasan transaksi.
- **Dampak**: Kosmetik, membuat konfusi untuk non-member.
- **Perbaikan**: Hanya tampilkan baris poin jika `isMember == true` dan `poinDigunakan > 0`.

---

## 11. Tidak ada opsi retry saat uangBayar kurang

- **Lokasi**: `konfirmasiDanBayar()` baris 256-264.
- **Deskripsi**: Jika `uangBayar < total`, transaksi langsung dibatalkan, stok dikembalikan, dan keranjang dikosongkan. User tidak bisa memasukkan uang lagi.
- **Dampak**: Mengganggu alur pelayanan; kasir harus memulai transaksi baru dari awal.
- **Perbaikan**: Tambahkan loop yang meminta uang bayar ulang sampai cukup atau user memilih batal.

---

## 12. `tukarVoucher` tidak validasi input `pilih` yang non-numerik

- **Lokasi**: `tukarVoucher()` baris 373-375.
- **Deskripsi**: Sama dengan defect #7, khusus untuk pilihan voucher.
- **Dampak**: Program bisa error jika input bukan angka.
- **Perbaikan**: Terapkan validasi numerik sama seperti defect #7.

---

## Ringkasan Perbaikan yang Akan Dilakukan

| No | Cacat | Prioritas | Aksi |
|----|-------|-----------|------|
| 1 | Stok dikurangi saat keranjang, bukan konfirmasi | Tinggi | Pindahkan pengurangan stok ke `konfirmasiDanBayar()` setelah sukses |
| 2 | Keranjang tidak dikosongkan saat kembali menu | Tinggi | Clear keranjang saat keluar `fiturTransaksi` |
| 3 | Pencarian hanya kode, tidak ada nama | Tinggi | Tambah pencarian nama + daftar pilihan |
| 4 | Satu vektor, bukan 5 per kategori | Tinggi | Restruktur ke 5 vektor kategori |
| 5 | Lihat stok tidak grouped kategori | Tinggi | Tampilkan grouped per kategori |
| 6 | Tidak ada validasi tanggal DD/MM/YYYY | Tinggi | Tambah regex/manual validasi format |
| 7 | Tidak ada validasi input numerik | Tinggi | Tambah `cin.fail()` handling di semua input angka |
| 8 | Hardcoded 14 item default | Sedang | Hitung ukuran array otomatis |
| 9 | formatRupiah truncasi desimal | Sedang | Gunakan pembulatan sebelum format |
| 10 | Poin ditampilkan untuk non-member | Rendah | Kondisional tampilan poin |
| 11 | Tidak ada retry uang kurang | Sedang | Loop input uang sampai cukup/batal |
| 12 | tukarVoucher input validasi | Rendah | Validasi numerik pilihan |

---

Setiap cacat di atas akan diperbaiki dalam `RetailIn.cpp`, dan dokumentasi PDF (`generate_pdf.py`) akan disesuaikan agar mencerminkan perilaku baru.