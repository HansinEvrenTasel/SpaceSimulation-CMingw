/* include/dosyaokuma.h */
#ifndef DOSYAOKUMA_H
#define DOSYAOKUMA_H

/**
* @file dosyaokuma.h
* @description Dosya okuma islemlerini yoneten fonksiyonlar
* @assignment Odev 2
* @date 15.05.2025
* @author Hansın Evren Taşel
*/

#include "gezegen.h"
#include "kayacgezegen.h"
#include "gazdevigezegen.h"
#include "buzdevigezegen.h"
#include "cucegezegen.h"
#include "uzayaraci.h"
#include "kisi.h"

typedef struct {
    Gezegen** gezegenler;
    int gezegenSayisi;
    UzayAraci** araclar;
    int aracSayisi;
    Kisi** kisiler;
    int kisiSayisi;
} SimulasyonVerileri;

// Gezegenler.txt dosyasindan gezegen verilerini okuma
Gezegen** dosya_gezegenler_oku(const char* dosyaYolu, int* gezegenSayisi);

// Araclar.txt dosyasindan arac verilerini okuma
UzayAraci** dosya_araclar_oku(const char* dosyaYolu, int* aracSayisi);

// Kisiler.txt dosyasindan kisi verilerini okuma ve araclara ekleme
Kisi** dosya_kisiler_oku(const char* dosyaYolu, int* kisiSayisi, UzayAraci** araclar, int aracSayisi);

// Tum dosyalari okuma ve simulasyon verilerini hazirlama
SimulasyonVerileri* dosya_tum_dosyalari_oku(const char* gezegenlerDosyaYolu, const char* araclarDosyaYolu, const char* kisilerDosyaYolu);

// Simulasyon verileri icin bellek serbest birakma
void simulasyon_verileri_serbest_birak(SimulasyonVerileri* veriler);

#endif /* DOSYAOKUMA_H */