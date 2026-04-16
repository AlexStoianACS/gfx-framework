#pragma once
#include "lab_m1/Tema2/Entities/Static/GameObject.h"

namespace m1
{
    class Station : public GameObject
    {
    public:
        Station(glm::vec3 position, glm::vec3 color, glm::vec3 scale);
        ~Station();

        void RenderMesh(const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix) override;

        glm::vec3 color;
    };
}