#include <iostream>
#include <iomanip>
using namespace std;

int main() {

    const int PANJANG_JUDUL = 31;     // judul maksimal 30 karakter (sesuai lebar kolom tabel)
    const int PANJANG_NAMA = 16;      // nama peminjam maksimal 15 karakter
    const int JUMLAH_POPULER = 3;     // banyaknya buku populer yang ditampilkan
    const int BATAS_HARI = 7;         // lama peminjaman (hari)
    const int DENDA_PER_HARI = 1000;  // denda keterlambatan per hari (Rp)
    const int HARGA_MAKS = 999999;    // biaya pinjam maksimal (agar muat di kolom tabel)
    const int MENU_KELUAR = 7;        // nomor menu "Keluar dari Program"

    const char *GARIS_BUKU    = "+-----+--------------------------------+-----------+-----------------+";
    const char *GARIS_3KOLOM  = "+-----+--------------------------------+-----------------+";
    const char *GARIS_MENU    = "+-----+----------------------+";
    const char *GARIS_STRUK   = "+----------------------+--------------------------------+";
    const char *GARIS_LAPORAN = "+-----+--------------------------------+-----------+----------+-------------+";

    const int JUMLAH_AWAL = 6;
    const char dataAwal[JUMLAH_AWAL][PANJANG_JUDUL] = {
        "Animal Farm",
        "Atomic Habits",
        "Bicara Itu Ada Seninya",
        "Sherlock Holmes",
        "The Metamorphosis",
        "No Longer Human"
    };
    const int hargaAwal[JUMLAH_AWAL] = {5000, 7000, 6000, 5000, 8000, 6000};
    const char *pemilik = "Arya";
    const char *noHP = "6281234567890";

    int jumlahBuku = JUMLAH_AWAL;

    char *judul = new char[jumlahBuku * PANJANG_JUDUL];
    char *peminjam = new char[jumlahBuku * PANJANG_NAMA];
    int *status = new int[jumlahBuku];          // 1 = tersedia, 0 = sedang dipinjam
    int *jumlahPinjam = new int[jumlahBuku];    // berapa kali buku sudah dipinjam
    int *harga = new int[jumlahBuku];           // biaya pinjam (Rp) per 7 hari
    int *populer = new int[JUMLAH_POPULER];     // indeks buku populer
    char *input = new char[PANJANG_JUDUL];      // penampung ketikan (judul / kata kunci)
    char *inputNama = new char[PANJANG_NAMA];   // penampung ketikan nama peminjam

    int totalDenda = 0;                         // total denda yang sudah diterima

    for (int i = 0; i < jumlahBuku; i++) {
        char *tujuan = judul + i * PANJANG_JUDUL;
        int k = 0;
        while (dataAwal[i][k] != '\0') {
            tujuan[k] = dataAwal[i][k];
            k++;
        }
        tujuan[k] = '\0';

        peminjam[i * PANJANG_NAMA] = '\0';
        status[i] = 1;
        jumlahPinjam[i] = 0;
        harga[i] = hargaAwal[i];
    }

    int pilihan = 0;

    while (pilihan != MENU_KELUAR) {

        cout << "\n==================== PERPUSTAKAAN MINI ====================" << endl;
        cout << "\n--- MENU ---" << endl;
        cout << GARIS_MENU << endl;
        cout << "| " << left << setw(3) << "No" << " | " << setw(20) << "Menu" << " |" << endl;
        cout << GARIS_MENU << endl;
        cout << "| " << right << setw(3) << 1 << " | " << left << setw(20) << "Daftar Buku" << " |" << endl;
        cout << "| " << right << setw(3) << 2 << " | " << left << setw(20) << "Pinjam Buku" << " |" << endl;
        cout << "| " << right << setw(3) << 3 << " | " << left << setw(20) << "Kembalikan Buku" << " |" << endl;
        cout << "| " << right << setw(3) << 4 << " | " << left << setw(20) << "Cari Buku" << " |" << endl;
        cout << "| " << right << setw(3) << 5 << " | " << left << setw(20) << "Tambah Buku Baru" << " |" << endl;
        cout << "| " << right << setw(3) << 6 << " | " << left << setw(20) << "Laporan Pendapatan" << " |" << endl;
        cout << "| " << right << setw(3) << 7 << " | " << left << setw(20) << "Keluar dari Program" << " |" << endl;
        cout << GARIS_MENU << endl;
        cout << "Pilih menu (1-" << MENU_KELUAR << "): ";
        cin >> pilihan;
        if (cin.fail()) {
            if (cin.eof()) {
                pilihan = MENU_KELUAR;
            } else {
                pilihan = -1;
            }
            cin.clear();
        }
        cin.ignore(1000, '\n');

        // =================================================
        //  MENU 1: DAFTAR BUKU (+ buku populer)
        // =================================================
        if (pilihan == 1) {
            cout << "\n--- DAFTAR BUKU ---" << endl;
            cout << GARIS_BUKU << endl;
            cout << "| " << left << setw(3) << "No" << " | " << setw(30) << "Judul"
                 << " | " << setw(9) << "Harga" << " | " << setw(15) << "Status" << " |" << endl;
            cout << GARIS_BUKU << endl;

            int jumlahTersedia = 0;
            for (int i = 0; i < jumlahBuku; i++) {
                const char *teksStatus;
                if (status[i] == 1) {
                    teksStatus = "Tersedia";
                    jumlahTersedia++;
                } else {
                    teksStatus = "Sedang dipinjam";
                }
                cout << "| " << right << setw(3) << i + 1 << " | " << left << setw(30)
                     << judul + i * PANJANG_JUDUL << " | Rp " << right << setw(6) << harga[i]
                     << " | " << left << setw(15) << teksStatus << " |" << endl;
            }
            cout << GARIS_BUKU << endl;
            cout << "Total " << jumlahBuku << " buku | tersedia " << jumlahTersedia
                 << " | dipinjam " << jumlahBuku - jumlahTersedia << endl;

            for (int p = 0; p < JUMLAH_POPULER; p++) {
                int terbaik = -1;
                for (int i = 0; i < jumlahBuku; i++) {
                    int sudahDipilih = 0;
                    for (int q = 0; q < p; q++) {
                        if (populer[q] == i) {
                            sudahDipilih = 1;
                        }
                    }
                    if (sudahDipilih == 0) {
                        if (terbaik == -1 || jumlahPinjam[i] > jumlahPinjam[terbaik]) {
                            terbaik = i;
                        }
                    }
                }
                populer[p] = terbaik;
            }

            cout << "\n--- BUKU POPULER ---" << endl;
            cout << GARIS_3KOLOM << endl;
            cout << "| " << left << setw(3) << "No" << " | " << setw(30) << "Judul"
                 << " | " << setw(15) << "Dipinjam (kali)" << " |" << endl;
            cout << GARIS_3KOLOM << endl;
            for (int p = 0; p < JUMLAH_POPULER; p++) {
                cout << "| " << right << setw(3) << p + 1 << " | " << left << setw(30)
                     << judul + populer[p] * PANJANG_JUDUL << " | " << right << setw(15)
                     << jumlahPinjam[populer[p]] << " |" << endl;
            }
            cout << GARIS_3KOLOM << endl;

        // =================================================
        //  MENU 2: PINJAM BUKU (dengan pembayaran)
        // =================================================
        } else if (pilihan == 2) {
            cout << "\n--- PINJAM BUKU ---" << endl;

            cout << GARIS_BUKU << endl;
            cout << "| " << left << setw(3) << "No" << " | " << setw(30) << "Judul"
                 << " | " << setw(9) << "Harga" << " | " << setw(15) << "Status" << " |" << endl;
            cout << GARIS_BUKU << endl;
            for (int i = 0; i < jumlahBuku; i++) {
                const char *teksStatus;
                if (status[i] == 1) {
                    teksStatus = "Tersedia";
                } else {
                    teksStatus = "Sedang dipinjam";
                }
                cout << "| " << right << setw(3) << i + 1 << " | " << left << setw(30)
                     << judul + i * PANJANG_JUDUL << " | Rp " << right << setw(6) << harga[i]
                     << " | " << left << setw(15) << teksStatus << " |" << endl;
            }
            cout << GARIS_BUKU << endl;

            cout << "Masukkan nomor buku yang ingin dipinjam (1-" << jumlahBuku << "): ";
            int nomor;
            cin >> nomor;
            if (cin.fail()) {
                cin.clear();
                nomor = -1;
            }
            cin.ignore(1000, '\n');

            if (nomor >= 1 && nomor <= jumlahBuku) {
                int idx = nomor - 1;
                int *ptrStatus = &status[idx];

                if (*ptrStatus == 0) {
                    cout << "Maaf, buku \"" << judul + idx * PANJANG_JUDUL
                         << "\" sedang dipinjam oleh " << peminjam + idx * PANJANG_NAMA
                         << " dan belum bisa dipinjam." << endl;
                } else {
                    cout << "Masukkan nama peminjam (maks. 15 karakter): ";
                    cin.getline(inputNama, PANJANG_NAMA);
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                    }

                    if (inputNama[0] == '\0') {
                        cout << "Nama tidak boleh kosong. Peminjaman dibatalkan." << endl;
                    } else {
                        // ---------- PEMBAYARAN ----------
                        int biaya = harga[idx];
                        cout << "\nBiaya pinjam \"" << judul + idx * PANJANG_JUDUL << "\" untuk "
                             << BATAS_HARI << " hari: Rp" << biaya << endl;

                        cout << "\n--- METODE PEMBAYARAN ---" << endl;
                        cout << GARIS_MENU << endl;
                        cout << "| " << left << setw(3) << "No" << " | " << setw(20) << "Metode" << " |" << endl;
                        cout << GARIS_MENU << endl;
                        cout << "| " << right << setw(3) << 1 << " | " << left << setw(20) << "Tunai" << " |" << endl;
                        cout << "| " << right << setw(3) << 2 << " | " << left << setw(20) << "Transfer / E-Wallet" << " |" << endl;
                        cout << "| " << right << setw(3) << 3 << " | " << left << setw(20) << "Batalkan Peminjaman" << " |" << endl;
                        cout << GARIS_MENU << endl;
                        cout << "Pilih metode pembayaran (1-3): ";
                        int metode;
                        cin >> metode;
                        if (cin.fail()) {
                            cin.clear();
                            metode = -1;
                        }
                        cin.ignore(1000, '\n');

                        int lunas = 0;
                        int dibayar = 0;
                        int kembalian = 0;
                        const char *namaMetode = "";

                        if (metode == 1) {
                            namaMetode = "Tunai";
                            int batal = 0;
                            while (lunas == 0 && batal == 0) {
                                int uang;
                                cout << "Masukkan jumlah uang (0 untuk batal): Rp";
                                cin >> uang;
                                if (cin.fail()) {
                                    if (cin.eof()) {
                                        uang = 0;
                                    } else {
                                        uang = -1;
                                    }
                                    cin.clear();
                                }
                                cin.ignore(1000, '\n');

                                if (uang == 0) {
                                    batal = 1;
                                } else if (uang < 0) {
                                    cout << "Nominal tidak valid." << endl;
                                } else if (uang < biaya) {
                                    cout << "Uang kurang Rp" << biaya - uang
                                         << ". Silakan masukkan lagi." << endl;
                                } else {
                                    lunas = 1;
                                    dibayar = uang;
                                    kembalian = uang - biaya;
                                }
                            }
                        } else if (metode == 2) {
                            namaMetode = "Transfer / E-Wallet";
                            cout << "Silakan transfer Rp" << biaya << " ke nomor " << noHP
                                 << " (a.n. " << pemilik << ")." << endl;
                            cout << "Sudah melakukan pembayaran? (1 = Ya, 2 = Batal): ";
                            int konfirmasi;
                            cin >> konfirmasi;
                            if (cin.fail()) {
                                cin.clear();
                                konfirmasi = -1;
                            }
                            cin.ignore(1000, '\n');

                            if (konfirmasi == 1) {
                                lunas = 1;
                                dibayar = biaya;
                                kembalian = 0;
                            }
                        }

                        if (lunas == 1) {
                            char *tujuan = peminjam + idx * PANJANG_NAMA;
                            int k = 0;
                            while (inputNama[k] != '\0') {
                                tujuan[k] = inputNama[k];
                                k++;
                            }
                            tujuan[k] = '\0';

                            *ptrStatus = 0;
                            jumlahPinjam[idx]++;

                            // ---------- STRUK PEMBAYARAN ----------
                            cout << "\n=== PEMBAYARAN BERHASIL - STRUK ===" << endl;
                            cout << GARIS_STRUK << endl;
                            cout << "| " << left << setw(20) << "Keterangan" << " | " << setw(30) << "Rincian" << " |" << endl;
                            cout << GARIS_STRUK << endl;
                            cout << "| " << left << setw(20) << "Judul buku" << " | " << setw(30) << judul + idx * PANJANG_JUDUL << " |" << endl;
                            cout << "| " << left << setw(20) << "Peminjam" << " | " << setw(30) << inputNama << " |" << endl;
                            cout << "| " << left << setw(20) << "Metode bayar" << " | " << setw(30) << namaMetode << " |" << endl;
                            cout << "| " << left << setw(20) << "Biaya sewa (Rp)" << " | " << setw(30) << biaya << " |" << endl;
                            cout << "| " << left << setw(20) << "Dibayar (Rp)" << " | " << setw(30) << dibayar << " |" << endl;
                            cout << "| " << left << setw(20) << "Kembalian (Rp)" << " | " << setw(30) << kembalian << " |" << endl;
                            cout << "| " << left << setw(20) << "Batas kembali (hari)" << " | " << setw(30) << BATAS_HARI << " |" << endl;
                            cout << "| " << left << setw(20) << "Denda/hari (Rp)" << " | " << setw(30) << DENDA_PER_HARI << " |" << endl;
                            cout << GARIS_STRUK << endl;
                            cout << "Ambil buku ke pemilik (" << pemilik << "): https://wa.me/" << noHP << endl;
                        } else {
                            cout << "Pembayaran tidak dilakukan. Peminjaman dibatalkan." << endl;
                        }
                    }
                }
            } else {
                cout << "Nomor buku tidak valid." << endl;
            }

        // =================================================
        //  MENU 3: KEMBALIKAN BUKU
        // =================================================
        } else if (pilihan == 3) {
            cout << "\n--- KEMBALIKAN BUKU ---" << endl;

            int jumlahDipinjam = 0;
            for (int i = 0; i < jumlahBuku; i++) {
                if (status[i] == 0) {
                    jumlahDipinjam++;
                }
            }

            if (jumlahDipinjam == 0) {
                cout << "Tidak ada buku yang sedang dipinjam." << endl;
            } else {
                cout << GARIS_3KOLOM << endl;
                cout << "| " << left << setw(3) << "No" << " | " << setw(30) << "Judul"
                     << " | " << setw(15) << "Peminjam" << " |" << endl;
                cout << GARIS_3KOLOM << endl;
                for (int i = 0; i < jumlahBuku; i++) {
                    if (status[i] == 0) {
                        cout << "| " << right << setw(3) << i + 1 << " | " << left << setw(30)
                             << judul + i * PANJANG_JUDUL << " | " << setw(15)
                             << peminjam + i * PANJANG_NAMA << " |" << endl;
                    }
                }
                cout << GARIS_3KOLOM << endl;

                cout << "Masukkan nomor buku yang dikembalikan: ";
                int nomor;
                cin >> nomor;
                if (cin.fail()) {
                    cin.clear();
                    nomor = -1;
                }
                cin.ignore(1000, '\n');

                if (nomor >= 1 && nomor <= jumlahBuku && status[nomor - 1] == 0) {
                    int idx = nomor - 1;

                    cout << "Sudah berapa hari buku dipinjam? ";
                    int hari;
                    cin >> hari;
                    if (cin.fail()) {
                        cin.clear();
                        hari = -1;
                    }
                    cin.ignore(1000, '\n');

                    if (hari < 0) {
                        cout << "Jumlah hari tidak valid. Pengembalian dibatalkan." << endl;
                    } else {
                        // Cek keterlambatan
                        if (hari > BATAS_HARI) {
                            int terlambat = hari - BATAS_HARI;
                            int denda = terlambat * DENDA_PER_HARI;
                            totalDenda = totalDenda + denda;
                            cout << "Terlambat " << terlambat << " hari. Denda Rp" << denda
                                 << " dibayar saat pengembalian." << endl;
                        } else {
                            cout << "Dikembalikan tepat waktu. Tidak ada denda." << endl;
                        }

                        int *ptrStatus = &status[idx];
                        *ptrStatus = 1;                         // status kembali tersedia
                        peminjam[idx * PANJANG_NAMA] = '\0';    // hapus nama peminjam

                        cout << "Pemilik (" << pemilik << ") mengkonfirmasi pengembalian. Buku \""
                             << judul + idx * PANJANG_JUDUL << "\" kembali tersedia." << endl;
                    }
                } else {
                    cout << "Nomor tidak valid atau buku tersebut tidak sedang dipinjam." << endl;
                }
            }

        // ======================
        //  MENU 4: CARI BUKU
        // ======================
        } else if (pilihan == 4) {
            cout << "\n--- CARI BUKU ---" << endl;
            cout << "Masukkan kata kunci judul: ";
            cin.getline(input, PANJANG_JUDUL);
            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
            }

            if (input[0] == '\0') {
                cout << "Kata kunci tidak boleh kosong." << endl;
            } else {
                // hasil[i] = 1 jika buku ke-i cocok dengan kata kunci
                int *hasil = new int[jumlahBuku];
                int jumlahKetemu = 0;

                for (int i = 0; i < jumlahBuku; i++) {
                    char *teks = judul + i * PANJANG_JUDUL;
                    int ketemu = 0;
                    int mulai = 0;

                    // Geser posisi awal satu per satu, cek apakah kata kunci cocok di situ
                    while (teks[mulai] != '\0' && ketemu == 0) {
                        int cocok = 1;
                        int k = 0;
                        while (input[k] != '\0' && cocok == 1) {
                            char huruf1 = teks[mulai + k];
                            char huruf2 = input[k];
                            if (huruf1 >= 'A' && huruf1 <= 'Z') {
                                huruf1 = huruf1 + 32;   // ubah ke huruf kecil
                            }
                            if (huruf2 >= 'A' && huruf2 <= 'Z') {
                                huruf2 = huruf2 + 32;
                            }
                            if (huruf1 != huruf2) {
                                cocok = 0;
                            }
                            k++;
                        }
                        if (cocok == 1) {
                            ketemu = 1;
                        }
                        mulai++;
                    }

                    hasil[i] = ketemu;
                    if (ketemu == 1) {
                        jumlahKetemu++;
                    }
                }

                if (jumlahKetemu == 0) {
                    cout << "Tidak ada buku yang cocok dengan kata kunci tersebut." << endl;
                } else {
                    cout << GARIS_BUKU << endl;
                    cout << "| " << left << setw(3) << "No" << " | " << setw(30) << "Judul"
                         << " | " << setw(9) << "Harga" << " | " << setw(15) << "Status" << " |" << endl;
                    cout << GARIS_BUKU << endl;
                    for (int i = 0; i < jumlahBuku; i++) {
                        if (hasil[i] == 1) {
                            const char *teksStatus;
                            if (status[i] == 1) {
                                teksStatus = "Tersedia";
                            } else {
                                teksStatus = "Sedang dipinjam";
                            }
                            cout << "| " << right << setw(3) << i + 1 << " | " << left << setw(30)
                                 << judul + i * PANJANG_JUDUL << " | Rp " << right << setw(6) << harga[i]
                                 << " | " << left << setw(15) << teksStatus << " |" << endl;
                        }
                    }
                    cout << GARIS_BUKU << endl;
                }

                delete[] hasil;
            }

        // =============================
        //  MENU 5: TAMBAH BUKU BARU
        // =============================
        } else if (pilihan == 5) {
            cout << "\n--- TAMBAH BUKU BARU ---" << endl;
            cout << "Masukkan judul buku baru (maks. 30 karakter): ";
            cin.getline(input, PANJANG_JUDUL);
            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
            }

            if (input[0] == '\0') {
                cout << "Judul tidak boleh kosong. Penambahan dibatalkan." << endl;
            } else {
                cout << "Masukkan biaya pinjam (Rp, untuk " << BATAS_HARI << " hari): ";
                int hargaBaru;
                cin >> hargaBaru;
                if (cin.fail()) {
                    cin.clear();
                    hargaBaru = -1;
                }
                cin.ignore(1000, '\n');

                if (hargaBaru < 1 || hargaBaru > HARGA_MAKS) {
                    cout << "Biaya tidak valid (1 - " << HARGA_MAKS
                         << "). Penambahan dibatalkan." << endl;
                } else {
                    int jumlahBaru = jumlahBuku + 1;

                    // 1) Buat array baru yang ukurannya 1 lebih besar
                    char *judulBaru = new char[jumlahBaru * PANJANG_JUDUL];
                    char *peminjamBaru = new char[jumlahBaru * PANJANG_NAMA];
                    int *statusBaru = new int[jumlahBaru];
                    int *jumlahPinjamBaru = new int[jumlahBaru];
                    int *hargaBaruArr = new int[jumlahBaru];

                    // 2) Salin semua data lama ke array baru
                    for (int i = 0; i < jumlahBuku; i++) {
                        char *asalJudul = judul + i * PANJANG_JUDUL;
                        char *tujuanJudul = judulBaru + i * PANJANG_JUDUL;
                        int k = 0;
                        while (asalJudul[k] != '\0') {
                            tujuanJudul[k] = asalJudul[k];
                            k++;
                        }
                        tujuanJudul[k] = '\0';

                        char *asalNama = peminjam + i * PANJANG_NAMA;
                        char *tujuanNama = peminjamBaru + i * PANJANG_NAMA;
                        k = 0;
                        while (asalNama[k] != '\0') {
                            tujuanNama[k] = asalNama[k];
                            k++;
                        }
                        tujuanNama[k] = '\0';

                        statusBaru[i] = status[i];
                        jumlahPinjamBaru[i] = jumlahPinjam[i];
                        hargaBaruArr[i] = harga[i];
                    }

                    // 3) Isi data buku baru di posisi paling belakang
                    char *tujuanBaru = judulBaru + jumlahBuku * PANJANG_JUDUL;
                    int k = 0;
                    while (input[k] != '\0') {
                        tujuanBaru[k] = input[k];
                        k++;
                    }
                    tujuanBaru[k] = '\0';
                    peminjamBaru[jumlahBuku * PANJANG_NAMA] = '\0';
                    statusBaru[jumlahBuku] = 1;          // buku baru langsung tersedia
                    jumlahPinjamBaru[jumlahBuku] = 0;
                    hargaBaruArr[jumlahBuku] = hargaBaru;

                    // 4) Hapus array lama, lalu arahkan pointer ke array baru
                    delete[] judul;
                    delete[] peminjam;
                    delete[] status;
                    delete[] jumlahPinjam;
                    delete[] harga;

                    judul = judulBaru;
                    peminjam = peminjamBaru;
                    status = statusBaru;
                    jumlahPinjam = jumlahPinjamBaru;
                    harga = hargaBaruArr;
                    jumlahBuku = jumlahBaru;

                    cout << "Buku \"" << judul + (jumlahBuku - 1) * PANJANG_JUDUL
                         << "\" berhasil ditambahkan dengan nomor " << jumlahBuku << "." << endl;
                }
            }

        // =================================================
        //  MENU 6: LAPORAN PENDAPATAN
        // =================================================
        } else if (pilihan == 6) {
            cout << "\n--- LAPORAN PENDAPATAN ---" << endl;
            cout << GARIS_LAPORAN << endl;
            cout << "| " << left << setw(3) << "No" << " | " << setw(30) << "Judul"
                 << " | " << setw(9) << "Harga" << " | " << setw(8) << "Dipinjam"
                 << " | " << setw(11) << "Pendapatan" << " |" << endl;
            cout << GARIS_LAPORAN << endl;

            int totalSewa = 0;
            for (int i = 0; i < jumlahBuku; i++) {
                int pendapatan = harga[i] * jumlahPinjam[i];
                totalSewa = totalSewa + pendapatan;
                cout << "| " << right << setw(3) << i + 1 << " | " << left << setw(30)
                     << judul + i * PANJANG_JUDUL << " | Rp " << right << setw(6) << harga[i]
                     << " | " << right << setw(8) << jumlahPinjam[i] << " | Rp "
                     << right << setw(8) << pendapatan << " |" << endl;
            }
            cout << GARIS_LAPORAN << endl;
            cout << "Total pendapatan sewa : Rp" << totalSewa << endl;
            cout << "Total denda           : Rp" << totalDenda << endl;
            cout << "Total keseluruhan     : Rp" << totalSewa + totalDenda << endl;

        // =================================================
        //  MENU 7: KELUAR
        // =================================================
        } else if (pilihan == MENU_KELUAR) {
            cout << "\nTerima kasih telah menggunakan Perpustakaan Mini!" << endl;

        } else {
            cout << "\nPilihan tidak valid. Masukkan angka 1 sampai " << MENU_KELUAR << "." << endl;
        }
    }

    delete[] judul;
    delete[] peminjam;
    delete[] status;
    delete[] jumlahPinjam;
    delete[] harga;
    delete[] populer;
    delete[] input;
    delete[] inputNama;

    return 0;
}
