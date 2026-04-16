#pragma once
#include "lab_m1/Tema2/Entities/Static/GameObject.h"

namespace m1
{
    enum class RailType
    {
        NORMAL,
        BRIDGE,
        TUNNEL
    };

    class Rail : public GameObject
    {
    public:

        Rail(glm::vec3 start, glm::vec3 end, RailType type);
        ~Rail();

        void RenderMesh(const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix) override;

        bool isDamaged;

        RailType type;
        Rail* next;

        int station;

        glm::vec3 startPosition;
        glm::vec3 endPosition;
    };
}