#ifndef FITUR_H_INCLUDED
#define FITUR_H_INCLUDED

#include "bstree.h"

bool isKabisat(int tahun);
int jumlahHariBulan(int bulan, int tahun);
bool validasiTanggal(int tgl);
int konversiTanggalKeHari(int tgl);
int selisihHari(int tgl1, int tgl2);
int mundurHari(int tgl, int n);
int majuHari(int tgl, int n);

void bacaBaris(const char prompt[], char hasil[], int kapasitas);
bool teksKeAngka(const char s[], int &hasil);
bool adaDiDaftar(const char s[], const char daftar[]);
void inputTeks(const char prompt[], char hasil[], int maks, bool kode);
int inputAngka(const char prompt[], int minim, int maks);
int inputTanggal(const char prompt[], bool bolehNol);
void inputPilihan(const char prompt[], const char daftar[], char hasil[]);
bool inputYaTidak(const char prompt[]);
adrKegiatan pilihKegiatan(ListKegiatan LK, const char prompt[]);
adrPendonor pilihPendonor(ListPendonor LP, const char prompt[]);

int tanggalBolehDonor(adrPendonor P);
int sisaTunggu(adrPendonor P, int tglKegiatan);
int hitungKantongLolos(ListDonasi L, adrKegiatan K);
int hitungDonasiLolos(ListDonasi L, adrPendonor P);
int simpanDonasi(ListDonasi &LD, adrNode &root, adrKegiatan K, adrPendonor P, int jumlah, bool lolos);
void tampilNamaKasus(int kasus);
bool cekSinkronBST(ListPendonor LP, adrNode root);

void tambahKegiatan(ListKegiatan &LK);
void tambahPendonor(ListPendonor &LP, adrNode &root);
void catatDonasi(ListKegiatan LK, ListPendonor LP, ListDonasi &LD, adrNode &root);

void telusuriBolehDonor(adrNode root, int batas, const char gol[], const char rhesus[], int &jumlah, int &dikunjungi);
void tampilBolehDonorLagi(adrNode root, const char gol[], const char rhesus[]);
void tampilPersentaseTarget(ListKegiatan LK, ListDonasi LD);
void tampilStokGolonganDarah(ListDonasi LD);

void tampilDaftarPiagam(ListPendonor LP, ListDonasi LD);
void tampilRekapLokasi(ListKegiatan LK, ListDonasi LD);
void catatContoh(ListDonasi &LD, adrNode &root, adrKegiatan K, adrPendonor P, int jumlah, bool lolos);
void muatDataContoh(ListKegiatan &LK, ListPendonor &LP, ListDonasi &LD, adrNode &root);

#endif
