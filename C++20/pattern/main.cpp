#include "pattern.hpp"
#include <cstdlib>

template <PatternIndex T>
void write_pattern_to_image(std::string_view input_file, std::string_view output_file, Pattern<T> &pattern) {
    cv::Mat frame;
    cv::Mat img = cv::imread(std::string(input_file));
    if (img.empty())
        throw PatternException("Could not open input image.");
    // modify with random file junk
    map_pattern<std::string>(frame, pattern, img);
    // write back out to file for next run
    cv::imwrite(std::string(output_file), frame);
    std::cout << "Wrote: " << output_file << " \n";
}

int main(int argc, char **argv) {
    Pattern<std::string> pattern;
    if (argc == 4) {
        try {
            read_file<std::string>(argv[1], pattern);
            write_pattern_to_image<std::string>(argv[2], argv[3], pattern);
        } catch (const std::runtime_error &e) {
            std::cerr << e.what() << "\n";
            return EXIT_FAILURE;
        }
    } else if (argc == 3) {
        try {
            read_stream<std::string>(std::cin, pattern);
            write_pattern_to_image<std::string>(argv[1], argv[2], pattern);
        } catch (const std::runtime_error &e) {
            std::cerr << e.what() << "\n";
            return EXIT_FAILURE;
        }
    } else {
        try {
            read_stream<std::string>(std::cin, pattern);
            pattern.echo(std::cout, false);
        } catch (const std::runtime_error &e) {
            std::cerr << e.what() << "\n";
            return EXIT_FAILURE;
        }
    }
    return EXIT_SUCCESS;
}
