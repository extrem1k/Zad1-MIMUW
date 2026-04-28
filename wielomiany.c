//
// Created by lukkor on 9.11.2025.
//
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>

#define N  11 // wielomian ma 11 miejsc, czyli stopien wielomianu to 10



void normalizacja(int tab[N])
{
    int c=getchar();
    int znak = 1;

    while (c != '\n') {

        
        while (c == ' ') c = getchar();

        if (c == '-') { znak = -1; c = getchar(); }
        else if (c == '+') { znak = 1; c = getchar(); }
        else znak = 1;

        
        while (c == ' ') c = getchar();

        
        int wsp = 0;
        bool jestliczba=false;

        if (isdigit(c)) {
            wsp = c - '0';
            jestliczba = true;
            while (isdigit(c = getchar()))
                wsp = wsp * 10 + (c - '0');
        }

        
        while (c == ' ') c = getchar();

        
        int potega = 0;

        
        if (c == 'x') {

            if (!jestliczba)
                wsp = 1;   // dla samego "x"



            while ((c = getchar()) == ' ');

            if (c == '^') {
                while ((c = getchar()) == ' ');

                if (isdigit(c)) {
                    potega = c - '0';
                    while (isdigit(c = getchar()))
                        potega = potega * 10 + (c - '0');
                }
            }
            else potega = 1;
        }


        tab[potega] += wsp*znak;
    }
}


void wyzeruj(int tab[])
{
    for (int i=0; i<N; i++) {
        tab[i]=0;
    }
}


void mnozenie(int akumulator[],int wielomian[]) {
    int pomocnicza[N];
    wyzeruj(pomocnicza);
    for (int i=0; i<N; i++)
        for (int j=0; j<N; j++)
             if (akumulator[i]!=0 &&0!= wielomian[j])
                 pomocnicza[i+j]+=akumulator[i]*wielomian[j];
    for (int i=0; i<N; i++) akumulator[i]=pomocnicza[i];
}
void suma(int akumulator[],int wielomian[]){
    for (int i=0; i<N; i++) akumulator[i]+=wielomian[i];
}

void wypisz(int wielomian[]) {
    bool pierwszy = true;

    for (int potega = N - 1; potega >= 0; potega--) {

        int wsp = wielomian[potega];
        if (wsp != 0) {

            // znak przed x
            if (!pierwszy) {
                printf(wsp > 0 ? " + " : " - ");
            } else {
                if (wsp < 0) printf("-");
                pierwszy = false;
            }

            int wart = wsp < 0 ? -wsp : wsp; 

            
            if (potega == 0) {
                printf("%d", wart);
            }
            else {

                if (wart != 1) printf("%d", wart);

                if (potega == 1)
                    printf("x");
                else
                    printf("x^%d", potega);
            }
        }
    }
    if (pierwszy) printf("0");
    printf("\n");
}



int main() {
    // index to potega a wartosc to wspolczynnik
    int wielomian[N];
    int akumulator[N] = {0};
    int znak;
    int c;

    while ((c=getchar()) !='.') {
        znak = c;
        wyzeruj(wielomian);
        normalizacja(wielomian);
        if (znak == '+') { suma(akumulator, wielomian);}
        else if (znak == '*') {mnozenie(akumulator, wielomian);}
       wypisz(akumulator);
    }

}