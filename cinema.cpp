#include "cinema.h"

void createListFilm(ListFilm &L)
{
    L.first = NULL;
    L.last = NULL;
}

bool isEmptyFilm(ListFilm L)
{
    return L.first == NULL;
}

bool isEmptyBangku(adrFilm p)
{
    return p->bangkuPertama == NULL;
}

adrFilm createElemenFilm(string judul, int durasi)
{
    adrFilm p = new elemenFilm;
    p->info.judul = judul;
    p->info.durasi = durasi;
    p->next = NULL;
    p->prev = NULL;
    p->bangkuPertama = NULL;
    p->bangkuTerakhir = NULL;
    return p;
}

adrFilm searchFilm(ListFilm L, string judul)
{
    adrFilm p = L.first;
    while (p != NULL)
    {
        if (p->info.judul == judul)
        {
            return p;
        }
        p = p->next;
    }
    return NULL;
}

bool addFilm(ListFilm &L, adrFilm p)
{
    if (p == NULL)
    {
        return false;
    }
    if (searchFilm(L, p->info.judul) != NULL)
    {
        cout << "Film dengan judul \"" << p->info.judul << "\" sudah ada." << endl;
        return false;
    }
    if (isEmptyFilm(L))
    {
        L.first = p;
        L.last = p;
    }
    else
    {
        p->prev = L.last;
        L.last->next = p;
        L.last = p;
    }
    return true;
}

void deleteFilm(ListFilm &L, adrFilm p)
{
    if (isEmptyFilm(L))
    {
        cout << "List film kosong." << endl;
        return;
    }
    if (p == NULL)
    {
        cout << "Film tidak ditemukan." << endl;
        return;
    }

    while (p->bangkuPertama != NULL)
    {
        deleteBangku(p, p->bangkuPertama);
    }

    if (p == L.first && p == L.last)
    {
        L.first = NULL;
        L.last = NULL;
    }
    else if (p == L.first)
    {
        L.first = p->next;
        L.first->prev = NULL;
    }
    else if (p == L.last)
    {
        L.last = p->prev;
        L.last->next = NULL;
    }
    else
    {
        p->prev->next = p->next;
        p->next->prev = p->prev;
    }
    p->next = NULL;
    p->prev = NULL;
    delete p;
}

void printFilm(ListFilm L)
{
    if (isEmptyFilm(L))
    {
        cout << "Belum ada film." << endl;
        return;
    }
    int no = 1;
    adrFilm p = L.first;
    while (p != NULL)
    {
        cout << no << ". " << p->info.judul << " (" << p->info.durasi << " menit)" << endl;
        no++;
        p = p->next;
    }
}

// urutkan judul film A-Z, daftar bangku ikut ditukar
void sortFilm(ListFilm &L)
{
    for (adrFilm a = L.first; a != NULL; a = a->next)
    {
        for (adrFilm b = a->next; b != NULL; b = b->next)
        {
            if (b->info.judul < a->info.judul)
            {
                swap(a->info, b->info);
                swap(a->bangkuPertama, b->bangkuPertama);
                swap(a->bangkuTerakhir, b->bangkuTerakhir);
            }
        }
    }
}

adrBangku createElemenBangku(string posisiBangku, string namaPenonton)
{
    adrBangku q = new elemenBangku;
    q->info.posisiBangku = posisiBangku;
    q->info.namaPenonton = namaPenonton;
    q->next = NULL;
    q->prev = NULL;
    return q;
}

adrBangku searchBangku(adrFilm p, string posisiBangku)
{
    if (p == NULL)
    {
        return NULL;
    }
    adrBangku q = p->bangkuPertama;
    while (q != NULL)
    {
        if (q->info.posisiBangku == posisiBangku)
        {
            return q;
        }
        q = q->next;
    }
    return NULL;
}

bool addBangku(adrFilm p, adrBangku q)
{
    if (p == NULL || q == NULL)
    {
        return false;
    }
    if (searchBangku(p, q->info.posisiBangku) != NULL)
    {
        cout << "Bangku " << q->info.posisiBangku << " sudah terisi pada film ini." << endl;
        return false;
    }
    if (isEmptyBangku(p))
    {
        p->bangkuPertama = q;
        p->bangkuTerakhir = q;
    }
    else
    {
        q->prev = p->bangkuTerakhir;
        p->bangkuTerakhir->next = q;
        p->bangkuTerakhir = q;
    }
    return true;
}

void deleteBangku(adrFilm p, adrBangku q)
{
    if (p == NULL)
    {
        cout << "Film tidak ditemukan." << endl;
        return;
    }
    if (isEmptyBangku(p))
    {
        cout << "Film ini belum memiliki bangku." << endl;
        return;
    }
    if (q == NULL)
    {
        cout << "Bangku tidak ditemukan." << endl;
        return;
    }

    if (q == p->bangkuPertama && q == p->bangkuTerakhir)
    {
        p->bangkuPertama = NULL;
        p->bangkuTerakhir = NULL;
    }
    else if (q == p->bangkuPertama)
    {
        p->bangkuPertama = q->next;
        p->bangkuPertama->prev = NULL;
    }
    else if (q == p->bangkuTerakhir)
    {
        p->bangkuTerakhir = q->prev;
        p->bangkuTerakhir->next = NULL;
    }
    else
    {
        q->prev->next = q->next;
        q->next->prev = q->prev;
    }
    q->next = NULL;
    q->prev = NULL;
    delete q;
}

void printBangku(adrFilm p)
{
    if (p == NULL)
    {
        cout << "Film tidak ditemukan." << endl;
        return;
    }
    if (isEmptyBangku(p))
    {
        cout << "   (belum ada bangku terpesan)" << endl;
        return;
    }
    adrBangku q = p->bangkuPertama;
    while (q != NULL)
    {
        cout << "   - Bangku " << q->info.posisiBangku << " : " << q->info.namaPenonton << endl;
        q = q->next;
    }
}

void printAll(ListFilm L)
{
    if (isEmptyFilm(L))
    {
        cout << "Belum ada data film." << endl;
        return;
    }
    int no = 1;
    adrFilm p = L.first;
    while (p != NULL)
    {
        cout << no << ". " << p->info.judul << " (" << p->info.durasi << " menit)"
             << " - " << countBangku(p) << " bangku terpesan" << endl;
        printBangku(p);
        no++;
        p = p->next;
    }
}

int countBangku(adrFilm p)
{
    int n = 0;
    if (p == NULL)
    {
        return 0;
    }
    adrBangku q = p->bangkuPertama;
    while (q != NULL)
    {
        n++;
        q = q->next;
    }
    return n;
}

void tambahFilmContoh(ListFilm &L, string judul, int durasi)
{
    adrFilm p = createElemenFilm(judul, durasi);
    if (!addFilm(L, p))
    {
        delete p;
    }
}

void tambahBangkuContoh(ListFilm &L, string judul, string posisi, string nama)
{
    adrFilm p = searchFilm(L, judul);
    if (p != NULL)
    {
        adrBangku q = createElemenBangku(posisi, nama);
        if (!addBangku(p, q))
        {
            delete q;
        }
    }
}

void muatDataContoh(ListFilm &L)
{
    tambahFilmContoh(L, "Petualangan Senja", 120);
    tambahFilmContoh(L, "Misteri Rumah Tua", 105);
    tambahFilmContoh(L, "Komedi Kampus", 95);
    tambahBangkuContoh(L, "Petualangan Senja", "A1", "Budi");
    tambahBangkuContoh(L, "Petualangan Senja", "A2", "Sari");
    tambahBangkuContoh(L, "Petualangan Senja", "A3", "Tono");
    tambahBangkuContoh(L, "Misteri Rumah Tua", "B5", "Andi");
    tambahBangkuContoh(L, "Misteri Rumah Tua", "B6", "Dewi");
    cout << "Data contoh dimuat (3 film, 5 bangku)." << endl;
}

void tampilMenu()
{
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
    cout << "12. Urutkan film" << endl;
    cout << "13. Update nama penonton" << endl;
    cout << "0.  Keluar" << endl;
    cout << "Pilih menu: ";
}
