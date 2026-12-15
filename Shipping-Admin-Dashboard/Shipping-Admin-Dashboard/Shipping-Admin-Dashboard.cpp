#include <iostream>
#include "Dashboard.h"

int main() {
    try {
        Dashboard app("shipments.txt");
        app.Run();
    }
    catch (const std::exception& ex) {
        std::cerr << "Fatal application error: " << ex.what() << '\n';
        return 1;
    }
    return 0;
}
