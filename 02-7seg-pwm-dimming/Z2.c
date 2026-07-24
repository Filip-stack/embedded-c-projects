// opis polaczen
// PA0 podlaczone do segmentu "a" ... PA7 podlaczone do segmentu "dp"
// PD7 podlaczone do C4 ... PD4 podlaczone do C1

// kompiluje sie
// dziala zgodnie z wymaganiami
#define F_CPU 4000000UL // czestotliwosc zegara systemowego
#include <avr/io.h> // biblioteka i/o
#include <avr/interrupt.h> // biblioteka do przerwan
#include <avr/pgmspace.h> // biblioteka do obslugi pamieci programu

const uint8_t kody_7seg[16] PROGMEM = { // tablica transkodowania w pamieci programu
	0xC0, 0xF9, 0xA4, 0xB0,0x99, 0x92, 0x82, 0xF8, // 0, 1, 2, 3, 4, 5,6, 7
	0x80, 0x90, 0x88, 0x83, 0xC6, 0xA1, 0x86, 0x8E  // 8, 9, A, B, C, D, E,F
};

volatile uint8_t cyfry_bin[4] = {11, 10, 8, 9}; // kody binarne wyswietlanych cyfr

volatile uint8_t licznik = 0; // licznik aktywnego modulu
volatile uint16_t licznik_5s = 0; // licznik do odmierzania czasu 5 sekund
volatile uint8_t stan_jasnosci = 0; // 0 to 100% jasnosci a 1 to 50% jasnosci

ISR(TIMER1_COMPA_vect) // obsluga wyswietlacza w przerwaniu
{
	licznik++; // modyfikacja licznika
	if(licznik >= 4) {
		licznik = 0;
	}
	// zamiana z kodu binarnego na 7 segmentowy
	uint8_t bin = cyfry_bin[licznik];
	uint8_t kod_7seg = pgm_read_byte(&kody_7seg[bin]);

	PORTA = kod_7seg; // wpisanie kodu na port segmentow
	PORTD &= ~(1 << (7 - licznik)); // aktywacja kolejnego modulu
	licznik_5s++;
	if (licznik_5s >= 1000) // 200 Hz * 5 s = 1000
	{
		licznik_5s = 0;
		
		if (OCR1B >= 2)
		{
			OCR1B /= 2; // Skr�cenie czasu �wiecenia o po�ow�
		}
		
	
	}
	
	

}
ISR(TIMER1_COMPB_vect) { // wylaczenie cyfry
	
	PORTD |= 0xF0; // wygaszenie wyswietlacza, piny PD4-PD7 w stan wysoki
}




int main(void)
{
	DDRA = 0xFF; // port A jako wyjscia
	PORTA = 0xFF; // wszystkie segmenty zgaszone
	DDRD |= 0xF0; // PD4-PD7 jako wyjscia
	PORTD |= 0xF0; // wszystkie moduly wylaczone
	
	OCR1A = 19999; // wartosc maksymalna dla czestotliwosci przerwan 200Hz
	OCR1B = 19900; // poczatkowa jasnosc 100%
	TCCR1B |= (1 << WGM12) | (1 << CS10); // ustawienie trybu CTC i ustawienie preskalera na 1 w timerze 1
	TIMSK |= (1 << OCIE1A) | (1 << OCIE1B); // zezwolenie na przerwania od przyrownania
	
	sei(); // wl�czenie globalnego systemu przerwan

	

	
    while (1) // petla programu
    {	
	asm("nop");	
    }
}
