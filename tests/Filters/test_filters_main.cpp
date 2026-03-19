// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include <iostream>
#include <exception>

#include "test_suites.h"

int main() {
    try {
        std::cout << "###########################################\n";
        std::cout << "       RUNNING ALL UNIT TESTS\n";
        std::cout << "###########################################\n";

        // Call the functions defined in your other files
        runBlurTests();
        runBrightnessTests();
        runGreyscaleTests();
        runEdgeDetectionTests();
        runEmbossTests();
        runThresholdTests();
        runHistogramTests();
        runSaltPepperTests();
        runSharpenTests();
        
        std::cout << "\n###########################################\n";
        std::cout << "    ALL TEST SUITES PASSED SUCCESSFULLY!\n";
        std::cout << "###########################################\n";
        
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "\n[FATAL ERROR] An uncaught exception failed a test: " << e.what() << "\n";
        return 1;
    }
}
