#include "fitur.h"

bool isKabisat(int tahun) {
    // I.S.: tahun terdefinisi.
    // F.S.: Mengembalikan true jika tahun habis dibagi 4 dan tidak habis dibagi 100, atau habis dibagi 400.

    return (tahun % 4 == 0 && tahun % 100 != 0) || tahun % 400 == 0;
}

int jumlahHariBulan(int bulan, int tahun) {
    // I.S.: bulan bernilai 1 sampai 12 dan tahun terdefinisi.
    // F.S.: Mengembalikan jumlah hari pada bulan tersebut dengan memperhitungkan tahun kabisat.

    int hari = 31;
    if (bulan == 4 || bulan == 6 || bulan == 9 || bulan == 11) hari = 30;
    else if (bulan == 2 && isKabisat(tahun)) hari = 29;
    else if (bulan == 2) hari = 28;
    return hari;
}

bool validasiTanggal(int tgl) {
    // I.S.: tgl berupa bilangan bulat berformat YYYYMMDD.
    // F.S.: Mengembalikan true jika tgl adalah tanggal yang benar-benar ada pada tahun 1900 sampai 2100.

    int tahun = tgl / 10000, bulan = tgl / 100 % 100, hari = tgl % 100;
    return tahun >= 1900 && tahun <= 2100 && bulan >= 1 && bulan <= 12 && hari >= 1 && hari <= jumlahHariBulan(bulan, tahun);
}

int konversiTanggalKeHari(int tgl) {
    // I.S.: tgl adalah tanggal valid berformat YYYYMMDD.
    // F.S.: Mengembalikan nomor urut hari dari tgl yang dihitung sejak 1 Januari 1900.

    int tahun = tgl / 10000, bulan = tgl / 100 % 100, total = tgl % 100;
    for (int t = 1900; t < tahun; t++) {
        if (isKabisat(t)) total += 366;
        else total += 365;
    }
    for (int b = 1; b < bulan; b++) total += jumlahHariBulan(b, tahun);
    return total;
}

int selisihHari(int tgl1, int tgl2) {
    // I.S.: tgl1 dan tgl2 adalah tanggal valid.
    // F.S.: Mengembalikan banyak hari dari tgl2 menuju tgl1, bernilai positif jika tgl1 lebih akhir.

    return konversiTanggalKeHari(tgl1) - konversiTanggalKeHari(tgl2);
}

int mundurHari(int tgl, int n) {
    // I.S.: tgl adalah tanggal valid dan n >= 0.
    // F.S.: Mengembalikan tanggal n hari sebelum tgl.

    int tahun = tgl / 10000, bulan = tgl / 100 % 100, hari = tgl % 100;
    for (int i = 0; i < n; i++) {
        hari--;
        if (hari == 0) {
            bulan--;
            if (bulan == 0) {
                bulan = 12;
                tahun--;
            }
            hari = jumlahHariBulan(bulan, tahun);
        }
    }
    return tahun * 10000 + bulan * 100 + hari;
}

int majuHari(int tgl, int n) {
    // I.S.: tgl adalah tanggal valid dan n >= 0.
    // F.S.: Mengembalikan tanggal n hari sesudah tgl.

    int tahun = tgl / 10000, bulan = tgl / 100 % 100, hari = tgl % 100;
    for (int i = 0; i < n; i++) {
        hari++;
        if (hari > jumlahHariBulan(bulan, tahun)) {
            hari = 1;
            bulan++;
            if (bulan == 13) {
                bulan = 1;
                tahun++;
            }
        }
    }
    return tahun * 10000 + bulan * 100 + hari;
}

void bacaBaris(const char prompt[], char hasil[], int kapasitas) {
    // I.S.: prompt terdefinisi dan hasil mampu menampung kapasitas karakter termasuk '\0'.
    // F.S.: hasil berisi satu baris input tanpa spasi di awal dan akhir; jika baris terlalu panjang atau input habis, hasil kosong.

    bool terlaluPanjang = false;
    int awal = 0, akhir = 0;
    cout << prompt;
    hasil[0] = '\0';
    cin.getline(hasil, kapasitas);
    while (cin.fail() && !cin.eof()) {
        terlaluPanjang = true;
        cin.clear();
        cin.getline(hasil, kapasitas);
    }
    if (terlaluPanjang) hasil[0] = '\0';
    akhir = panjangTeks(hasil) - 1;
    while (awal <= akhir && (hasil[awal] == ' ' || hasil[awal] == '\t' || hasil[awal] == '\r')) awal++;
    while (akhir >= awal && (hasil[akhir] == ' ' || hasil[akhir] == '\t' || hasil[akhir] == '\r')) akhir--;
    for (int i = awal; i <= akhir; i++) hasil[i - awal] = hasil[i];
    hasil[akhir - awal + 1] = '\0';
}

bool teksKeAngka(const char s[], int &hasil) {
    // I.S.: s adalah teks yang diakhiri '\0'.
    // F.S.: Jika s bilangan bulat maksimal 9 digit, hasil berisi nilainya dan mengembalikan true; selain itu hasil 0 dan false.

    int awal = 0, panjang = panjangTeks(s);
    if (s[0] == '-') awal = 1;
    bool valid = panjang > awal && panjang - awal <= 9;
    hasil = 0;
    for (int i = awal; valid && i < panjang; i++) {
        if (s[i] >= '0' && s[i] <= '9') hasil = hasil * 10 + (s[i] - '0');
        else valid = false;
    }
    if (!valid) hasil = 0;
    if (awal == 1) hasil = -hasil;
    return valid;
}

bool adaDiDaftar(const char s[], const char daftar[]) {
    // I.S.: daftar berisi pilihan yang dipisahkan satu spasi, contoh "A B AB O".
    // F.S.: Mengembalikan true jika s sama dengan salah satu pilihan pada daftar.

    char pilihan[11];
    int n = 0, panjang = panjangTeks(daftar);
    bool ada = false;
    for (int i = 0; i <= panjang && !ada; i++) {
        if (daftar[i] == ' ' || daftar[i] == '\0') {
            pilihan[n] = '\0';
            ada = n > 0 && samaTeks(s, pilihan);
            n = 0;
        } else if (n < 10) {
            pilihan[n] = daftar[i];
            n++;
        }
    }
    return ada;
}

void inputTeks(const char prompt[], char hasil[], int maks, bool kode) {
    // I.S.: prompt terdefinisi dan hasil mampu menampung maks karakter.
    // F.S.: hasil berisi teks tidak kosong maksimal maks karakter; jika kode true, teks berupa huruf besar/angka tanpa spasi.

    char baris[101];
    bool valid = false;
    hasil[0] = '\0';
    while (!valid && !cin.fail()) {
        bacaBaris(prompt, baris, 101);
        valid = baris[0] != '\0' && panjangTeks(baris) <= maks;
        for (int i = 0; kode && baris[i] != '\0'; i++) {
            baris[i] = hurufBesar(baris[i]);
            if ((baris[i] < 'A' || baris[i] > 'Z') && (baris[i] < '0' || baris[i] > '9')) valid = false;
        }
        if (valid) {
            salinTeks(hasil, baris);
        } else if (!cin.fail()) {
            cout << "  Wajib diisi, maksimal " << maks << " karakter";
            if (kode) cout << ", hanya huruf/angka tanpa spasi." << endl;
            else cout << "." << endl;
        }
    }
}

int inputAngka(const char prompt[], int minim, int maks) {
    // I.S.: prompt terdefinisi dan minim <= maks.
    // F.S.: Mengembalikan bilangan bulat dari minim sampai maks, atau minim jika input habis.

    char baris[101];
    int nilai = minim;
    bool valid = false;
    while (!valid && !cin.fail()) {
        bacaBaris(prompt, baris, 101);
        valid = teksKeAngka(baris, nilai) && nilai >= minim && nilai <= maks;
        if (!valid && !cin.fail()) cout << "  Masukkan angka " << minim << " sampai " << maks << "." << endl;
    }
    if (!valid) nilai = minim;
    return nilai;
}

int inputTanggal(const char prompt[], bool bolehNol) {
    // I.S.: prompt terdefinisi.
    // F.S.: Mengembalikan tanggal valid berformat YYYYMMDD, atau 0 jika bolehNol true dan pengguna mengisi 0.

    char baris[101];
    int tgl = 0;
    bool valid = false;
    while (!valid && !cin.fail()) {
        bacaBaris(prompt, baris, 101);
        valid = teksKeAngka(baris, tgl) && ((bolehNol && tgl == 0) || validasiTanggal(tgl));
        if (!valid && !cin.fail()) {
            cout << "  Tanggal tidak valid";
            if (tgl / 100 % 100 == 2 && tgl % 100 == 29) cout << " (" << tgl / 10000 << " bukan tahun kabisat)";
            cout << ", gunakan format YYYYMMDD." << endl;
        }
    }
    if (!valid) tgl = 0;
    return tgl;
}

void inputPilihan(const char prompt[], const char daftar[], char hasil[]) {
    // I.S.: daftar berisi pilihan yang dipisahkan spasi dan hasil mampu menampung pilihan terpanjang.
    // F.S.: hasil berisi jawaban pengguna dalam huruf besar yang terdapat pada daftar pilihan.

    char baris[101];
    bool valid = false;
    hasil[0] = '\0';
    while (!valid && !cin.fail()) {
        bacaBaris(prompt, baris, 101);
        for (int i = 0; baris[i] != '\0'; i++) baris[i] = hurufBesar(baris[i]);
        valid = adaDiDaftar(baris, daftar);
        if (valid) salinTeks(hasil, baris);
        else if (!cin.fail()) cout << "  Pilih salah satu: " << daftar << endl;
    }
}

bool inputYaTidak(const char prompt[]) {
    // I.S.: prompt terdefinisi.
    // F.S.: Mengembalikan true jika pengguna menjawab Y, atau false jika menjawab N atau input habis.

    char jawab[2];
    inputPilihan(prompt, "Y N", jawab);
    return samaTeks(jawab, "Y");
}

adrKegiatan pilihKegiatan(ListKegiatan LK, const char prompt[]) {
    // I.S.: List kegiatan tersedia.
    // F.S.: Kode kegiatan dibaca, lalu mengembalikan alamat kegiatan dengan kode tersebut atau nullptr jika tidak ada.

    char kode[11];
    inputTeks(prompt, kode, 10, true);
    return findKegiatan(LK, kode);
}

adrPendonor pilihPendonor(ListPendonor LP, const char prompt[]) {
    // I.S.: List pendonor tersedia.
    // F.S.: ID pendonor dibaca, lalu mengembalikan alamat pendonor dengan ID tersebut atau nullptr jika tidak ada.

    char id[11];
    inputTeks(prompt, id, 10, true);
    return findPendonor(LP, id);
}

int tanggalBolehDonor(adrPendonor P) {
    // I.S.: P adalah elemen list pendonor yang sudah pernah donor.
    // F.S.: Mengembalikan tanggal paling awal P boleh donor lagi, yaitu 60 hari setelah donor terakhir.

    const int JARAK_MIN_DONOR = 60;
    return majuHari(P->info.tglDonorTerakhir, JARAK_MIN_DONOR);
}

int sisaTunggu(adrPendonor P, int tglKegiatan) {
    // I.S.: P adalah elemen list pendonor dan tglKegiatan tanggal valid.
    // F.S.: Mengembalikan 0 jika P belum pernah donor atau jarak ke tglKegiatan minimal 60 hari, selain itu sisa hari tunggu.

    int sisa = 0;
    if (P->info.tglDonorTerakhir != 0) sisa = selisihHari(tanggalBolehDonor(P), tglKegiatan);
    if (sisa < 0) sisa = 0;
    return sisa;
}

int hitungKantongLolos(ListDonasi L, adrKegiatan K) {
    // I.S.: List donasi tersedia dan K adalah elemen list kegiatan.
    // F.S.: Mengembalikan jumlah kantong dari donasi kegiatan K yang lolos skrining.

    int total = 0;
    for (adrDonasi D = L.first; D != nullptr; D = D->next)
        if (D->parent == K && D->info.skriningLolos) total += D->info.jumlahKantong;
    return total;
}

int hitungDonasiLolos(ListDonasi L, adrPendonor P) {
    // I.S.: List donasi tersedia dan P adalah elemen list pendonor.
    // F.S.: Mengembalikan banyak donasi milik P yang lolos skrining.

    int n = 0;
    for (adrDonasi D = L.first; D != nullptr; D = D->next)
        if (D->child == P && D->info.skriningLolos) n++;
    return n;
}

int simpanDonasi(ListDonasi &LD, adrNode &root, adrKegiatan K, adrPendonor P, int jumlah, bool lolos) {
    // I.S.: K dan P belum berelasi dan P sudah boleh donor pada tanggal kegiatan K.
    // F.S.: Donasi disisipkan ke list donasi; jika lolos, node P di BST diperbarui dan mengembalikan kasus hapus, selain itu -1.

    InfoDonasi x;
    int kasus = -1;
    x.jumlahKantong = jumlah;
    x.skriningLolos = lolos;
    insertAfterDonasi(LD, alokasiDonasi(x, K, P));
    if (lolos) updateNode(root, P, K->info.tanggal, kasus);
    return kasus;
}

void tampilNamaKasus(int kasus) {
    // I.S.: kasus adalah hasil deleteNode (0 sampai 3).
    // F.S.: Keterangan kasus penghapusan node BST ditampilkan.

    if (kasus == 0) cout << "tidak ditemukan";
    else if (kasus == 1) cout << "daun";
    else if (kasus == 2) cout << "satu anak";
    else cout << "dua anak, diganti successor in-order";
}

bool cekSinkronBST(ListPendonor LP, adrNode root) {
    // I.S.: List pendonor dan pohon tersedia.
    // F.S.: Mengembalikan true jika jumlah node sama dengan jumlah pendonor dan setiap pendonor ditemukan di BST.

    bool sinkron = jumlahNode(root) == jumlahPendonor(LP);
    for (adrPendonor P = LP.first; P != nullptr && sinkron; P = P->next)
        sinkron = findNodePendonor(root, P->info.tglDonorTerakhir, P->info.id) != nullptr;
    return sinkron;
}

void tambahKegiatan(ListKegiatan &LK) {
    // I.S.: List kegiatan tersedia.
    // F.S.: Jika kode belum dipakai dan semua input valid, kegiatan baru ditambahkan di akhir list.

    InfoKegiatan x;
    inputTeks("Kode kegiatan      : ", x.kode, 10, true);
    if (findKegiatan(LK, x.kode) != nullptr) {
        cout << "Kode " << x.kode << " sudah dipakai." << endl;
    } else if (!cin.fail()) {
        inputTeks("Lokasi             : ", x.lokasi, 30, false);
        x.tanggal = inputTanggal("Tanggal (YYYYMMDD) : ", false);
        x.targetKantong = inputAngka("Target kantong     : ", 1, 10000);
        if (!cin.fail()) {
            insertLastKegiatan(LK, alokasiKegiatan(x));
            cout << "Kegiatan " << x.kode << " ditambahkan di akhir list." << endl;
        }
    }
}

void tambahPendonor(ListPendonor &LP, adrNode &root) {
    // I.S.: List pendonor dan BST tersedia serta sinkron.
    // F.S.: Jika ID belum dipakai dan semua input valid, pendonor baru ditambahkan di awal list dan dimasukkan ke BST.

    InfoPendonor x;
    inputTeks("ID pendonor        : ", x.id, 10, true);
    if (findPendonor(LP, x.id) != nullptr) {
        cout << "ID " << x.id << " sudah terdaftar." << endl;
    } else if (!cin.fail()) {
        inputTeks("Nama               : ", x.nama, 30, false);
        inputPilihan("Golongan darah     : ", "A B AB O", x.golDarah);
        inputPilihan("Rhesus (+/-)       : ", "+ -", x.rhesus);
        x.tglDonorTerakhir = inputTanggal("Donor terakhir (YYYYMMDD, 0 = belum pernah): ", true);
        if (!cin.fail()) {
            adrPendonor P = alokasiPendonor(x);
            insertFirstPendonor(LP, P);
            insertNode(root, P);
            cout << "Pendonor " << x.id << " ditambahkan di awal list dan dimasukkan ke BST." << endl;
        }
    }
}

void catatDonasi(ListKegiatan LK, ListPendonor LP, ListDonasi &LD, adrNode &root) {
    // I.S.: List kegiatan, pendonor, donasi, dan BST tersedia serta sinkron.
    // F.S.: Donasi dicatat jika data ada, belum berelasi, dan jarak minimal 60 hari; jika lolos, posisi BST pendonor diperbarui.

    const int MAKS_KANTONG = 2;
    adrKegiatan K = pilihKegiatan(LK, "Kode kegiatan : ");
    adrPendonor P = nullptr;
    if (K != nullptr) P = pilihPendonor(LP, "ID pendonor   : ");
    if (K == nullptr || P == nullptr) {
        cout << "DITOLAK: kegiatan atau pendonor tidak ditemukan." << endl;
    } else if (isBerelasi(LD, K, P)) {
        cout << "DITOLAK: pendonor sudah tercatat pada kegiatan ini." << endl;
    } else if (sisaTunggu(P, K->info.tanggal) > 0) {
        cout << "DITOLAK: selisih donor terakhir " << P->info.tglDonorTerakhir << " ke kegiatan " << K->info.tanggal
             << " = " << selisihHari(K->info.tanggal, P->info.tglDonorTerakhir) << " hari (minimal 60)." << endl;
        cout << "Harus menunggu " << sisaTunggu(P, K->info.tanggal) << " hari lagi, boleh donor mulai "
             << tanggalBolehDonor(P) << "." << endl;
    } else {
        if (P->info.tglDonorTerakhir == 0) cout << "Pendonor belum pernah donor, boleh donor." << endl;
        else cout << "Selisih " << selisihHari(K->info.tanggal, P->info.tglDonorTerakhir) << " hari, boleh donor." << endl;
        int jumlah = inputAngka("Jumlah kantong (1-2)  : ", 1, MAKS_KANTONG);
        bool lolos = inputYaTidak("Skrining lolos? (Y/N) : ");
        int tglLama = P->info.tglDonorTerakhir;
        if (!cin.fail()) {
            int kasus = simpanDonasi(LD, root, K, P, jumlah, lolos);
            cout << "Donasi dicatat (insert after). Progres " << K->info.kode << ": " << hitungKantongLolos(LD, K)
                 << "/" << K->info.targetKantong << " kantong lolos." << endl;
            if (lolos) {
                int n = hitungDonasiLolos(LD, P);
                cout << "Tanggal donor terakhir " << P->info.id << ": " << tglLama << " -> " << P->info.tglDonorTerakhir
                     << ", node BST dihapus (kasus ";
                tampilNamaKasus(kasus);
                cout << ") lalu di-insert ulang." << endl;
                if (n == 10 || (n >= 25 && n % 25 == 0))
                    cout << "*** PIAGAM PENGHARGAAN: " << P->info.nama << " (" << P->info.id << ") donor ke-" << n << " ***" << endl;
            } else {
                cout << "Skrining tidak lolos: tanggal donor terakhir dan posisi BST tidak berubah." << endl;
            }
        }
    }
}

void telusuriBolehDonor(adrNode root, int batas, const char gol[], const char rhesus[], int &jumlah, int &dikunjungi) {
    // I.S.: Pohon tersedia dan batas = mundurHari(tanggal acuan, 60); gol kosong berarti semua golongan.
    // F.S.: Pendonor dengan key <= batas ditampilkan in-order; subtree kanan dilewati jika key node > batas.

    if (root != nullptr) {
        dikunjungi++;
        telusuriBolehDonor(root->left, batas, gol, rhesus, jumlah, dikunjungi);
        if (keyNode(root) <= batas) {
            if (gol[0] == '\0' || (samaTeks(root->info->info.golDarah, gol) && samaTeks(root->info->info.rhesus, rhesus))) {
                tampilPendonor(root->info);
                jumlah++;
            }
            telusuriBolehDonor(root->right, batas, gol, rhesus, jumlah, dikunjungi);
        }
    }
}

void tampilBolehDonorLagi(adrNode root, const char gol[], const char rhesus[]) {
    // I.S.: Pohon tersedia; gol dan rhesus kosong berarti semua golongan.
    // F.S.: Tanggal acuan dibaca, lalu pendonor yang sudah boleh donor lagi ditampilkan terurut tanggal donor terakhir.

    const int JARAK_MIN_DONOR = 60;
    int acuan = inputTanggal("Tanggal acuan (YYYYMMDD): ", false);
    int jumlah = 0, dikunjungi = 0;
    if (!cin.fail()) {
        int batas = mundurHari(acuan, JARAK_MIN_DONOR);
        cout << "Batas donor terakhir: " << batas << " (atau belum pernah donor)" << endl;
        telusuriBolehDonor(root, batas, gol, rhesus, jumlah, dikunjungi);
        cout << jumlah << " pendonor boleh donor. Node dikunjungi: " << dikunjungi << " dari " << jumlahNode(root) << "." << endl;
    }
}

void tampilPersentaseTarget(ListKegiatan LK, ListDonasi LD) {
    // I.S.: List kegiatan dan list donasi tersedia.
    // F.S.: Setiap kegiatan ditampilkan dengan total kantong lolos, target, dan persentase pencapaian dua angka desimal.

    cetakKolom("Kode", 11);
    cetakKolom("Lokasi", 31);
    cout << "Pencapaian" << endl;
    for (adrKegiatan K = LK.first; K != nullptr; K = K->next) {
        int total = hitungKantongLolos(LD, K);
        double persen = (double) total / K->info.targetKantong * 100;
        int seratusKali = (int) (persen * 100 + 0.5);
        cetakKolom(K->info.kode, 11);
        cetakKolom(K->info.lokasi, 31);
        cout << total << " / " << K->info.targetKantong << " kantong (" << seratusKali / 100 << ".";
        if (seratusKali % 100 < 10) cout << '0';
        cout << seratusKali % 100 << "%)" << endl;
    }
}

void tampilStokGolonganDarah(ListDonasi LD) {
    // I.S.: List donasi tersedia.
    // F.S.: Stok 8 kombinasi golongan darah dari donasi lolos ditampilkan beserta semua golongan terbanyak dan tersedikit.

    char gol[8][3] = {"A", "A", "B", "B", "AB", "AB", "O", "O"};
    char rhesus[8][2] = {"+", "-", "+", "-", "+", "-", "+", "-"};
    int stok[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    for (adrDonasi D = LD.first; D != nullptr; D = D->next)
        for (int i = 0; i < 8; i++)
            if (D->info.skriningLolos && samaTeks(D->child->info.golDarah, gol[i]) && samaTeks(D->child->info.rhesus, rhesus[i]))
                stok[i] += D->info.jumlahKantong;
    int maks = stok[0], minim = stok[0];
    for (int i = 0; i < 8; i++) {
        cetakGolongan(gol[i], rhesus[i]);
        cout << stok[i] << " kantong" << endl;
        if (stok[i] > maks) maks = stok[i];
        if (stok[i] < minim) minim = stok[i];
    }
    cout << "Stok terbanyak (" << maks << " kantong):";
    for (int i = 0; i < 8; i++)
        if (stok[i] == maks) cout << " " << gol[i] << rhesus[i];
    cout << endl << "Stok tersedikit (" << minim << " kantong):";
    for (int i = 0; i < 8; i++)
        if (stok[i] == minim) cout << " " << gol[i] << rhesus[i];
    cout << endl;
}

void tampilDaftarPiagam(ListPendonor LP, ListDonasi LD) {
    // I.S.: List pendonor dan list donasi tersedia.
    // F.S.: Banyak donasi lolos setiap pendonor ditampilkan beserta piagam tertinggi yang sudah diraih.

    for (adrPendonor P = LP.first; P != nullptr; P = P->next) {
        int n = hitungDonasiLolos(LD, P);
        cetakKolom(P->info.id, 11);
        cetakKolom(P->info.nama, 31);
        cout << n << " donasi lolos";
        if (n >= 25) cout << ", piagam ke-" << n / 25 * 25;
        else if (n >= 10) cout << ", piagam ke-10";
        cout << endl;
    }
}

void tampilRekapLokasi(ListKegiatan LK, ListDonasi LD) {
    // I.S.: List kegiatan dan list donasi tersedia.
    // F.S.: Setiap lokasi berbeda (tanpa membedakan huruf besar/kecil) ditampilkan dengan banyak kegiatan, kantong lolos, dan target.

    for (adrKegiatan K = LK.first; K != nullptr; K = K->next) {
        bool sudahDirekap = false;
        for (adrKegiatan Q = LK.first; Q != K; Q = Q->next)
            if (samaTeks(Q->info.lokasi, K->info.lokasi, true)) sudahDirekap = true;
        if (!sudahDirekap) {
            int banyak = 0, kantong = 0, target = 0;
            for (adrKegiatan Q = K; Q != nullptr; Q = Q->next) {
                if (samaTeks(Q->info.lokasi, K->info.lokasi, true)) {
                    banyak++;
                    kantong += hitungKantongLolos(LD, Q);
                    target += Q->info.targetKantong;
                }
            }
            cetakKolom(K->info.lokasi, 31);
            cout << banyak << " kegiatan, " << kantong << "/" << target << " kantong lolos" << endl;
        }
    }
}

void catatContoh(ListDonasi &LD, adrNode &root, adrKegiatan K, adrPendonor P, int jumlah, bool lolos) {
    // I.S.: K dan P adalah elemen list kegiatan dan list pendonor (boleh nullptr).
    // F.S.: Donasi disimpan dengan aturan catatDonasi jika K dan P ada, belum berelasi, dan jarak donor terpenuhi.

    if (K != nullptr && P != nullptr && !isBerelasi(LD, K, P) && sisaTunggu(P, K->info.tanggal) == 0)
        simpanDonasi(LD, root, K, P, jumlah, lolos);
}

void muatDataContoh(ListKegiatan &LK, ListPendonor &LP, ListDonasi &LD, adrNode &root) {
    // I.S.: Semua list dan BST tersedia.
    // F.S.: Jika data masih kosong, 12 kegiatan, 8 pendonor, dan 23 donasi contoh dimasukkan memakai operasi ADT.

    InfoKegiatan k[12] = {{"K01", "Aula Kampus", 20250110, 2}, {"K02", "Balai Kota", 20250315, 4},
        {"K03", "Masjid Raya", 20250520, 4}, {"K04", "Aula Kampus", 20250725, 4}, {"K05", "Balai Kota", 20250930, 4},
        {"K06", "Masjid Raya", 20251205, 4}, {"K07", "Aula Kampus", 20260210, 4}, {"K08", "Balai Kota", 20260415, 4},
        {"K09", "Masjid Raya", 20260620, 4}, {"K10", "Aula Kampus", 20260825, 2}, {"K11", "Balai Kota", 20261030, 5},
        {"K12", "Gedung Serbaguna", 20261222, 5}};
    InfoPendonor p[8] = {{"P01", "Ahmad Fauzi", "O", "+", 0}, {"P02", "Budi Santoso", "A", "+", 0},
        {"P03", "Citra Lestari", "B", "+", 20240901}, {"P04", "Dewi Anggraini", "AB", "-", 0},
        {"P05", "Eko Prasetyo", "O", "-", 20260801}, {"P06", "Fitri Handayani", "A", "-", 0},
        {"P07", "Gilang Ramadhan", "B", "-", 20261001}, {"P08", "Hana Pertiwi", "O", "+", 20260815}};
    if (LK.first != nullptr || LP.first != nullptr) {
        cout << "Data contoh hanya dapat dimuat saat data masih kosong." << endl;
    } else {
        for (int i = 0; i < 12; i++) insertLastKegiatan(LK, alokasiKegiatan(k[i]));
        for (int i = 0; i < 8; i++) {
            adrPendonor P = alokasiPendonor(p[i]);
            insertFirstPendonor(LP, P);
            insertNode(root, P);
        }
        adrKegiatan K = LK.first;
        for (int i = 0; i < 10; i++) {
            catatContoh(LD, root, K, findPendonor(LP, "P01"), 1, true);
            K = K->next;
        }
        K = LK.first;
        for (int i = 0; i < 9; i++) {
            catatContoh(LD, root, K, findPendonor(LP, "P02"), 1, true);
            K = K->next;
        }
        catatContoh(LD, root, findKegiatan(LK, "K10"), findPendonor(LP, "P03"), 1, true);
        catatContoh(LD, root, findKegiatan(LK, "K11"), findPendonor(LP, "P04"), 1, false);
        catatContoh(LD, root, findKegiatan(LK, "K11"), findPendonor(LP, "P05"), 1, true);
        catatContoh(LD, root, findKegiatan(LK, "K11"), findPendonor(LP, "P08"), 2, true);
        cout << "Data contoh dimuat: " << jumlahKegiatan(LK) << " kegiatan, " << jumlahPendonor(LP) << " pendonor, "
             << jumlahDonasi(LD) << " donasi." << endl;
    }
}
