#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define KEY 7
#define IV 15

unsigned char rotate_left(unsigned char x){
    return (x << 1) | (x >> 7);
}

unsigned char rotate_right(unsigned char x){
    return (x >> 1) | (x << 7);
}

unsigned char substitute(unsigned char x){ return x + KEY; }
unsigned char inverse_sub(unsigned char x){ return x - KEY; }

unsigned char encrypt_round(unsigned char block){ return rotate_left(substitute(block)); }
unsigned char decrypt_round(unsigned char block){ return inverse_sub(rotate_right(block)); }

void print_binary(unsigned char x){
    for(int i=7;i>=0;i--) printf("%d", (x>>i)&1);
    printf("\n"); 
}

void encrypt(char text[]){
    unsigned char prev = IV;
    FILE *fout = fopen("cipher.txt","w");
    if(!fout){ printf("Gagal membuat file cipher.txt\n"); return; }

    printf("\nCiphertext (biner per karakter):\n\n");

    for(int i=0;i<strlen(text);i++){
        unsigned char block = text[i] ^ prev;
        block = encrypt_round(block);
        block = encrypt_round(block);

        print_binary(block);
        fprintf(fout,"%d ",block); 
        prev = block;
    }

    fclose(fout);
    printf("\nCiphertext tersimpan di file cipher.txt\n");
}

void decrypt(){
    int choice;
    printf("Baca ciphertext dari file? (1=Ya, 2=Manual input): ");
    scanf("%d",&choice);
    getchar();

    int n;
    unsigned char data[256]; 

    if(choice==1){
        FILE *fin = fopen("cipher.txt","r");
        if(!fin){ printf("File cipher.txt tidak ditemukan!\n"); return; }
        n=0;
        while(fscanf(fin,"%hhu",&data[n])==1) n++;
        fclose(fin);
    } else {
        printf("Jumlah karakter ciphertext: ");
        scanf("%d",&n);
        printf("Masukkan ciphertext (angka 0-255, dipisah spasi):\n");
        for(int i=0;i<n;i++) scanf("%hhu",&data[i]);
    }

    unsigned char prev = IV;
    printf("\nPlaintext:\n");
    for(int i=0;i<n;i++){
        unsigned char block = data[i];
        unsigned char temp = block;
        block = decrypt_round(block);
        block = decrypt_round(block);
        block = block ^ prev;
        printf("%c", block);
        prev = temp;
    }
    printf("\n");
}

int main(){
    int menu;
    char text[256];

    printf("=== MINI BLOCK CHIPER ===\n");
    printf("1. Enkripsi\n2. Dekripsi\nPilih: ");
    scanf("%d",&menu);
    getchar();

    if(menu==1){
        printf("Masukkan pesan: ");
        fgets(text,sizeof(text),stdin);
        text[strcspn(text,"\n")]=0;
        encrypt(text);
    } else if(menu==2){
        decrypt();
    } else printf("Pilihan tidak valid\n");

    return 0;
}


