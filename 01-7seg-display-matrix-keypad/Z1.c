// opis polaczen
// PA-PA7 podlaczone do segmentow a-dp
// PD7-PD4 podlaczone do C1-C4
// PD7-PD4 podlaczone do K4-K1
// PD3-PD0 podlaczone do W4-W1
// PB0 podlaczone do diody D0

#define F_CPU 1000000UL // zegar procesora 1 MHz
#include <avr/io.h> // biblioteka i/o
#include <avr/interrupt.h> // biblioteka do przerwan
#include <avr/pgmspace.h> // biblioteka do tworzenia stalych w pamieci programu
#include <util/delay.h> // biblioteka do opoznien

const uint8_t kody_cyfr[11] PROGMEM =
{ // tablica kodow 7-segmentowych (wspolna anoda)
	0xC0,0xF9,0xA4,0xB0,0x99,0x92,0x82,0xF8,0x80,0x90,0xFF 
};
const uint8_t uklad_klawiszy[4][4] =
{
	{0,  1,  2,  3},  // S1-S4
	{4,  5,  6,  7},  //  S5-S8
	{8,  9, 10, 10},  // S9-S12 
	{10, 10, 10, 10}  // S13-S16 
	// 10  - pusty znak
};

ISR(TIMER0_COMP_vect)
{
	static uint8_t aktywny_modul = 0; // pamieta ostatnio wyswietlany modul
	
	static uint8_t licznik_czasu = 0; // spowalnia odczyt klawiatury do 20 Hz
	static uint8_t czas_blokady = 0; // odlicza czas blokady przed wpisaniem kolejnej cyfry
	
	
	static uint8_t pozycja_cyfry = 0; // pamieta na ktorym miejscu wpisac kolejna cyfre
	static uint8_t bufor_obrazu[4] = {10, 10, 10, 10}; // przechowuje cyfry widoczne na ekranie
		
	static uint8_t odczyt_matrycy[4] = {0, 0, 0, 0}; // buforuje stany wierszy dla poszczegolnych kolumn
	
	
	
	if (czas_blokady > 0)
	{
		czas_blokady--; // dekrementacja blokady przy kazdym wejsciu 
	}
	
	
	odczyt_matrycy[aktywny_modul] = (~PIND) & 0x0F; // zapisanie zwartych wierszy dla obecnej kolumny
	
	licznik_czasu++;
	if (licznik_czasu>=20)
	{
		licznik_czasu = 0; // reset licznika
		
		
		if (czas_blokady == 0 && pozycja_cyfry < 4)
		{
			for (uint8_t i=0; i < 4; i++) // jesli mozna wpisywac i jest miejsce na ekranie
			{ 
				if (odczyt_matrycy[i]) // przeszukanie kolumn
				{ 
					for (uint8_t j = 0; j < 4; j++) 
					{ // przeszukanie wierszy
						
						if (odczyt_matrycy[i] & (1 << j))
						{ 
							if (uklad_klawiszy[j][3 - i] < 10 && czas_blokady == 0) // znalezionie  zwartego wiersz
							{ // sprawdzanie czy to cyfra
								
								bufor_obrazu[pozycja_cyfry] = uklad_klawiszy[j][3 - i]; // dodanie cyfry do pamieci
								
								pozycja_cyfry++; // przesuniecie wskaznika wpisu na kolejne miejsce
								
								czas_blokady = 200; // nalozenie blokady na 500 ms 200*2.5 ms
								
								
							}
						}
					}
				}
			}
		}
	}
	
	PORTD |= 0xF0; // wygaszenie kolumn
	aktywny_modul = (aktywny_modul + 1) & 3; // obliczenie nastepnego modulu
	PORTA = pgm_read_byte(&kody_cyfr[bufor_obrazu[aktywny_modul]]); // zczytanie danych z bufora
	PORTD &= ~(1 << (7 - aktywny_modul)); // wlaczenie nowej kolumny
}

int main(void)
{
	DDRA = 0xFF; // caly port A jako wyjscia 
	PORTA = 0xFF; // zgaszenie segmentow na starcie 
	
	DDRB |= (1 << PB0); // PB0 jako wyjscie 
	
	DDRD = 0xF0; // PD7-PD4 to wyjscia  PD3-PD0 to wejscia 
	PORTD = 0xFF; // podciagniecie wejsc i wylaczenie wyjsc kolumn
	
	
	OCR0 = 38; // przerwanie co 2.5 ms
	TCCR0 = (1 << WGM01) | (1 << CS01) | (1 << CS00); // tryb CTC, ustawienie preskalera 64
	TIMSK |= (1 << OCIE0); // aktywacja przerwania zrownania
	
	sei(); // globalne wlaczenie przerwan
	
	while(1)
	{
		PORTB ^= (1 << PB0); // zmiana stanu diody na przeciwny
		
		_delay_ms(500); // opoznienie 500 ms
	}
}