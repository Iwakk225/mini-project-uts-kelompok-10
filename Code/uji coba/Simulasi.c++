#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
#include <cstdlib>
using namespace std;

const int MAKS = 100;                       

const string FILE_PELANGGAN = "pelanggan.txt";
const string FILE_ANTREAN   = "antrean.txt";

const string MENUNGGU = "Menunggu";
const string DILAYANI = "Sedang Dilayani";
const string SELESAI  = "Selesai";

struct Pelanggan {
    string id;                              
    string nama;
};

struct Antrian {
    int    nomor;                        
    string idPelanggan;                     
    string status;                          
};

Pelanggan daftarPelanggan[MAKS];
Antrian   daftarAntrean[MAKS];

Pelanggan *ptrPelanggan = daftarPelanggan;  // pointer ke elemen pertama array
Antrian   *ptrAntrean   = daftarAntrean;

int jumlahPelanggan = 0;
int jumlahAntrean   = 0;
int urutID          = 1;                    // untuk membuat ID PLG01, PLG02, ...
int nomorBerikutnya = 1;                    // untuk membuat nomor A001, A002, ...


string pad(int angka, int lebar) {
    string s = to_string(angka);
    while ((int)s.size() < lebar) s = "0" + s;
    return s;
}

// Nomor antrean ditampilkan dengan format A001
string formatNomor(int nomor) {
    return "A" + pad(nomor, 3);
}

// Baca satu baris teks dari keyboard
string bacaTeks(const string &pesan) {
    string teks;
    cout << pesan;
    if (!getline(cin, teks)) exit(0);    
    return teks;
}

// Baca angka dari keyboard. Hasil -1 jika inputnya bukan angka
int bacaAngka(const string &pesan) {
    string teks = bacaTeks(pesan);
    if (teks.empty() || teks.size() > 6) return -1;
    if (teks.find_first_not_of("0123456789") != string::npos) return -1;
    return stoi(teks);
}

Pelanggan *cariPelanggan(const string &id) {
    for (Pelanggan *p = ptrPelanggan; p < ptrPelanggan + jumlahPelanggan; p++) {
        if (p->id == id) return p;
    }
    return nullptr;
}

// Ambil nama dari ID pelanggan 
string namaDari(const string &id) {
    Pelanggan *p = cariPelanggan(id);
    if (p == nullptr) return "(dihapus)";
    return p->nama;
}

// Validasi nama
bool namaValid(const string &nama) {
    if (nama.length() < 3) {
        cout << "Nama pelanggan minimal 3 karakter.\n";
        return false;
    }
    for (char huruf : nama) {
        if (huruf >= '0' && huruf <= '9') {
            cout << "Nama pelanggan tidak boleh mengandung angka.\n";
            return false;
        }
    }
    return true;
}

// Minta nama sampai valid
string bacaNama(const string &pesan) {
    string nama;
    do {
        nama = bacaTeks(pesan);
    } while (!namaValid(nama));
    return nama;
}

// Menu 1 : Tambah Data
void tambahPelanggan() {
    if (jumlahPelanggan >= MAKS) {
        cout << "Data pelanggan sudah penuh!\n";
        return;
    }

    cout << "\n=== PENDAFTARAN PELANGGAN ===\n";
    string nama = bacaNama("Nama pelanggan : ");

    Pelanggan *baru = ptrPelanggan + jumlahPelanggan;
    baru->id   = "PLG" + pad(urutID, 2);
    baru->nama = nama;

    urutID++;
    jumlahPelanggan++;

    cout << "\n--- BERHASIL TERDAFTAR ---\n";
    cout << "ID pelanggan   : " << baru->id << "\n";
    cout << "Nama           : " << baru->nama << "\n";
}

// Menu 2 (pilihan 1) : Tampilkan seluruh pelanggan
void tampilPelanggan() {
    cout << "\n===== DATA PELANGGAN =====\n";
    cout << left << setw(12) << "ID" << "Nama\n";
    cout << "------------------------------------\n";

    if (jumlahPelanggan == 0) {
        cout << "Belum ada pelanggan yang terdaftar.\n";
        return;
    }

    for (Pelanggan *p = ptrPelanggan; p < ptrPelanggan + jumlahPelanggan; p++) {
        cout << left << setw(12) << p->id << p->nama << "\n";
    }
    cout << "Total pelanggan: " << jumlahPelanggan << "\n";
}

// Menu 3 (pilihan 1) : Cari pelanggan berdasarkan ID atau nama
void cariDataPelanggan() {
    string kata = bacaTeks("Masukkan ID atau nama pelanggan: ");
    int ditemukan = 0;

    if (!kata.empty()) {
        for (Pelanggan *p = ptrPelanggan; p < ptrPelanggan + jumlahPelanggan; p++) {
            bool cocokID   = (p->id == kata);
            bool cocokNama = (p->nama.find(kata) != string::npos);

            if (cocokID || cocokNama) {
                cout << p->id << " | " << p->nama << "\n";
                ditemukan++;
            }
        }
    }

    if (ditemukan == 0) cout << "Pelanggan tidak ditemukan.\n";
}

// Menu 4 : Ubah Data (nama pelanggan)
void ubahPelanggan() {
    Pelanggan *p = cariPelanggan(bacaTeks("Masukkan ID pelanggan yang diubah: "));
    if (p == nullptr) {
        cout << "Pelanggan tidak ditemukan.\n";
        return;
    }

    cout << "Nama saat ini : " << p->nama << "\n";
    p->nama = bacaNama("Nama baru     : ");
    cout << "Data pelanggan berhasil diubah.\n";
}

// Menu 5 : Hapus Data (pelanggan)
void hapusPelanggan() {
    Pelanggan *p = cariPelanggan(bacaTeks("Masukkan ID pelanggan yang dihapus: "));
    if (p == nullptr) {
        cout << "Pelanggan tidak ditemukan.\n";
        return;
    }

    string yakin = bacaTeks("Hapus " + p->nama + "? (y/n): ");
    if (yakin != "y" && yakin != "Y") {
        cout << "Penghapusan dibatalkan.\n";
        return;
    }

    // Geser data di kanannya satu langkah ke kiri
    Pelanggan *akhir = ptrPelanggan + jumlahPelanggan - 1;
    for (; p < akhir; p++) {
        *p = *(p + 1);
    }
    jumlahPelanggan--;
    cout << "Pelanggan berhasil dihapus.\n";
}

Antrian *cariAntrean(int nomor) {
    for (Antrian *a = ptrAntrean; a < ptrAntrean + jumlahAntrean; a++) {
        if (a->nomor == nomor) return a;
    }
    return nullptr;
}

// Menu 6 (pilihan 1) : Tambah antrean
void tambahAntrean() {
    if (jumlahAntrean >= MAKS) {
        cout << "Data antrean sudah penuh!\n";
        return;
    }

    Pelanggan *p = cariPelanggan(bacaTeks("\nMasukkan ID pelanggan (contoh PLG01): "));
    if (p == nullptr) {
        cout << "ID pelanggan tidak ditemukan.\n";
        return;
    }

    Antrian *baru = ptrAntrean + jumlahAntrean;
    baru->nomor       = nomorBerikutnya;
    baru->idPelanggan = p->id;
    baru->status      = MENUNGGU;

    nomorBerikutnya++;
    jumlahAntrean++;

    cout << "Nomor antrean untuk " << p->nama << " : " << formatNomor(baru->nomor) << "\n";
}

void panggilAntrean() {
    for (Antrian *a = ptrAntrean; a < ptrAntrean + jumlahAntrean; a++) {
        if (a->status == MENUNGGU) {
            a->status = DILAYANI;

            cout << "\n[SEDANG DILAYANI]\n";
            cout << "   Nomor : " << formatNomor(a->nomor) << "\n";
            cout << "   ID    : " << a->idPelanggan << "\n";
            cout << "   Nama  : " << namaDari(a->idPelanggan) << "\n";
            return;
        }
    }
    cout << "Tidak ada antrean yang menunggu.\n";
}

void selesaiLayanan() {
    int nomor = bacaAngka("Masukkan nomor antrean yang selesai (angka, contoh 3 untuk A003): ");
    if (nomor == -1) {
        cout << "Nomor antrean harus berupa angka.\n";
        return;
    }

    Antrian *a = cariAntrean(nomor);
    if (a == nullptr || a->status != DILAYANI) {
        cout << "Antrean tidak ditemukan atau belum dilayani.\n";
        return;
    }

    a->status = SELESAI;
    cout << "Antrean " << formatNomor(nomor) << " selesai dilayani.\n";
}

void simpanPelanggan() {
    ofstream file(FILE_PELANGGAN);
    if (!file.is_open()) {
        cout << "File " << FILE_PELANGGAN << " gagal dibuka.\n";
        return;
    }

    file << jumlahPelanggan << " " << urutID << "\n";
    for (Pelanggan *p = ptrPelanggan; p < ptrPelanggan + jumlahPelanggan; p++) {
        file << p->id << " " << p->nama << "\n";
    }
    file.close();
    cout << "Data pelanggan disimpan ke " << FILE_PELANGGAN << ".\n";
}

void simpanAntrean() {
    fstream file(FILE_ANTREAN, ios::out);
    if (!file.is_open()) {
        cout << "File " << FILE_ANTREAN << " gagal dibuka.\n";
        return;
    }

    file << jumlahAntrean << " " << nomorBerikutnya << "\n";
    for (Antrian *a = ptrAntrean; a < ptrAntrean + jumlahAntrean; a++) {
        file << a->nomor << " " << a->idPelanggan << " " << a->status << "\n";
    }
    file.close();
    cout << "Data antrean disimpan ke " << FILE_ANTREAN << ".\n";
}

void simpanData() {
    simpanPelanggan();
    simpanAntrean();
}

void bacaPelanggan() {
    ifstream file(FILE_PELANGGAN);
    if (!file.is_open()) {
        cout << "File " << FILE_PELANGGAN << " belum tersedia.\n";
        return;
    }

    Pelanggan sementara[MAKS];          
    int jumlah = 0, urut = 0;

    file >> jumlah >> urut;
    bool valid = file && jumlah >= 0 && jumlah <= MAKS && urut >= 1;

    for (int i = 0; valid && i < jumlah; i++) {
        file >> sementara[i].id;
        getline(file, sementara[i].nama); 
        if (!sementara[i].nama.empty()) sementara[i].nama.erase(0, 1);
        valid = bool(file);
    }

    if (!valid) {
        cout << "Format " << FILE_PELANGGAN << " tidak valid.\n";
        return;
    }

    jumlahPelanggan = jumlah;
    urutID = urut;
    for (int i = 0; i < jumlah; i++) *(ptrPelanggan + i) = sementara[i];
    file.close();
    cout << "Data pelanggan dibaca: " << jumlah << " pelanggan.\n";
}

// antrean.txt 
void bacaAntrean() {
    fstream file(FILE_ANTREAN, ios::in);
    if (!file.is_open()) {
        cout << "File " << FILE_ANTREAN << " belum tersedia.\n";
        return;
    }

    Antrian sementara[MAKS];
    int jumlah = 0, berikutnya = 0;

    file >> jumlah >> berikutnya;
    bool valid = file && jumlah >= 0 && jumlah <= MAKS && berikutnya >= 1;

    for (int i = 0; valid && i < jumlah; i++) {
        file >> sementara[i].nomor >> sementara[i].idPelanggan;
        getline(file, sementara[i].status); // sisa baris = status (ada spasi di depan)
        if (!sementara[i].status.empty()) sementara[i].status.erase(0, 1);

        valid = file && (sementara[i].status == MENUNGGU ||
                         sementara[i].status == DILAYANI ||
                         sementara[i].status == SELESAI);
    }

    if (!valid) {
        cout << "Format " << FILE_ANTREAN << " tidak valid.\n";
        return;
    }

    jumlahAntrean = jumlah;
    nomorBerikutnya = berikutnya;
    for (int i = 0; i < jumlah; i++) *(ptrAntrean + i) = sementara[i];
    file.close();
    cout << "Data antrean dibaca: " << jumlah << " antrean.\n";
}

// Menu 8 : Baca Data
void bacaData() {
    bacaPelanggan();
    bacaAntrean();
}

void tampilAntrean(bool semua) {
    cout << (semua ? "\n===== SELURUH ANTREAN =====\n"
                   : "\n===== ANTREAN AKTIF =====\n");
    cout << left << setw(10) << "Nomor" << setw(12) << "ID"
         << setw(20) << "Nama" << "Status\n";
    cout << "------------------------------------------------------\n";

    int jumlah = 0;
    for (Antrian *a = ptrAntrean; a < ptrAntrean + jumlahAntrean; a++) {
        if (semua || a->status != SELESAI) {
            cout << left << setw(10) << formatNomor(a->nomor)
                 << setw(12) << a->idPelanggan
                 << setw(20) << namaDari(a->idPelanggan)
                 << a->status << "\n";
            jumlah++;
        }
    }

    if (jumlah == 0) cout << "Tidak ada antrean.\n";
}

// Menu 3 (pilihan 2) : Cari antrean berdasarkan nomor
void cariRiwayat() {
    int nomor = bacaAngka("Masukkan nomor antrean yang dicari (angka, contoh 3 untuk A003): ");
    if (nomor == -1) {
        cout << "Nomor antrean harus berupa angka.\n";
        return;
    }

    Antrian *a = cariAntrean(nomor);
    if (a == nullptr) {
        cout << "Riwayat antrean tidak ditemukan.\n";
        return;
    }

    cout << "\nRiwayat antrean ditemukan.\n";
    cout << "Nomor antrean : " << formatNomor(a->nomor) << "\n";
    cout << "ID pelanggan  : " << a->idPelanggan << "\n";
    cout << "Nama          : " << namaDari(a->idPelanggan) << "\n";
    cout << "Status        : " << a->status << "\n";
}

// Menu 9 : Laporan
void laporan() {
    int menunggu = 0, dilayani = 0, selesai = 0;

    for (Antrian *a = ptrAntrean; a < ptrAntrean + jumlahAntrean; a++) {
        if (a->status == MENUNGGU)      menunggu++;
        else if (a->status == DILAYANI) dilayani++;
        else                            selesai++;
    }

    cout << "\n=============== LAPORAN ANTREAN ===============\n";
    cout << "Jumlah pelanggan terdaftar    : " << jumlahPelanggan << "\n";
    cout << "Jumlah seluruh antrean        : " << jumlahAntrean << "\n";
    cout << "Menunggu                      : " << menunggu << "\n";
    cout << "Sedang dilayani               : " << dilayani << "\n";
    cout << "Pelanggan yang telah dilayani : " << selesai << "\n";

    cout << "\nDaftar pelanggan yang telah dilayani:\n";
    int no = 0;
    for (Antrian *a = ptrAntrean; a < ptrAntrean + jumlahAntrean; a++) {
        if (a->status == SELESAI) {
            no++;
            cout << no << ". " << formatNomor(a->nomor)
                 << " - " << namaDari(a->idPelanggan) << "\n";
        }
    }
    if (no == 0) cout << "(belum ada)\n";
}


void menuTampil() {
    cout << "\n--- TAMPILKAN DATA ---\n";
    cout << "1. Data pelanggan\n";
    cout << "2. Seluruh data antrean\n";
    cout << "3. Antrean aktif\n";
    cout << "0. Kembali\n";

    switch (bacaAngka("Pilihan: ")) {
        case 1: tampilPelanggan();    break;
        case 2: tampilAntrean(true);  break;
        case 3: tampilAntrean(false); break;
        case 0: break;
        default: cout << "Pilihan tidak valid.\n";
    }
}

// Submenu Menu 3
void menuCari() {
    cout << "\n--- CARI DATA ---\n";
    cout << "1. Pelanggan berdasarkan ID atau nama\n";
    cout << "2. Antrean berdasarkan nomor\n";
    cout << "0. Kembali\n";

    switch (bacaAngka("Pilihan: ")) {
        case 1: cariDataPelanggan(); break;
        case 2: cariRiwayat();       break;
        case 0: break;
        default: cout << "Pilihan tidak valid.\n";
    }
}

// Submenu Menu 6
void menuTransaksi() {
    cout << "\n--- PROSES TRANSAKSI ANTREAN ---\n";
    cout << "1. Tambah antrean\n";
    cout << "2. Panggil antrean berikutnya\n";
    cout << "3. Selesaikan pelayanan\n";
    cout << "0. Kembali\n";

    switch (bacaAngka("Pilihan: ")) {
        case 1: tambahAntrean();  break;
        case 2: panggilAntrean(); break;
        case 3: selesaiLayanan(); break;
        case 0: break;
        default: cout << "Pilihan tidak valid.\n";
    }
}

void tampilMenuUtama() {
    cout << "\n=============================================\n";
    cout << "         SISTEM ANTREAN PELAYANAN\n";
    cout << "=============================================\n";
    cout << "1. Tambah Data\n";
    cout << "2. Tampilkan Data\n";
    cout << "3. Cari Data\n";
    cout << "4. Ubah Data\n";
    cout << "5. Hapus Data\n";
    cout << "6. Proses Transaksi\n";
    cout << "7. Simpan Data\n";
    cout << "8. Baca Data\n";
    cout << "9. Laporan\n";
    cout << "0. Keluar\n";
}

int main() {
    int pilihan;

    do {
        tampilMenuUtama();
        pilihan = bacaAngka("Pilihan: ");

        switch (pilihan) {
            case 1: tambahPelanggan();  break;
            case 2: menuTampil();       break;
            case 3: menuCari();         break;
            case 4: ubahPelanggan();    break;
            case 5: hapusPelanggan();   break;
            case 6: menuTransaksi();    break;
            case 7: simpanData();       break;
            case 8: bacaData();         break;
            case 9: laporan();          break;
            case 0: cout << "\nTerima kasih telah menggunakan layanan kami!\n"; break;
            default: cout << "Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);

    return 0;
}