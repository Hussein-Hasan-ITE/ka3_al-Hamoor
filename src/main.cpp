// OWNER: P1 (Core). Do not edit.
#include "core/App.h"

int main() {
    App app;
    if (!app.init(1280, 720, "Underwater World")) return -1;
    app.run();
    return 0;
}
