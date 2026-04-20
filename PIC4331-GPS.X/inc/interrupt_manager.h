/** 
 * interrupt_manager.h
 * 
 * Provides an interrupt that manages all ISRs defined.
 */

#pragma once

void TIMER0_ISR();
void __interrupt (high_priority) ISR();