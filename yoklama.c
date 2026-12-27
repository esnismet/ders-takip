#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

typedef struct{
    char isim[50];
    int devamsizlik;
}Ders;

Ders dersler[20];
int dersayisi = 0;

int sayial();
void kaydet();
void yukle();
void dersekle();
void derscikar();
void okulagitmedim();
void goster();

int main(){
    int karar=0;
    yukle();

    while(1){
        printf("*----------------------------------------*\n");
        printf("*  Ders Takip Uygulamasina Hosgeldiniz   *\n");
        printf("*            1)Ders Ekle                 *\n");
        printf("*            2)Ders Cikar                *\n");
        printf("*            3)Okula Gitmedim            *\n");
        printf("*            4)Gitmedigim gunleri goster *\n");
        printf("*            0)Cikis yap                 *\n");
        printf("*----------------------------------------*\n");
        printf("Islem yapmak istediginiz rakami tuslayin: ");
        karar = sayial();

        switch(karar){
            case 1:
                dersekle();
                break;
            case 2:
                derscikar();
                break;
            case 3:
                okulagitmedim();
                break;
            case 4:
                goster();
                break;
            case 0:
                printf("\nKendine ciks davran aslan parcasi");
                return 0;
            default:
                printf("\nAvaramisin?\n");
                break;
        }
    }

    return 0;
}
void dersekle(){
    if(dersayisi >= 20){
        printf("Ders sinirina ulastin\n");
        return;
    }

    printf("Dersin ismini giriniz: "); 
    fgets(dersler[dersayisi].isim, 50, stdin);
    dersler[dersayisi].isim[strcspn(dersler[dersayisi].isim, "\n")] = '\0';
    
    if(strlen(dersler[dersayisi].isim) == 0){
        printf("Bos isim olmaz\n");
        return;
    }

    if(strchr(dersler[dersayisi].isim, ';') != NULL){
        printf("Isimde ; kullanamazsin\n");
        return;
    }
    for(int i = 0; i < dersayisi; i++){
        if(strcmp(dersler[i].isim, dersler[dersayisi].isim) == 0){
            printf("Bu ders zaten var\n");
            return;
        }
    }

    dersler[dersayisi].devamsizlik = 0;
    dersayisi++;

    printf("Ders eklendi!\n");
    kaydet();
   
}
void derscikar(){
    if(dersayisi == 0){
        printf("Henuz ders yok\n");
        return;
    }

    goster();
    printf("\nHangi dersi cikaracaksin? Numarasini yaz: ");
    int secim;
    secim = sayial();

    if(secim < 1 || secim > dersayisi){
        printf("\nBoyle bir ders yok\n");
        return;
    }

    for(int i = secim-1; i < dersayisi-1; i++){
        dersler[i] = dersler[i+1];
    }
    dersayisi--;

    kaydet();
    printf("\nDers cikarildi\n");
}

void okulagitmedim(){
    if(dersayisi==0){
        printf("Henuz ders yok\n");
        return;
    }
    goster();
    printf("\nHangi derse gitmedin? Numarasini yaz: ");
    int secim;
    secim = sayial();

    if(secim < 1 || secim > dersayisi){
        printf("Boyle bir ders yok\n");
        return;
    }

    dersler[secim-1].devamsizlik++;
    kaydet();
    printf("\nKaydedildi. %s devamsizlik: %d\n\n", dersler[secim-1].isim, dersler[secim-1].devamsizlik);

    
}

void goster(){
    if(dersayisi == 0){
        printf("\nHenuz ders yok\n");
        return;
    }
    for(int i = 0; i < dersayisi; i++){
        printf("\n%d) %s - Devamsizlik: %d\n", i+1, dersler[i].isim, dersler[i].devamsizlik);
    }
}
void yukle(){
    FILE *dosya = fopen("dersler.txt", "r");
    if(dosya == NULL){
        return; 
    }

    while(dersayisi < 20 && fscanf(dosya, "%49[^;];%d\n", dersler[dersayisi].isim, &dersler[dersayisi].devamsizlik) == 2){
        dersayisi++;
    }


    fclose(dosya);
}
void kaydet(){
    FILE *dosya = fopen("dersler.txt", "w");
    if(dosya == NULL){
        printf("Dosya acilamadi, kaydedilemedi\n");
        return;
    }
    for(int i = 0; i < dersayisi; i++){
        fprintf(dosya, "%s;%d\n", dersler[i].isim, dersler[i].devamsizlik);
    }
    fclose(dosya);
}
int sayial(){
    char satir[100];
    while(1){
        fgets(satir, 100, stdin);

        char *son;
        errno = 0;
        long sayi = strtol(satir, &son, 10);

        if(son == satir){
            printf("Sayi girmen lazim: ");
            continue;
        }
        if(errno == ERANGE || sayi > INT_MAX || sayi < INT_MIN){
            printf("O kadar buyuk sayi olmaz: ");
            continue;
        }
        return (int)sayi;
    }
}
