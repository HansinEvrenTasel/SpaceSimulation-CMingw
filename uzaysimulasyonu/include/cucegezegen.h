/* include/cucegezegen.h */
#ifndef CUCEGEZEGEN_H
#define CUCEGEZEGEN_H

/**
* @file cucegezegen.h
* @description Cuce gezegen yapisini tanimlar
* @assignment Odev 2
* @date 16.05.2025
* @author Hansın Evren Taşel
*/

#include "gezegen.h"

// Cuce gezegen yapisi - Gezegen'den kalitim alir
typedef struct {
    Gezegen temel; // Kalitim icin temel Gezegen yapisini ilk eleman olarak iceriyor
    // Cuce gezegene ozgu ozellikler buraya eklenebilir
} CuceGezegen;

// Cuce gezegen olusturma fonksiyonu
CuceGezegen* cucegezegen_olustur(const char* adi, int gunSaatSayisi, const char* baslangicTarihi);

// Bellek serbest birakma
void cucegezegen_serbest_birak(CuceGezegen* gezegen);

// Zaman ilerletme - Cuce gezegene ozgu implementasyon
void cucegezegen_zaman_ilerlet(Gezegen* gezegen, int saatSayisi);

// Yaslanma orani hesaplama - Cuce gezegen icin 0.01
double cucegezegen_yaslanma_orani_hesapla(Gezegen* gezegen);

#endif /* CUCEGEZEGEN_H */