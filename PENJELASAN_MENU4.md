# Penjelasan Menu Utama 4 — Laporan Owner

Dokumen ini menjelaskan fungsi-fungsi yang berkaitan dengan **menu utama 4 (Laporan Owner)**
setelah dirombak. Branch: `tipeHarga`.

Menu 4 sekarang berisi **3 laporan + Kembali**:

1. Daftar Nama Sales
2. Properti Belum Terjual per Jenis (dari satu sales)
3. Jumlah Properti per Jenis beserta status **terjual / belum terjual**

Menu 4.4 "Properti Terjual" dihapus; status terjual sekarang masuk ke laporan 4.3.
Semua laporan bersifat **read-only** (tidak mengubah list).

---

## Daftar Isi

- [A. Alur Menu 4](#a-alur-menu-4)
- [B. Tiga Fungsi Laporan Inti](#b-tiga-fungsi-laporan-inti)
- [C. Fungsi Pendukung](#c-fungsi-pendukung-yang-dipakai-menu-4)
- [D. Fungsi Penulis Data yang Dibaca Menu 4](#d-fungsi-penulis-data-yang-dibaca-menu-4)
- [E. Struktur Data](#e-struktur-data-yang-mendasarinya)
- [F. Sifat Data dan Catatan Logika](#f-sifat-data-dan-catatan-logika)
- [G. Ringkasan Semua Fungsi](#g-ringkasan-semua-fungsi)
- [H. Contoh Output](#h-contoh-output)

---

## A. Alur Menu 4

Item menu didefinisikan di `main.c:24`:

```c
char *itemLaporan[] = {
    "Daftar Nama Sales",
    "Properti Belum Terjual per Jenis",
    "Jumlah Properti per Jenis",
    "Kembali"
};
```

Alur eksekusi:

```
main()                                    main.c:720
 └─ menuPanah("MENU LAPORAN", itemLaporan, 4)   main.c:722 → source.c:632
     ├─ [1] laporanNamaSales(L)                       → source.c:673
     ├─ [2] input NIP sales, lalu
     │      laporanBelumTerjual(L, T, nip)            → source.c:753
     ├─ [3] laporanJumlahJenis(L, T)                  → source.c:838
     └─ [0] kembali ke menu utama
```

Perulangan `do-while` membuat submenu tampil terus sampai user memilih **Kembali**.
Setiap item (kecuali Kembali) diberi jeda `getch()`.

Khusus item 2 (`main.c:730-760`):

1. `isEmpty(L)` → error bila belum ada sales.
2. `laporanNamaSales(L)` ditampilkan lebih dulu sebagai acuan NIP + nama (`main.c:738`).
3. Loop input NIP; kosong = batal, `findParent` gagal = ulangi.
4. `laporanBelumTerjual(L, T, nip)` dipanggil tanpa input jenis (`main.c:758`).

---

## B. Tiga Fungsi Laporan Inti

### 1. `laporanNamaSales(ListParent L)` — `source.c:673`

**Untuk:** menu 4.1, daftar nama sales saja.

**Langkah:**

1. `isEmpty(L)` → `err("Data Sales Masih Kosong")` bila kosong.
2. Telusuri parent dari `L.first` lewat `nextParent`.
3. Cetak nomor, NIP, dan nama tiap sales.
4. Cetak `Jumlah Sales : N` di akhir.

**Fungsi pendukung:** `isEmpty`, `countParent`.

**Catatan:** fungsi ini juga dipakai menu 4.2 sebelum meminta input NIP, sehingga user
langsung melihat NIP yang bisa dipilih.

---

### 2. `laporanBelumTerjual(ListParent L, ListTransaksi T, string nipSales)` — `source.c:766`

**Untuk:** menu 4.2, daftar properti **belum terjual** milik satu sales, dikelompokkan
per jenis.

**Langkah:**

1. `findParent(L, nipSales)`; kalau `NULL` → `err("Data Sales Tidak Ditemukan")`.
2. Kumpulkan semua jenis yang dimiliki sales lewat `kumpulkanJenisChild` (`source.c:704`).
3. Urutkan jenis dengan `urutkanJenis` (`source.c:723`): **rumah → tanah → jenis lain**.
4. Untuk tiap jenis, hitung rekap lewat `rekapBelumTerjualJenis` (`source.c:741`), cetak
   penanda `[Jenis n]` dengan field `jenis`, `jumlah`, `total harga` (titik dua sejajar),
   lalu cetak detail tiap properti lewat `tampilDetailBelumTerjualJenis` (`source.c:754`)
   dengan penanda `[Properti n]` dan field `id`, `jenis`, `alamat`, `harga`.
5. Cetak total properti belum terjual dan total harga keseluruhan.
6. Jika sales tidak punya child:
   - `adaTransaksiSales(T, nip)` true → "Semua properti sales ini sudah terjual"
   - selain itu → "Sales ini belum memiliki properti"

**Fungsi pendukung:** `findParent`, `cariJenis`, `kumpulkanJenisChild`, `prioritasJenis`,
`urutkanJenis`, `rekapBelumTerjualJenis`, `tampilDetailBelumTerjualJenis`, `strcmpi`,
`haveChild`, `adaTransaksiSales`.

**Catatan:** karena jenis dikumpulkan dari data child yang ada, laporan otomatis
mendukung jenis apa pun (misalnya data uji "Apartemen"), bukan hanya rumah/tanah.
`T` hanya dipakai untuk membedakan alasan kosong, bukan untuk memfilter.

---

### 3. `laporanJumlahJenis(ListParent L, ListTransaksi T)` — `source.c:854`

**Untuk:** menu 4.3, jumlah properti per jenis beserta status **terjual** dan
**belum terjual**, per sales dan total keseluruhan.

**Langkah:**

1. `isEmpty(L)` → error bila kosong.
2. Kumpulkan semua jenis dari dua sumber lewat `kumpulkanSemuaJenis` (`source.c:838`):
   - properti yang masih ada di list child (belum terjual)
   - properti di riwayat transaksi `T` (sudah terjual)
3. Urutkan jenis dengan prioritas rumah → tanah → lainnya.
4. Untuk setiap sales dan setiap jenis:
   - `hitungTerjualJenis(T, nip, jenis)` (`source.c:824`) → jumlah terjual
   - `hitungBelumTerjualJenis(child, jenis)` (`source.c:813`) → jumlah belum terjual
   - cetak penanda `[Jenis n]` dengan field `jenis`, `terjual`, `belum terjual`, `jumlah`
     (titik dua sejajar)
5. Akumulasikan ke total per jenis, lalu cetak total semua sales dan total keseluruhan.

**Fungsi pendukung:** `isEmpty`, `kumpulkanJenisChild`, `cariJenis`, `urutkanJenis`,
`hitungTerjualJenis`, `hitungBelumTerjualJenis`, `kumpulkanSemuaJenis`.

**Catatan:** status terjual dihitung dari riwayat transaksi menu 3. Jenis yang hanya
muncul di riwayat (semua propertinya sudah laku) tetap tampil dengan nilai belum terjual 0.

---

## C. Fungsi Pendukung yang Dipakai Menu 4

| Fungsi | Lokasi | Peran |
| --- | --- | --- |
| `menuPanah` | `source.c:632` | Navigasi panah submenu Laporan |
| `isEmpty` | `source.c:76` | Cek `L.first == NULL` |
| `countParent` | `source.c:156` | Hitung jumlah sales untuk footer 4.1 |
| `findParent` | `source.c:145` | Cari sales berdasarkan NIP (4.2 + validasi input) |
| `haveChild` | `source.c:124` | Cek sales masih punya properti |
| `adaTransaksiSales` | `source.c:111` | Cek riwayat milik sales untuk pesan kosong |
| `cariJenis` | `source.c:694` | Cari indeks jenis di daftar unik (case-insensitive) |
| `kumpulkanJenisChild` | `source.c:704` | Kumpulkan jenis unik dari list child |
| `prioritasJenis` | `source.c:715` | Urutan tampil: rumah, tanah, lainnya |
| `urutkanJenis` | `source.c:723` | Bubble sort daftar jenis |
| `rekapBelumTerjualJenis` | `source.c:741` | Hitung jumlah + total harga satu jenis |
| `tampilDetailBelumTerjualJenis` | `source.c:754` | Cetak detail properti satu jenis (per baris) |
| `hitungBelumTerjualJenis` | `source.c:813` | Hitung properti satu jenis di list child |
| `hitungTerjualJenis` | `source.c:824` | Hitung properti satu jenis di riwayat transaksi |
| `kumpulkanSemuaJenis` | `source.c:838` | Gabungkan jenis dari child dan riwayat |
| `err` | `source.c:5` | Pesan kesalahan |
| `menuLaporan` | `source.c:59` | Fungsi lama pencetak menu; tidak dipanggil (dead code) |

---

## D. Fungsi Penulis Data yang Dibaca Menu 4

| Fungsi | Lokasi | Hubungan |
| --- | --- | --- |
| `inisialisasiTransaksi` | `source.c:83` | Mengosongkan `T.first` saat program mulai |
| `insertTransaksi` | `source.c:87` | Mengisi riwayat saat properti terjual (menu 3) |
| `jualProperti` | `source.c:564` | Menghapus properti dari child + menambah `totalPenjualan` |

---

## E. Struktur Data yang Mendasarinya

| Tipe | Lokasi | Isi |
| --- | --- | --- |
| `ListParent` | `header.h:36-38` | `first` → rantai sales |
| `NodeParent` / `DataParent` | `header.h:18-34` | NIP, nama, telepon, `totalPenjualan`, `firstChild` |
| `NodeChild` / `DataChild` | `header.h:11-28` | nomor properti, jenis, alamat, harga |
| `ListTransaksi` | `header.h:57-59` | `first` → rantai riwayat |
| `NodeTransaksi` / `DataTransaksi` | `header.h:41-55` | data properti + NIP/nama sales saat terjual |

Konstanta `MAX_JENIS` di `source.c:3` membatasi jumlah jenis unik yang ditampung
(20 jenis).

---

## F. Sifat Data dan Catatan Logika

| Status | Sumber data |
| --- | --- |
| Belum terjual | list child (`P->firstChild`) |
| Terjual | riwayat transaksi `T` |
| Total penjualan sales | field `totalPenjualan` (diisi `jualProperti`) |
| "Belum punya properti" vs "semua terjual" | `haveChild` + `adaTransaksiSales` |

Keterbatasan:

1. `hitungTerjualJenis` mencocokkan **NIP saat transaksi**. Jika NIP sales diubah lewat
   Ubah Sales, riwayat tetap memakai NIP lama sehingga angka terjual bisa tidak cocok.
2. Total di laporan 4.3 dijumlahkan dari sales yang **masih ada**. Riwayat milik sales
   yang sudah dihapus tidak masuk baris mana pun.
3. Properti yang dihapus lewat menu Hapus Properti (bukan dijual) hilang dari kedua
   status, karena tidak punya riwayat.
4. Nilai uang masih `int` (batas ±2,147 miliar), jadi total harga bisa overflow bila
   akumulasinya besar.
5. Jenis ditampilkan sesuai data aslinya (`rumah`, `Rumah`, `Apartemen`, ...), tetapi
   pencocokan selalu case-insensitive (`strcmpi`).

---

## G. Ringkasan Semua Fungsi

| No | Fungsi | Lokasi | Peran |
| --- | --- | --- | --- |
| 1 | `laporanNamaSales` | `source.c:673` | 4.1 daftar nama sales |
| 2 | `laporanBelumTerjual` | `source.c:766` | 4.2 properti belum terjual per jenis |
| 3 | `laporanJumlahJenis` | `source.c:854` | 4.3 jumlah per jenis + status |
| 4 | `cariJenis` | `source.c:694` | Cari jenis di daftar unik |
| 5 | `kumpulkanJenisChild` | `source.c:704` | Kumpulkan jenis dari child |
| 6 | `prioritasJenis` | `source.c:715` | Prioritas urutan jenis |
| 7 | `urutkanJenis` | `source.c:723` | Urutkan daftar jenis |
| 8 | `rekapBelumTerjualJenis` | `source.c:741` | Hitung jumlah + total harga per jenis |
| 9 | `tampilDetailBelumTerjualJenis` | `source.c:754` | Cetak detail properti per jenis |
| 10 | `hitungBelumTerjualJenis` | `source.c:813` | Hitung child per jenis |
| 11 | `hitungTerjualJenis` | `source.c:824` | Hitung riwayat per jenis |
| 12 | `kumpulkanSemuaJenis` | `source.c:838` | Gabung jenis child + riwayat |
| 13 | `menuPanah` | `source.c:632` | Navigasi submenu |
| 14 | `isEmpty` | `source.c:76` | Cek list sales kosong |
| 15 | `countParent` | `source.c:156` | Hitung jumlah sales |
| 16 | `findParent` | `source.c:145` | Cari sales berdasarkan NIP |
| 17 | `haveChild` | `source.c:124` | Cek sales masih punya properti |
| 18 | `adaTransaksiSales` | `source.c:111` | Cek riwayat milik sales |
| 19 | `err` | `source.c:5` | Pesan kesalahan |
| 20 | `insertTransaksi` | `source.c:87` | Isi riwayat transaksi |
| 21 | `jualProperti` | `source.c:564` | Transaksi yang mengubah sumber data |
| 22 | `menuLaporan` | `source.c:59` | Dead code menu lama |

---

## H. Contoh Output

Data uji: Andi (`11111`) punya R1 rumah (terjual), R2 rumah, T1 tanah, A1 apartemen;
Budi (`22222`) punya R3 rumah (terjual).

**4.1**

```
--- DAFTAR NAMA SALES ---

[Sales 1]
  nip  : 11111
  nama : Andi

[Sales 2]
  nip  : 22222
  nama : Budi

jumlah sales : 2
```

**4.2 untuk Andi**

```
--- PROPERTI BELUM TERJUAL MILIK Andi (11111) ---

[Jenis 1]
  jenis       : rumah
  jumlah      : 1
  total harga : Rp 200

  [Properti 1]
    id     : R2
    jenis  : rumah
    alamat : Jl Uji
    harga  : Rp 200

[Jenis 2]
  jenis       : tanah
  jumlah      : 1
  total harga : Rp 50

  [Properti 1]
    id     : T1
    jenis  : tanah
    alamat : Jl Uji
    harga  : Rp 50

[Jenis 3]
  jenis       : apartemen
  jumlah      : 1
  total harga : Rp 400

  [Properti 1]
    id     : A1
    jenis  : apartemen
    alamat : Jl Uji
    harga  : Rp 400

total belum terjual : 3
total harga         : Rp 650
```

**4.3**

```
--- JUMLAH PROPERTI PER JENIS (TERJUAL / BELUM TERJUAL) ---

[Sales 1]
  nip  : 11111
  nama : Andi

  [Jenis 1]
    jenis         : rumah
    terjual       : 1
    belum terjual : 1
    jumlah        : 2

  [Jenis 2]
    jenis         : tanah
    terjual       : 0
    belum terjual : 1
    jumlah        : 1

  [Jenis 3]
    jenis         : apartemen
    terjual       : 0
    belum terjual : 1
    jumlah        : 1

[Sales 2]
  nip  : 22222
  nama : Budi

  [Jenis 1]
    jenis         : rumah
    terjual       : 1
    belum terjual : 0
    jumlah        : 1

  [Jenis 2]
    jenis         : tanah
    terjual       : 0
    belum terjual : 0
    jumlah        : 0

  [Jenis 3]
    jenis         : apartemen
    terjual       : 0
    belum terjual : 0
    jumlah        : 0

=== TOTAL SEMUA SALES ===

  [Jenis 1]
    jenis         : rumah
    terjual       : 2
    belum terjual : 1
    jumlah        : 3

  [Jenis 2]
    jenis         : tanah
    terjual       : 0
    belum terjual : 1
    jumlah        : 1

  [Jenis 3]
    jenis         : apartemen
    terjual       : 0
    belum terjual : 1
    jumlah        : 1

total terjual       : 2
total belum terjual : 3
total properti      : 5
```
