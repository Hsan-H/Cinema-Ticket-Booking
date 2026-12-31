#ifndef CINEMA_H
#define CINEMA_H

#include <iostream>
#include <string>

using namespace std;

typedef struct elemenFilm *adrFilm;
typedef struct elemenBangku *adrBangku;

struct film
{
    string judul;
    int durasi;
};

struct bangku
{
    string posisiBangku;
    string namaPenonton;
};

struct elemenBangku
{
    bangku info;
    adrBangku next;
    adrBangku prev;
};

struct elemenFilm
{
    film info;
    adrFilm next;
    adrFilm prev;
    adrBangku bangkuPertama;
    adrBangku bangkuTerakhir;
};

struct ListFilm
{
    adrFilm first;
    adrFilm last;
};

void createListFilm(ListFilm &L);
bool isEmptyFilm(ListFilm L);
bool isEmptyBangku(adrFilm p);
adrFilm createElemenFilm(string judul, int durasi);
bool addFilm(ListFilm &L, adrFilm p);
void deleteFilm(ListFilm &L, adrFilm p);
adrFilm searchFilm(ListFilm L, string judul);
void printFilm(ListFilm L);
void sortFilm(ListFilm &L);
adrBangku createElemenBangku(string posisiBangku, string namaPenonton);
bool addBangku(adrFilm p, adrBangku q);
void deleteBangku(adrFilm p, adrBangku q);
adrBangku searchBangku(adrFilm p, string posisiBangku);
void printBangku(adrFilm p);
void printAll(ListFilm L);
int countBangku(adrFilm p);
void tambahFilmContoh(ListFilm &L, string judul, int durasi);
void tambahBangkuContoh(ListFilm &L, string judul, string posisi, string nama);
void muatDataContoh(ListFilm &L);
void tampilMenu();

#endif
