#include <iostream>
#include <fstream>
using namespace std;

class Klinik {
private:
    struct Pasien {
        int nomor;
        string nama;
        int umur;
        string keluhan;
        string poli;
    };

    Pasien pasien[100];

    int jumlahPasien;
    int totalDilayani;

public:

    Klinik() {
        jumlahPasien = 0;
        totalDilayani = 0;
    }

    bool login() {
        string username, password;

        cout << "==============================" << endl;
        cout << "      LOGIN ADMIN KLINIK      " << endl;
        cout << "==============================" << endl;

        cout << "Username : ";
        cin >> username;

        cout << "Password : ";
        cin >> password;

        if (username == "admin" && password == "1234") {
            cout << "\nLogin berhasil!\n";
            return true;
        }
        else {
            cout << "\nLogin gagal!\n";
            return false;
        }
    }

    void tambahPasien() {

        cout << "\n===== TAMBAH DATA PASIEN =====" << endl;

        pasien[jumlahPasien].nomor = jumlahPasien + 1;

        cin.ignore();

        cout << "Nama Pasien : ";
        getline(cin, pasien[jumlahPasien].nama);

        cout << "Umur Pasien : ";
        cin >> pasien[jumlahPasien].umur;

        cin.ignore();

        cout << "Keluhan     : ";
        getline(cin, pasien[jumlahPasien].keluhan);

        cout << "Pilih Poli (Umum/Gigi/Anak) : ";
        getline(cin, pasien[jumlahPasien].poli);

        jumlahPasien++;

        cout << "\nData pasien berhasil ditambahkan!\n";
    }

    void tampilPasien() {

        if (jumlahPasien == 0) {
            cout << "\nBelum ada data pasien.\n";
            return;
        }

        cout << "\n===== DAFTAR PASIEN =====" << endl;

        for (int i = 0; i < jumlahPasien; i++) {

            cout << "\nData Pasien ke-" << i + 1 << endl;
            cout << "Nomor Antrian : " << pasien[i].nomor << endl;
            cout << "Nama          : " << pasien[i].nama << endl;
            cout << "Umur          : " << pasien[i].umur << endl;
            cout << "Keluhan       : " << pasien[i].keluhan << endl;
            cout << "Poli          : " << pasien[i].poli << endl;
        }
    }

    void hapusPasien() {

        if (jumlahPasien == 0) {
            cout << "\nData pasien kosong.\n";
            return;
        }

        int nomor;
        bool ditemukan = false;

        cout << "\nMasukkan nomor antrian yang ingin dihapus : ";
        cin >> nomor;

        for (int i = 0; i < jumlahPasien; i++) {

            if (pasien[i].nomor == nomor) {

                for (int j = i; j < jumlahPasien - 1; j++) {
                    pasien[j] = pasien[j + 1];
                }

                jumlahPasien--;
                ditemukan = true;

                cout << "\nData pasien berhasil dihapus.\n";
                break;
            }
        }

        if (!ditemukan) {
            cout << "\nNomor antrian tidak ditemukan.\n";
        }
    }

    void panggilPasien() {

        if (jumlahPasien == 0) {
            cout << "\nTidak ada pasien dalam antrian.\n";
            return;
        }

        cout << "\n===== PASIEN DIPANGGIL =====" << endl;

        cout << "Nomor Antrian : " << pasien[0].nomor << endl;
        cout << "Nama          : " << pasien[0].nama << endl;
        cout << "Poli          : " << pasien[0].poli << endl;

        for (int i = 0; i < jumlahPasien - 1; i++) {
            pasien[i] = pasien[i + 1];
        }

        jumlahPasien--;
        totalDilayani++;

        cout << "\nPasien berhasil dipanggil.\n";
    }

    void tampilTotal() {

        cout << "\n===== TOTAL PASIEN =====" << endl;
        cout << "Total pasien yang telah dilayani : "
             << totalDilayani << endl;
    }

    void simpanFile() {

        ofstream file("laporan_pasien.txt");

        if (!file.is_open()) {
            cout << "\nFile gagal dibuat.\n";
            return;
        }

        file << "===== LAPORAN DATA PASIEN =====\n\n";

        for (int i = 0; i < jumlahPasien; i++) {

            file << "Pasien ke-" << i + 1 << endl;
            file << "Nomor Antrian : " << pasien[i].nomor << endl;
            file << "Nama          : " << pasien[i].nama << endl;
            file << "Umur          : " << pasien[i].umur << endl;
            file << "Keluhan       : " << pasien[i].keluhan << endl;
            file << "Poli          : " << pasien[i].poli << endl;
            file << "=============================\n";
        }

        file.close();

        cout << "\nData berhasil disimpan ke laporan_pasien.txt\n";
    }

    void menu() {

        int pilihan;

        do {

            cout << "\n==================================" << endl;
            cout << "          VINA KLINIK             " << endl;
            cout << "==================================" << endl;
            cout << "1. Tambah Pasien" << endl;
            cout << "2. Hapus Pasien" << endl;
            cout << "3. Tampilkan Pasien" << endl;
            cout << "4. Panggil Pasien" << endl;
            cout << "5. Total Pasien Dilayani" << endl;
            cout << "6. Simpan Laporan" << endl;
            cout << "7. Keluar" << endl;
            cout << "Pilih Menu : ";
            cin >> pilihan;

            switch (pilihan) {

                case 1:
                    tambahPasien();
                    break;

                case 2:
                    hapusPasien();
                    break;

                case 3:
                    tampilPasien();
                    break;

                case 4:
                    panggilPasien();
                    break;

                case 5:
                    tampilTotal();
                    break;

                case 6:
                    simpanFile();
                    break;

                case 7:
                    cout << "\nProgram selesai.\n";
                    break;

                default:
                    cout << "\nMenu tidak tersedia.\n";
            }

        } while (pilihan != 7);
    }
};


int main() {

    Klinik vina;

    if (vina.login()) {
        vina.menu();
    }

    return 0;
}
