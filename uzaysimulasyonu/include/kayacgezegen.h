/* include/kayacgezegen.h */
#ifndef KAYACGEZEGEN_H
#define KAYACGEZEGEN_H

/**
* @file kayacgezegen.h
* @description Kayac gezegen yapisini tanimlar
* @assignment Odev 2
* @date 16.05.2025
* @author Hansın Evren Taşel
*/

#include "gezegen.h"

// Kayac gezegen yapisi - Gezegen'den kalitim alir
typedef struct {
    Gezegen temel; // Kalitim icin temel Gezegen yapisini ilk eleman olarak iceriyor
    // Kayac gezegene ozgu ozellikler buraya eklenebilir
} KayacGezegen;

// Kayac gezegen olusturma fonksiyonu
KayacGezegen* kayacgezegen_olustur(const char* adi, int gunSaatSayisi, const char* baslangicTarihi);

// Bellek serbest birakma
void kayacgezegen_serbest_birak(KayacGezegen* gezegen);

// Zaman ilerletme - Kayac gezegene ozgu implementasyon
void kayacgezegen_zaman_ilerlet(Gezegen* gezegen, int saatSayisi);

// Yaslanma orani hesaplama - Kayac gezegen icin 1.0
double kayacgezegen_yaslanma_orani_hesapla(Gezegen* gezegen);

#endif /* KAYACGEZEGEN_H */