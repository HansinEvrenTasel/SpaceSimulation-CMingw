/* src/zaman.c */
#include "../include/zaman.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/**
* @file zaman.c
* @description Zaman islemlerini yoneten fonksiyonlar
* @assignment Odev 2
* @date 18.05.2025
* @author Hansın Evren Taşel
*/

// Her ayin gun sayisi
static const int AYLARIN_GUN_SAYILARI[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

// Artik yil kontrolu
static int artik_yil_mi(int yil) {
    return (yil % 4 == 0 && yil % 100 != 0) || (yil % 400 == 0);
}

// Ayin gun sayisini verir, artik yili da dikkate alir
static int ayin_gun_sayisi(int ay, int yil) {
    if (ay == 2 && artik_yil_mi(yil)) {
        return 29;
    }
    return AYLARIN_GUN_SAYILARI[ay];
}

Zaman* zaman_olustur(int gun, int ay, int yil, int saat, int dakika) {
    Zaman* yeniZaman = (Zaman*)malloc(sizeof(Zaman));
    if (!yeniZaman) {
        fprintf(stderr, "Bellek ayrilamadi: zaman_olustur\n");
        return NULL;
    }
    
    yeniZaman->gun = gun;
    yeniZaman->ay = ay;
    yeniZaman->yil = yil;
    yeniZaman->saat = saat;
    yeniZaman->dakika = dakika;
    
    return yeniZaman;
}

Zaman* zaman_kopyala(const Zaman* kaynak) {
    if (!kaynak) return NULL;
    
    return zaman_olustur(kaynak->gun, kaynak->ay, kaynak->yil, kaynak->saat, kaynak->dakika);
}

void zaman_serbest_birak(Zaman* zaman) {
    if (zaman) {
        free(zaman);
    }
}

void zaman_ilerlet(Zaman* zaman, int saat, int gunUzunlugu) {
    if (!zaman) return;
    
    // Saati ilerlet
    zaman->saat += saat;
    
    // Gün hesabı (her gezegenin günü farklı uzunlukta olabilir)
    int ekGun = zaman->saat / gunUzunlugu;
    zaman->saat = zaman->saat % gunUzunlugu;
    
    // Günü ilerlet
    zaman->gun += ekGun;
    
    // Ay ve yıl düzeltmesi
    while (zaman->gun > ayin_gun_sayisi(zaman->ay, zaman->yil)) {
        zaman->gun -= ayin_gun_sayisi(zaman->ay, zaman->yil);
        zaman->ay++;
        
        if (zaman->ay > 12) {
            zaman->ay = 1;
            zaman->yil++;
        }
    }
}

int zaman_saat_farki(const Zaman* z1, const Zaman* z2) {
    if (!z1 || !z2) return 0;
    
    // Bu basit bir hesaplama, gerçek uygulamada daha karmaşık olabilir
    // Önce yıl, ay, gün farkını hesaplayıp sonra saate çeviriyoruz
    
    // Tarih farki (gün sayısı olarak)
    int gunFarki = 0;
    
    // Yıllar arası fark
    for (int y = z1->yil; y < z2->yil; y++) {
        gunFarki += artik_yil_mi(y) ? 366 : 365;
    }
    
    // İlk tarihten yıl sonuna kadar
    for (int a = z1->ay; a <= 12; a++) {
        if (a == z1->ay) {
            gunFarki += ayin_gun_sayisi(a, z1->yil) - z1->gun;
        } else {
            gunFarki += ayin_gun_sayisi(a, z1->yil);
        }
    }
    
    // İkinci tarihin yılbaşından itibaren günleri
    for (int a = 1; a < z2->ay; a++) {
        gunFarki += ayin_gun_sayisi(a, z2->yil);
    }
    gunFarki += z2->gun;
    
    // Saat farkı
    int saatFarki = gunFarki * 24; // Günleri saate çevir
    saatFarki += z2->saat - z1->saat; // Saat farkını ekle
    
    return saatFarki;
}

Zaman* zaman_belirli_saat_sonra(const Zaman* zaman, int saatSayisi, int gunUzunlugu) {
    if (!zaman) return NULL;
    
    Zaman* yeniZaman = zaman_kopyala(zaman);
    if (!yeniZaman) return NULL;
    
    zaman_ilerlet(yeniZaman, saatSayisi, gunUzunlugu);
    
    return yeniZaman;
}

int zaman_karsilastir(const Zaman* z1, const Zaman* z2) {
    if (!z1 || !z2) return 0;
    
    // Yıl karşılaştırması
    if (z1->yil > z2->yil) return 1;
    if (z1->yil < z2->yil) return -1;
    
    // Ay karşılaştırması
    if (z1->ay > z2->ay) return 1;
    if (z1->ay < z2->ay) return -1;
    
    // Gün karşılaştırması
    if (z1->gun > z2->gun) return 1;
    if (z1->gun < z2->gun) return -1;
    
    // Saat karşılaştırması
    if (z1->saat > z2->saat) return 1;
    if (z1->saat < z2->saat) return -1;
    
    // Dakika karşılaştırması
    if (z1->dakika > z2->dakika) return 1;
    if (z1->dakika < z2->dakika) return -1;
    
    // Eşitse
    return 0;
}

char* zaman_tarih_string(const Zaman* zaman) {
    if (!zaman) return NULL;
    
    char* str = (char*)malloc(11 * sizeof(char)); // GG.AA.YYYY + \0
    if (!str) {
        fprintf(stderr, "Bellek ayrilamadi: zaman_tarih_string\n");
        return NULL;
    }
    
    sprintf(str, "%02d.%02d.%04d", zaman->gun, zaman->ay, zaman->yil);
    
    return str;
}

char* zaman_saat_string(const Zaman* zaman) {
    if (!zaman) return NULL;
    
    char* str = (char*)malloc(6 * sizeof(char)); // SS:DD + \0
    if (!str) {
        fprintf(stderr, "Bellek ayrilamadi: zaman_saat_string\n");
        return NULL;
    }
    
    sprintf(str, "%02d:%02d", zaman->saat, zaman->dakika);
    
    return str;
}

Zaman* zaman_string_tarih(const char* tarihStr) {
    if (!tarihStr) return NULL;
    
    int gun, ay, yil;
    if (sscanf(tarihStr, "%d.%d.%d", &gun, &ay, &yil) != 3) {
        fprintf(stderr, "Gecersiz tarih formati: %s\n", tarihStr);
        return NULL;
    }
    
    // Tarih doğrulama
    if (ay < 1 || ay > 12 || gun < 1 || gun > ayin_gun_sayisi(ay, yil)) {
        fprintf(stderr, "Gecersiz tarih: %s\n", tarihStr);
        return NULL;
    }
    
    return zaman_olustur(gun, ay, yil, 0, 0); // Saat 00:00 ile başlat
}