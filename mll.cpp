#include "mll.h"

void createListMahasiswa(ListMahasiswa &L) {
    L.first = nullptr;
    L.last = nullptr;
}

void createListKelas(ListKelas &L) {
    L.first = nullptr;
    L.last = nullptr;
}

bool isEmptyMahasiswa(ListMahasiswa L) {
    return L.first == nullptr;
}

bool isEmptyKelas(ListKelas L) {
    return L.first == nullptr;
}

adrMahasiswa createElemenMahasiswa(string nama, string nim, string email) {
    adrMahasiswa p = new elemenMahasiswa;
    p->info.nama = nama;
    p->info.nim = nim;
    p->info.email = email;
    p->next = nullptr;
    p->prev = nullptr;
    p->firstRelasi = nullptr;
    return p;
}

adrKelas createElemenKelas(string nama, string kode, string pengajar) {
    adrKelas p = new elemenKelas;
    p->info.nama = nama;
    p->info.kode = kode;
    p->info.pengajar = pengajar;
    p->next = nullptr;
    p->prev = nullptr;
    return p;
}

adrRelasi createElemenRelasi(adrKelas kelas) {
    adrRelasi p = new elemenRelasi;
    p->kelas = kelas;
    p->next = nullptr;
    return p;
}

void addMahasiswa(ListMahasiswa &L, adrMahasiswa p) {
    if (isEmptyMahasiswa(L)) {
        L.first = p;
        L.last = p;
    } else {
        p->prev = L.last;
        L.last->next = p;
        L.last = p;
    }
    cout << "Data mahasiswa berhasil ditambahkan!" << endl;
}

void addKelas(ListKelas &L, adrKelas p) {
    if (isEmptyKelas(L)) {
        L.first = p;
        L.last = p;
    } else {
        p->prev = L.last;
        L.last->next = p;
        L.last = p;
    }
    cout << "Data kelas berhasil ditambahkan!" << endl;
}

adrMahasiswa searchMahasiswa(ListMahasiswa L, string nim) {
    adrMahasiswa p = L.first;
    while (p != nullptr) {
        if (p->info.nim == nim) return p;
        p = p->next;
    }
    return nullptr;
}

adrKelas searchKelas(ListKelas L, string kode) {
    adrKelas p = L.first;
    while (p != nullptr) {
        if (p->info.kode == kode) return p;
        p = p->next;
    }
    return nullptr;
}

bool isRelasiExist(adrMahasiswa mahasiswa, adrKelas kelas) {
    adrRelasi r = mahasiswa->firstRelasi;
    while (r != nullptr) {
        if (r->kelas == kelas) return true;
        r = r->next;
    }
    return false;
}

void enrollMahasiswa(ListMahasiswa &LM, ListKelas LK, string nim, string kode) {
    adrMahasiswa mhs = searchMahasiswa(LM, nim);
    adrKelas kls = searchKelas(LK, kode);

    if (mhs == nullptr) {
        cout << "Mahasiswa tidak ditemukan!" << endl;
        return;
    }
    if (kls == nullptr) {
        cout << "Kelas tidak ditemukan!" << endl;
        return;
    }
    if (isRelasiExist(mhs, kls)) {
        cout << "Mahasiswa sudah mengikuti kelas tersebut!" << endl;
        return;
    }

    adrRelasi r = createElemenRelasi(kls);
    if (mhs->firstRelasi == nullptr) {
        mhs->firstRelasi = r;
    } else {
        adrRelasi bantu = mhs->firstRelasi;
        while (bantu->next != nullptr) {
            bantu = bantu->next;
        }
        bantu->next = r;
    }
    cout << "Mahasiswa berhasil enroll ke kelas!" << endl;
}

void unenrollMahasiswa(ListMahasiswa &LM, string nim, string kode) {
    adrMahasiswa mhs = searchMahasiswa(LM, nim);
    if (mhs == nullptr) {
        cout << "Mahasiswa tidak ditemukan!" << endl;
        return;
    }

    adrRelasi r = mhs->firstRelasi;
    adrRelasi prev = nullptr;
    while (r != nullptr && r->kelas->info.kode != kode) {
        prev = r;
        r = r->next;
    }

    if (r == nullptr) {
        cout << "Relasi tidak ditemukan!" << endl;
    } else {
        if (prev == nullptr) {
            mhs->firstRelasi = r->next;
        } else {
            prev->next = r->next;
        }
        delete r;
        cout << "Mahasiswa berhasil keluar dari kelas!" << endl;
    }
}

void displayListMahasiswa(ListMahasiswa L) {
    if (isEmptyMahasiswa(L)) {
        cout << "Belum ada data mahasiswa!" << endl;
        return;
    }
    cout << endl << "========== DAFTAR MAHASISWA ==========" << endl;
    adrMahasiswa p = L.first;
    while (p != nullptr) {
        cout << "NIM   : " << p->info.nim << endl;
        cout << "Nama  : " << p->info.nama << endl;
        cout << "Email : " << p->info.email << endl;
        cout << "Kelas : ";

        adrRelasi r = p->firstRelasi;
        if (r == nullptr) {
            cout << "Belum mengikuti kelas";
        } else {
            while (r != nullptr) {
                cout << r->kelas->info.nama;
                if (r->next != nullptr) cout << ", ";
                r = r->next;
            }
        }
        cout << endl << "--------------------------------------" << endl;
        p = p->next;
    }
}

void displayListKelas(ListKelas L) {
    if (isEmptyKelas(L)) {
        cout << "Belum ada data kelas!" << endl;
        return;
    }
    cout << endl << "========== DAFTAR KELAS ==========" << endl;
    adrKelas p = L.first;
    while (p != nullptr) {
        cout << "Kode     : " << p->info.kode << endl;
        cout << "Nama     : " << p->info.nama << endl;
        cout << "Pengajar : " << p->info.pengajar << endl;
        cout << "----------------------------------" << endl;
        p = p->next;
    }
}

void displayKelasMahasiswa(ListMahasiswa L, string nim) {
    adrMahasiswa mhs = searchMahasiswa(L, nim);
    if (mhs == nullptr) {
        cout << "Mahasiswa tidak ditemukan!" << endl;
        return;
    }
    cout << endl << "Kelas yang diikuti " << mhs->info.nama << ":" << endl;
    adrRelasi r = mhs->firstRelasi;
    if (r == nullptr) {
        cout << "Belum mengikuti kelas apa pun." << endl;
    } else {
        while (r != nullptr) {
            cout << "- " << r->kelas->info.nama << " (" << r->kelas->info.kode << ")" << endl;
            r = r->next;
        }
    }
}

void displayMahasiswaKelas(ListMahasiswa LM, ListKelas LK, string kode) {
    adrKelas kls = searchKelas(LK, kode);
    if (kls == nullptr) {
        cout << "Kelas tidak ditemukan!" << endl;
        return;
    }
    cout << endl << "Mahasiswa yang mengikuti " << kls->info.nama << ":" << endl;
    adrMahasiswa p = LM.first;
    bool ketemu = false;
    while (p != nullptr) {
        adrRelasi r = p->firstRelasi;
        while (r != nullptr) {
            if (r->kelas == kls) {
                cout << "- " << p->info.nama << " (" << p->info.nim << ")" << endl;
                ketemu = true;
            }
            r = r->next;
        }
        p = p->next;
    }
    if (!ketemu) {
        cout << "Belum ada mahasiswa yang mengikuti kelas ini." << endl;
    }
}

void deleteMahasiswa(ListMahasiswa &L, string nim) {
    adrMahasiswa p = searchMahasiswa(L, nim);
    if (p == nullptr) {
        cout << "Mahasiswa tidak ditemukan!" << endl;
        return;
    }
    while (p->firstRelasi != nullptr) {
        adrRelasi hapus = p->firstRelasi;
        p->firstRelasi = hapus->next;
        delete hapus;
    }
    if (p == L.first && p == L.last) {
        L.first = nullptr;
        L.last = nullptr;
    } else if (p == L.first) {
        L.first = p->next;
        L.first->prev = nullptr;
    } else if (p == L.last) {
        L.last = p->prev;
        L.last->next = nullptr;
    } else {
        p->prev->next = p->next;
        p->next->prev = p->prev;
    }
    delete p;
    cout << "Data mahasiswa berhasil dihapus!" << endl;
}

void deleteKelas(ListMahasiswa &LM, ListKelas &LK, string kode) {
    adrKelas kls = searchKelas(LK, kode);
    if (kls == nullptr) {
        cout << "Kelas tidak ditemukan!" << endl;
        return;
    }
    adrMahasiswa mhs = LM.first;
    while (mhs != nullptr) {
        adrRelasi r = mhs->firstRelasi;
        adrRelasi prev = nullptr;
        while (r != nullptr) {
            if (r->kelas == kls) {
                adrRelasi hapus = r;
                r = r->next;
                if (prev == nullptr) {
                    mhs->firstRelasi = r;
                } else {
                    prev->next = r;
                }
                delete hapus;
            } else {
                prev = r;
                r = r->next;
            }
        }
        mhs = mhs->next;
    }

    if (kls == LK.first && kls == LK.last) {
        LK.first = nullptr;
        LK.last = nullptr;
    } else if (kls == LK.first) {
        LK.first = kls->next;
        LK.first->prev = nullptr;
    } else if (kls == LK.last) {
        LK.last = kls->prev;
        LK.last->next = nullptr;
    } else {
        kls->prev->next = kls->next;
        kls->next->prev = kls->prev;
    }
    delete kls;
    cout << "Data kelas berhasil dihapus!" << endl;
}

void editMahasiswa(ListMahasiswa &L, string nim, string nama, string email) {
    adrMahasiswa p = searchMahasiswa(L, nim);
    if (p == nullptr) {
        cout << "Mahasiswa tidak ditemukan!" << endl;
        return;
    }
    if (nama != "" && nama != "-") p->info.nama = nama;
    if (email != "" && email != "-") p->info.email = email;
    cout << "Data mahasiswa berhasil diperbarui!" << endl;
}

void editKelas(ListKelas &L, string kode, string kodeBaru, string nama, string pengajar) {
    adrKelas p = searchKelas(L, kode);
    if (p == nullptr) {
        cout << "Kelas tidak ditemukan!" << endl;
        return;
    }
    if (kodeBaru != "" && kodeBaru != "-" && kodeBaru != kode) {
        if (searchKelas(L, kodeBaru) != nullptr) {
            cout << "Kode kelas baru sudah digunakan!" << endl;
            return;
        }
        p->info.kode = kodeBaru;
    }
    if (nama != "" && nama != "-") p->info.nama = nama;
    if (pengajar != "" && pengajar != "-") p->info.pengajar = pengajar;
    cout << "Data kelas berhasil diperbarui!" << endl;
}

adrNodeBST createNodeBST(adrMahasiswa mhs) {
    adrNodeBST node = new NodeBST;
    node->dataMhs = mhs;
    node->left = nullptr;
    node->right = nullptr;
    return node;
}

adrNodeBST insertBST(adrNodeBST root, adrMahasiswa mhs) {
    if (root == nullptr) return createNodeBST(mhs);
    if (mhs->info.nim < root->dataMhs->info.nim) {
        root->left = insertBST(root->left, mhs);
    } else if (mhs->info.nim > root->dataMhs->info.nim) {
        root->right = insertBST(root->right, mhs);
    }
    return root;
}

adrNodeBST buildBSTFromList(ListMahasiswa L) {
    adrNodeBST root = nullptr;
    adrMahasiswa p = L.first;
    while (p != nullptr) {
        root = insertBST(root, p);
        p = p->next;
    }
    return root;
}

adrMahasiswa searchMahasiswaBST(adrNodeBST root, string nim) {
    if (root == nullptr) return nullptr;
    if (nim == root->dataMhs->info.nim) {
        return root->dataMhs;
    } else if (nim < root->dataMhs->info.nim) {
        return searchMahasiswaBST(root->left, nim);
    } else {
        return searchMahasiswaBST(root->right, nim);
    }
}

void searchKelasMahasiswaBST(adrNodeBST root, string nim) {
    adrMahasiswa mhs = searchMahasiswaBST(root, nim);
    if (mhs == nullptr) {
        cout << "Mahasiswa dengan NIM " << nim << " tidak ditemukan!" << endl;
        return;
    }
    cout << endl << "Hasil Pencarian BST:" << endl;
    cout << "NIM   : " << mhs->info.nim << endl;
    cout << "Nama  : " << mhs->info.nama << endl;
    cout << "Kelas yang diikuti:" << endl;

    adrRelasi r = mhs->firstRelasi;
    if (r == nullptr) {
        cout << "- Belum mengikuti kelas apa pun." << endl;
    } else {
        while (r != nullptr) {
            cout << "- " << r->kelas->info.nama << " (" << r->kelas->info.kode << ")" << endl;
            r = r->next;
        }
    }
}

void initDummyData(ListMahasiswa &LM, ListKelas &LK) {
    addMahasiswa(LM, createElemenMahasiswa("Budi Santoso", "101", "budi@student.ac.id"));
    addMahasiswa(LM, createElemenMahasiswa("Siti Aminah", "102", "siti@student.ac.id"));
    addMahasiswa(LM, createElemenMahasiswa("Andi Pratama", "103", "andi@student.ac.id"));
    addMahasiswa(LM, createElemenMahasiswa("Dewi Lestari", "104", "dewi@student.ac.id"));
    addMahasiswa(LM, createElemenMahasiswa("Rizky Ramadhan", "105", "rizky@student.ac.id"));
    addMahasiswa(LM, createElemenMahasiswa("Putri Ayu", "106", "putri@student.ac.id"));
    addMahasiswa(LM, createElemenMahasiswa("Fajar Nugraha", "107", "fajar@student.ac.id"));
    addMahasiswa(LM, createElemenMahasiswa("Nadia Safitri", "108", "nadia@student.ac.id"));
    addMahasiswa(LM, createElemenMahasiswa("Dimas Saputra", "109", "dimas@student.ac.id"));
    addMahasiswa(LM, createElemenMahasiswa("Rina Melati", "110", "rina@student.ac.id"));

    addKelas(LK, createElemenKelas("Algoritma Pemrograman", "ALPRO", "Pak Hendra"));
    addKelas(LK, createElemenKelas("Struktur Data", "STD", "Bu Ratna"));
    addKelas(LK, createElemenKelas("Basis Data", "BASDAT", "Pak Arif"));
    addKelas(LK, createElemenKelas("Pemrograman Web", "WEB", "Bu Diana"));
    addKelas(LK, createElemenKelas("Jaringan Komputer", "JARKOM", "Pak Eko"));

    enrollMahasiswa(LM, LK, "101", "ALPRO");
    enrollMahasiswa(LM, LK, "101", "STD");
    enrollMahasiswa(LM, LK, "102", "ALPRO");
    enrollMahasiswa(LM, LK, "103", "BASDAT");
    enrollMahasiswa(LM, LK, "104", "WEB");
    enrollMahasiswa(LM, LK, "105", "STD");
    enrollMahasiswa(LM, LK, "106", "JARKOM");
    enrollMahasiswa(LM, LK, "107", "ALPRO");
    enrollMahasiswa(LM, LK, "108", "BASDAT");
    enrollMahasiswa(LM, LK, "109", "WEB");
    enrollMahasiswa(LM, LK, "110", "STD");
}
