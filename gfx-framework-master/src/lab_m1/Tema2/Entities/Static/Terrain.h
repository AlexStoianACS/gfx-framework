#pragma once
#include "lab_m1/Tema2/Entities/Static/GameObject.h"

namespace m1
{
    enum class TerrainType
    {
        PLAIN,
        WATER,
        MOUNTAIN
    };

    class Terrain : public GameObject
    {
    public:
        Terrain(glm::vec3 position, TerrainType type);
        ~Terrain();

        void RenderMesh(const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix) override;

        TerrainType type;
    };
}