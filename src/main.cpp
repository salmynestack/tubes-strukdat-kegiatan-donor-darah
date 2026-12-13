#include "multilist.h"
#include "bstree.h"
#include "fitur.h"

void menuKegiatan(ListKegiatan &LK, ListDonasi &LD) {
    // I.S.: List kegiatan dan list donasi tersedia.
    // F.S.: Operasi tambah, cari, tampil, dan hapus kegiatan dijalankan sampai pengguna memilih 0.

    int pilih = -1;
    while (pilih != 0) {
        cout << "\n--- KELOLA KEGIATAN ---\n1. Tambah Kegiatan\n2. Cari Kegiatan\n3. Tampilkan Semua Kegiatan\n"
             << "4. Hapus Kegiatan\n0. Kembali\n";
        pilih = inputAngka("Pilihan: ", 0, 4);
        if (pilih == 1) {
            tambahKegiatan(LK);
        } else if (pilih == 3) {
            tampilKegiatanBesertaPendonor(LK, LD);
        } else if (pilih == 2 || pilih == 4) {
            adrKegiatan K = pilihKegiatan(LK, "Kode kegiatan: ");
            if (K == nullptr) {
                cout << "Kegiatan tidak ditemukan." << endl;
            } else if (pilih == 2) {
                tampilKegiatan(K);
                tampilRelasiKegiatan(LD, K);
                cout << "Kantong lolos: " << hitungKantongLolos(LD, K) << " dari target " << K->info.targetKantong << endl;
            } else {
                cout << hitungPendonorKegiatan(LD, K) << " donasi milik kegiatan ini ikut terhapus." << endl;
                if (inputYaTidak("Yakin hapus? (Y/N): ")) {
                    deleteKegiatan(LK, LD, K);
                    cout << "Kegiatan beserta donasinya dihapus." << endl;
                }
            }
        }
    }
}

void menuPendonor(ListPendonor &LP, ListDonasi &LD, adrNode &root) {
    // I.S.: List pendonor, list donasi, dan BST tersedia serta sinkron.
    // F.S.: Operasi tambah, cari, tampil, dan hapus pendonor dijalankan sampai pengguna memilih 0; BST tetap sinkron.

    int pilih = -1;
    while (pilih != 0) {
        cout << "\n--- KELOLA PENDONOR ---\n1. Tambah Pendonor\n2. Cari Pendonor\n3. Tampilkan Semua Pendonor\n"
             << "4. Hapus Pendonor\n0. Kembali\n";
        pilih = inputAngka("Pilihan: ", 0, 4);
        if (pilih == 1) {
            tambahPendonor(LP, root);
        } else if (pilih == 3) {
            tampilPendonorBesertaKegiatan(LP, LD);
        } else if (pilih == 2 || pilih == 4) {
            adrPendonor P = pilihPendonor(LP, "ID pendonor: ");
            if (P == nullptr) {
                cout << "Pendonor tidak ditemukan." << endl;
            } else if (pilih == 2) {
                tampilPendonor(P);
                if (P->info.tglDonorTerakhir != 0) cout << "Boleh donor lagi mulai " << tanggalBolehDonor(P) << endl;
                tampilRelasiPendonor(LD, P);
                cout << "Donasi lolos skrining: " << hitungDonasiLolos(LD, P) << " kali" << endl;
            } else {
                cout << hitungKegiatanPendonor(LD, P) << " donasi milik pendonor ini ikut terhapus." << endl;
                if (inputYaTidak("Yakin hapus? (Y/N): ")) {
                    int kasus;
                    deleteNode(root, P->info.tglDonorTerakhir, P->info.id, kasus);
                    deletePendonor(LP, LD, P);
                    cout << "Pendonor dan donasinya dihapus, node BST dihapus (kasus ";
                    tampilNamaKasus(kasus);
                    cout << ")." << endl;
                }
            }
        }
    }
}

void menuRelasi(ListKegiatan LK, ListPendonor LP, ListDonasi &LD) {
    // I.S.: List kegiatan, pendonor, dan donasi tersedia.
    // F.S.: Operasi cek relasi, hapus donasi, hitung relasi, dan tampil list donasi dijalankan sampai pengguna memilih 0.

    int pilih = -1;
    while (pilih != 0) {
        cout << "\n--- PENGELOLAAN RELASI ---\n1. Cek Pendonor Berelasi dengan Kegiatan\n2. Hapus Donasi\n"
             << "3. Hitung Pendonor dalam Kegiatan\n4. Hitung Kegiatan yang Diikuti Pendonor\n5. Tampilkan List Donasi\n0. Kembali\n";
        pilih = inputAngka("Pilihan: ", 0, 5);
        adrKegiatan K = nullptr;
        adrPendonor P = nullptr;
        if (pilih >= 1 && pilih <= 3) K = pilihKegiatan(LK, "Kode kegiatan: ");
        if (pilih == 1 || pilih == 2 || pilih == 4) P = pilihPendonor(LP, "ID pendonor  : ");
        if (pilih == 5) {
            tampilSemuaDonasi(LD);
        } else if (pilih == 3 && K != nullptr) {
            cout << "Jumlah pendonor dalam kegiatan " << K->info.kode << ": " << hitungPendonorKegiatan(LD, K) << endl;
        } else if (pilih == 4 && P != nullptr) {
            cout << "Jumlah kegiatan yang diikuti " << P->info.id << ": " << hitungKegiatanPendonor(LD, P) << endl;
        } else if ((pilih == 1 || pilih == 2) && K != nullptr && P != nullptr) {
            adrDonasi D = findDonasi(LD, K, P);
            if (!isBerelasi(LD, K, P)) {
                cout << "Pendonor " << P->info.id << " tidak berelasi dengan kegiatan " << K->info.kode << "." << endl;
            } else if (pilih == 1) {
                cout << "Berelasi: " << D->info.jumlahKantong << " kantong, ";
                if (D->info.skriningLolos) cout << "lolos" << endl;
                else cout << "tidak lolos" << endl;
            } else if (inputYaTidak("Yakin hapus donasi? (Y/N): ")) {
                deleteDonasi(LD, D);
                cout << "Donasi dihapus, tanggal donor terakhir " << P->info.id << " tetap " << P->info.tglDonorTerakhir << "." << endl;
            }
        } else if (pilih != 0) {
            cout << "Kegiatan atau pendonor tidak ditemukan." << endl;
        }
    }
}

void menuLaporan(ListKegiatan LK, ListDonasi LD, adrNode root) {
    // I.S.: List kegiatan, list donasi, dan BST tersedia.
    // F.S.: Laporan yang dipilih ditampilkan sampai pengguna memilih 0.

    int pilih = -1;
    while (pilih != 0) {
        cout << "\n--- LAPORAN ---\n1. Pendonor yang Boleh Donor Lagi\n2. Persentase Target Kegiatan\n"
             << "3. Stok Golongan Darah\n0. Kembali\n";
        pilih = inputAngka("Pilihan: ", 0, 3);
        if (pilih == 1) tampilBolehDonorLagi(root, "", "");
        else if (pilih == 2) tampilPersentaseTarget(LK, LD);
        else if (pilih == 3) tampilStokGolonganDarah(LD);
    }
}

void menuBST(ListPendonor LP, adrNode root) {
    // I.S.: List pendonor dan BST tersedia.
    // F.S.: Operasi BST yang dipilih dijalankan sampai pengguna memilih 0.

    int pilih = -1;
    while (pilih != 0) {
        cout << "\n--- OPERASI BST (key = tglDonorTerakhir), status: ";
        if (cekSinkronBST(LP, root)) cout << "SINKRON";
        else cout << "TIDAK SINKRON";
        cout << " ---\n1. In-order\n2. Pre-order\n3. Post-order\n4. Minimum\n5. Maksimum\n6. Tinggi Pohon\n"
             << "7. Jumlah Node\n8. Cari Node\n9. Tampilkan Struktur Pohon\n0. Kembali\n";
        pilih = inputAngka("Pilihan: ", 0, 9);
        if (root == nullptr && pilih != 0 && pilih != 6 && pilih != 7 && pilih != 8) {
            cout << "BST kosong." << endl;
        } else if (pilih == 1) {
            printInorder(root);
        } else if (pilih == 2) {
            printPreorder(root);
        } else if (pilih == 3) {
            printPostorder(root);
        } else if (pilih == 4) {
            tampilSemuaNodeKey(root, keyNode(findMin(root)));
        } else if (pilih == 5) {
            tampilSemuaNodeKey(root, keyNode(findMax(root)));
        } else if (pilih == 6) {
            cout << "Tinggi pohon: " << tinggiTree(root) << endl;
        } else if (pilih == 7) {
            cout << "Jumlah node: " << jumlahNode(root) << " (jumlah pendonor: " << jumlahPendonor(LP) << ")" << endl;
        } else if (pilih == 8) {
            int key = inputTanggal("Key (YYYYMMDD, 0 = belum pernah donor): ", true);
            tampilJalurPencarian(root, key);
            tampilSemuaNodeKey(root, key);
        } else if (pilih == 9) {
            printTree(root, 0);
        }
    }
}

void menuFiturTambahan(ListKegiatan &LK, ListPendonor &LP, ListDonasi &LD, adrNode &root) {
    // I.S.: Semua list dan BST tersedia.
    // F.S.: Fitur tambahan yang dipilih dijalankan sampai pengguna memilih 0.

    int pilih = -1;
    while (pilih != 0) {
        cout << "\n--- FITUR TAMBAHAN ---\n1. Cari Pendonor Darurat (golongan + rhesus)\n2. Piagam Penghargaan\n"
             << "3. Rekap Donasi per Lokasi\n4. Muat Data Contoh\n0. Kembali\n";
        pilih = inputAngka("Pilihan: ", 0, 4);
        if (pilih == 1) {
            char gol[3], rhesus[2];
            inputPilihan("Golongan darah: ", "A B AB O", gol);
            inputPilihan("Rhesus (+/-)  : ", "+ -", rhesus);
            tampilBolehDonorLagi(root, gol, rhesus);
        } else if (pilih == 2) {
            tampilDaftarPiagam(LP, LD);
        } else if (pilih == 3) {
            tampilRekapLokasi(LK, LD);
        } else if (pilih == 4) {
            muatDataContoh(LK, LP, LD, root);
        }
    }
}

int main() {
    // I.S.: Program dijalankan dan belum ada data.
    // F.S.: Menu utama dijalankan sampai pengguna memilih 0, lalu semua memori dibebaskan.

    ListKegiatan LK;
    ListPendonor LP;
    ListDonasi LD;
    adrNode root = nullptr;
    int pilih = -1;
    createListKegiatan(LK);
    createListPendonor(LP);
    createListDonasi(LD);
    while (pilih != 0) {
        cout << "\n=== SISTEM PENGELOLAAN KEGIATAN DONOR DARAH ===\nData: " << jumlahKegiatan(LK) << " kegiatan, "
             << jumlahPendonor(LP) << " pendonor, " << jumlahDonasi(LD) << " donasi, " << jumlahNode(root) << " node BST\n"
             << "1. Kelola Kegiatan\n2. Kelola Pendonor\n3. Catat Donasi\n4. Pengelolaan Relasi\n5. Laporan\n"
             << "6. Operasi Binary Search Tree\n7. Fitur Tambahan\n0. Keluar\n";
        pilih = inputAngka("Pilihan: ", 0, 7);
        if (pilih == 1) menuKegiatan(LK, LD);
        else if (pilih == 2) menuPendonor(LP, LD, root);
        else if (pilih == 3) catatDonasi(LK, LP, LD, root);
        else if (pilih == 4) menuRelasi(LK, LP, LD);
        else if (pilih == 5) menuLaporan(LK, LD, root);
        else if (pilih == 6) menuBST(LP, root);
        else if (pilih == 7) menuFiturTambahan(LK, LP, LD, root);
    }
    dealokasiTree(root);
    while (LK.first != nullptr) deleteKegiatan(LK, LD, LK.first);
    while (LP.first != nullptr) deletePendonor(LP, LD, LP.first);
    cout << "Program selesai, semua memori dibebaskan." << endl;
    return 0;
}
