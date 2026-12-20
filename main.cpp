#include <iostream>
#include "mll.h"

using namespace std;

int main() {
    ListMahasiswa LM;
    ListKelas LK;
    createListMahasiswa(LM);
    createListKelas(LK);
    initDummyData(LM, LK);

    int pilihan;
    do {
        cout << endl << "====================================" << endl;
        cout << "  ONLINE LEARNING PLATFORM SYSTEM" << endl;
        cout << "====================================" << endl;
        cout << "1. Tambah Mahasiswa" << endl;
        cout << "2. Tambah Kelas Online" << endl;
        cout << "3. Enroll Mahasiswa ke Kelas" << endl;
        cout << "4. Unenroll Mahasiswa dari Kelas" << endl;
        cout << "5. Tampilkan Semua Mahasiswa" << endl;
        cout << "6. Tampilkan Semua Kelas" << endl;
        cout << "7. Tampilkan Kelas yang Diikuti Mahasiswa" << endl;
        cout << "8. Tampilkan Mahasiswa dalam Kelas" << endl;
        cout << "9. Hapus Data Mahasiswa" << endl;
        cout << "10. Hapus Data Kelas" << endl;
        cout << "11. Update Data Mahasiswa" << endl;
        cout << "12. Update Data Kelas" << endl;
        cout << "13. Cari Mahasiswa (BST - NIM)" << endl;
        cout << "14. Cari Kelas Mahasiswa (BST - NIM)" << endl;
        cout << "0. Keluar" << endl;
        cout << "====================================" << endl;
        cout << "Pilih Menu: ";
        cin >> pilihan;
        cin.ignore();
        string nama, nim, email;
        string kode, pengajar;
        if (pilihan == 1) {
            cout << endl << "--- TAMBAH MAHASISWA ---" << endl;
            cout << "NIM   : ";
            getline(cin, nim);
            cout << "Nama  : ";
            getline(cin, nama);
            cout << "Email : ";
            getline(cin, email);

            if (searchMahasiswa(LM, nim) == nullptr) {
                adrMahasiswa p = createElemenMahasiswa(nama, nim, email);
                addMahasiswa(LM, p);
            } else {
                cout << "NIM sudah terdaftar!" << endl;
            }
        } else if (pilihan == 2) {
            cout << endl << "--- TAMBAH KELAS ONLINE ---" << endl;
            cout << "Kode Kelas : ";
            getline(cin, kode);
            cout << "Nama Kelas : ";
            getline(cin, nama);
            cout << "Pengajar   : ";
            getline(cin, pengajar);

            if (searchKelas(LK, kode) == nullptr) {
                adrKelas p = createElemenKelas(nama, kode, pengajar);
                addKelas(LK, p);
            } else {
                cout << "Kode kelas sudah terdaftar!" << endl;
            }
        } else if (pilihan == 3) {
            cout << endl << "--- ENROLL MAHASISWA ---" << endl;
            cout << "NIM Mahasiswa : ";
            getline(cin, nim);
            cout << "Kode Kelas    : ";
            getline(cin, kode);
            enrollMahasiswa(LM, LK, nim, kode);
        } else if (pilihan == 4) {
            cout << endl << "--- UNENROLL MAHASISWA ---" << endl;
            cout << "NIM Mahasiswa : ";
            getline(cin, nim);
            cout << "Kode Kelas    : ";
            getline(cin, kode);
            unenrollMahasiswa(LM, nim, kode);
        } else if (pilihan == 5) {
            displayListMahasiswa(LM);
        } else if (pilihan == 6) {
            displayListKelas(LK);
        } else if (pilihan == 7) {
            cout << "Masukkan NIM Mahasiswa: ";
            getline(cin, nim);
            displayKelasMahasiswa(LM, nim);
        } else if (pilihan == 8) {
            cout << "Masukkan Kode Kelas: ";
            getline(cin, kode);
            displayMahasiswaKelas(LM, LK, kode);
        } else if (pilihan == 9) {
            cout << "Masukkan NIM Mahasiswa: ";
            getline(cin, nim);
            deleteMahasiswa(LM, nim);
        } else if (pilihan == 10) {
            cout << "Masukkan Kode Kelas: ";
            getline(cin, kode);
            deleteKelas(LM, LK, kode);
        } else if (pilihan == 11) {
            cout << "NIM Mahasiswa : ";
            getline(cin, nim);
            cout << "Nama baru (untuk tetap (-) / nama baru) : ";
            getline(cin, nama);
            cout << "Email baru (untuk tetap (-) / email baru : ";
            getline(cin, email);
            editMahasiswa(LM, nim, nama, email);
        } else if (pilihan == 12) {
            string kodeBaru;
            cout << "Kode Kelas : ";
            getline(cin, kode);
            cout << "Kode kelas baru (untuk tetap (-) / kode baru): ";
            getline(cin, kodeBaru);
            cout << "Nama kelas baru (untuk tetap (-) / nama kelas baru): ";
            getline(cin, nama);
            cout << "Pengajar baru (untuk tetap (-) / pengajar baru): ";
            getline(cin, pengajar);
            editKelas(LK, kode, kodeBaru, nama, pengajar);
        } else if (pilihan == 13) {
            cout << endl << "--- CARI MAHASISWA (BST) ---" << endl;
            cout << "Masukkan NIM Mahasiswa: ";
            getline(cin, nim);
            adrNodeBST root = buildBSTFromList(LM);
            adrMahasiswa hasil = searchMahasiswaBST(root, nim);
            if (hasil != nullptr) {
                cout << "Data Ditemukan!" << endl;
                cout << "NIM   : " << hasil->info.nim << endl;
                cout << "Nama  : " << hasil->info.nama << endl;
                cout << "Email : " << hasil->info.email << endl;
            } else {
                cout << "Mahasiswa tidak ditemukan!" << endl;
            }
        } else if (pilihan == 14) {
            cout << endl << "--- CARI KELAS MAHASISWA (BST) ---" << endl;
            cout << "Masukkan NIM Mahasiswa: ";
            getline(cin, nim);

            adrNodeBST root = buildBSTFromList(LM);
            searchKelasMahasiswaBST(root, nim);
        } else if (pilihan == 0) {
            cout << endl << "Terima kasih telah menggunakan sistem!" << endl;
        } else {
            cout << endl << "Pilihan tidak tersedia!" << endl;
        }
    } while (pilihan != 0);

    return 0;
}
