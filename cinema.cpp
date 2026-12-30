#include "cinema.h"

void createListFilm(ListFilm &L) {
    L.first = NULL;
    L.last = NULL;
}

bool isEmptyFilm(ListFilm L) {
    return L.first == NULL;
}

bool isEmptyBangku(adrFilm p) {
    return p->bangkuPertama == NULL;
}

adrFilm createElemenFilm(string judul, int durasi) {
    adrFilm p = new elemenFilm;
    p->info.judul = judul;
    p->info.durasi = durasi;
    p->next = NULL;
    p->prev = NULL;
    p->bangkuPertama = NULL;
    return p;
}

adrFilm searchFilm(ListFilm L, string judul) {
    adrFilm p = L.first;
    while (p != NULL) {
        if (p->info.judul == judul) {
            return p;
        }
        p = p->next;
    }
    return NULL;
}

bool addFilm(ListFilm &L, adrFilm p) {
    if (p == NULL) {
        return false;
    }
    if (searchFilm(L, p->info.judul) != NULL) {
        cout << "Film dengan judul \"" << p->info.judul << "\" sudah ada." << endl;
        return false;
    }
    if (isEmptyFilm(L)) {
        L.first = p;
        L.last = p;
    } else {
        p->prev = L.last;
        L.last->next = p;
        L.last = p;
    }
    return true;
}

void deleteFilm(ListFilm &L, adrFilm p) {
    if (isEmptyFilm(L)) {
        cout << "List film kosong." << endl;
        return;
    }
    if (p == NULL) {
        cout << "Film tidak ditemukan." << endl;
        return;
    }

    while (p->bangkuPertama != NULL) {
        deleteBangku(p, p->bangkuPertama);
    }

    if (p == L.first && p == L.last) {
        L.first = NULL;
        L.last = NULL;
    } else if (p == L.first) {
        L.first = p->next;
        L.first->prev = NULL;
    } else if (p == L.last) {
        L.last = p->prev;
        L.last->next = NULL;
    } else {
        p->prev->next = p->next;
        p->next->prev = p->prev;
    }
    p->next = NULL;
    p->prev = NULL;
    delete p;
}

void printFilm(ListFilm L) {
    if (isEmptyFilm(L)) {
        cout << "Belum ada film." << endl;
        return;
    }
    int no = 1;
    adrFilm p = L.first;
    while (p != NULL) {
        cout << no << ". " << p->info.judul << " (" << p->info.durasi << " menit)" << endl;
        no++;
        p = p->next;
    }
}

adrBangku createElemenBangku(string posisiBangku, string namaPenonton) {
    adrBangku q = new elemenBangku;
    q->info.posisiBangku = posisiBangku;
    q->info.namaPenonton = namaPenonton;
    q->next = NULL;
    return q;
}

adrBangku searchBangku(adrFilm p, string posisiBangku) {
    if (p == NULL) {
        return NULL;
    }
    adrBangku q = p->bangkuPertama;
    while (q != NULL) {
        if (q->info.posisiBangku == posisiBangku) {
            return q;
        }
        q = q->next;
    }
    return NULL;
}

bool addBangku(adrFilm p, adrBangku q) {
    if (p == NULL || q == NULL) {
        return false;
    }
    if (!posisiValid(q->info.posisiBangku)) {
        cout << "Posisi bangku tidak valid. Gunakan huruf A-" << char('A' + BARIS - 1)
             << " dan angka 1-" << KOLOM << ", contoh: A1." << endl;
        return false;
    }
    if (searchBangku(p, q->info.posisiBangku) != NULL) {
        cout << "Bangku " << q->info.posisiBangku << " sudah terisi pada film ini." << endl;
        return false;
    }
    if (isEmptyBangku(p)) {
        p->bangkuPertama = q;
    } else {
        adrBangku last = p->bangkuPertama;
        while (last->next != NULL) {
            last = last->next;
        }
        last->next = q;
    }
    return true;
}

void deleteBangku(adrFilm p, adrBangku q) {
    if (p == NULL) {
        cout << "Film tidak ditemukan." << endl;
        return;
    }
    if (isEmptyBangku(p)) {
        cout << "Film ini belum memiliki bangku." << endl;
        return;
    }
    if (q == NULL) {
        cout << "Bangku tidak ditemukan." << endl;
        return;
    }

    if (q == p->bangkuPertama) {
        p->bangkuPertama = q->next;
    } else {
        adrBangku sebelum = p->bangkuPertama;
        while (sebelum != NULL && sebelum->next != q) {
            sebelum = sebelum->next;
        }
        if (sebelum == NULL) {
            cout << "Bangku tidak ditemukan pada film ini." << endl;
            return;
        }
        sebelum->next = q->next;
    }
    q->next = NULL;
    delete q;
}

void printBangku(adrFilm p) {
    if (p == NULL) {
        cout << "Film tidak ditemukan." << endl;
        return;
    }
    if (isEmptyBangku(p)) {
        cout << "   (belum ada bangku terpesan)" << endl;
        return;
    }
    adrBangku q = p->bangkuPertama;
    while (q != NULL) {
        cout << "   - Bangku " << q->info.posisiBangku << " : " << q->info.namaPenonton << endl;
        q = q->next;
    }
}

void printAll(ListFilm L) {
    if (isEmptyFilm(L)) {
        cout << "Belum ada data film." << endl;
        return;
    }
    int no = 1;
    adrFilm p = L.first;
    while (p != NULL) {
        cout << no << ". " << p->info.judul << " (" << p->info.durasi << " menit)"
             << " - " << countBangku(p) << " bangku terpesan" << endl;
        printBangku(p);
        no++;
        p = p->next;
    }
}

int countBangku(adrFilm p) {
    int n = 0;
    if (p == NULL) {
        return 0;
    }
    adrBangku q = p->bangkuPertama;
    while (q != NULL) {
        n++;
        q = q->next;
    }
    return n;
}

void tambahFilmContoh(ListFilm &L, string judul, int durasi) {
    adrFilm p = createElemenFilm(judul, durasi);
    if (!addFilm(L, p)) {
        delete p;
    }
}

void tambahBangkuContoh(ListFilm &L, string judul, string posisi, string nama) {
    adrFilm p = searchFilm(L, judul);
    if (p != NULL) {
        adrBangku q = createElemenBangku(posisi, nama);
        if (!addBangku(p, q)) {
            delete q;
        }
    }
}

void muatDataContoh(ListFilm &L) {
    tambahFilmContoh(L, "Petualangan Senja", 120);
    tambahFilmContoh(L, "Misteri Rumah Tua", 105);
    tambahFilmContoh(L, "Komedi Kampus", 95);
    tambahFilmContoh(L, "Aksi Malam", 110);
    tambahFilmContoh(L, "Drama Hujan", 130);
    tambahBangkuContoh(L, "Petualangan Senja", "C3", "Budi");
    tambahBangkuContoh(L, "Petualangan Senja", "A1", "Sari");
    tambahBangkuContoh(L, "Petualangan Senja", "B5", "Tono");
    tambahBangkuContoh(L, "Petualangan Senja", "A3", "Rina");
    tambahBangkuContoh(L, "Misteri Rumah Tua", "D4", "Andi");
    tambahBangkuContoh(L, "Misteri Rumah Tua", "A2", "Dewi");
    tambahBangkuContoh(L, "Misteri Rumah Tua", "B6", "Fajar");
    tambahBangkuContoh(L, "Aksi Malam", "E8", "Joko");
    tambahBangkuContoh(L, "Aksi Malam", "C1", "Maya");
    cout << "Data contoh dimuat (5 film, 9 bangku)." << endl;
}

void tampilMenu() {
    cout << endl;
    cout << "===== CINEMA TICKET BOOKING =====" << endl;
    cout << "1.  Tambah film" << endl;
    cout << "2.  Cari film" << endl;
    cout << "3.  Tampilkan semua film" << endl;
    cout << "4.  Hapus film" << endl;
    cout << "5.  Tambah bangku pada film" << endl;
    cout << "6.  Cari bangku pada film" << endl;
    cout << "7.  Tampilkan bangku suatu film" << endl;
    cout << "8.  Hapus bangku dari film" << endl;
    cout << "9.  Tampilkan seluruh data (film dan bangku)" << endl;
    cout << "10. Hitung bangku terpesan pada film" << endl;
    cout << "11. Muat data contoh" << endl;
    cout << "12. Ubah data film" << endl;
    cout << "13. Ubah data bangku (pindah bangku / ganti nama)" << endl;
    cout << "14. Urutkan film berdasarkan judul" << endl;
    cout << "15. Cari bangku kosong pada film" << endl;
    cout << "0.  Keluar" << endl;
    cout << "Pilih menu: ";
}

bool posisiValid(string posisi) {
    if (posisi.size() != 2) {
        return false;
    }
    if (posisi[0] < 'A' || posisi[0] >= 'A' + BARIS) {
        return false;
    }
    if (posisi[1] < '1' || posisi[1] > '0' + KOLOM) {
        return false;
    }
    return true;
}

bool updateFilm(ListFilm L, adrFilm p, string judulBaru, int durasiBaru) {
    if (p == NULL) {
        cout << "Film tidak ditemukan." << endl;
        return false;
    }
    adrFilm lain = searchFilm(L, judulBaru);
    if (lain != NULL && lain != p) {
        cout << "Judul \"" << judulBaru << "\" sudah dipakai film lain." << endl;
        return false;
    }
    p->info.judul = judulBaru;
    p->info.durasi = durasiBaru;
    return true;
}

bool updateBangku(adrFilm p, adrBangku q, string posisiBaru, string namaBaru) {
    if (p == NULL || q == NULL) {
        cout << "Film atau bangku tidak ditemukan." << endl;
        return false;
    }
    if (!posisiValid(posisiBaru)) {
        cout << "Posisi bangku tidak valid. Gunakan huruf A-" << char('A' + BARIS - 1)
             << " dan angka 1-" << KOLOM << ", contoh: A1." << endl;
        return false;
    }
    adrBangku lain = searchBangku(p, posisiBaru);
    if (lain != NULL && lain != q) {
        cout << "Bangku " << posisiBaru << " sudah terisi pada film ini." << endl;
        return false;
    }
    q->info.posisiBangku = posisiBaru;
    q->info.namaPenonton = namaBaru;
    return true;
}

// selection sort berdasarkan judul; yang ditukar info beserta penghubung ke bangkunya
void sortFilm(ListFilm &L) {
    adrFilm i = L.first;
    while (i != NULL) {
        adrFilm min = i;
        adrFilm j = i->next;
        while (j != NULL) {
            if (j->info.judul < min->info.judul) {
                min = j;
            }
            j = j->next;
        }
        if (min != i) {
            film tmpInfo = i->info;
            i->info = min->info;
            min->info = tmpInfo;

            adrBangku tmpPertama = i->bangkuPertama;
            i->bangkuPertama = min->bangkuPertama;
            min->bangkuPertama = tmpPertama;
        }
        i = i->next;
    }
}

void printBangkuKosong(adrFilm p) {
    if (p == NULL) {
        cout << "Film tidak ditemukan." << endl;
        return;
    }
    int kapasitas = BARIS * KOLOM;
    cout << "Bangku kosong pada \"" << p->info.judul << "\": "
         << kapasitas - countBangku(p) << " dari " << kapasitas << endl;
    for (int b = 0; b < BARIS; b++) {
        char huruf = 'A' + b;
        bool adaKosong = false;
        cout << "   Baris " << huruf << " :";
        for (int k = 1; k <= KOLOM; k++) {
            string posisi = "";
            posisi += huruf;
            posisi += char('0' + k);
            if (searchBangku(p, posisi) == NULL) {
                cout << " " << posisi;
                adaKosong = true;
            }
        }
        if (!adaKosong) {
            cout << " (penuh)";
        }
        cout << endl;
    }
}