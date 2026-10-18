#ifndef PARSE_HH
#define PARSE_HH

#include <iostream>
#include <random>
#include <fstream>
#include <chrono>

#include "camera.hh"
#include "renderer.hh"
#include "sample.hh"
#include "mesh.hh"

std::unique_ptr<Material> parse_material(std::ifstream& scene_file);
void parse_scene_and_render(const char* scene_filename, const char* preview_filename);

#endif /* PARSE_HH */