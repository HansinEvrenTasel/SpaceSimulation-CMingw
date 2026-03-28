/* include/buzdevigezegen.h */
#ifndef BUZDEVIGEZEGEN_H
#define BUZDEVIGEZEGEN_H

/**
* @file buzdevigezegen.h
* @description Buz devi gezegen yapisini tanimlar
* @assignment Odev 2
* @date 16.05.2025
* @author Hansın Evren Taşel
*/

#include "gezegen.h"

// Buz Devi gezegen yapisi - Gezegen'den kalitim alir
typedef struct {
    Gezegen temel; // Kalitim icin temel Gezegen yapisini ilk eleman olarak iceriyor
    // Buz devi gezegene ozgu ozellikler buraya eklenebilir
} BuzDeviGezegen;

// Buz devi gezegen olusturma fonksiyonu
BuzDeviGezegen* buzdevigezegen_olustur(const char* adi, int gunSaatSayisi, const char* baslangicTarihi);

// Bellek serbest birakma
void buzdevigezegen_serbest_birak(BuzDeviGezegen* gezegen);

// Zaman ilerletme - Buz devi gezegene ozgu implementasyon
void buzdevigezegen_zaman_ilerlet(Gezegen* gezegen, int saatSayisi);

// Yaslanma orani hesaplama - Buz devi gezegen icin 0.5
double buzdevigezegen_yaslanma_orani_hesapla(Gezegen* gezegen);

#endif /* BUZDEVIGEZEGEN_H */