/**
 * Minimal application: system clock, LED and a cooperative 500 ms blinker.
 *
 * The LED pin is board specific: board::gpio_c13 exists on the generic_* boards
 * (PC13 is only an example there). A concrete board aliases its LED as
 * board::gpio_led_builtin (see templates/own_board) and calls
 * setup::led(board::gpio_led_builtin).
 */
#include "board.h"
#include "setup.h"
#include "gpio/gpio.h"
#include "process/runnable.h"
#include "timer/systick.h"
#include <cstdint>

using namespace llbase;

namespace
{

class Blinker : public Runnable
{
public:
    void loop(std::uint32_t time) override
    {
        if (alarm(time, 500U))
        {
            board::gpio_c13.toggle();
        }
    }
};

Blinker blinker;

} // namespace

int main(void)
{
    setup::clock();                 // maximum clock of the board
    setup::led(board::gpio_c13);    // port clock + push-pull output (active low)

    Runnable::All::setup(systick.millis());
    for (;;)
    {
        Runnable::All::loop(systick.millis());
    }
}
