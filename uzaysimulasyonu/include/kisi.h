/* include/kisi.h */
#ifndef KISI_H
#define KISI_H

/**
* @file kisi.h
* @description Kisi yapisini ve ilgili fonksiyonlari tanimlar
* @assignment Odev 2
* @date 14.05.2025
* @author Hansın Evren Taşel
*/

typedef struct {
    char* isim;
    int yas;
    int kalanOmur;    // Saat cinsinden kalan omur
    char* bulunduguUzayAraciAdi;
    int hayattaMi;    // 1: hayatta, 0: hayatta degil
} Kisi;

// Kisi olusturma fonksiyonu
Kisi* kisi_olustur(const char* isim, int yas, int kalanOmur, const char* uzayAraciAdi);

// Kisi icin bellek serbest birakma
void kisi_serbest_birak(Kisi* kisi);

// Kisinin omrunu azaltma fonksiyonu
// Donus: 1: hayatta, 0: oldu
int kisi_omur_azalt(Kisi* kisi, int saatSayisi);

// Kisinin bulundugu uzay aracini degistirme
void kisi_uzay_araci_degistir(Kisi* kisi, const char* yeniUzayAraciAdi);

// Hayatta mi kontrolu
int kisi_hayatta_mi(const Kisi* kisi);

#endif /* KISI_H */