/* src/kayacgezegen.c */
#include "../include/kayacgezegen.h"
#include <stdlib.h>
#include <stdio.h>

/**
* @file kayacgezegen.c
* @description Kayac gezegen yapisi ve ilgili fonksiyonlarin uygulamalari
* @assignment Odev 2
* @date 16.05.2025
* @author Hansın Evren Taşel
*/

KayacGezegen* kayacgezegen_olustur(const char* adi, int gunSaatSayisi, const char* baslangicTarihi) {
    KayacGezegen* yeniGezegen = (KayacGezegen*)malloc(sizeof(KayacGezegen));
    if (!yeniGezegen) {
        fprintf(stderr, "Bellek ayrilamadi: kayacgezegen_olustur\n");
        return NULL;
    }
    
    // Temel yapıyı başlat
    gezegen_temel_olustur(&yeniGezegen->temel, GEZEGEN_KAYAC, adi, gunSaatSayisi, baslangicTarihi);
    
    // Sanal fonksiyonları ata (polimorfizm benzetimi)
    yeniGezegen->temel.zamanIlerlet = kayacgezegen_zaman_ilerlet;
    yeniGezegen->temel.yaslanmaOraniHesapla = kayacgezegen_yaslanma_orani_hesapla;
    yeniGezegen->temel.serbetBirak = (GezegenSerbetBirakFonksiyonu)kayacgezegen_serbest_birak;
    
    return yeniGezegen;
}

void kayacgezegen_serbest_birak(KayacGezegen* gezegen) {
    if (!gezegen) return;
    
    // Temel sınıf temizliği
    gezegen_temel_serbest_birak(&gezegen->temel);
    
    // Bu türe özgü temizlik (şu an yok)
    
    // Kendisini serbest bırak
    free(gezegen);
}

void kayacgezegen_zaman_ilerlet(Gezegen* gezegen, int saatSayisi) {
    if (!gezegen) return;
    
    // Gezegendeki zamanı ilerlet
    zaman_ilerlet(gezegen->mevcutZaman, saatSayisi, gezegen->gunSaatSayisi);
}

double kayacgezegen_yaslanma_orani_hesapla(Gezegen* gezegen) {
    return 1.0; // Kayaç gezegenlerde yaşlanma normal hızda (1.0)
}