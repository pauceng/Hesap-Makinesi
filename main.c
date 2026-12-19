#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void menuyu_goster(const char *son_sonuc);
static void devam_et_bekle(void);
int tam_sayi_oku(const char *mesaj);
double ondalikli_oku(const char *mesaj);
int basit_islem(double a, char islem, double b, double *sonuc);
double us_al(double taban, double us);
int karekok_al(double sayi, double *sonuc);
int faktoriyel_hesapla(int n, unsigned long long *sonuc);
int ebob_hesapla(int a, int b);

int main(void)
{
    int secim;
    char son_sonuc[256] = "Henuz islem yapilmadi.";

    do
    {
        menuyu_goster(son_sonuc);
        secim = tam_sayi_oku("Seciminiz: ");

        switch (secim)
        {
            case 1:
            {
                double sayi1 = ondalikli_oku("Birinci sayiyi giriniz: ");
                double sayi2 = ondalikli_oku("Ikinci sayiyi giriniz: ");
                double sonuc = 0.0;
                char islem;

                printf("Islem seciniz (+, -, *, /): ");
                scanf(" %c", &islem);
                while (getchar() != '\n') {} 

                if (basit_islem(sayi1, islem, sayi2, &sonuc))
                {
                    snprintf(son_sonuc, sizeof(son_sonuc), "%.4lf %c %.4lf = %.4lf", sayi1, islem, sayi2, sonuc);
                    printf("Sonuc: %s\n", son_sonuc);
                }
                else
                {
                    snprintf(son_sonuc, sizeof(son_sonuc), "Islem basarisiz (gecersiz giris/bolme).");
                }
                devam_et_bekle();
                break;
            }
            case 2:
            {
                double taban = ondalikli_oku("Taban (x): ");
                double us = ondalikli_oku("Us (y): ");
                double sonuc = us_al(taban, us);

                snprintf(son_sonuc, sizeof(son_sonuc), "%.4lf ^ %.4lf = %.4lf", taban, us, sonuc);
                printf("Sonuc: %s\n", son_sonuc);
                devam_et_bekle();
                break;
            }
            case 3:
            {
                double sayi = ondalikli_oku("Karekokunu almak istediginiz sayiyi giriniz: ");
                double sonuc = 0.0;

                if (karekok_al(sayi, &sonuc))
                {
                    snprintf(son_sonuc, sizeof(son_sonuc), "sqrt(%.4lf) = %.4lf", sayi, sonuc);
                    printf("Sonuc: %s\n", son_sonuc);
                }
                else
                {
                    snprintf(son_sonuc, sizeof(son_sonuc), "Karekok alinmadi (negatif sayi).");
                }
                devam_et_bekle();
                break;
            }
            case 4:
            {
                int n = tam_sayi_oku("Faktoriyeli alinacak tam sayiyi giriniz (0-20): ");
                unsigned long long sonuc = 0;

                if (faktoriyel_hesapla(n, &sonuc))
                {
                    snprintf(son_sonuc, sizeof(son_sonuc), "%d! = %llu", n, sonuc);
                    printf("Sonuc: %s\n", son_sonuc);
                }
                else
                {
                    snprintf(son_sonuc, sizeof(son_sonuc), "Faktoriyel hesaplanamadi (aralik disi).");
                }
                devam_et_bekle();
                break;
            }
            case 5:
            {
                int sayi1 = tam_sayi_oku("I. Sayi: ");
                int sayi2 = tam_sayi_oku("II. Sayi: ");
                int ebob = ebob_hesapla(sayi1, sayi2);

                snprintf(son_sonuc, sizeof(son_sonuc), "EBOB(%d, %d) = %d", sayi1, sayi2, ebob);
                printf("Sonuc: %s\n", son_sonuc);
                devam_et_bekle();
                break;
            }
            case 0:
                printf("Programdan cikiliyor...\n");
                break;
            default:
                snprintf(son_sonuc, sizeof(son_sonuc), "Gecersiz secim! Lutfen 0-5 arasi girin.");
                printf("%s\n", son_sonuc);
                devam_et_bekle();
                break;
        }
    } while (secim != 0);

    return 0;
}

void menuyu_goster(const char *son_sonuc)
{
    printf("Son Islem: %s\n", son_sonuc);
    printf("-------------------------------\n");
    printf("1. Dort Islem (+, -, *, /)\n");
    printf("2. Us Alma (x^y)\n");
    printf("3. Karekok Alma (sqrt(x))\n");
    printf("4. Faktoriyel (n!)\n");
    printf("5. EBOB Hesaplama\n");
    printf("0. Cikis\n");
}

static void devam_et_bekle(void)
{
    printf("\nMenuye donmek icin Enter'a basin...");
    fflush(stdout);
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}

int tam_sayi_oku(const char *mesaj)
{
    int deger;
    while (1)
    {
        printf("%s", mesaj);
        if (scanf("%d", &deger) == 1)
        {
            while (getchar() != '\n') {} 
            return deger;
        }
        printf("Hatali giris! Lutfen gecerli bir tam sayi girin.\n");
        while (getchar() != '\n') {}
    }
}

double ondalikli_oku(const char *mesaj)
{
    double deger;
    while (1)
    {
        printf("%s", mesaj);
        if (scanf("%lf", &deger) == 1)
        {
            return deger;
        }
        printf("Hatali giris! Lutfen gecerli bir sayi girin.\n");
        while (getchar() != '\n') {}
    }
}

int basit_islem(double a, char islem, double b, double *sonuc)
{
    switch (islem)
    {
        case '+':
            *sonuc = a + b;
            return 1;
        case '-':
            *sonuc = a - b;
            return 1;
        case '*':
            *sonuc = a * b;
            return 1;
        case '/':
            if (a == 0.0 && b == 0.0)
            {
                printf("Gecersiz islem! 0/0 belirsizdir.\n");
                return 0;
            }
            if (b == 0.0)
            {
                printf("Gecersiz islem! Sifira bolme hatasi.\n");
                return 0;
            }
            *sonuc = a / b;
            return 1;
        default:
            printf("Gecersiz islem operatoru!\n");
            return 0;
    }
}

double us_al(double taban, double us)
{
    return pow(taban, us);
}

int karekok_al(double sayi, double *sonuc)
{
    if (sayi < 0.0)
    {
        printf("Gecersiz islem! Negatif sayinin gercek karekoku yoktur.\n");
        return 0;
    }
    *sonuc = sqrt(sayi);
    return 1;
}

int faktoriyel_hesapla(int n, unsigned long long *sonuc)
{
    if (n < 0)
    {
        printf("Gecersiz islem! Negatif sayilarin faktoriyeli tanimli degildir.\n");
        return 0;
    }
    if (n > 20)
    {
        printf("Uyari: unsigned long long siniri nedeniyle en fazla 20! hesaplanabilir.\n");
        return 0;
    }

    unsigned long long carpim = 1;
    for (int i = 2; i <= n; i++)
    {
        carpim *= (unsigned long long)i;
    }
    *sonuc = carpim;
    return 1;
}

int ebob_hesapla(int a, int b)
{
    a = abs(a);
    b = abs(b);
    while (b != 0)
    {
        int kalan = a % b;
        a = b;
        b = kalan;
    }
    return a;
}
