/* include/uzayaraci.h */
#ifndef UZAYARACI_H
#define UZAYARACI_H

/**
* @file uzayaraci.h
* @description Uzay araci yapisini ve ilgili fonksiyonlari tanimlar
* @assignment Odev 2
* @date 14.05.2025
* @author Hansın Evren Taşel
*/

#include "kisi.h"
#include "zaman.h"

// Durum sabitleri
#define DURUM_BEKLIYOR "Bekliyor"
#define DURUM_YOLDA "Yolda"
#define DURUM_VARDI "Vardi"
#define DURUM_IMHA "IMHA"

typedef struct {
    char* aracAdi;
    char* cikisGezegeni;
    char* varisGezegeni;
    char* cikisTarihi;
    int mesafe;           // Saat cinsinden mesafe
    char* durum;          // Aracin durumu: "Bekliyor", "Yolda", "Vardi", "IMHA"
    int hedefeKalanSaat;
    char* hedefeVarisZamani;
    Kisi** yolcular;      // Kisi pointer dizisi
    int yolcuSayisi;
    int yolcuKapasite;    // Dinamik dizi icin
} UzayAraci;

// UzayAraci olusturma fonksiyonu
UzayAraci* uzayaraci_olustur(const char* aracAdi, const char* cikisGezegeni, 
                            const char* varisGezegeni, const char* cikisTarihi, 
                            int mesafe);

// Araca yolcu ekleme
void uzayaraci_yolcu_ekle(UzayAraci* arac, Kisi* kisi);

// Araç icin bellek serbest birakma
void uzayaraci_serbest_birak(UzayAraci* arac);

// Aractaki yolcularin omrunu azaltma ve hayatta kalanlari sayma
int uzayaraci_yolcu_omur_azalt(UzayAraci* arac, int saatSayisi, double yaslanmaOrani);

// Araci hareket ettirme (seyahate baslama)
void uzayaraci_hareket_ettir(UzayAraci* arac, Zaman* gezegenTarih, int gezegenGunUzunlugu);

// Yoldaki araci ilerletme ve varis kontrolu
// Donus: 1: varis yapti, 0: henuz varmadi
int uzayaraci_saati_ilerlet(UzayAraci* arac, int saatSayisi);

// Hayattaki yolcu sayisini hesaplama
int uzayaraci_hayatta_yolcu_sayisi(const UzayAraci* arac);

#endif /* UZAYARACI_H */