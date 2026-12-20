#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

typedef struct elemenMahasiswa *adrMahasiswa;
typedef struct elemenKelas *adrKelas;
typedef struct elemenRelasi *adrRelasi;
typedef struct NodeBST *adrNodeBST;

struct Mahasiswa {
    string nama;
    string nim;
    string email;
};

struct Kelas {
    string nama;
    string kode;
    string pengajar;
};

struct elemenMahasiswa {
    Mahasiswa info;
    adrMahasiswa next;
    adrMahasiswa prev;
    adrRelasi firstRelasi;
};

struct elemenKelas {
    Kelas info;
    adrKelas next;
    adrKelas prev;
};

struct elemenRelasi {
    adrKelas kelas;
    adrRelasi next;
};

struct ListMahasiswa {
    adrMahasiswa first;
    adrMahasiswa last;
};

struct ListKelas {
    adrKelas first;
    adrKelas last;
};

struct NodeBST {
    adrMahasiswa dataMhs;
    adrNodeBST left;
    adrNodeBST right;
};

void createListMahasiswa(ListMahasiswa &L);
void createListKelas(ListKelas &L);
bool isEmptyMahasiswa(ListMahasiswa L);
bool isEmptyKelas(ListKelas L);
adrMahasiswa createElemenMahasiswa(string nama, string nim, string email);
adrKelas createElemenKelas(string nama, string kode, string pengajar);
adrRelasi createElemenRelasi(adrKelas kelas);
void addMahasiswa(ListMahasiswa &L, adrMahasiswa p);
void addKelas(ListKelas &L, adrKelas p);
adrMahasiswa searchMahasiswa(ListMahasiswa L, string nim);
adrKelas searchKelas(ListKelas L, string kode);
void enrollMahasiswa(ListMahasiswa &LM, ListKelas LK, string nim, string kode);
void unenrollMahasiswa(ListMahasiswa &LM, string nim, string kode);
void displayListMahasiswa(ListMahasiswa L);
void displayListKelas(ListKelas L);
void displayKelasMahasiswa(ListMahasiswa L, string nim);
void displayMahasiswaKelas(ListMahasiswa LM, ListKelas LK, string kode);
void deleteMahasiswa(ListMahasiswa &L, string nim);
void deleteKelas(ListMahasiswa &LM, ListKelas &LK, string kode);
bool isRelasiExist(adrMahasiswa mahasiswa, adrKelas kelas);
void editMahasiswa(ListMahasiswa &L, string nim, string nama, string email);
void editKelas(ListKelas &L, string kode, string kodeBaru, string nama, string pengajar);
adrNodeBST createNodeBST(adrMahasiswa mhs);
adrNodeBST insertBST(adrNodeBST root, adrMahasiswa mhs);
adrNodeBST buildBSTFromList(ListMahasiswa L);
adrMahasiswa searchMahasiswaBST(adrNodeBST root, string nim);
void searchKelasMahasiswaBST(adrNodeBST root, string nim);
void initDummyData(ListMahasiswa &LM, ListKelas &LK);

#endif
