/* src/kisi.c */
#include "../include/kisi.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/**
* @file kisi.c
* @description Kisi yapisi ve ilgili fonksiyonlarin uygulamalari
* @assignment Odev 2
* @date 18.05.2025
* @author Hansın Evren Taşel
*/

Kisi* kisi_olustur(const char* isim, int yas, int kalanOmur, const char* uzayAraciAdi) {
    Kisi* yeniKisi = (Kisi*)malloc(sizeof(Kisi));
    if (!yeniKisi) {
        fprintf(stderr, "Bellek ayrilamadi: kisi_olustur\n");
        return NULL;
    }
    
    // String kopyalama işlemleri
    yeniKisi->isim = (char*)malloc(strlen(isim) + 1);
    if (!yeniKisi->isim) {
        fprintf(stderr, "Bellek ayrilamadi: kisi_olustur (isim)\n");
        free(yeniKisi);
        return NULL;
    }
    strcpy(yeniKisi->isim, isim);
    
    yeniKisi->bulunduguUzayAraciAdi = (char*)malloc(strlen(uzayAraciAdi) + 1);
    if (!yeniKisi->bulunduguUzayAraciAdi) {
        fprintf(stderr, "Bellek ayrilamadi: kisi_olustur (uzayAraciAdi)\n");
        free(yeniKisi->isim);
        free(yeniKisi);
        return NULL;
    }
    strcpy(yeniKisi->bulunduguUzayAraciAdi, uzayAraciAdi);
    
    // Diğer özellikleri atama
    yeniKisi->yas = yas;
    yeniKisi->kalanOmur = kalanOmur;
    yeniKisi->hayattaMi = 1; // Başlangıçta hayatta
    
    return yeniKisi;
}

void kisi_serbest_birak(Kisi* kisi) {
    if (kisi) {
        if (kisi->isim) free(kisi->isim);
        if (kisi->bulunduguUzayAraciAdi) free(kisi->bulunduguUzayAraciAdi);
        free(kisi);
    }
}

int kisi_omur_azalt(Kisi* kisi, int saatSayisi) {
    if (!kisi || !kisi->hayattaMi) return 0;
    
    kisi->kalanOmur -= saatSayisi;
    
    // Kalan ömür 0 veya daha az ise kişi ölmüş demektir
    if (kisi->kalanOmur <= 0) {
        kisi->kalanOmur = 0; // Negatif değer olmasını önle
        kisi->hayattaMi = 0;
        return 0; // Kişi artık hayatta değil
    }
    
    return 1; // Kişi hala hayatta
}

void kisi_uzay_araci_degistir(Kisi* kisi, const char* yeniUzayAraciAdi) {
    if (!kisi || !yeniUzayAraciAdi) return;
    
    // Eski araç adını serbest bırak
    if (kisi->bulunduguUzayAraciAdi) free(kisi->bulunduguUzayAraciAdi);
    
    // Yeni araç adını ata
    kisi->bulunduguUzayAraciAdi = (char*)malloc(strlen(yeniUzayAraciAdi) + 1);
    if (!kisi->bulunduguUzayAraciAdi) {
        fprintf(stderr, "Bellek ayrilamadi: kisi_uzay_araci_degistir\n");
        return;
    }
    strcpy(kisi->bulunduguUzayAraciAdi, yeniUzayAraciAdi);
}

int kisi_hayatta_mi(const Kisi* kisi) {
    return kisi ? kisi->hayattaMi : 0;
}