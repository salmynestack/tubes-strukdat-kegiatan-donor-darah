/* file : multilist.h */
/* ADT Multi Linked List model MLL-02 untuk Kegiatan Donor Darah
   list parent (Kegiatan), list child (Pendonor), dan list relasi (Donasi) terpisah */
#ifndef MULTILIST_H_INCLUDED
#define MULTILIST_H_INCLUDED
#include <iostream>
#include <string>
#define Nil NULL
using namespace std;

typedef struct ElmKegiatan *adrKegiatan;
typedef struct ElmPendonor *adrPendonor;
typedef struct ElmDonasi *adrDonasi;

struct InfoKegiatan {
    string kode;
    string lokasi;
    int tanggal;            /* format YYYYMMDD */
    int targetKantong;
};

struct InfoPendonor {
    string id;
    string nama;
    string golDarah;        /* A, B, AB, atau O */
    string rhesus;          /* + atau - */
    int tglDonorTerakhir;   /* format YYYYMMDD, 0 = belum pernah donor (key BST) */
};

struct InfoDonasi {
    int jumlahKantong;
    bool skriningLolos;
};

/* list parent: singly linked list dengan first dan last */
struct ElmKegiatan {
    InfoKegiatan info;
    adrKegiatan next;
};
struct ListKegiatan {
    adrKegiatan first;
    adrKegiatan last;
};

/* list child: doubly linked list dengan first dan last */
struct ElmPendonor {
    InfoPendonor info;
    adrPendonor next;
    adrPendonor prev;
};
struct ListPendonor {
    adrPendonor first;
    adrPendonor last;
};

/* list relasi: setiap elemen menunjuk satu parent dan satu child */
struct ElmDonasi {
    InfoDonasi info;
    adrKegiatan parent;
    adrPendonor child;
    adrDonasi next;
};
struct ListDonasi {
    adrDonasi first;
};

/********* pembuatan list kosong *********/
void createListKegiatan(ListKegiatan &L);
/* I.S. sembarang
   F.S. terbentuk list kegiatan kosong, first = last = Nil */
void createListPendonor(ListPendonor &L);
/* I.S. sembarang
   F.S. terbentuk list pendonor kosong, first = last = Nil */
void createListDonasi(ListDonasi &L);
/* I.S. sembarang
   F.S. terbentuk list donasi kosong, first = Nil */

/********* manajemen memori *********/
adrKegiatan alokasiKegiatan(InfoKegiatan x);
/* mengirimkan address elemen kegiatan baru dengan info x dan next = Nil */
adrPendonor alokasiPendonor(InfoPendonor x);
/* mengirimkan address elemen pendonor baru dengan info x, next = prev = Nil */
adrDonasi alokasiDonasi(InfoDonasi x, adrKegiatan K, adrPendonor P);
/* mengirimkan address elemen donasi baru dengan info x, parent = K, child = P, next = Nil */
void dealokasiKegiatan(adrKegiatan &P);
/* I.S. P terdefinisi
   F.S. memori yang digunakan P dikembalikan ke sistem */
void dealokasiPendonor(adrPendonor &P);
/* I.S. P terdefinisi
   F.S. memori yang digunakan P dikembalikan ke sistem */
void dealokasiDonasi(adrDonasi &P);
/* I.S. P terdefinisi
   F.S. memori yang digunakan P dikembalikan ke sistem */

/********* penambahan elemen *********/
void insertLastKegiatan(ListKegiatan &L, adrKegiatan P);
/* I.S. sembarang, P sudah dialokasikan
   F.S. menempatkan elemen beralamat P pada akhir list kegiatan */
void insertFirstPendonor(ListPendonor &L, adrPendonor P);
/* I.S. sembarang, P sudah dialokasikan
   F.S. menempatkan elemen beralamat P pada awal list pendonor */
void insertFirstDonasi(ListDonasi &L, adrDonasi P);
/* I.S. sembarang, P sudah dialokasikan
   F.S. menempatkan elemen beralamat P pada awal list donasi */
void insertAfterDonasi(ListDonasi &L, adrDonasi P, adrDonasi Prec);
/* I.S. P sudah dialokasikan, Prec alamat salah satu elemen list donasi
   F.S. menempatkan elemen beralamat P sesudah elemen beralamat Prec */

/********* penghapusan elemen *********/
void delFirstKegiatan(ListKegiatan &L, adrKegiatan &P);
/* I.S. list tidak kosong
   F.S. P adalah elemen pertama list yang dilepas dari list */
void delLastKegiatan(ListKegiatan &L, adrKegiatan &P);
/* I.S. list tidak kosong
   F.S. P adalah elemen terakhir list yang dilepas dari list */
void delAfterKegiatan(ListKegiatan &L, adrKegiatan &P, adrKegiatan Prec);
/* I.S. list tidak kosong, Prec alamat salah satu elemen list dan Prec->next tidak Nil
   F.S. P adalah Prec->next yang dilepas dari list */
void delFirstPendonor(ListPendonor &L, adrPendonor &P);
/* I.S. list tidak kosong
   F.S. P adalah elemen pertama list yang dilepas dari list */
void delLastPendonor(ListPendonor &L, adrPendonor &P);
/* I.S. list tidak kosong
   F.S. P adalah elemen terakhir list yang dilepas dari list */
void delAfterPendonor(ListPendonor &L, adrPendonor &P, adrPendonor Prec);
/* I.S. list tidak kosong, Prec alamat salah satu elemen list dan Prec->next tidak Nil
   F.S. P adalah Prec->next yang dilepas dari list */
void delFirstDonasi(ListDonasi &L, adrDonasi &P);
/* I.S. list tidak kosong
   F.S. P adalah elemen pertama list yang dilepas dari list */
void delAfterDonasi(ListDonasi &L, adrDonasi &P, adrDonasi Prec);
/* I.S. list tidak kosong, Prec alamat salah satu elemen list dan Prec->next tidak Nil
   F.S. P adalah Prec->next yang dilepas dari list */

/********* pencarian elemen *********/
adrKegiatan findElmKegiatan(ListKegiatan L, string kode);
/* mengembalikan address kegiatan dengan info.kode = kode, Nil jika tidak ada */
adrPendonor findElmPendonor(ListPendonor L, string id);
/* mengembalikan address pendonor dengan info.id = id, Nil jika tidak ada */
adrDonasi findElmDonasi(ListDonasi L, adrKegiatan K, adrPendonor P);
/* mengembalikan address donasi yang menghubungkan K dan P, Nil jika tidak ada */
adrKegiatan findBeforeKegiatan(ListKegiatan L, adrKegiatan P);
/* mengembalikan address elemen sebelum P, Nil jika P elemen pertama */
adrDonasi findBeforeDonasi(ListDonasi L, adrDonasi P);
/* mengembalikan address elemen sebelum P, Nil jika P elemen pertama */
adrDonasi findPrecDonasi(ListDonasi L, adrKegiatan K);
/* mengembalikan address donasi terakhir milik kegiatan K; jika K belum punya donasi,
   mengembalikan elemen terakhir list; jika list kosong, mengembalikan Nil */
bool isBerelasi(ListDonasi L, adrKegiatan K, adrPendonor P);
/* mengembalikan true jika kegiatan K dan pendonor P dihubungkan oleh suatu donasi */

/********* operasi multi list *********/
void deleteDonasi(ListDonasi &L, adrDonasi D);
/* I.S. D adalah elemen list donasi
   F.S. D dilepas dari list donasi lalu didealokasi */
void deleteKegiatan(ListKegiatan &LK, ListDonasi &LD, adrKegiatan K);
/* I.S. K adalah elemen list kegiatan
   F.S. semua donasi milik K dihapus, lalu K dilepas dari list kegiatan dan didealokasi */
void deletePendonor(ListPendonor &LP, ListDonasi &LD, adrPendonor P);
/* I.S. P adalah elemen list pendonor dan node BST milik P sudah dihapus
   F.S. semua donasi milik P dihapus, lalu P dilepas dari list pendonor dan didealokasi */
int hitungPendonorKegiatan(ListDonasi L, adrKegiatan K);
/* mengembalikan banyak pendonor (child) yang berdonasi pada kegiatan K */
int hitungKegiatanPendonor(ListDonasi L, adrPendonor P);
/* mengembalikan banyak kegiatan (parent) yang diikuti pendonor P */

/********* menampilkan elemen *********/
void printInfoKegiatan(adrKegiatan K);
/* I.S. K terdefinisi
   F.S. info kegiatan K ditampilkan dalam satu baris */
void printInfoPendonor(adrPendonor P);
/* I.S. P terdefinisi
   F.S. info pendonor P ditampilkan dalam satu baris */
void printRelasiKegiatan(ListDonasi L, adrKegiatan K);
/* I.S. list donasi mungkin kosong
   F.S. semua pendonor pada kegiatan K ditampilkan beserta jumlah kantong dan hasil skrining */
void printRelasiPendonor(ListDonasi L, adrPendonor P);
/* I.S. list donasi mungkin kosong
   F.S. semua kegiatan yang diikuti P ditampilkan beserta jumlah kantong dan hasil skrining */
void printKegiatanBesertaPendonor(ListKegiatan LK, ListDonasi LD);
/* I.S. list mungkin kosong
   F.S. setiap kegiatan ditampilkan beserta pendonor yang berdonasi padanya */
void printPendonorBesertaKegiatan(ListPendonor LP, ListDonasi LD);
/* I.S. list mungkin kosong
   F.S. setiap pendonor ditampilkan beserta kegiatan yang diikutinya */

#endif // MULTILIST_H_INCLUDED
