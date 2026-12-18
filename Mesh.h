//methods
#pragma once
#include <vector>

class Mesh {
public:
    // read matrix, min/max по Z
    bool LoadFromFile(const char* fileName);

    void Draw();

    // Re button
    void ToggleWireframe() { wireframe = !wireframe; }

    float GetZMin() const { return zMin; }
    float GetZMax() const { return zMax; }

private:
    int n = 0;                 // sz matrix
    std::vector<float> z;      // str values
    float zMin = 0.0f, zMax = 0.0f;
    bool wireframe = false;

    void Vertex(int row, int col) const;   // color
};