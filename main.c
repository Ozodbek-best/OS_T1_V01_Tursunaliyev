#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>

#define BUF 64

/* ---------- Kiritishni tekshirish ---------- */

/* Butun son o'qiydi. To'g'ri bo'lsa 1, xato bo'lsa 0 qaytaradi. */
static int oqishButun(const char *taklif, int *natija)
{
    char buf[BUF];
    char *tugash;
    long long qiymat;

    printf("%s", taklif);
    if (fgets(buf, sizeof buf, stdin) == NULL) {
        printf("Xato: kiritish o'qilmadi.\n");
        return 0;
    }

    /* Qator buferga sig'magan bo'lsa, '\n' bo'lmaydi: qoldig'ini tashlaymiz */
    if (strchr(buf, '\n') == NULL) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }
        printf("Xato: kiritilgan qator juda uzun.\n");
        return 0;
    }
    buf[strcspn(buf, "\n")] = '\0';

    errno = 0;
    qiymat = strtoll(buf, &tugash, 10);

    if (tugash == buf) {
        printf("Xato: son kiritilmadi (raqam o'rniga boshqa belgi).\n");
        return 0;
    }
    while (isspace((unsigned char)*tugash)) {
        tugash++;                       /* oxiridagi bo'shliqlarga ruxsat */
    }
    if (*tugash != '\0') {
        printf("Xato: butun son o'rniga noto'g'ri belgilar bor.\n");
        return 0;
    }
    if (errno == ERANGE || qiymat < INT_MIN || qiymat > INT_MAX) {
        printf("Xato: son int oralig'iga sig'maydi (%d ... %d).\n",
               INT_MIN, INT_MAX);
        return 0;
    }

    *natija = (int)qiymat;
    return 1;
}

/* ---------- 1-masala: oddiy funksiyalar (qiymat return bilan) ---------- */

static int raqamlarYigindisi(long long n)
{
    int s = 0;
    if (n < 0) n = -n;
    do {
        s += (int)(n % 10);
        n /= 10;
    } while (n > 0);
    return s;
}

static int raqamlarSoni(long long n)
{
    int k = 0;
    if (n < 0) n = -n;
    do {
        k++;
        n /= 10;
    } while (n > 0);
    return k;
}

static long long teskariSon(long long n)
{
    int manfiy = (n < 0);
    long long r = 0;
    if (manfiy) n = -n;
    while (n > 0) {
        r = r * 10 + n % 10;
        n /= 10;
    }
    return manfiy ? -r : r;
}

/* ---------- 2-masala: natija pointer orqali qaytariladi ---------- */

void raqamlar(int n, int *yig, int *soni)
{
    long long m = n;                    /* INT_MIN uchun xavfsiz */

    if (yig == NULL || soni == NULL) {
        return;
    }
    if (m < 0) m = -m;

    *yig = 0;
    *soni = 0;
    do {
        *yig += (int)(m % 10);
        (*soni)++;
        m /= 10;
    } while (m > 0);
}

/* ---------- main ---------- */

int main(void)
{
    int n;

    if (!oqishButun("Butun son kiriting: ", &n)) {
        return 1;
    }

    printf("\n=== 1-masala (oddiy funksiyalar) ===\n");
    printf("Raqamlar yig'indisi : %d\n", raqamlarYigindisi(n));
    printf("Raqamlar soni       : %d\n", raqamlarSoni(n));
    printf("Teskari son         : %lld\n", teskariSon(n));

    printf("\n=== 2-masala (pointerlar) ===\n");
    int yig, soni;
    raqamlar(n, &yig, &soni);           /* & bilan manzil uzatamiz */
    printf("Raqamlar yig'indisi : %d\n", yig);
    printf("Raqamlar soni       : %d\n", soni);

    printf("n   manzili: %p\n", (void *)&n);
    printf("yig manzili: %p\n", (void *)&yig);
    printf("soni manzili: %p\n", (void *)&soni);

    return 0;
<<<<<<< HEAD
        
}   
=======
}
>>>>>>> a99683ef9f5803383f42007ac36daa3314e0b4fe
