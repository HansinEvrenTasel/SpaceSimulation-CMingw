/* include/gezegen.h */
#ifndef GEZEGEN_H
#define GEZEGEN_H

/**
* @file gezegen.h
* @description Gezegen soyut yapisini ve türeyen gezegen türlerinin ortak ozelliklerini tanimlar
* @assignment Odev 2
* @date 16.05.2025
* @author Hansın Evren Taşel
*/

#include "zaman.h"
#include "uzayaraci.h"

// Gezegen turleri icin sabitler
typedef enum {
    GEZEGEN_KAYAC = 0,        // Yaslanma orani: 1.0
    GEZEGEN_GAZ_DEVI = 1,     // Yaslanma orani: 0.1
    GEZEGEN_BUZ_DEVI = 2,     // Yaslanma orani: 0.5
    GEZEGEN_CUCE = 3          // Yaslanma orani: 0.01
} GezegenTuru;

// İleri tanim
struct Gezegen;

// Fonksiyon isaretcileri (function pointers) - polimorfizm benzetimi icin
typedef void (*ZamanIlerletFonksiyonu)(struct Gezegen* gezegen, int saatSayisi);
typedef double (*YaslanmaOraniHesaplaFonksiyonu)(struct Gezegen* gezegen);
typedef void (*GezegenSerbetBirakFonksiyonu)(struct Gezegen* gezegen);

// Soyut gezegen yapisi - C'de inheritance (kalitim) benzetimi
typedef struct Gezegen {
    GezegenTuru tur;
    char* adi;
    int gunSaatSayisi;
    Zaman* mevcutZaman;
    UzayAraci** bekleyenAraclar;   // Dinamik dizi
    int bekleyenAracSayisi;
    int bekleyenAracKapasite;
    char** varisYapanAraclar;      // Dinamik dizi
    int varisYapanAracSayisi;
    int varisYapanAracKapasite;
    
    // Sanal fonksiyonlar (virtual functions) - polimorfizm benzetimi icin
    ZamanIlerletFonksiyonu zamanIlerlet;
    YaslanmaOraniHesaplaFonksiyonu yaslanmaOraniHesapla;
    GezegenSerbetBirakFonksiyonu serbetBirak;
} Gezegen;

// Gezegen temel yapici fonksiyon (constructor) - alt turler tarafindan cagirilir
void gezegen_temel_olustur(Gezegen* gezegen, GezegenTuru tur, const char* adi, 
                          int gunSaatSayisi, const char* baslangicTarihi);

// Gezegen temel boslastici fonksiyon - alt türler tarafindan cagirilir
void gezegen_temel_serbest_birak(Gezegen* gezegen);

// Arac ekleme fonksiyonu - tum gezegen turleri icin ortak
void gezegen_arac_ekle(Gezegen* gezegen, UzayAraci* arac);

// Varis yapan araci kaydetme - tum gezegen turleri icin ortak
void gezegen_arac_varis_yapti(Gezegen* gezegen, UzayAraci* arac);

// Hareket edecek araclari kontrol etme - tum gezegen turleri icin ortak
// Donus: Hareket eden araclarin listesi (dinamik dizi)
UzayAraci** gezegen_hareket_edecek_araclari_kontrol_et(Gezegen* gezegen, int* aracSayisi);

// Gezegendeki toplam nufusu hesaplama - tum gezegen turleri icin ortak
int gezegen_toplam_nufus_hesapla(Gezegen* gezegen, UzayAraci** tumAraclar, int aracSayisi);

#endif /* GEZEGEN_H */