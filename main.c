/*
Name: Dom

Description: Using an MSP-EXP430G2ET to apply the timer and interrupt
functions.

Date: 10/30/25
*/

#include <msp430.h>

volatile int blink, i;

int main(void)
{
    volatile unsigned int i;
    WDTCTL = WDTPW + WDTHOLD;                 // Stop watchdog timer
    P1DIR |= (BIT0 | BIT6);                            // Set P1.0 to output direction
    
    //configuring the button
    P1DIR &= ~BIT3;
    P1OUT |= BIT3;
    P1REN |= BIT3;

    //Creating an enabling the interrupt for the button on the
    //microcontroller
    P1IE |= BIT3;
    P1IES |= BIT3;
    P1IFG = 0;


    //Enabling the timer function on the microcontroller
    TACCR0 = 6554;
    TACCTL0 |= CCIE;
    TACTL |= TASSEL0 | MC0;

    __enable_interrupt();

    while(1)
    {

  }
}

/*interrupt function that will turn on the red LED
  when the button on the microcontroller is pressed*/
#pragma vector=PORT1_VECTOR
__interrupt void P1_ISR(void) {
   
  P1OUT ^= BIT6;

  P1IFG = 0;


}

/*Timer that flashes the green LED*/
#pragma vector = TIMER0_A0_VECTOR
__interrupt void TIMER0_A0_ISR(void) {


    if(!(P1IN & BIT6)){
      P1OUT^= BIT0;
    }

}
