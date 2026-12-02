#include <iostream>
using namespace std;

int main() {

    const int JUMLAH_BUKU = 6;
    const int MAKS_PESANAN = 5;
    const int BATAS_HARI = 7;   

    char judul[JUMLAH_BUKU][50] = {
        "Legenda Ambaruwo",
        "Misteri Ambacong",
        "Kisah cinta rusdi dan imutz",
        "Atomic Habits",
        "Negeri 5 Menara",
        "Dilan 1990"
    };
    char pemilik[JUMLAH_BUKU][20] = {"Andi", "Budi", "Citra", "Dewi", "Eko", "Fajar"};
    char noHP[JUMLAH_BUKU][20] = {
        "6281234500001", "6281234500002", "6281234500003",
        "6281234500004", "6281234500005", "6281234500006"
    };
    int status[JUMLAH_BUKU] = {1, 0, 1, 1, 0, 1};   

    int populer[3] = {0, 1, 2};   

    
    int pesanan[MAKS_PESANAN];
    int jumlahPesanan = 0;

    
    char cari[50];
    char catatan[100];
    char jawab;
    int idx = -1;
    int ulangi = 1;

   
    cout << "===== PERPUSTAKAAN MINI =====" << endl;

    while (ulangi == 1) {

        
        cout << "\n--- Rekomendasi Buku Populer ---" << endl;
        for (int i = 0; i < 3; i++) {
            cout << i + 1 << ". " << judul[populer[i]] << endl;
        }

       
        cout << "\nApakah Anda tertarik dengan buku tersebut? (y/t): ";
        cin >> jawab;

        if (jawab == 'y' || jawab == 'Y') {
            
            int pilih;
            cout << "Pilih nomor buku (1-3): ";
            cin >> pilih;

            if (pilih >= 1 && pilih <= 3) {
                pesanan[jumlahPesanan] = populer[pilih - 1];
                jumlahPesanan++;
                cout << "Buku \"" << judul[populer[pilih - 1]]
                     << "\" dimasukkan ke list pesanan." << endl;
                ulangi = 0;
            } else {
                cout << "Nomor tidak valid, kembali ke rekomendasi." << endl;
            }
        } else {
            
            cout << "\n--- Daftar Buku ---" << endl;
            for (int i = 0; i < JUMLAH_BUKU; i++) {
                cout << i + 1 << ". " << judul[i];
                if (status[i] == 1) {
                    cout << " (tersedia)" << endl;
                } else {
                    cout << " (sedang dipinjam)" << endl;
                }
            }

           
            cin.ignore(100, '\n');
            cout << "Masukkan judul buku: ";
            cin.getline(cari, 50);

            idx = -1;
            for (int i = 0; i < JUMLAH_BUKU; i++) {
                int sama = 1;
                int k = 0;
                while (sama == 1 && (judul[i][k] != '\0' || cari[k] != '\0')) {
                    char huruf1 = judul[i][k];
                    char huruf2 = cari[k];
                    if (huruf1 >= 'A' && huruf1 <= 'Z') {
                        huruf1 = huruf1 + 32;   
                    }
                    if (huruf2 >= 'A' && huruf2 <= 'Z') {
                        huruf2 = huruf2 + 32;
                    }
                    if (huruf1 != huruf2) {
                        sama = 0;
                    }
                    k++;
                }
                if (sama == 1) {
                    idx = i;
                }
            }

            if (idx == -1) {
               
                cout << "PERINGATAN: Buku tidak ada di daftar!" << endl;
            } else {
                
                ulangi = 0;
                cout << "\nBuku ditemukan: " << judul[idx]
                     << " (pemilik: " << pemilik[idx] << ")" << endl;

               
                if (status[idx] == 1) {
                    cout << "Status: Tersedia" << endl;
                } else {
                    
                    cout << "Status: Sedang dipinjam" << endl;
                }

               
                cout << "Masukkan ke list pesanan? (y/t): ";
                cin >> jawab;
                if (jawab == 'y' || jawab == 'Y') {
                    pesanan[jumlahPesanan] = idx;
                    jumlahPesanan++;
                    cout << "Buku \"" << judul[idx]
                         << "\" dimasukkan ke list pesanan." << endl;
                }
            }
        }
    }

  
    if (jumlahPesanan > 0) {

        cout << "\n--- List Pesanan ---" << endl;
        for (int i = 0; i < jumlahPesanan; i++) {
            cout << i + 1 << ". " << judul[pesanan[i]] << endl;
        }

       
        cout << "\nApakah Anda siap memesan? (y/t): ";
        cin >> jawab;

        if (jawab == 'y' || jawab == 'Y') {

            for (int i = 0; i < jumlahPesanan; i++) {
                int buku = pesanan[i];
                int *ptrStatus = &status[buku];  

               
                cout << "\n=== Memesan: " << judul[buku] << " ===" << endl;
                cout << "Link hubungi pemilik: https://wa.me/" << noHP[buku] << endl;
                cout << "Template pesan:" << endl;
                cout << "  \"Halo " << pemilik[buku] << ", saya ingin meminjam buku "
                     << judul[buku] << ".\"" << endl;

                
                cin.ignore(100, '\n');
                cout << "Tambahkan sedikit editing pada pesan (Enter jika tidak ada): ";
                cin.getline(catatan, 100);
                cout << "\nPesan terkirim:" << endl;
                cout << "  \"Halo " << pemilik[buku] << ", saya ingin meminjam buku "
                     << judul[buku] << ". " << catatan << "\"" << endl;

             
                cout << "\n[Simulasi] Apakah pemilik setuju? (y/t): ";
                cin >> jawab;

                if (jawab == 'y' || jawab == 'Y') {
                 
                    cout << "Pemilik " << pemilik[buku] << " mengirim buku \""
                         << judul[buku] << "\" sesuai informasi." << endl;
                    *ptrStatus = 0;   

   
                    int sudahKembali = 0;
                    int hari = 0;

                  
                    while (sudahKembali == 0) {
                        cout << "\nPeminjam sedang membaca buku..." << endl;
                        cout << "Sudah berapa hari buku dipinjam? ";
                        cin >> hari;

                       
                        if (hari > BATAS_HARI) {
                           
                            cout << "Pemilik mengingatkan peminjam: buku terlambat "
                                 << hari - BATAS_HARI << " hari, mohon segera dikembalikan."
                                 << endl;
                        } else {
                            cout << "Masih dalam batas waktu peminjaman ("
                                 << BATAS_HARI << " hari)." << endl;
                        }

                        
                        cout << "Apakah buku sudah dikembalikan? (y/t): ";
                        cin >> jawab;
                        if (jawab == 'y' || jawab == 'Y') {
                            sudahKembali = 1;
                        }
                    }

                    
                    cout << "\nPemilik mengkonfirmasi pengembalian buku." << endl;

                    
                    *ptrStatus = 1;
                    cout << "Status buku \"" << judul[buku]
                         << "\" kembali menjadi tersedia." << endl;

                } else {

                    cout << "Pesanan gagal: pemilik tidak menyetujui peminjaman." << endl;
                }
            }
        }
    }

    cout << "\nSelesai. Terima kasih telah menggunakan Perpustakaan Mini!" << endl;
    return 0;
}
