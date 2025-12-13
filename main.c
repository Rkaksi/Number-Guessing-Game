#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h> // toupper() için

// Sabitler 
#define MIN_NUMBER 1
#define MAX_NUMBER 100

// Oyunun ana mantığını içeren fonksiyon
void playGame() {
    int secretNumber, guess;
    int attempts = 0;
    int input_status;

    // Rastgele sayıyı üret
    secretNumber = rand() % MAX_NUMBER + MIN_NUMBER;

    printf("\n--- Yeni Oyun Basliyor ---\n");
    printf("%d ile %d arasinda bir sayi tuttum. Bakalim kac tahminde bulacaksin.\n", MIN_NUMBER, MAX_NUMBER);

    do {
        printf("Tahmininizi girin: ");
        
        // Kullanıcıdan girdiyi almayı dener
        input_status = scanf("%d", &guess);

        // Girdi Kontrolü: Geçersiz (sayı dışı) girdi
        if (input_status != 1) {
            printf("Gecersiz girdi. Lutfen bir tam sayi girin.\n");
            // Geçersiz girdiyi temizle
            while (getchar() != '\n'); 
            continue; // Döngüyü yeniden başlat
        }
        
        // Girdi Kontrolu: Aralık dışı girdi
        if (guess < MIN_NUMBER || guess > MAX_NUMBER) {
            printf("Lutfen %d ile %d arasinda bir sayi girin.\n", MIN_NUMBER, MAX_NUMBER);
            continue; // Döngüyü yeniden başlat
        }

        attempts++; // Geçerli tahmin sayısını artır

        // Tahmini değerlendir
        if (guess > secretNumber) {
            printf("Daha kucuk bir sayi deneyin. (Deneme: %d)\n", attempts);
        } else if (guess < secretNumber) {
            printf("Daha buyuk bir sayi deneyin. (Deneme: %d)\n", attempts);
        } else {
            printf(" Tebrikler! Sayi %d idi. %d tahminde bildiniz.\n", secretNumber, attempts);
        }

    } while (guess != secretNumber);
}

int main() {
    char choice;
    
    // Rastgele sayı üreticiyi başlatır (main'de bir kez cağrılır)
    srand(time(NULL));

    printf("### Sayi Tahmin Oyununa Hos Geldiniz! ###\n");
    
    // Oyunun tekrar etme döngüsü
    do {
        playGame(); // Oyun fonksiyonunu cağır

        printf("Tekrar oynamak ister misiniz? (e/h): ");
        // scanf'ten önce boşluk bırakarak önceki girdide kalan boşluk karakterini temizle
        if (scanf(" %c", &choice) != 1) {
             // Geçersiz girdi temizliği
            while (getchar() != '\n');
            choice = 'h'; // Varsayılan olarak cıkış yap
        }
        
        choice = toupper(choice); // Büyük/küçük harf duyarlılığını ortadan kaldır

    } while (choice == 'E');

    printf("\nOyun bitti. Tesekkurler!\n");
    return 0;
}