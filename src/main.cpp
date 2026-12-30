#include "app/PathlabApp.hpp"

#include <cstdlib>
#include <exception>
#include <filesystem>
#include <iostream>

int main(int argc, char* argv[]) {
    try {
        // Keep runtime resources beside the executable, independent of the launch directory.
        const auto directory = argc > 0
            ? std::filesystem::absolute(argv[0]).parent_path()
            : std::filesystem::current_path();
        PathlabApp app(directory / "assets");
        app.run();
        return EXIT_SUCCESS;
    } catch (const std::exception& error) {
        std::cerr << "PathLab: " << error.what() << '\n';
        return EXIT_FAILURE;
    }
}
