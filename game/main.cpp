#include "input.h"
#include "visual.h"
#include "menu.h"
#include <cstdlib>
#include <ctime>

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    Input input;
    Visual visual;

    Menu menu(input, visual);
    menu.run();

    return 0;
}
