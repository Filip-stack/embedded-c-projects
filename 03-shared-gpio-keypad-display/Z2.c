//Poni¿ej podaj swoje dane
// Filip Bartoszuk
// 103340
// 4.1/1
// gr. lab 1
//Cw9Z1
//////////////////////////////////////////
// opis polaczen
// PA-PA7 podlaczone do segmentow a-dp
// PD7-PD4 podlaczone do C1-C4
// PD7-PD4 podlaczone do K4-K1
// PD3-PD0 podlaczone do W4-W1
// PB0 podlaczone do diody D0

#define F_CPU 1000000UL //
#include <avr/io.h> // biblioteka io
#include <avr/interrupt.h> // biblioteka przerw
#include <avr/pgmspace.h> // biblioteka pamieci flash
#include <util/delay.h> // biblioteka opoznien

const uint8_t kody_cyfr[11] PROGMEM =
{ // tablica kodow
	0xC0, 0xF9, 0xA4, 0xB0, 0x99, 0x92, 0x82, 0xF8, 0x80, 0x90, 0xFF
};

const uint8_t uklad_klawiszy[4][4] =
{
	{0,  1,  2,  3},  //s1-s4
	{4,  5,  6,  7},  // s5-s8
	{8,  9, 10, 10},  //  s9-s12
	{10, 10, 10, 99}  //s13-s16
};

ISR(TIMER0_COMP_vect)
{
	static uint8_t aktywny_modul = 0; // aktualnie swiecacy modul
	static uint8_t licznik_czasu = 0; // zlicza wejscia do obslugi 20 hz
	static uint8_t czas_blokady = 0; // timer kary 500ms
	static uint8_t ile_cyfr = 0; // ile wpisano liczb
	static uint8_t bufor_surowy[4] = {10, 10, 10, 10}; // realne wcisniecia
	static uint8_t bufor_obrazu[4] = {10, 10, 10, 10}; // widok z maskowanymi zerami
	static uint8_t odczyt_matrycy[4] = {0, 0, 0, 0}; // zapis stanu pinow
	
	// czytamy port 
	odczyt_matrycy[aktywny_modul] = (~PIND) & 0x0F; // czytaj klawiature
	
	licznik_czasu++;
	if (licznik_czasu >= 10)
	{ // czestotliwosc 20 hz
		licznik_czasu = 0; // reset
		
		
		if (czas_blokady > 0)
		{
			czas_blokady--; // dekrementacja blokady przy kazdym wejsciu 
		}
		
		if (czas_blokady == 0)
		{ // sprawdzanie czy mozna wpisac
			for (uint8_t i = 0; i < 4; i++)
			{ // kolumny
				if (odczyt_matrycy[i])
				{
					for (uint8_t j = 0; j < 4; j++) // jak jest wcisniete
					{ // wiersze
						if (odczyt_matrycy[i] & (1 << j))
						{
							uint8_t klaw = uklad_klawiszy[j][3 - i]; // bierzemy cyfre

							if (klaw < 10 && ile_cyfr < 4)
							{ // poprawne 0-9 i jest miejsce
								bufor_surowy[0] = bufor_surowy[1]; // wypchnij w lewo
								bufor_surowy[1] = bufor_surowy[2];
								bufor_surowy[2] = bufor_surowy[3];
								bufor_surowy[3] = klaw; // wpisz na prawy skraj
								ile_cyfr++;
								czas_blokady = 10; // blokada na 500 ms 
							}
							else if (klaw == 99)
							{
								
								bufor_surowy[0] = 10; // czysc wszystko
								bufor_surowy[1] = 10;
								bufor_surowy[2] = 10;
								
								bufor_surowy[3] = 10;
								ile_cyfr = 0; // zeruj licznik
								czas_blokady = 10; // nalam blokade
							}

							if (czas_blokady == 10)
							{ // filtr zer wywolany tylko po wpisie
								uint8_t wazna_cyfra = 0; // czy juz byla powazna cyfra
								for(uint8_t k = 0; k < 4; k++)
								{
									
									if(bufor_surowy[k] == 10)
									{ // pustych nie ruszamy
										bufor_obrazu[k] = 10;
									}
									else
									{
										// jesli mamy 0 na poczatku
										if(bufor_surowy[k] == 0 && wazna_cyfra == 0 && k < 3)
										{
											bufor_obrazu[k] = 10; // wygas zero
										}
										else
										{
											wazna_cyfra = 1; // od teraz zera sa wazne
											bufor_obrazu[k] = bufor_surowy[k]; // wpisz
										}
									}
								}
							}
						}
					}
				}
			}
		}
	}
	
	PORTD |= 0xF0; // wygas moduly i twardy reset
	aktywny_modul = (aktywny_modul + 1) & 3; // idz do nastepnego
	PORTA = pgm_read_byte(&kody_cyfr[bufor_obrazu[aktywny_modul]]); // wypissnie znaku
	PORTD &= ~(1 << (7 - aktywny_modul)); // zero zasilajace kolumne
}

int main(void)
{
	DDRA = 0xFF; // wejscia segmentow
	PORTA = 0xFF; // twarde gaszenie na start
	
	DDRB |= (1 << PB0); // pb0 jako dioda led
	
	DDRD = 0xF0; // gorne piny to kolumny wyjscia, dolne to wiersze wejscia
	PORTD = 0xFF; // wylacz tranzystory i podciagnij rezystory na dol
	
	
	OCR0 = 77; // zrownywanie
	TCCR0 = (1 << WGM01) | (1 << CS01) | (1 << CS00); // tryb ctc
	TIMSK |= (1 << OCIE0); // przerywaj po zrownaniu
	
	sei(); // zezwalaj
	
	while(1)
	{
		PORTB ^= (1 << PB0); // zmienianie stanu diody na przeciwny
		_delay_ms(500); // opoznienie
	}
}