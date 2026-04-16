#pragma once

#include <string>

#include "core/gpu/mesh.h"
#include "utils/glm_utils.h"
#include "lab_m1/Tema1/editor.h"


namespace obj2D
{
    Mesh* CreateSquare(const std::string& name, glm::vec3 leftBottomCorner, float width, glm::vec3 color);
    Mesh* CreateRectangle(const std::string& name, glm::vec3 leftBottomCorner, float width, float height, glm::vec3 color);
    Mesh* CreateStartButton(const std::string& name, glm::vec3 leftBottomCorner, float width, glm::vec3 color);
    Mesh* CreateShipBlock(const std::string& name, glm::vec3 leftBottomCorner, float width, glm::vec3 color1, glm::vec3 color2);
    Mesh* CreateBrick(const std::string& name, glm::vec3 leftBottomCorner, float width, float height, glm::vec3 color);
    Mesh* CreatePaddleFromGrid(const std::string& name, glm::vec3 leftBottomCorner, float width, glm::vec3 color, std::vector<std::vector<editor::BlockType>> grid);
    Mesh* CreateBall(const std::string& name, glm::vec3 center, float radius, glm::vec3 color);
}