#include "bstree.h"

adrNode alokasiNode(adrPendonor P) {
    // I.S.: P adalah elemen list pendonor.
    // F.S.: Mengembalikan alamat node baru dengan info P serta left dan right bernilai nullptr.

    adrNode N = new Node;
    N->info = P;
    N->left = nullptr;
    N->right = nullptr;
    return N;
}

void dealokasiNode(adrNode &N) {
    // I.S.: N adalah node yang sudah dilepas dari pohon.
    // F.S.: Memori N dikembalikan ke sistem dan N bernilai nullptr, elemen pendonor yang ditunjuk tetap ada.

    delete N;
    N = nullptr;
}

int keyNode(adrNode N) {
    // I.S.: N bukan nullptr.
    // F.S.: Mengembalikan key node, yaitu tanggal donor terakhir pendonor yang ditunjuk N.

    return N->info->info.tglDonorTerakhir;
}

void insertNode(adrNode &root, adrPendonor P) {
    // I.S.: Pohon tersedia (mungkin kosong) dan P adalah elemen list pendonor.
    // F.S.: Node berisi P masuk ke pohon; key lebih kecil ke kiri, key lebih besar atau sama ke kanan.

    if (root == nullptr) {
        root = alokasiNode(P);
    } else if (P->info.tglDonorTerakhir < keyNode(root)) {
        insertNode(root->left, P);
    } else {
        insertNode(root->right, P);
    }
}

adrNode findNode(adrNode root, int key) {
    // I.S.: Pohon tersedia (mungkin kosong).
    // F.S.: Mengembalikan node pertama dengan key tersebut, atau nullptr jika tidak ada.

    while (root != nullptr && keyNode(root) != key) {
        if (key < keyNode(root)) root = root->left;
        else root = root->right;
    }
    return root;
}

adrNode findNodePendonor(adrNode root, int key, const char id[]) {
    // I.S.: Pohon tersedia (mungkin kosong).
    // F.S.: Mengembalikan node dengan key dan id pendonor yang cocok, atau nullptr jika tidak ada.

    adrNode N = findNode(root, key);
    while (N != nullptr && !samaTeks(N->info->info.id, id)) N = findNode(N->right, key);
    return N;
}

void deleteNode(adrNode &root, int key, const char id[], int &kasus) {
    // I.S.: Pohon tersedia (mungkin kosong).
    // F.S.: Node dengan key dan id cocok dihapus; kasus bernilai 1 (daun), 2 (satu anak), 3 (dua anak), atau 0 (tidak ada).

    if (root == nullptr) {
        kasus = 0;
    } else if (key < keyNode(root)) {
        deleteNode(root->left, key, id, kasus);
    } else if (key > keyNode(root) || !samaTeks(root->info->info.id, id)) {
        deleteNode(root->right, key, id, kasus);
    } else if (root->left != nullptr && root->right != nullptr) {
        adrNode pengganti = findMin(root->right);
        int kasusPengganti;
        root->info = pengganti->info;
        deleteNode(root->right, keyNode(pengganti), pengganti->info->info.id, kasusPengganti);
        kasus = 3;
    } else {
        adrNode hapus = root;
        if (root->left == nullptr && root->right == nullptr) kasus = 1;
        else kasus = 2;
        if (root->left != nullptr) root = root->left;
        else root = root->right;
        dealokasiNode(hapus);
    }
}

void updateNode(adrNode &root, adrPendonor P, int keyBaru, int &kasus) {
    // I.S.: Node milik P ada di pohon dengan key lama P->info.tglDonorTerakhir.
    // F.S.: Node P dihapus dengan key lama, tanggal donor terakhir P diganti keyBaru, lalu P dimasukkan kembali.

    deleteNode(root, P->info.tglDonorTerakhir, P->info.id, kasus);
    P->info.tglDonorTerakhir = keyBaru;
    insertNode(root, P);
}

adrNode findMin(adrNode root) {
    // I.S.: Pohon tersedia (mungkin kosong).
    // F.S.: Mengembalikan node paling kiri (key terkecil), atau nullptr jika pohon kosong.

    while (root != nullptr && root->left != nullptr) root = root->left;
    return root;
}

adrNode findMax(adrNode root) {
    // I.S.: Pohon tersedia (mungkin kosong).
    // F.S.: Mengembalikan node paling kanan (key terbesar), atau nullptr jika pohon kosong.

    while (root != nullptr && root->right != nullptr) root = root->right;
    return root;
}

int tinggiTree(adrNode root) {
    // I.S.: Pohon tersedia (mungkin kosong).
    // F.S.: Mengembalikan banyak node pada jalur terpanjang dari root ke daun (pohon kosong bernilai 0).

    int tinggi = 0;
    if (root != nullptr) {
        int kiri = tinggiTree(root->left), kanan = tinggiTree(root->right);
        if (kiri > kanan) tinggi = 1 + kiri;
        else tinggi = 1 + kanan;
    }
    return tinggi;
}

int jumlahNode(adrNode root) {
    // I.S.: Pohon tersedia (mungkin kosong).
    // F.S.: Mengembalikan banyak node pada pohon.

    int jumlah = 0;
    if (root != nullptr) jumlah = 1 + jumlahNode(root->left) + jumlahNode(root->right);
    return jumlah;
}

void printInorder(adrNode root) {
    // I.S.: Pohon tersedia (mungkin kosong).
    // F.S.: Pendonor setiap node ditampilkan dengan urutan kiri - akar - kanan (terurut tanggal).

    if (root != nullptr) {
        printInorder(root->left);
        tampilPendonor(root->info);
        printInorder(root->right);
    }
}

void printPreorder(adrNode root) {
    // I.S.: Pohon tersedia (mungkin kosong).
    // F.S.: Pendonor setiap node ditampilkan dengan urutan akar - kiri - kanan.

    if (root != nullptr) {
        tampilPendonor(root->info);
        printPreorder(root->left);
        printPreorder(root->right);
    }
}

void printPostorder(adrNode root) {
    // I.S.: Pohon tersedia (mungkin kosong).
    // F.S.: Pendonor setiap node ditampilkan dengan urutan kiri - kanan - akar.

    if (root != nullptr) {
        printPostorder(root->left);
        printPostorder(root->right);
        tampilPendonor(root->info);
    }
}

void printTree(adrNode root, int level) {
    // I.S.: Pohon tersedia (mungkin kosong) dan level adalah kedalaman root.
    // F.S.: Struktur pohon ditampilkan diputar 90 derajat, subtree kanan di atas dan subtree kiri di bawah.

    if (root != nullptr) {
        printTree(root->right, level + 1);
        for (int i = 0; i < level * 12; i++) cout << ' ';
        cout << "[" << keyNode(root) << " " << root->info->info.id << "]" << endl;
        printTree(root->left, level + 1);
    }
}

void tampilSemuaNodeKey(adrNode root, int key) {
    // I.S.: Pohon tersedia (mungkin kosong).
    // F.S.: Semua pendonor dengan key tersebut ditampilkan; key kembar dicari pada subtree kanan.

    adrNode N = findNode(root, key);
    if (N == nullptr) cout << "Tidak ada node dengan key " << key << "." << endl;
    while (N != nullptr) {
        tampilPendonor(N->info);
        N = findNode(N->right, key);
    }
}

void tampilJalurPencarian(adrNode root, int key) {
    // I.S.: Pohon tersedia (mungkin kosong).
    // F.S.: Key setiap node yang dilewati saat mencari key ditampilkan dari root sampai ditemukan atau habis.

    cout << "Jalur pencarian: ";
    while (root != nullptr && keyNode(root) != key) {
        cout << keyNode(root);
        if (key < keyNode(root)) {
            cout << " -kiri-> ";
            root = root->left;
        } else {
            cout << " -kanan-> ";
            root = root->right;
        }
    }
    if (root == nullptr) cout << "nullptr (tidak ditemukan)" << endl;
    else cout << keyNode(root) << " (ditemukan)" << endl;
}

void dealokasiTree(adrNode &root) {
    // I.S.: Pohon tersedia (mungkin kosong).
    // F.S.: Semua node didealokasi secara post-order dan root bernilai nullptr.

    if (root != nullptr) {
        dealokasiTree(root->left);
        dealokasiTree(root->right);
        dealokasiNode(root);
    }
}
