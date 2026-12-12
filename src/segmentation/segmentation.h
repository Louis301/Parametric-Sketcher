
#pragma once

#include <iostream>
#include <string>
#include <vector>

struct Segment {
    std::string name;
    std::vector<float> vertices;   // x, y, z, x, y, z...
    std::vector<unsigned int> indices;
};

bool LoadAndVerifyDAE(const std::string& filepath, std::vector<Segment>& out_segments);