/**
 * @file
 * Project-wide strong peripheral interrupt handlers.
 *
 * Included exactly once by platform/irq/wiring.cpp (llbase_platform target).
 * Keep this header out of application sources (no #include "llbase_isr.h" in
 * main.cpp), otherwise the handlers are defined twice.
 *
 * SPDX-FileCopyrightText: NONE
 * SPDX-License-Identifier: CC0-1.0
 */
#ifndef LLBASE_ISR_H_
#define LLBASE_ISR_H_

#include "config/defaults.h"
#include "irq/irq.h"
#include "irq/vector_names.h"
#include "board.h"
#include "usb/usb.h"

#ifndef LLBASE_ISR_OWN_USART1
LLBASE_STRONG_ISR(USART1_IRQHandler)
{
    LLBASE_IRQ_PROLOGUE();
    board::uart1.isr();
}
#endif

#if LLBASE_USE_USB && !defined(LLBASE_ISR_OWN_USB)
LLBASE_STRONG_ISR(LLBASE_ISR_USB)
{
    LLBASE_IRQ_PROLOGUE();
    llbase::usb::isr();
}
#endif

#endif // LLBASE_ISR_H_
