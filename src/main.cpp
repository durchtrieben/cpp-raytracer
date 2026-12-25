#include <chrono>
#include <cstdlib>
#include <exception>
#include <fstream>
#include <iostream>
#include <stdexcept>

#include "rt/options.hpp"

int main(int argc, char** argv)
{
    rt::Options options;
    try {
        options = rt::parse_options({argv + 1, argv + argc});
    } catch (const std::invalid_argument& e) {
        std::cerr << "raytracer: " << e.what() << "\n\n" << rt::usage_text;
        return 2;
    }
    if (options.help) {
        std::cout << rt::usage_text;
        return EXIT_SUCCESS;
    }

    // Open before rendering so a bad path fails now and not minutes later.
    std::ofstream out(options.output, std::ios::binary);
    if (!out) {
        std::cerr << "raytracer: cannot open '" << options.output << "' for writing\n";
        return EXIT_FAILURE;
    }

    try {
        const rt::Scene scene = options.scene == rt::SceneId::small ? rt::small_scene()
                                                                    : rt::sphere_field();

        const auto start = std::chrono::steady_clock::now();
        const rt::Image image = rt::render(scene, options.render);
        const std::chrono::duration<double> elapsed = std::chrono::steady_clock::now() - start;

        rt::write_ppm(out, image);
        out.close();
        if (!out) {
            std::cerr << "raytracer: error while writing '" << options.output << "'\n";
            return EXIT_FAILURE;
        }

        std::cerr << options.output << ": " << image.width() << 'x' << image.height() << " in "
                  << elapsed.count() << " s\n";
    } catch (const std::exception& e) {
        std::cerr << "raytracer: " << e.what() << '\n';
        return EXIT_FAILURE;
    }
}
