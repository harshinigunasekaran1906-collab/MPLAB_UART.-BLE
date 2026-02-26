#include <xc.h>
#include <string.h>

#pragma config FOSC = INTRC_NOCLKOUT
#pragma config WDTE = OFF
#pragma config PWRTE = OFF
#pragma config MCLRE = ON
#pragma config CP = OFF
#pragma config CPD = OFF
#pragma config BOREN = OFF
#pragma config IESO = OFF
#pragma config FCMEN = OFF
#pragma config LVP = OFF

#define _XTAL_FREQ 8000000

void UART_Init(void)
{
    TRISCbits.TRISC6 = 1;
    TRISCbits.TRISC7 = 1;

    SPBRG = 51;     // 9600 baud
    BRGH = 1;
    SYNC = 0;
    SPEN = 1;
    TXEN = 1;
    CREN = 1;
}

void UART_Write(char d)
{
    while(!PIR1bits.TXIF);
    TXREG = d;
}

void UART_Write_Text(const char *t)
{
    while(*t) UART_Write(*t++);
}

char UART_Read(void)
{
    while(!PIR1bits.RCIF);
    return RCREG;
}

void main(void)
{
    ANSEL = 0;
    ANSELH = 0;
    OSCCON = 0b01110010;

    UART_Init();
    __delay_ms(1000);

    UART_Write_Text("Bluetooth \r\n");

    char rxBuffer[6];
    unsigned char i = 0;

    while(1)
    {
        char ch = UART_Read();

        rxBuffer[i++] = ch;

        if(i == 5)   // length of "hello"
        {
            rxBuffer[5] = '\0';
            i = 0;

            if(strcmp(rxBuffer, "hello") == 0)
            {
                UART_Write_Text("\nhi\r\n");
            }
        }
    }
}
