/* include/gazdevigezegen.h */
#ifndef GAZDEVIGEZEGEN_H
#define GAZDEVIGEZEGEN_H

/**
* @file gazdevigezegen.h
* @description Gaz devi gezegen yapisini tanimlar
* @assignment Odev 2
* @date 16.05.2025
* @author Hansın Evren Taşel
*/

#include "gezegen.h"

// Gaz Devi gezegen yapisi - Gezegen'den kalitim alir
typedef struct {
    Gezegen temel; // Kalitim icin temel Gezegen yapisini ilk eleman olarak iceriyor
    // Gaz devi gezegene ozgu ozellikler buraya eklenebilir
} GazDeviGezegen;

// Gaz devi gezegen olusturma fonksiyonu
GazDeviGezegen* gazdevigezegen_olustur(const char* adi, int gunSaatSayisi, const char* baslangicTarihi);

// Bellek serbest birakma
void gazdevigezegen_serbest_birak(GazDeviGezegen* gezegen);

// Zaman ilerletme - Gaz devi gezegene ozgu implementasyon
void gazdevigezegen_zaman_ilerlet(Gezegen* gezegen, int saatSayisi);

// Yaslanma orani hesaplama - Gaz devi gezegen icin 0.1
double gazdevigezegen_yaslanma_orani_hesapla(Gezegen* gezegen);

#endif /* GAZDEVIGEZEGEN_H */