#include "parse.hh"

int main(int argc, char* argv[]) {
    if (argc == 3) {
        parse_scene_and_render(argv[1], argv[2]);
    } else {
        std::cout << "Usage spath [scene_filename] [preview_filename]" << std::endl;
    }

    return EXIT_SUCCESS;
}