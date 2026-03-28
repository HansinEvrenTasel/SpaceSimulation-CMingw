/* src/simulasyon.c */
#include "../include/simulasyon.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

/**
* @file simulasyon.c
* @description Simulasyon islemlerini yoneten fonksiyonlarin uygulamalari
* @assignment Odev 2
* @date 17.05.2025
* @author Hansın Evren Taşel
*/

#define BASLANGIC_KAPASITE 10
#define HASH_BOYUTU 101 // Basit bir hash tablosu boyutu

// Basit bir hash map yapisi
typedef struct HashNode {
    char* anahtar;
    void* deger;
    struct HashNode* sonraki;
} HashNode;

typedef struct {
    HashNode** elemanlar;
    int boyut;
} HashMap;

// Hash fonksiyonu
static unsigned int hash_hesapla(const char* anahtar, int boyut) {
    unsigned int hash = 5381; // FNV-1a hash başlangıç değeri
    int c;
    
    while ((c = *anahtar++)) {
        hash = ((hash << 5) + hash) ^ c; // hash * 33 ^ c
    }
    
    return hash % boyut;
}

// Hash map oluşturma
static HashMap* hashmap_olustur(int boyut) {
    HashMap* map = (HashMap*)malloc(sizeof(HashMap));
    if (!map) {
        fprintf(stderr, "Bellek ayrilamadi: hashmap_olustur\n");
        return NULL;
    }
    
    map->elemanlar = (HashNode**)calloc(boyut, sizeof(HashNode*));
    if (!map->elemanlar) {
        fprintf(stderr, "Bellek ayrilamadi: hashmap_olustur (elemanlar)\n");
        free(map);
        return NULL;
    }
    
    map->boyut = boyut;
    
    return map;
}

// Hash map'e eleman ekleme
static void hashmap_ekle(HashMap* map, const char* anahtar, void* deger) {
    if (!map || !anahtar) return;
    
    unsigned int index = hash_hesapla(anahtar, map->boyut);
    
    // Zaten var mı diye kontrol et
    HashNode* node = map->elemanlar[index];
    while (node) {
        if (strcmp(node->anahtar, anahtar) == 0) {
            // Eğer bu anahtar zaten varsa, değeri güncelle
            node->deger = deger;
            return;
        }
        node = node->sonraki;
    }
    
    // Yeni düğüm oluştur
    HashNode* yeniNode = (HashNode*)malloc(sizeof(HashNode));
    if (!yeniNode) {
        fprintf(stderr, "Bellek ayrilamadi: hashmap_ekle (yeniNode)\n");
        return;
    }
    
    yeniNode->anahtar = strdup(anahtar);
    if (!yeniNode->anahtar) {
        fprintf(stderr, "Bellek ayrilamadi: hashmap_ekle (anahtar)\n");
        free(yeniNode);
        return;
    }
    
    yeniNode->deger = deger;
    yeniNode->sonraki = map->elemanlar[index];
    map->elemanlar[index] = yeniNode;
}

// Hash map'ten eleman alma
static void* hashmap_bul(HashMap* map, const char* anahtar) {
    if (!map || !anahtar) return NULL;
    
    unsigned int index = hash_hesapla(anahtar, map->boyut);
    
    HashNode* node = map->elemanlar[index];
    while (node) {
        if (strcmp(node->anahtar, anahtar) == 0) {
            return node->deger;
        }
        node = node->sonraki;
    }
    
    return NULL; // Bulunamadı
}

// Hash map'i serbest bırakma
static void hashmap_serbest_birak(HashMap* map) {
    if (!map) return;
    
    for (int i = 0; i < map->boyut; i++) {
        HashNode* node = map->elemanlar[i];
        while (node) {
            HashNode* silinecek = node;
            node = node->sonraki;
            free(silinecek->anahtar);
            free(silinecek);
        }
    }
    
    free(map->elemanlar);
    free(map);
}

// Simulasyon oluşturma
Simulasyon* simulasyon_olustur(const char* gezegenlerDosyaYolu, const char* araclarDosyaYolu, const char* kisilerDosyaYolu) {
    Simulasyon* simulasyon = (Simulasyon*)malloc(sizeof(Simulasyon));
    if (!simulasyon) {
        fprintf(stderr, "Bellek ayrilamadi: simulasyon_olustur\n");
        return NULL;
    }
    
    // Varsayılan değerler
    simulasyon->yoldakiAraclar = NULL;
    simulasyon->yoldakiAracSayisi = 0;
    simulasyon->yoldakiAracKapasite = 0;
    simulasyon->simulasyonBittiMi = 0;
    simulasyon->simulasyonSaati = 0;
    simulasyon->simulasyonHizi = 1;
    simulasyon->ekranGuncellemeFrekansi = 1;
    simulasyon->beklemeZamani = 10; // Milisaniye
    simulasyon->gezegenlerMap = NULL;
    simulasyon->araclarMap = NULL;
    
    // Dosyalardan verileri oku
    SimulasyonVerileri* veriler = dosya_tum_dosyalari_oku(gezegenlerDosyaYolu, araclarDosyaYolu, kisilerDosyaYolu);
    if (!veriler) {
        free(simulasyon);
        return NULL;
    }
    
    // Verileri simulasyon yapısına kopyala
    simulasyon->gezegenler = veriler->gezegenler;
    simulasyon->gezegenSayisi = veriler->gezegenSayisi;
    simulasyon->araclar = veriler->araclar;
    simulasyon->aracSayisi = veriler->aracSayisi;
    
    // Yoldaki araçlar için dinamik dizi oluştur
    simulasyon->yoldakiAraclar = (UzayAraci**)malloc(BASLANGIC_KAPASITE * sizeof(UzayAraci*));
    if (!simulasyon->yoldakiAraclar) {
        fprintf(stderr, "Bellek ayrilamadi: simulasyon_olustur (yoldakiAraclar)\n");
        simulasyon_verileri_serbest_birak(veriler);
        free(simulasyon);
        return NULL;
    }
    simulasyon->yoldakiAracKapasite = BASLANGIC_KAPASITE;
    
    // Hızlı erişim için HashMap oluştur
    simulasyon->gezegenlerMap = hashmap_olustur(HASH_BOYUTU);
    simulasyon->araclarMap = hashmap_olustur(HASH_BOYUTU);
    
    if (!simulasyon->gezegenlerMap || !simulasyon->araclarMap) {
        fprintf(stderr, "HashMap olusturulamadi: simulasyon_olustur\n");
        simulasyon_serbest_birak(simulasyon);
        free(veriler); // Veriler zaten simulasyona kopyalandı, sadece yapıyı serbest bırak
        return NULL;
    }
    
    // Gezegenleri ve araçları hash map'e ekle
    for (int i = 0; i < simulasyon->gezegenSayisi; i++) {
        hashmap_ekle((HashMap*)simulasyon->gezegenlerMap, simulasyon->gezegenler[i]->adi, simulasyon->gezegenler[i]);
    }
    
    for (int i = 0; i < simulasyon->aracSayisi; i++) {
        hashmap_ekle((HashMap*)simulasyon->araclarMap, simulasyon->araclar[i]->aracAdi, simulasyon->araclar[i]);
    }
    
    // Verileri serbest bırak (dizileri simulasyona taşıdık, sadece yapıyı serbest bırak)
    free(veriler);
    
    return simulasyon;
}

// Simulasyon temizleme/serbest bırakma
void simulasyon_serbest_birak(Simulasyon* simulasyon) {
    if (!simulasyon) return;
    
    // Gezegenleri serbest bırak
    if (simulasyon->gezegenler) {
        for (int i = 0; i < simulasyon->gezegenSayisi; i++) {
            Gezegen* gezegen = simulasyon->gezegenler[i];
            
            // Gezegen türüne göre doğru serbest bırakma fonksiyonunu çağır
            if (gezegen && gezegen->serbetBirak) {
                gezegen->serbetBirak(gezegen);
            }
        }
        free(simulasyon->gezegenler);
    }
    
    // Araçları serbest bırak
    if (simulasyon->araclar) {
        for (int i = 0; i < simulasyon->aracSayisi; i++) {
            uzayaraci_serbest_birak(simulasyon->araclar[i]);
        }
        free(simulasyon->araclar);
    }
    
    // Yoldaki araçlar listesini serbest bırak
    if (simulasyon->yoldakiAraclar) {
        free(simulasyon->yoldakiAraclar);
    }
    
    // Hash map'leri serbest bırak
    if (simulasyon->gezegenlerMap) {
        hashmap_serbest_birak((HashMap*)simulasyon->gezegenlerMap);
    }
    
    if (simulasyon->araclarMap) {
        hashmap_serbest_birak((HashMap*)simulasyon->araclarMap);
    }
    
    free(simulasyon);
}

// Simulasyon hız ayarları
void simulasyon_hizini_ayarla(Simulasyon* simulasyon, int hiz) {
    if (simulasyon && hiz > 0) {
        simulasyon->simulasyonHizi = hiz;
    }
}

void simulasyon_ekran_guncelleme_frekansi_ayarla(Simulasyon* simulasyon, int frekans) {
    if (simulasyon && frekans > 0) {
        simulasyon->ekranGuncellemeFrekansi = frekans;
    }
}

void simulasyon_bekleme_zamani_ayarla(Simulasyon* simulasyon, int beklemeZamani) {
    if (simulasyon && beklemeZamani >= 0) {
        simulasyon->beklemeZamani = beklemeZamani;
    }
}

// Mevcut durumu ekrana yazdırma
// Mevcut durumu ekrana yazdırma
void simulasyon_durum_goster(Simulasyon* simulasyon) {
    if (!simulasyon) return;

    // Ekranı temizle
    system("cls"); // Windows için

    // Simülasyon saatini göster
    printf("Iterasyon (saat): %d\n\n", simulasyon->simulasyonSaati);
    printf("UZAY SIMULASYONU\n");
    // "Bekleme: %dms" kısmı kaldırıldı ve "Ekran guncelleme" ifadesi netleştirildi.
    printf("Hiz Ayarlari: Her adimda %d saat, Ekran guncelleme: %d adimda bir\n\n",
           simulasyon->simulasyonHizi, simulasyon->ekranGuncellemeFrekansi);

    // Gezegenler bölümü
    printf("- GEZEGENLER DURUMU -\n");
    printf("%-15s", "Gezegenler:");

    for (int i = 0; i < simulasyon->gezegenSayisi; i++) {
        printf("[%-10s]", simulasyon->gezegenler[i]->adi);
    }
    printf("\n");

    // Tarih satırı
    printf("%-15s", "Tarih:");
    for (int i = 0; i < simulasyon->gezegenSayisi; i++) {
        char* tarih = zaman_tarih_string(simulasyon->gezegenler[i]->mevcutZaman);
        printf("%-12s", tarih);
        free(tarih);
    }
    printf("\n");

    // Nüfus satırı
    printf("%-15s", "Nufus:");
    for (int i = 0; i < simulasyon->gezegenSayisi; i++) {
        int nufus = gezegen_toplam_nufus_hesapla(simulasyon->gezegenler[i], simulasyon->araclar, simulasyon->aracSayisi);
        printf("%-12d", nufus);
    }
    printf("\n\n");

    // Uzay Araçları bölümü
    printf("- UZAY ARACLARI DURUMU -\n");
    printf("%-15s %-15s %-15s %-15s %-15s %-15s\n",
           "Arac Adi", "Durum", "Cikis", "Varis", "Kalan Saat", "Varis Tarihi");

    // Tablo ayırıcısı
    printf("------------------------------------------------------------------------------------------\n"); // Ayırıcı biraz uzatıldı

    for (int i = 0; i < simulasyon->aracSayisi; i++) {
        UzayAraci* arac = simulasyon->araclar[i];

        char* durum = arac->durum;
        char hedefeKalanSaatStr[16];
        char* hedefeVarisZamaniStr = arac->hedefeVarisZamani; // Bu zaten IMHA için "--" oluyor

        if (strcmp(durum, DURUM_IMHA) == 0) {
            strcpy(hedefeKalanSaatStr, "--"); // IMHA için "Hedefe Kalan Saat" de "--" olarak ayarlandı [cite: 21]
            // hedefeVarisZamaniStr zaten uzayaraci.c içinde IMHA durumunda "--" olarak ayarlanmıştı.
        } else if (strcmp(durum, DURUM_VARDI) == 0) {
            strcpy(hedefeKalanSaatStr, "0");
        } else if (strcmp(durum, DURUM_BEKLIYOR) == 0) {
            sprintf(hedefeKalanSaatStr, "%d", arac->mesafe);
        } else { // DURUM_YOLDA
            sprintf(hedefeKalanSaatStr, "%d", arac->hedefeKalanSaat);
        }

        printf("%-15s %-15s %-15s %-15s %-15s %-15s\n",
               arac->aracAdi, durum, arac->cikisGezegeni, arac->varisGezegeni,
               hedefeKalanSaatStr, hedefeVarisZamaniStr);
    }
    printf("\n");

    // Simülasyon bittiğinde mesaj göster
    if (simulasyon->simulasyonBittiMi) {
        printf("Simulasyon tamamlandi! Tum araclar hedeflerine ulasti veya imha oldu.\n");
    }
}

// Simulasyonu belirtilen saat kadar ilerletme
void simulasyon_saatleri_ilerlet(Simulasyon* simulasyon, int saatSayisi) {
   if (!simulasyon) return;
    
    // Her gezegen türü için ömür azaltma farklı hızda yapılacak
    for (int i = 0; i < simulasyon->aracSayisi; i++) {
    UzayAraci* arac = simulasyon->araclar[i];
    if (strcmp(arac->durum, DURUM_IMHA) == 0) continue; // İmha olmuş araçları atla
    
    double yaslanmaOrani = 1.0;  // Varsayılan oran (Kayaç gezegen veya uzay yolculuğu)
    int gezegenTuru = -1;  // Gezegen türünü takip et
    
    if (strcmp(arac->durum, DURUM_YOLDA) != 0) {
        // Bir gezegende olan araçlarda, o gezegenin yaşlanma oranı geçerli
        Gezegen* bulunduguGezegen = NULL;
        
        if (strcmp(arac->durum, DURUM_BEKLIYOR) == 0) {
            bulunduguGezegen = hashmap_bul((HashMap*)simulasyon->gezegenlerMap, arac->cikisGezegeni);
        } else if (strcmp(arac->durum, DURUM_VARDI) == 0) {
            bulunduguGezegen = hashmap_bul((HashMap*)simulasyon->gezegenlerMap, arac->varisGezegeni);
        }
        
        if (bulunduguGezegen) {
            gezegenTuru = bulunduguGezegen->tur;
            if (bulunduguGezegen->yaslanmaOraniHesapla) {
                yaslanmaOrani = bulunduguGezegen->yaslanmaOraniHesapla(bulunduguGezegen);
            }
        }
    }
    
    // Yaşlanma oranına göre ömrü azalt
    // Gezegen türüne göre özel ayarlamalar
    uzayaraci_yolcu_omur_azalt(arac, saatSayisi, yaslanmaOrani);
}
    
    // Tüm gezegenlerin zamanını ilerlet
    for (int i = 0; i < simulasyon->gezegenSayisi; i++) {
        Gezegen* gezegen = simulasyon->gezegenler[i];
        
        // Gezegen türüne özgü zaman ilerletme fonksiyonunu çağır
        if (gezegen->zamanIlerlet) {
            gezegen->zamanIlerlet(gezegen, saatSayisi);
        }
        
        // Çıkış tarihi gelen araçları hareket ettir
        int hareketEdenAracSayisi = 0;
        UzayAraci** hareketEdenAraclar = gezegen_hareket_edecek_araclari_kontrol_et(gezegen, &hareketEdenAracSayisi);
        
        if (hareketEdenAraclar) {
            // Kapasite kontrolü yap
            if (simulasyon->yoldakiAracSayisi + hareketEdenAracSayisi > simulasyon->yoldakiAracKapasite) {
                int yeniKapasite = simulasyon->yoldakiAracKapasite * 2;
                if (yeniKapasite < simulasyon->yoldakiAracSayisi + hareketEdenAracSayisi) {
                    yeniKapasite = simulasyon->yoldakiAracSayisi + hareketEdenAracSayisi;
                }
                
                UzayAraci** yeniDizi = (UzayAraci**)realloc(simulasyon->yoldakiAraclar, yeniKapasite * sizeof(UzayAraci*));
                if (!yeniDizi) {
                    fprintf(stderr, "Bellek ayrilamadi: simulasyon_saatleri_ilerlet (yoldakiAraclar genisletme)\n");
                    free(hareketEdenAraclar);
                    return;
                }
                
                simulasyon->yoldakiAraclar = yeniDizi;
                simulasyon->yoldakiAracKapasite = yeniKapasite;
            }
            
            // Hareket eden araçları yoldaki araçlara ekle
            for (int j = 0; j < hareketEdenAracSayisi; j++) {
                simulasyon->yoldakiAraclar[simulasyon->yoldakiAracSayisi++] = hareketEdenAraclar[j];
            }
            
            free(hareketEdenAraclar);
        }
    }
    
    // Yoldaki araçları ilerlet ve varış kontrolü yap
    for (int i = 0; i < simulasyon->yoldakiAracSayisi; i++) {
        UzayAraci* arac = simulasyon->yoldakiAraclar[i];
        
        // Arac imha olmadıysa yolda ilerlet
        if (strcmp(arac->durum, DURUM_IMHA) != 0) {
            int varildiMi = uzayaraci_saati_ilerlet(arac, saatSayisi);
            
            // Araç vardıysa varış gezegenine ekle
            if (varildiMi) {
                Gezegen* varisGezegeni = hashmap_bul((HashMap*)simulasyon->gezegenlerMap, arac->varisGezegeni);
                if (varisGezegeni) {
                    gezegen_arac_varis_yapti(varisGezegeni, arac);
                }
                
                // Yoldaki araçlardan çıkarılacak olarak işaretle
                simulasyon->yoldakiAraclar[i] = NULL;
            }
        } else {
            // İmha olmuş araçları listeden çıkarılacak olarak işaretle
            simulasyon->yoldakiAraclar[i] = NULL;
        }
    }
    
    // NULL işaretlenmiş araçları yoldaki araçlar listesinden çıkar
    int yeniIndex = 0;
    for (int i = 0; i < simulasyon->yoldakiAracSayisi; i++) {
        if (simulasyon->yoldakiAraclar[i] != NULL) {
            simulasyon->yoldakiAraclar[yeniIndex++] = simulasyon->yoldakiAraclar[i];
        }
    }
    simulasyon->yoldakiAracSayisi = yeniIndex;
    
    // Simülasyon saatini ilerlet
    simulasyon->simulasyonSaati += saatSayisi;
    
    // Tüm araçların varıp varmadığını kontrol et
    simulasyon->simulasyonBittiMi = simulasyon_tum_araclar_varildi_mi(simulasyon);
}

// Tüm araçların varılıp varılmadığını kontrol etme
int simulasyon_tum_araclar_varildi_mi(Simulasyon* simulasyon) {
    if (!simulasyon) return 0;
    
    for (int i = 0; i < simulasyon->aracSayisi; i++) {
        UzayAraci* arac = simulasyon->araclar[i];
        
        if (strcmp(arac->durum, DURUM_VARDI) != 0 && strcmp(arac->durum, DURUM_IMHA) != 0) {
            return 0; // Hala yolda veya bekleyen araç var
        }
    }
    
    return 1; // Tüm araçlar ya vardı ya da imha oldu
}


// Simulasyonu çalıştırma - ana döngü
void simulasyon_calistir(Simulasyon* simulasyon) {
    if (!simulasyon) return;
    
    // Başlangıç durumunu göster
    simulasyon_durum_goster(simulasyon);
    
    int adimSayisi = 0;
    
    // Simülasyon bitene kadar devam et
    while (!simulasyon->simulasyonBittiMi) {
        // Birden fazla saati bir adımda ilerlet
        simulasyon_saatleri_ilerlet(simulasyon, simulasyon->simulasyonHizi);
        adimSayisi++;
        
        // Ekranı sadece belirli aralıklarla güncelle
        if (adimSayisi % simulasyon->ekranGuncellemeFrekansi == 0) {
            simulasyon_durum_goster(simulasyon);
        }
    }
    
    // Son durumu göster
    simulasyon_durum_goster(simulasyon);
}