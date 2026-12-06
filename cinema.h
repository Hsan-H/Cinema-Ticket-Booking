#ifndef CINEMA_H
#define CINEMA_H

#include <iostream>
#include <string>

using namespace std;

typedef struct elemenFilm *adrFilm;
typedef struct elemenBangku *adrBangku;

// ===== Info parent dan child =====
struct film
{
    string judul;
    int durasi; // dalam waktu menit
};

struct bangku
{
    string posisiBangku; // contoh: A1, B5
    string namaPenonton;
};

// ===== Elemen child (doubly linked list) =====
struct elemenBangku
{
    bangku info;
    adrBangku next;
    adrBangku prev;
};

// ===== Elemen parent (doubly linked list) =====
struct elemenFilm
{
    film info;
    adrFilm next;
    adrFilm prev;
    adrBangku bangkuPertama;  // penghubung ke list child milik film ini
    adrBangku bangkuTerakhir; // memudahkan penambahan di akhir list child
};

// ===== List utama (parent) =====
struct ListFilm
{
    adrFilm first;
    adrFilm last;
};

// ===== Operasi dasar =====
void createListFilm(ListFilm &L);
bool isEmptyFilm(ListFilm L);
bool isEmptyBangku(adrFilm p);

// ===== Parent: createParent, insertParent, deleteParent, findParent, printParent =====
adrFilm createElemenFilm(string judul, int durasi);
bool addFilm(ListFilm &L, adrFilm p);   // false jika judul sudah ada
void deleteFilm(ListFilm &L, adrFilm p); // ikut menghapus seluruh bangku milik film
adrFilm searchFilm(ListFilm L, string judul);
void printFilm(ListFilm L);

// ===== Child: createChild, insertChild, deleteChild, findChild, printChild =====
adrBangku createElemenBangku(string posisiBangku, string namaPenonton);
bool addBangku(adrFilm p, adrBangku q); // false jika posisi sudah terisi pada film p
void deleteBangku(adrFilm p, adrBangku q);
adrBangku searchBangku(adrFilm p, string posisiBangku);
void printBangku(adrFilm p);

// ===== Menampilkan seluruh struktur dan fitur tambahan =====
void printAll(ListFilm L);
int countBangku(adrFilm p);

#endif
