/* include/zaman.h */
#ifndef ZAMAN_H
#define ZAMAN_H

/**
* @file zaman.h
* @description Zaman islemlerini yoneten yapi ve fonksiyonlar
* @assignment Odev 2
* @date 15.05.2025
* @author Hansın Evren Taşel
*/

typedef struct {
    int gun;
    int ay;
    int yil;
    int saat;
    int dakika;
} Zaman;

// Zaman yapici fonksiyonu
Zaman* zaman_olustur(int gun, int ay, int yil, int saat, int dakika);

// Zaman kopyalama fonksiyonu
Zaman* zaman_kopyala(const Zaman* kaynak);

// Zaman serbest birakma fonksiyonu
void zaman_serbest_birak(Zaman* zaman);

// Zamani ilerletme fonksiyonu, verilen saat kadar ilerletir ve gun uzunlugunu dikkate alir
void zaman_ilerlet(Zaman* zaman, int saat, int gunUzunlugu);

// İki zaman arasindaki saat farkini hesaplar
int zaman_saat_farki(const Zaman* z1, const Zaman* z2);

// Bir zamandan belirli saat sonrasini hesaplar
Zaman* zaman_belirli_saat_sonra(const Zaman* zaman, int saatSayisi, int gunUzunlugu);

// Zaman karsilastirma: z1 > z2 ise 1, z1 == z2 ise 0, z1 < z2 ise -1
int zaman_karsilastir(const Zaman* z1, const Zaman* z2);

// Zamani string'e cevirir: "GG.AA.YYYY"
char* zaman_tarih_string(const Zaman* zaman);

// Zamani saat:dakika formatinda string'e cevirir: "SS:DD"
char* zaman_saat_string(const Zaman* zaman);

// String'i zamana cevirir: "GG.AA.YYYY"
Zaman* zaman_string_tarih(const char* tarihStr);

#endif /* ZAMAN_H */