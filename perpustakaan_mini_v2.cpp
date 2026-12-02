#include <iostream>
using namespace std;

int main() {
    // =====================================================
    //  KONSTANTA
    // =====================================================
    const int PANJANG_TEKS = 50;      // panjang maksimal judul / nama (sudah termasuk '\0')
    const int JUMLAH_POPULER = 3;     // banyaknya buku populer yang ditampilkan
    const int BATAS_HARI = 7;         // batas lama peminjaman (hari)
    const int DENDA_PER_HARI = 1000;  // denda keterlambatan per hari (Rp)
    const int MENU_KELUAR = 5;        // nomor menu "Keluar dari Program"

    // =====================================================
    //  DATA AWAL
    //  Hanya bahan salinan untuk mengisi array dinamis di bawah.
    // =====================================================
    const int JUMLAH_AWAL = 6;
    const char dataAwal[JUMLAH_AWAL][PANJANG_TEKS] = {
        "Animal Farm",
        "Atomic Habits",
        "Bicara Itu Ada Seninya",
        "Sherlock Holmes",
        "The Metamorphosis",
        "No Longer Human"
    };
    const char *pemilik = "Arya";
    const char *noHP = "6281234567890";

    // =====================================================
    //  ARRAY DINAMIS (dibuat dengan new, dihapus dengan delete[])
    //  Teks (judul dan nama peminjam) disimpan dalam satu array char panjang.
    //  Teks ke-i dimulai dari alamat: array + i * PANJANG_TEKS
    // =====================================================
    int jumlahBuku = JUMLAH_AWAL;

    char *judul = new char[jumlahBuku * PANJANG_TEKS];
    char *peminjam = new char[jumlahBuku * PANJANG_TEKS];
    int *status = new int[jumlahBuku];          // 1 = tersedia, 0 = sedang dipinjam
    int *jumlahPinjam = new int[jumlahBuku];    // berapa kali buku sudah dipinjam
    int *populer = new int[JUMLAH_POPULER];     // indeks buku populer
    char *input = new char[PANJANG_TEKS];       // penampung ketikan pengguna

    // Isi data awal: semua buku berstatus tersedia
    for (int i = 0; i < jumlahBuku; i++) {
        char *tujuan = judul + i * PANJANG_TEKS;
        int k = 0;
        while (dataAwal[i][k] != '\0') {
            tujuan[k] = dataAwal[i][k];
            k++;
        }
        tujuan[k] = '\0';

        peminjam[i * PANJANG_TEKS] = '\0';   // belum ada peminjam
        status[i] = 1;
        jumlahPinjam[i] = 0;
    }

    // =====================================================
    //  PROGRAM UTAMA
    // =====================================================
    int pilihan = 0;

    while (pilihan != MENU_KELUAR) {

        // ---- Hitung jumlah buku yang tersedia ----
        int jumlahTersedia = 0;
        for (int i = 0; i < jumlahBuku; i++) {
            if (status[i] == 1) {
                jumlahTersedia++;
            }
        }

        // ---- 1. Daftar buku ----
        cout << "\n==================== PERPUSTAKAAN MINI ====================" << endl;
        cout << "\n--- DAFTAR BUKU ---" << endl;
        for (int i = 0; i < jumlahBuku; i++) {
            cout << i + 1 << ". " << judul + i * PANJANG_TEKS;
            if (status[i] == 1) {
                cout << "  [tersedia]" << endl;
            } else {
                cout << "  [sedang dipinjam oleh " << peminjam + i * PANJANG_TEKS << "]" << endl;
            }
        }
        cout << "Total " << jumlahBuku << " buku | tersedia " << jumlahTersedia
             << " | dipinjam " << jumlahBuku - jumlahTersedia << endl;

        // ---- 2. Buku populer (paling sering dipinjam) ----
        // Ambil buku dengan jumlahPinjam terbesar yang belum terpilih, ulangi 3 kali.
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
        for (int p = 0; p < JUMLAH_POPULER; p++) {
            cout << p + 1 << ". " << judul + populer[p] * PANJANG_TEKS
                 << " (dipinjam " << jumlahPinjam[populer[p]] << " kali)" << endl;
        }

        // ---- 3. Menu ----
        cout << "\n--- MENU ---" << endl;
        cout << "1. Pinjam Buku" << endl;
        cout << "2. Kembalikan Buku" << endl;
        cout << "3. Cari Buku" << endl;
        cout << "4. Tambah Buku Baru" << endl;
        cout << "5. Keluar dari Program" << endl;
        cout << "Pilih menu (1-" << MENU_KELUAR << "): ";
        cin >> pilihan;
        if (cin.fail()) {          // jika yang diketik bukan angka
            if (cin.eof()) {
                pilihan = MENU_KELUAR;   // input sudah berakhir (Ctrl+D / Ctrl+Z) -> keluar
            } else {
                pilihan = -1;
            }
            cin.clear();
        }
        cin.ignore(1000, '\n');    // buang sisa Enter

        // =================================================
        //  MENU 1: PINJAM BUKU
        // =================================================
        if (pilihan == 1) {
            cout << "\n--- PINJAM BUKU ---" << endl;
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
                int *ptrStatus = &status[idx];   // pointer ke status buku yang dipilih

                if (*ptrStatus == 0) {
                    // Buku sedang dipinjam -> tidak bisa dipinjam
                    cout << "Maaf, buku \"" << judul + idx * PANJANG_TEKS
                         << "\" sedang dipinjam oleh " << peminjam + idx * PANJANG_TEKS
                         << " dan belum bisa dipinjam." << endl;
                } else {
                    cout << "Masukkan nama peminjam: ";
                    cin.getline(input, PANJANG_TEKS);
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                    }

                    if (input[0] == '\0') {
                        cout << "Nama tidak boleh kosong. Peminjaman dibatalkan." << endl;
                    } else {
                        // Simpan nama peminjam ke slot buku ini
                        char *tujuan = peminjam + idx * PANJANG_TEKS;
                        int k = 0;
                        while (input[k] != '\0') {
                            tujuan[k] = input[k];
                            k++;
                        }
                        tujuan[k] = '\0';

                        *ptrStatus = 0;          // status berubah menjadi sedang dipinjam
                        jumlahPinjam[idx]++;

                        cout << "\nPeminjaman berhasil! Buku \"" << judul + idx * PANJANG_TEKS
                             << "\" dipinjam oleh " << input << "." << endl;
                        cout << "Ambil buku ke pemilik (" << pemilik << "): https://wa.me/"
                             << noHP << endl;
                        cout << "Batas pengembalian " << BATAS_HARI
                             << " hari. Denda keterlambatan Rp" << DENDA_PER_HARI
                             << " per hari." << endl;
                    }
                }
            } else {
                cout << "Nomor buku tidak valid." << endl;
            }

        // =================================================
        //  MENU 2: KEMBALIKAN BUKU
        // =================================================
        } else if (pilihan == 2) {
            cout << "\n--- KEMBALIKAN BUKU ---" << endl;

            if (jumlahBuku - jumlahTersedia == 0) {
                cout << "Tidak ada buku yang sedang dipinjam." << endl;
            } else {
                cout << "Buku yang sedang dipinjam:" << endl;
                for (int i = 0; i < jumlahBuku; i++) {
                    if (status[i] == 0) {
                        cout << i + 1 << ". " << judul + i * PANJANG_TEKS
                             << " (peminjam: " << peminjam + i * PANJANG_TEKS << ")" << endl;
                    }
                }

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
                            cout << "Terlambat " << terlambat << " hari. Denda: Rp"
                                 << terlambat * DENDA_PER_HARI << endl;
                        } else {
                            cout << "Dikembalikan tepat waktu. Tidak ada denda." << endl;
                        }

                        int *ptrStatus = &status[idx];
                        *ptrStatus = 1;                       // status kembali tersedia
                        peminjam[idx * PANJANG_TEKS] = '\0';  // hapus nama peminjam

                        cout << "Pemilik (" << pemilik << ") mengkonfirmasi pengembalian. Buku \""
                             << judul + idx * PANJANG_TEKS << "\" kembali tersedia." << endl;
                    }
                } else {
                    cout << "Nomor tidak valid atau buku tersebut tidak sedang dipinjam." << endl;
                }
            }

        // =================================================
        //  MENU 3: CARI BUKU (kata kunci, tidak peka huruf besar/kecil)
        // =================================================
        } else if (pilihan == 3) {
            cout << "\n--- CARI BUKU ---" << endl;
            cout << "Masukkan kata kunci judul: ";
            cin.getline(input, PANJANG_TEKS);
            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
            }

            if (input[0] == '\0') {
                cout << "Kata kunci tidak boleh kosong." << endl;
            } else {
                int jumlahKetemu = 0;

                for (int i = 0; i < jumlahBuku; i++) {
                    char *teks = judul + i * PANJANG_TEKS;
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

                    if (ketemu == 1) {
                        jumlahKetemu++;
                        cout << i + 1 << ". " << teks;
                        if (status[i] == 1) {
                            cout << "  [tersedia]" << endl;
                        } else {
                            cout << "  [sedang dipinjam]" << endl;
                        }
                    }
                }

                if (jumlahKetemu == 0) {
                    cout << "Tidak ada buku yang cocok dengan kata kunci tersebut." << endl;
                }
            }

        // =================================================
        //  MENU 4: TAMBAH BUKU BARU (array dinamis diperbesar)
        // =================================================
        } else if (pilihan == 4) {
            cout << "\n--- TAMBAH BUKU BARU ---" << endl;
            cout << "Masukkan judul buku baru: ";
            cin.getline(input, PANJANG_TEKS);
            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
            }

            if (input[0] == '\0') {
                cout << "Judul tidak boleh kosong. Penambahan dibatalkan." << endl;
            } else {
                int jumlahBaru = jumlahBuku + 1;

                // 1) Buat array baru yang ukurannya 1 lebih besar
                char *judulBaru = new char[jumlahBaru * PANJANG_TEKS];
                char *peminjamBaru = new char[jumlahBaru * PANJANG_TEKS];
                int *statusBaru = new int[jumlahBaru];
                int *jumlahPinjamBaru = new int[jumlahBaru];

                // 2) Salin semua data lama ke array baru
                for (int i = 0; i < jumlahBuku; i++) {
                    char *asalJudul = judul + i * PANJANG_TEKS;
                    char *tujuanJudul = judulBaru + i * PANJANG_TEKS;
                    int k = 0;
                    while (asalJudul[k] != '\0') {
                        tujuanJudul[k] = asalJudul[k];
                        k++;
                    }
                    tujuanJudul[k] = '\0';

                    char *asalNama = peminjam + i * PANJANG_TEKS;
                    char *tujuanNama = peminjamBaru + i * PANJANG_TEKS;
                    k = 0;
                    while (asalNama[k] != '\0') {
                        tujuanNama[k] = asalNama[k];
                        k++;
                    }
                    tujuanNama[k] = '\0';

                    statusBaru[i] = status[i];
                    jumlahPinjamBaru[i] = jumlahPinjam[i];
                }

                // 3) Isi data buku baru di posisi paling belakang
                char *tujuanBaru = judulBaru + jumlahBuku * PANJANG_TEKS;
                int k = 0;
                while (input[k] != '\0') {
                    tujuanBaru[k] = input[k];
                    k++;
                }
                tujuanBaru[k] = '\0';
                peminjamBaru[jumlahBuku * PANJANG_TEKS] = '\0';
                statusBaru[jumlahBuku] = 1;          // buku baru langsung tersedia
                jumlahPinjamBaru[jumlahBuku] = 0;

                // 4) Hapus array lama, lalu arahkan pointer ke array baru
                delete[] judul;
                delete[] peminjam;
                delete[] status;
                delete[] jumlahPinjam;

                judul = judulBaru;
                peminjam = peminjamBaru;
                status = statusBaru;
                jumlahPinjam = jumlahPinjamBaru;
                jumlahBuku = jumlahBaru;

                cout << "Buku \"" << judul + (jumlahBuku - 1) * PANJANG_TEKS
                     << "\" berhasil ditambahkan dengan nomor " << jumlahBuku << "." << endl;
            }

        // =================================================
        //  MENU 5: KELUAR
        // =================================================
        } else if (pilihan == MENU_KELUAR) {
            cout << "\nTerima kasih telah menggunakan Perpustakaan Mini!" << endl;

        } else {
            cout << "\nPilihan tidak valid. Masukkan angka 1 sampai " << MENU_KELUAR << "." << endl;
        }
    }

    // =====================================================
    //  BEBASKAN MEMORI ARRAY DINAMIS
    // =====================================================
    delete[] judul;
    delete[] peminjam;
    delete[] status;
    delete[] jumlahPinjam;
    delete[] populer;
    delete[] input;

    return 0;
}
