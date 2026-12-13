#include "multilist.h"

void createListKegiatan(ListKegiatan &L) {
    L.first = Nil;
    L.last = Nil;
}

void createListPendonor(ListPendonor &L) {
    L.first = Nil;
    L.last = Nil;
}

void createListDonasi(ListDonasi &L) {
    L.first = Nil;
}

adrKegiatan alokasiKegiatan(InfoKegiatan x) {
    adrKegiatan P = new ElmKegiatan;
    P->info = x;
    P->next = Nil;
    return P;
}

adrPendonor alokasiPendonor(InfoPendonor x) {
    adrPendonor P = new ElmPendonor;
    P->info = x;
    P->next = Nil;
    P->prev = Nil;
    return P;
}

adrDonasi alokasiDonasi(InfoDonasi x, adrKegiatan K, adrPendonor P) {
    adrDonasi D = new ElmDonasi;
    D->info = x;
    D->parent = K;
    D->child = P;
    D->next = Nil;
    return D;
}

void dealokasiKegiatan(adrKegiatan &P) {
    delete P;
    P = Nil;
}

void dealokasiPendonor(adrPendonor &P) {
    delete P;
    P = Nil;
}

void dealokasiDonasi(adrDonasi &P) {
    delete P;
    P = Nil;
}

void insertLastKegiatan(ListKegiatan &L, adrKegiatan P) {
    if (L.first == Nil) {
        L.first = P;
        L.last = P;
    } else {
        L.last->next = P;
        L.last = P;
    }
}

void insertFirstPendonor(ListPendonor &L, adrPendonor P) {
    if (L.first == Nil) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertFirstDonasi(ListDonasi &L, adrDonasi P) {
    P->next = L.first;
    L.first = P;
}

void insertAfterDonasi(ListDonasi &L, adrDonasi P, adrDonasi Prec) {
    P->next = Prec->next;
    Prec->next = P;
}

void delFirstKegiatan(ListKegiatan &L, adrKegiatan &P) {
    P = L.first;
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.first = P->next;
        P->next = Nil;
    }
}

void delLastKegiatan(ListKegiatan &L, adrKegiatan &P) {
    P = L.last;
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        adrKegiatan Q = findBeforeKegiatan(L, P);
        Q->next = Nil;
        L.last = Q;
    }
}

void delAfterKegiatan(ListKegiatan &L, adrKegiatan &P, adrKegiatan Prec) {
    P = Prec->next;
    if (P == L.last) {
        L.last = Prec;
    }
    Prec->next = P->next;
    P->next = Nil;
}

void delFirstPendonor(ListPendonor &L, adrPendonor &P) {
    P = L.first;
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.first = P->next;
        L.first->prev = Nil;
        P->next = Nil;
    }
}

void delLastPendonor(ListPendonor &L, adrPendonor &P) {
    P = L.last;
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.last = P->prev;
        L.last->next = Nil;
        P->prev = Nil;
    }
}

void delAfterPendonor(ListPendonor &L, adrPendonor &P, adrPendonor Prec) {
    P = Prec->next;
    if (P == L.last) {
        delLastPendonor(L, P);
    } else {
        Prec->next = P->next;
        P->next->prev = Prec;
        P->next = Nil;
        P->prev = Nil;
    }
}

void delFirstDonasi(ListDonasi &L, adrDonasi &P) {
    P = L.first;
    L.first = P->next;
    P->next = Nil;
}

void delAfterDonasi(ListDonasi &L, adrDonasi &P, adrDonasi Prec) {
    P = Prec->next;
    Prec->next = P->next;
    P->next = Nil;
}

adrKegiatan findElmKegiatan(ListKegiatan L, string kode) {
    adrKegiatan P = L.first;
    while (P != Nil && P->info.kode != kode) {
        P = P->next;
    }
    return P;
}

adrPendonor findElmPendonor(ListPendonor L, string id) {
    adrPendonor P = L.first;
    while (P != Nil && P->info.id != id) {
        P = P->next;
    }
    return P;
}

adrDonasi findElmDonasi(ListDonasi L, adrKegiatan K, adrPendonor P) {
    adrDonasi D = L.first;
    while (D != Nil && (D->parent != K || D->child != P)) {
        D = D->next;
    }
    return D;
}

adrKegiatan findBeforeKegiatan(ListKegiatan L, adrKegiatan P) {
    adrKegiatan Q = Nil;
    if (L.first != P) {
        Q = L.first;
        while (Q->next != P) {
            Q = Q->next;
        }
    }
    return Q;
}

adrDonasi findBeforeDonasi(ListDonasi L, adrDonasi P) {
    adrDonasi Q = Nil;
    if (L.first != P) {
        Q = L.first;
        while (Q->next != P) {
            Q = Q->next;
        }
    }
    return Q;
}

adrDonasi findPrecDonasi(ListDonasi L, adrKegiatan K) {
    adrDonasi D = L.first;
    adrDonasi prec = Nil;
    adrDonasi akhir = Nil;
    while (D != Nil) {
        if (D->parent == K) {
            prec = D;
        }
        akhir = D;
        D = D->next;
    }
    if (prec == Nil) {
        prec = akhir;
    }
    return prec;
}

bool isBerelasi(ListDonasi L, adrKegiatan K, adrPendonor P) {
    return findElmDonasi(L, K, P) != Nil;
}

void deleteDonasi(ListDonasi &L, adrDonasi D) {
    adrDonasi P;
    adrDonasi Prec = findBeforeDonasi(L, D);
    if (Prec == Nil) {
        delFirstDonasi(L, P);
    } else {
        delAfterDonasi(L, P, Prec);
    }
    dealokasiDonasi(P);
}

void deleteKegiatan(ListKegiatan &LK, ListDonasi &LD, adrKegiatan K) {
    adrKegiatan P;
    adrDonasi D = LD.first;
    while (D != Nil) {
        adrDonasi berikut = D->next;
        if (D->parent == K) {
            deleteDonasi(LD, D);
        }
        D = berikut;
    }
    if (K == LK.first) {
        delFirstKegiatan(LK, P);
    } else if (K == LK.last) {
        delLastKegiatan(LK, P);
    } else {
        delAfterKegiatan(LK, P, findBeforeKegiatan(LK, K));
    }
    dealokasiKegiatan(P);
}

void deletePendonor(ListPendonor &LP, ListDonasi &LD, adrPendonor P) {
    adrPendonor Q;
    adrDonasi D = LD.first;
    while (D != Nil) {
        adrDonasi berikut = D->next;
        if (D->child == P) {
            deleteDonasi(LD, D);
        }
        D = berikut;
    }
    if (P == LP.first) {
        delFirstPendonor(LP, Q);
    } else if (P == LP.last) {
        delLastPendonor(LP, Q);
    } else {
        delAfterPendonor(LP, Q, P->prev);
    }
    dealokasiPendonor(Q);
}

int hitungPendonorKegiatan(ListDonasi L, adrKegiatan K) {
    int n = 0;
    adrDonasi D = L.first;
    while (D != Nil) {
        if (D->parent == K) {
            n++;
        }
        D = D->next;
    }
    return n;
}

int hitungKegiatanPendonor(ListDonasi L, adrPendonor P) {
    int n = 0;
    adrDonasi D = L.first;
    while (D != Nil) {
        if (D->child == P) {
            n++;
        }
        D = D->next;
    }
    return n;
}

void printInfoKegiatan(adrKegiatan K) {
    cout << K->info.kode << " | " << K->info.lokasi << " | " << K->info.tanggal
         << " | target " << K->info.targetKantong << " kantong" << endl;
}

void printInfoPendonor(adrPendonor P) {
    cout << P->info.id << " | " << P->info.nama << " | " << P->info.golDarah << P->info.rhesus << " | ";
    if (P->info.tglDonorTerakhir == 0) {
        cout << "belum pernah donor" << endl;
    } else {
        cout << "donor terakhir " << P->info.tglDonorTerakhir << endl;
    }
}

void printRelasiKegiatan(ListDonasi L, adrKegiatan K) {
    int n = 0;
    adrDonasi D = L.first;
    while (D != Nil) {
        if (D->parent == K) {
            cout << "    - " << D->child->info.id << " | " << D->child->info.nama << " | "
                 << D->child->info.golDarah << D->child->info.rhesus << " | " << D->info.jumlahKantong << " kantong, ";
            if (D->info.skriningLolos) {
                cout << "lolos" << endl;
            } else {
                cout << "tidak lolos" << endl;
            }
            n++;
        }
        D = D->next;
    }
    if (n == 0) {
        cout << "    (belum ada pendonor)" << endl;
    }
}

void printRelasiPendonor(ListDonasi L, adrPendonor P) {
    int n = 0;
    adrDonasi D = L.first;
    while (D != Nil) {
        if (D->child == P) {
            cout << "    - " << D->parent->info.kode << " | " << D->parent->info.lokasi << " | "
                 << D->parent->info.tanggal << " | " << D->info.jumlahKantong << " kantong, ";
            if (D->info.skriningLolos) {
                cout << "lolos" << endl;
            } else {
                cout << "tidak lolos" << endl;
            }
            n++;
        }
        D = D->next;
    }
    if (n == 0) {
        cout << "    (belum pernah mengikuti kegiatan)" << endl;
    }
}

void printKegiatanBesertaPendonor(ListKegiatan LK, ListDonasi LD) {
    adrKegiatan K = LK.first;
    if (K == Nil) {
        cout << "Belum ada data kegiatan." << endl;
    }
    while (K != Nil) {
        printInfoKegiatan(K);
        printRelasiKegiatan(LD, K);
        K = K->next;
    }
}

void printPendonorBesertaKegiatan(ListPendonor LP, ListDonasi LD) {
    adrPendonor P = LP.first;
    if (P == Nil) {
        cout << "Belum ada data pendonor." << endl;
    }
    while (P != Nil) {
        printInfoPendonor(P);
        printRelasiPendonor(LD, P);
        P = P->next;
    }
}
