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
std::pair<double, Camera_state> parse_camera_keyframe(std::ifstream& scene_file, Camera_state previous);
void parse_scene_and_render(const char* scene_filename, const char* snapshot_filename);

#endif /* PARSE_HH */