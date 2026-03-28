/* include/simulasyon.h */
#ifndef SIMULASYON_H
#define SIMULASYON_H

/**
* @file simulasyon.h
* @description Simulasyon islemlerini yoneten fonksiyonlar
* @assignment Odev 2
* @date 17.05.2025
* @author Hansın Evren Taşel
*/

#include "dosyaokuma.h"

typedef struct {
    Gezegen** gezegenler;
    int gezegenSayisi;
    UzayAraci** araclar;
    int aracSayisi;
    UzayAraci** yoldakiAraclar;
    int yoldakiAracSayisi;
    int yoldakiAracKapasite;
    int simulasyonBittiMi;
    int simulasyonSaati;
    
    
    // Hiz ayarlari
    int simulasyonHizi;
    int ekranGuncellemeFrekansi;
    int beklemeZamani;
    
    // Hizli erisim icin hash/lookup tablolari
    void* gezegenlerMap;  // void* kullanarak generic bir yapi sagliyoruz
    void* araclarMap;
} Simulasyon;

// Simulasyon olusturma
Simulasyon* simulasyon_olustur(const char* gezegenlerDosyaYolu, const char* araclarDosyaYolu, const char* kisilerDosyaYolu);

// Simulasyon temizleme/serbest birakma
void simulasyon_serbest_birak(Simulasyon* simulasyon);

// Simulasyon hiz ayarlari
void simulasyon_hizini_ayarla(Simulasyon* simulasyon, int hiz);
void simulasyon_ekran_guncelleme_frekansi_ayarla(Simulasyon* simulasyon, int frekans);
void simulasyon_bekleme_zamani_ayarla(Simulasyon* simulasyon, int beklemeZamani);

// Mevcut durumu ekrana yazdirma
void simulasyon_durum_goster(Simulasyon* simulasyon);

// Simulasyonu belirtilen saat kadar ilerletme
void simulasyon_saatleri_ilerlet(Simulasyon* simulasyon, int saatSayisi);

// Tum araclarin varilip varilmadigini kontrol etme
int simulasyon_tum_araclar_varildi_mi(Simulasyon* simulasyon);

// Simulasyonu calistirma - ana dongu
void simulasyon_calistir(Simulasyon* simulasyon);

#endif /* SIMULASYON_H */