#include "cinema.h"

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
    cout << "0.  Keluar" << endl;
    cout << "Pilih menu: ";
}

int main()
{
    ListFilm L;
    createListFilm(L);

    int pilih;
    string judul, posisi, nama;
    int durasi;
    adrFilm p;
    adrBangku q;

    do
    {
        tampilMenu();
        cin >> pilih;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            pilih = -1;
        }
        else
        {
            cin.ignore(1000, '\n');
        }

        if (pilih == 1)
        {
            cout << "Judul film     : ";
            getline(cin, judul);
            cout << "Durasi (menit) : ";
            cin >> durasi;
            while (cin.fail() || durasi <= 0)
            {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Durasi harus angka lebih dari 0, ulangi: ";
                cin >> durasi;
            }
            cin.ignore(1000, '\n');
            p = createElemenFilm(judul, durasi);
            if (addFilm(L, p))
            {
                cout << "Film berhasil ditambahkan." << endl;
            }
            else
            {
                delete p;
            }
        }
        else if (pilih == 2)
        {
            cout << "Judul film yang dicari: ";
            getline(cin, judul);
            p = searchFilm(L, judul);
            if (p == NULL)
            {
                cout << "Film tidak ditemukan." << endl;
            }
            else
            {
                cout << "Ditemukan: " << p->info.judul << " (" << p->info.durasi << " menit), "
                     << countBangku(p) << " bangku terpesan." << endl;
            }
        }
        else if (pilih == 3)
        {
            printFilm(L);
        }
        else if (pilih == 4)
        {
            if (isEmptyFilm(L))
            {
                cout << "List film kosong." << endl;
            }
            else
            {
                cout << "Judul film yang dihapus: ";
                getline(cin, judul);
                p = searchFilm(L, judul);
                if (p == NULL)
                {
                    cout << "Film tidak ditemukan." << endl;
                }
                else
                {
                    deleteFilm(L, p);
                    cout << "Film beserta bangkunya berhasil dihapus." << endl;
                }
            }
        }
        else if (pilih == 5)
        {
            if (isEmptyFilm(L))
            {
                cout << "Belum ada film. Tambahkan film terlebih dahulu." << endl;
            }
            else
            {
                cout << "Judul film     : ";
                getline(cin, judul);
                p = searchFilm(L, judul);
                if (p == NULL)
                {
                    cout << "Film tidak ditemukan." << endl;
                }
                else
                {
                    cout << "Posisi bangku  : ";
                    getline(cin, posisi);
                    cout << "Nama penonton  : ";
                    getline(cin, nama);
                    q = createElemenBangku(posisi, nama);
                    if (addBangku(p, q))
                    {
                        cout << "Bangku berhasil ditambahkan." << endl;
                    }
                    else
                    {
                        delete q;
                    }
                }
            }
        }
        else if (pilih == 6)
        {
            cout << "Judul film     : ";
            getline(cin, judul);
            p = searchFilm(L, judul);
            if (p == NULL)
            {
                cout << "Film tidak ditemukan." << endl;
            }
            else if (isEmptyBangku(p))
            {
                cout << "Film ini belum memiliki bangku." << endl;
            }
            else
            {
                cout << "Posisi bangku  : ";
                getline(cin, posisi);
                q = searchBangku(p, posisi);
                if (q == NULL)
                {
                    cout << "Bangku tidak ditemukan." << endl;
                }
                else
                {
                    cout << "Bangku " << q->info.posisiBangku << " dipesan oleh "
                         << q->info.namaPenonton << "." << endl;
                }
            }
        }
        else if (pilih == 7)
        {
            cout << "Judul film     : ";
            getline(cin, judul);
            p = searchFilm(L, judul);
            if (p == NULL)
            {
                cout << "Film tidak ditemukan." << endl;
            }
            else
            {
                cout << p->info.judul << ":" << endl;
                printBangku(p);
            }
        }
        else if (pilih == 8)
        {
            cout << "Judul film     : ";
            getline(cin, judul);
            p = searchFilm(L, judul);
            if (p == NULL)
            {
                cout << "Film tidak ditemukan." << endl;
            }
            else if (isEmptyBangku(p))
            {
                cout << "Film ini belum memiliki bangku." << endl;
            }
            else
            {
                cout << "Posisi bangku yang dihapus: ";
                getline(cin, posisi);
                q = searchBangku(p, posisi);
                if (q == NULL)
                {
                    cout << "Bangku tidak ditemukan." << endl;
                }
                else
                {
                    deleteBangku(p, q);
                    cout << "Bangku berhasil dihapus." << endl;
                }
            }
        }
        else if (pilih == 9)
        {
            printAll(L);
        }
        else if (pilih == 10)
        {
            cout << "Judul film     : ";
            getline(cin, judul);
            p = searchFilm(L, judul);
            if (p == NULL)
            {
                cout << "Film tidak ditemukan." << endl;
            }
            else
            {
                cout << countBangku(p) << " bangku terpesan pada \"" << p->info.judul << "\"." << endl;
            }
        }
        else if (pilih == 11)
        {
            muatDataContoh(L);
        }
        else if (pilih == 0)
        {
            cout << "Program selesai." << endl;
        }
        else
        {
            cout << "Menu tidak tersedia." << endl;
        }
    } while (pilih != 0);

    // bebaskan semua memori sebelum keluar
    while (!isEmptyFilm(L))
    {
        deleteFilm(L, L.first);
    }
    return 0;
}
