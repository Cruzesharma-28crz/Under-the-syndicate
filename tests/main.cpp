#include <iostream>
void runCoreTests();
void runPaceTests();
void runWorldTests();
int main() {
    runCoreTests();
    runPaceTests();
    runWorldTests();
    std::cout << "All core, PACE and world tests passed.\\n";
    return 0;
}
