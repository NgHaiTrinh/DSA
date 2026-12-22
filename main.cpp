#include "core/ClinicEngine.h"
#include "presentation/ConsoleMenu.h"

int main() {
    ClinicEngine engine;
    ConsoleMenu menu(engine, "patients.csv");
    menu.run();
    return 0;
}
